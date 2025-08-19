#ifndef TIMER_H_
#define TIMER_H_

#include <stdio.h>
#include <iostream>

#include <time.h>
#include <sys/neutrino.h>
#include <sys/siginfo.h>
#include <sys/netmgr.h>
#include <sys/syspage.h>
#include <inttypes.h>
#include <stdint.h>
#include <sync.h>

#include <map>
#include <string>

#include "Constants.h"

// Dynamic allocation of arrays of X ammount of aircrafts
typedef struct {
	int numberOfAircrafts;
	int *id;
	int **pos;
	int **speed;
} MultipleAircraft;


typedef struct {
	int aircraftId;
	int pos[3];
	int speed[3];
} AircraftDetails;

typedef union {
	int aircraftId;
	AircraftDetails details;
} SingleAircraft;

union CommandBodyUnion {
	SingleAircraft single;
	MultipleAircraft multiple;
	int congestionDegreeSeconds;
};

typedef struct {
	int command;
	CommandBodyUnion body;
} InternalCommand;

typedef union {
  //ClientMessage msg;   // a message can be either from a client, or
	int command;
	struct _pulse pulse; // a pulse
	int newSpeed[3];
	//AircraftCommand aircraftCommand;
	InternalCommand internal;
} Message;


class Timer {
public:
	Timer(int chid);
	Timer(int chid, int customPulse);
	~Timer();
	int setTimer(int offset, int period);


	timer_t timerid;         // Timer ID
	struct sigevent event;   // Event structure for timer if it fires
	struct itimerspec timer; // Timerstruct for running timer
	int coid;                // Connection ID for timeout pulse
};

#endif /* TIMER_H_ */

