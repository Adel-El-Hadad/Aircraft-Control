#include "ComputerSystem.h"
#include <fstream>

ComputerSystem::ComputerSystem(){
	channelId = -1;
	coid = -1;
	operatorChid = -1;
	displayChid = -1;

	congestionDegreeSeconds = 15;

	//Start thread/execution
	pthread_create(&thread_id, NULL, startingPoint, (void *)this);
}

int ComputerSystem::getchannelId() const {
	return channelId;
}

void ComputerSystem::setOperatorChid(int id) {
	operatorChid = id;
}

void ComputerSystem::setDisplayChid(int id) {
	displayChid = id;
}

void ComputerSystem::setCongestionDegreeSeconds(int N) {
	congestionDegreeSeconds = N;
}

void ComputerSystem::setRadar(Radar &radar) {
	this->radar = radar;
}

void ComputerSystem::setCommSystem(CommunicationSystem &commSystem) {
	this->commSystem = commSystem;
}

void ComputerSystem::run() {

	// create channel for pulse timer
	channelId = ChannelCreate(0);
	if (channelId == -1) {
		cout << "couldn't create channel!\n";
	}

	if ((coid = ConnectAttach(0, 0, channelId, 0, 0)) == -1) {
		cout << "ComputerSystem: failed to attach.";
	}

	//Create Tasks that will run on repeat
	createPeriodicTasks();

	// Start listening for messages
	listen();
}

void ComputerSystem::createPeriodicTasks() {

	/*
		 * The following periodic tasks are to be performed by the computer system:
		 * Calculate airspace violation constraints - every 1 second
		 * Save the airspace state and operator requests to the logfile - every 30 seconds
		 * Codes corresponding to the index of the timer in the array are:
		 * AIRSPACE_VIOLATION_CONSTRAINT_TIMER 0
		 * LOG_AIRSPACE_TO_CONSOLE_TIMER 1
		 * OPCON_USER_ACTION_TIMER 2
		 * LOG_AIRSPACE_TO_FILE_TIMER 3
	 */

	// AIRSPACE VIOLATION (1 SECOND) - PULSE VALUE = 1
	struct sigevent sigev;
	timer_t timer;
	SIGEV_PULSE_INIT(&sigev, coid, SIGEV_PULSE_PRIO_INHERIT, 1, 0);
	timer_create(CLOCK_MONOTONIC, &sigev, &timer);
	struct itimerspec timerValue;
	timerValue.it_value.tv_sec = 1;
	timerValue.it_value.tv_nsec = 0;
	timerValue.it_interval.tv_sec = 1;
	timerValue.it_interval.tv_nsec = 0;
	timer_settime(timer, 0, &timerValue, NULL);

	// DISPLAY AIRSPACE (5 SECONDS) - PULSE VALUE = 2
	struct sigevent sigev2;
	timer_t timer2;
	SIGEV_PULSE_INIT(&sigev2, coid, SIGEV_PULSE_PRIO_INHERIT, 2, 0);
	timer_create(CLOCK_MONOTONIC, &sigev2, &timer2);
	struct itimerspec timerValue2;
	timerValue2.it_value.tv_sec = 5;
	timerValue2.it_value.tv_nsec = 0;
	timerValue2.it_interval.tv_sec = 5;
	timerValue2.it_interval.tv_nsec = 0;
	timer_settime(timer2, 0, &timerValue2, NULL);

	// LOG AIRSPACE (30 SECONDS) - PULSE VALUE = 3
	struct sigevent sigev3;
	timer_t timer3;
	SIGEV_PULSE_INIT(&sigev3, coid, SIGEV_PULSE_PRIO_INHERIT, 3, 0);
	timer_create(CLOCK_MONOTONIC, &sigev3, &timer3);
	struct itimerspec timerValue3;
	timerValue3.it_value.tv_sec = 30;
	timerValue3.it_value.tv_nsec = 0;
	timerValue3.it_interval.tv_sec = 30;
	timerValue3.it_interval.tv_nsec = 0;
	timer_settime(timer3, 0, &timerValue3, NULL);

}

void ComputerSystem::listen() {
	int rcvid;
	Message msg;
	while (1) {
		// Wait for any type of message.
		rcvid = MsgReceive(channelId, &msg, sizeof(msg), NULL);
		if (rcvid == 0) {
			// Handle internal switches from the pulses of the various timers.
			switch (msg.pulse.code) {
				case 1: //AIRSPACE VIOLATION
					checkViolations();
					break;
				case 2: //DISPLAY AIRSPACE
					displayAirspace(false);
					break;
				case 3: //LOG AIRSPACE
					displayAirspace(true);
					break;
			default:
				std::cout
						<< "ComputerSystem: received pulse with unknown code: "
						<< msg.pulse.code << " and unknown command: "
						<< msg.command << std::endl;
				break;
			}
		} else {
			// Handle messages from external processes
			cout << "Code received:" << msg.internal.command << endl;

			switch (msg.internal.command) {
				case COMMAND_SHOW_AIRCRAFT:
					sendDisplayCommand(msg.internal.body.single.aircraftId);
					MsgReply(rcvid, EOK, &msg, sizeof(msg));
					break;
				case COMMAND_SET_SPEED:
					commSystem.send(msg.internal.body.single.details.aircraftId, msg.internal.body.single.details.speed);
					sendDisplayCommand(msg.internal.body.single.details.aircraftId);
					MsgReply(rcvid, EOK, &msg, sizeof(msg));
					break;
				case COMMAND_SET_CONGESTION:
					congestionDegreeSeconds = msg.internal.body.congestionDegreeSeconds;
					cout << "Congestion is updated!";
					MsgReply(rcvid, EOK, &msg, sizeof(msg));
					break;
				default:
					std::cout << "ComputerSystem: " << "received unknown command " << msg.command << std::endl;
					MsgError(rcvid, ENOSYS);
					break;
			}
		}
	}
}


void ComputerSystem::sendDisplayCommand(int aircraftNumber) {
	RadarResponse out;
	if (radar.locateAircraft(aircraftNumber, &out)) {
		//Construct Message
		SingleAircraft a;
		a.details.aircraftId = aircraftNumber;
		for(int i = 0; i < 3; i++){
			a.details.pos[i] = out.pos[i];
			a.details.speed[i] = out.speed[i];
		}

		InternalCommand ic = {
			COMMAND_SHOW_AIRCRAFT, //Display Aircraft
			a //Single Aircraft
		};

		Message message;
		message.internal = ic;

		int coid = ConnectAttach(0, 0, displayChid, _NTO_SIDE_CHANNEL, 0);

		if (MsgSend(coid, &message, sizeof(message), NULL, 0) == -1) {
			cout << "ComputerSystem: Couldn't send command to the display." << endl;;
		}

		ConnectDetach(coid);
	} else {
		cout << "The aircraft requested is not found in the airspace" << endl;
	}
}

// Creates a plan view of the system using the data display, instructing it to log either to the console or to a file.
void ComputerSystem::displayAirspace(bool toFile) {

	vector<pair<int, RadarResponse>> airspace = radar.locateAll();
	int count = airspace.size();

	int *id = new int[count];
	int **pos = new int*[count];
	int **speed = new int*[count];

	//Initialize pointer 2d arrays
	for(int i = 0; i < count; i++){
		pos[i] = new int[3];
		speed[i] = new int[3];
	}

	for (int i = 0; i < count; i++) {
		id[i] = airspace[i].first;

		pos[i][0] = airspace[i].second.pos[0];
		pos[i][1] = airspace[i].second.pos[1];
		pos[i][2] = airspace[i].second.pos[2];

		speed[i][0] = airspace[i].second.speed[0];
		speed[i][1] = airspace[i].second.speed[1];
		speed[i][2] = airspace[i].second.speed[2];
	}


	//Constructing Message
	MultipleAircraft a;
	a.numberOfAircrafts = count;
	a.id = id;
	a.pos = pos;
	a.speed = speed;

	CommandBodyUnion cb;
	cb.multiple = a;

	InternalCommand ic;
	ic.command = COMMAND_DISPLAY_GRID;
	ic.body = cb;

	if(toFile){
		ic.command = COMMAND_SAVE_GRID;
	}

	Message message;
	message.internal = ic;

	int coid = ConnectAttach(0, 0, displayChid, _NTO_SIDE_CHANNEL, 0);
	if (MsgSend(coid, &message, sizeof(message), NULL, 0) == -1) {
		cout << "ComputerSystem: Couldn't send command to the display." << endl;;
	}
	ConnectDetach(coid);

	delete[] id;
	delete[] pos;
	delete[] speed;
}


void ComputerSystem::checkViolations() {
	vector<pair<int, RadarResponse>> airspace = radar.locateAll();
	int count = airspace.size();
	for (size_t i = 0; i < airspace.size(); i++) {
		for (size_t j = i + 1; j < airspace.size(); j++) {
			checkPairViolations(airspace[i], airspace[j]);
		}
	}
}


void ComputerSystem::checkPairViolations(pair<int, RadarResponse> a1, pair<int, RadarResponse> a2) {
	// (3D box overlapping): https://stackoverflow.com/a/20925869
	int VERTICAL_LIMIT = 1000;
	int HORIZONTAL_LIMIT = 3000;

	for(int n = 0; n < congestionDegreeSeconds; n++){
		int pos1prediction[3] = {
				a1.second.pos[0] + (a1.second.speed[0] * n),
				a1.second.pos[1] + (a1.second.speed[1] * n),
				a1.second.pos[2] + (a1.second.speed[2] * n)
		};

		int pos2prediction[3] = {
				a2.second.pos[0] + (a2.second.speed[0] * n),
				a2.second.pos[1] + (a2.second.speed[1] * n),
				a2.second.pos[2] + (a2.second.speed[2] * n)
		};

		int x1min = pos1prediction[0] - HORIZONTAL_LIMIT;
		int x1max = pos1prediction[0] + HORIZONTAL_LIMIT;
		int y1min = pos1prediction[1] - HORIZONTAL_LIMIT;
		int y1max = pos1prediction[1] + HORIZONTAL_LIMIT;
		int z1min = pos1prediction[2] - VERTICAL_LIMIT;
		int z1max = pos1prediction[2] + VERTICAL_LIMIT;

		int x2min = pos2prediction[0] - HORIZONTAL_LIMIT;
		int x2max = pos2prediction[0] + HORIZONTAL_LIMIT;
		int y2min = pos2prediction[1] - HORIZONTAL_LIMIT;
		int y2max = pos2prediction[1] + HORIZONTAL_LIMIT;
		int z2min = pos2prediction[2] - VERTICAL_LIMIT;
		int z2max = pos2prediction[2] + VERTICAL_LIMIT;

		if ((x1max >= x2min && x2max >= x1min) && (y1max >= y2min && y2max >= y1min) && (z1max >= z2min && z2max >= z1min)) {
			stringstream ss;
			ss << endl << "ALERT: Safety violation between aircrafts " << a1.first << " and " << a2.first << " in " << n << " seconds." << endl;
			cout << ss.str();

			return;
		}
	}
}

