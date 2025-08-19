#ifndef COMPUTER_SYSTEM_H
#define COMPUTER_SYSTEM_H

#include <sys/neutrino.h>
#include <iostream>
#include <map>

#include "Aircraft.h"
#include "Radar.h"
#include "CommunicationSystem.h"

using namespace std;

class ComputerSystem {
public:
	ComputerSystem();
	static void *startingPoint(void *thread){
		ComputerSystem *self = static_cast<ComputerSystem *>(thread);

		self->run();
	}

	void Join(void){
		pthread_join(thread_id, NULL);
	}

	int getchannelId() const;
	void setOperatorChid(int id);
	void setDisplayChid(int id);
	void setRadar(Radar &radar);
	void setCommSystem(CommunicationSystem &commSystem);
	void setCongestionDegreeSeconds(int N);
private:
	int channelId;
	int coid;
	pthread_t thread_id;
	int operatorChid;
	int displayChid;
	int congestionDegreeSeconds;

	Radar radar;
	CommunicationSystem commSystem;

	void run();
	void listen();
	void createPeriodicTasks();

	void sendDisplayCommand(int);
	void displayAirspace(bool toFile);

	void checkViolations(void);
	void checkPairViolations(pair<int, RadarResponse> a1, pair<int, RadarResponse> a2);

};

#endif /*COMPUTER_SYSTEM_H */
