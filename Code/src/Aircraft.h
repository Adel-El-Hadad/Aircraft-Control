//Aircraft.h

#ifndef AIRCRAFT_H
#define AIRCRAFT_H

#include <iostream>
#include <sstream>
#include <string>
#include <pthread.h>
#include <unistd.h>
#include <sys/neutrino.h>

//shm imports
#include <sys/mman.h>
#include <fcntl.h>

#include "Timer.h"
#include "Constants.h"


using namespace std;

typedef struct {
	int pos[3];
	int speed[3];
} RadarResponse;


class Aircraft {
	//Each aircraft would have its own thread
	pthread_t thread_id;

public:
	//Aircraft Constructor
	Aircraft(int id, int arrivalTime, int pos[3], int speed[3]);
	//Destructor
	virtual ~Aircraft();

	static void *startingPoint(void *thread){
		//converting the void pointer to an Aircraft pointer
		Aircraft* self = static_cast<Aircraft *>(thread);
		//start aircraft thread run
		self->Run();
	}

	void Join(void){
		pthread_join(thread_id, NULL);
	}

	void Run(void);

	//getter functions
	int getId(void) {return id;};
	int getchannelId(void) {return channelId;};
	bool isDone(void) {return terminated;};


private:
	void updateAircraftLocation(void);
	bool checkWithinLimits(void);

	int arrivalTime; //scheduled arrival time
	int id; //unique id
	int pos[3]; //3D position
	int speed[3]; //3D speed
	bool terminated;


	pthread_mutex_t mutex;


	time_t startTime;
	time_t finishTime;

	int channelId;
};
#endif /* AIRCRAFT_H */








