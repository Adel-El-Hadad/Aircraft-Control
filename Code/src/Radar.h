#ifndef RADAR_H_
#define RADAR_H_

#include <vector>
#include <map>

#include "Timer.h"
#include "Aircraft.h"

using namespace std;

class Radar{
public:
	Radar(); //default constructor
	Radar(vector<Aircraft *> &aircrafts); // constructor that takes vector of aircrafts
	bool locateAircraft(int aicraftId, RadarResponse *out); //checks if aircraft is located
	vector<pair<int, RadarResponse>> locateAll(void); // a vector that store

private:
	vector<Aircraft*> aircrafts;

	RadarResponse locateAircraft(Aircraft *p);
};

#endif /* RADAR_H_*/
