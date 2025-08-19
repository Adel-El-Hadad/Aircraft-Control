#include "Aircraft.h"

Aircraft::Aircraft(int id, int arrivalTime, int pos[3], int speed[3]){
	this->id = id;
	this->arrivalTime = arrivalTime;
	this->terminated = false;

	for (int i = 0; i < 3; i++){
		this->pos[i] = pos[i];
		this->speed[i] = speed[i];
	}

	//Start thread
	pthread_create(&thread_id, NULL, startingPoint, (void *)this);
}

//Destructor
Aircraft::~Aircraft() {

}

void Aircraft::Run(void){
	// crating a channel for the timer
	channelId = ChannelCreate(0);
	if (channelId == -1) {
		cout << "could not create channel" << endl;
	}

	// set timer and period and sets offset
	Timer timer(channelId);
	timer.setTimer(arrivalTime * 1000000, AIRCRAFT_PERIOD);


	int rcvid;
	Message msg;
	stringstream ss;

	bool arrived = false;
	while (true) {
		rcvid = MsgReceive(channelId, &msg, sizeof(msg), NULL);
		if(rcvid == 0){
			//A pulse was received!!!!
			switch(msg.pulse.code) {
				case PULSE_FROM_TIMER:
					if(!arrived) {
						arrived = true;
						time(&startTime);
					} else {
						pthread_mutex_lock(&mutex);
						//------Critical Section Starts------

						updateAircraftLocation();

						//Aircraft exited airspace bounds
						if(checkWithinLimits() == false){
							time(&finishTime);
							double execTime = difftime(finishTime, startTime);
							terminated = true;
							ChannelDestroy(channelId);

							ss.clear(); ss.str("");
							ss << endl << "ID: " << id <<  " Terminated with execution time of " << execTime << endl;
							cout << ss.str();

							return;
						}


						//------Critical Section Ends------
						pthread_mutex_unlock(&mutex);
					}
					break;
				default:
					ss.clear(); ss.str("");
					ss << endl << "Aircraft ID: " << id << ": received pulse with unknown code " << msg.pulse.code << endl;
					cout << ss.str();
			}
		} else {
			switch(msg.internal.command){
			case COMMAND_RADAR_LOCATE: {
				RadarResponse res { {pos[0],pos[1],pos[2]}, {speed[0],speed[1],speed[2]}};
				MsgReply(rcvid, EOK, &res, sizeof(res));
				break;
			}

			case COMMAND_COMMUNICATION_SET_SPEED: {
				pthread_mutex_lock(&mutex);
				this->speed[0] = msg.internal.body.single.details.speed[0];
				this->speed[1] = msg.internal.body.single.details.speed[1];
				this->speed[2] = msg.internal.body.single.details.speed[2];
				pthread_mutex_unlock(&mutex);

				MsgReply(rcvid, EOK, NULL, 0);
				break;
			}
			default:
				break;

			}
		}
	}
}

void Aircraft::updateAircraftLocation(void) {
    this->pos[0] += this->speed[0];
    this->pos[1] += this->speed[1];
    this->pos[2] += this->speed[2];
}

bool Aircraft::checkWithinLimits(void) {
	if(pos[0] < SPACE_X_MIN || pos[0] > SPACE_X_MAX || pos[1] < SPACE_Y_MIN || pos[1] > SPACE_Y_MAX || pos[2] < SPACE_Z_MIN || pos[2] > SPACE_Z_MAX){
		//Aircraft out of airspace limits
		return false;
	}
	return true;
}

