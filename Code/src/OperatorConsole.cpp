#include "OperatorConsole.h"
#include <sys/neutrino.h>
#include <atomic>
using namespace std;
pthread_mutex_t OperatorConsole::mutex = PTHREAD_MUTEX_INITIALIZER;

OperatorConsole::OperatorConsole(){
	compSystemChid = -1;

	//Initialize reading user commands
	readFromCin = true;

	//Start thread/execution
	pthread_create(&thread_id, NULL, startingPoint, (void *)this);
}

void OperatorConsole::run() {
	int fd = creat("./command_log.txt",  S_IRUSR | S_IWUSR | S_IXUSR);
	if (fd == -1){
		cout << "OperatorConsole: " << "Failed to open logfile. Errno is " << errno << endl;
	}

	string msg;
	while (readFromCin){
		//Get the command from cin and break it up using spaces, it can be used for set speed commands
		getline(cin,msg);

		cout << msg << endl;
		vector<string> splittedInput;
		parseMsg(splittedInput, msg);

		if (splittedInput.size() == 0)
			continue;

		//Log commmand to command_log.txt
		if (fd != -1) {
			// Create a char buffer with length equal to the message + 1 for the null terminator.
			char *buffer = new char[msg.length() + 1];
			// Copy the C++ string into the char buffer.
			strncpy(buffer, msg.c_str(), msg.length() + 1);
			// Write the command to the file with a newline.
			write(fd, buffer, msg.length() + 1);
			write(fd, "\n", 1);
			// Delete the buffer.
			delete[] buffer;
		}

		//Execute Command (send it to Computer System)
		if (splittedInput[0] == COMMAND_SHOW_AIRCRAFT_STRING) {
			if (splittedInput.size() < 2) {
				cout << "OpConsole: " << "Error: must provide aircraft id"<< endl;
				continue;
			}
			try {
				int aircraftId = stoi(splittedInput[1]);

					//Construct Message
					SingleAircraft a = { aircraftId };
					InternalCommand ic = {
						COMMAND_SHOW_AIRCRAFT, //Display Aircraft
						a //Single Aircraft
					};
					Message message;
					message.internal = ic;

					pthread_mutex_lock(&mutex);
					//Send Message to Computer System
					sendCommmandToCompSystem(message);
					pthread_mutex_unlock(&mutex);

			} catch (invalid_argument &e) {
				cout << "OpConsole: " << "Error: aircraft id is not a valid integer"<< endl;
				continue;
			}
		} else if (splittedInput[0] == COMMAND_SET_SPEED_STRING) {
			if (splittedInput.size() < 5) {
				cout << "Error: a valid command would be \"setspeed id speedX speedY speedZ\"" << endl;
				continue;
			}
			try {
				int aircraftId = stoi(splittedInput[1]);
				int components[3];
				for (size_t i = 0; i < 3; i++) {
					components[i] = stoi(splittedInput[2 + i]);
				}

				//Construct Message
				SingleAircraft a;
				a.details.aircraftId = aircraftId;
				a.details.speed[0] = components[0];
				a.details.speed[1] = components[1];
				a.details.speed[2] = components[2];

				InternalCommand ic = {
					COMMAND_SET_SPEED, //Update Aircraft speed
					a //Single Aircraft
				};

				Message message;
				message.internal = ic;

				pthread_mutex_lock(&mutex);
				//Send Message to Computer System
				sendCommmandToCompSystem(message);
				pthread_mutex_unlock(&mutex);

			} catch (invalid_argument &e) {
				cout << "OpConsole: " << "Error: given values not valid integers"<< endl;
				continue;
			}
		}
		else if(splittedInput[0] == COMMAND_SET_CONGESTION_STRING){

			if (splittedInput.size() < 2) {
				cout << "OpConsole: " << "Error: a valid command would be \"setcongestion [seconds]\"" << endl;
				continue;
			}
			try {
				int congestionDegreeSeconds = stoi(splittedInput[1]);

				if(congestionDegreeSeconds < 0 || congestionDegreeSeconds > 180){
					cout << "OpConsole: " << "Error: must congestion degree in seconds between 0 and 180" << endl;
					continue;
				}

				//Construct Message
				InternalCommand ic;
				ic.command = COMMAND_SET_CONGESTION;
				ic.body.congestionDegreeSeconds = congestionDegreeSeconds;

				Message message;
				message.internal = ic;

				pthread_mutex_lock(&mutex);
				//Send Message to Computer System
				sendCommmandToCompSystem(message);
				pthread_mutex_unlock(&mutex);

			} catch (invalid_argument &e) {
				cout << "OpConsole: " << "Error: degree of congestion is not a valid integer" << endl;
				continue;
			}

		} else {
			cout << "OpConsole: " << "Unknown Command, Available commands: show [id], setspeed [id] [x] [y] [z], setcongestion [seconds]" << endl;
			continue;
		}
	}

	if (fd != -1) {
		close(fd);
	}
}


void OperatorConsole::sendCommmandToCompSystem(Message msg) {
	int coid;
	if ((coid = ConnectAttach(0, 0, compSystemChid, 0, 0)) == -1) {
		cout << "OpConsole: Failed to connect to CompSystem!" << endl;
		return;
	}

	int sendId = MsgSend(coid, &msg, sizeof(msg), 0, 0);

	ConnectDetach(coid);
	if (sendId == -1) {
		cout << "OpConsole: failed to send!" << endl;
		return;
	}
};

// split string by spaces
void OperatorConsole::parseMsg(vector<string> &dest,
		string &str) {
	stringstream ss(str);
	string token;
	while (getline(ss, token, ' ')) {
		dest.push_back(token);
	}
}





