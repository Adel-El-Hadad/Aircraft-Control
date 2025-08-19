#ifndef COMMUNICATIONSYSTEM_H_
#define COMMUNICATIONSYSTEM_H_

#include <vector>

#include "Aircraft.h"

class CommunicationSystem {
public:
	CommunicationSystem();
	CommunicationSystem(vector<Aircraft*> &planes);
	bool send(Aircraft* R, int newSpeed[3]);
	bool send(int aircraftId, int newSpeed[3]);

private:
	std::vector<Aircraft*> aircrafts;
};

#endif /* COMMUNICATIONSYSTEM_H_ */
