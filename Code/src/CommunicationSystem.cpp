#include "CommunicationSystem.h"

CommunicationSystem::CommunicationSystem() {

}
CommunicationSystem::CommunicationSystem(vector<Aircraft*> &aircrafts) {
	this->aircrafts = aircrafts;
}

/**
 * Communication system:
 * This subsystem is responsible for the transmission of controller
 * commands to the specified aircraft. To send a command m to an
 * aircraft R over the communication subsystem, the computer system
 * emits the following command: send(R,m).
 */

bool CommunicationSystem::send(int aircraftId, int newSpeed[3]) {
	for (size_t i = 0; i < aircrafts.size(); i++) {
		if (aircrafts[i]->getId() == aircraftId && !aircrafts[i]->isDone()) {
			return send(aircrafts[i], newSpeed);
		}
	}
	return false;
}

bool CommunicationSystem::send(Aircraft* R, int newSpeed[3]) {

	int coid = ConnectAttach(0, 0, R->getchannelId(), 0, 0);

	//Construct Message
	SingleAircraft a;
	a.details.aircraftId = R->getId();
	a.details.speed[0] = newSpeed[0];
	a.details.speed[1] = newSpeed[1];
	a.details.speed[2] = newSpeed[2];

	InternalCommand ic = {
		COMMAND_COMMUNICATION_SET_SPEED, //Update Aircraft speed
		a //Single Aircraft
	};

	Message msg;
	msg.internal = ic;

	int sendId = MsgSend(coid, &msg, sizeof(msg), NULL, 0);

	ConnectDetach(coid);
	if (sendId == -1) {
		std::cout << "Message failed to send!" << std::endl;
		return false;
	}
	return true;
}
