/*
 * ATC.h
 *
 */

#ifndef ATC_H_
#define ATC_H_

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>


#include "Aircraft.h"
#include "OperatorConsole.h"
#include "Radar.h"
#include "DataDisplay.h"
#include "ComputerSystem.h"
#include "CommunicationSystem.h"

using namespace std;

class ATC {
public:
	ATC(); //Constructor
	virtual ~ATC();
private:
	void loadAircraftsFromFile(void);
	void initiateATC(void);

	vector<Aircraft *> aircrafts;

	int shm_airspace;
	void *airspacePtr;
};

#endif /* ATC_H_ */
