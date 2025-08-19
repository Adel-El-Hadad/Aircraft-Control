#include <iostream>
using namespace std;
#include "ATC.h"

ATC::ATC() {
	loadAircraftsFromFile();
	initiateATC();
}

ATC::~ATC() {
	// TODO Auto-generated destructor stub
}

void ATC::initiateATC(){
	//Computer System is initialized
	ComputerSystem compSystem;
	//compSystem.setCongestionDegreeSeconds(15);

	while(compSystem.getchannelId() == -1) ;

	//Operator Console is initialized
	OperatorConsole opConsole;
	opConsole.setCompSystemChid(compSystem.getchannelId());

	//Radar is initialized
	Radar radar = Radar(aircrafts);
	compSystem.setRadar(radar);

	//Data Display is initialized
	DataDisplay display;
	while(display.getchannelId() == -1) ;
	compSystem.setDisplayChid(display.getchannelId());

	//Communication System is initialized
	CommunicationSystem commSystem = CommunicationSystem(aircrafts);
	compSystem.setCommSystem(commSystem);

	//Everything is set up!

	//Termination Starts



	//join ComputerSystem thread
	compSystem.Join();

	//join DataDisplay thread
	display.Join();

	//join OperatorConsole thread
	opConsole.Join();

	//join Aircraft threads
	for(size_t i = 0; i < aircrafts.size(); i++){
		aircrafts.at(i)->Join();
	}
}

void ATC::loadAircraftsFromFile(void){

	std::string filename = "./input.txt";
	std::ifstream input_file_stream;
	input_file_stream.open(filename);

	// Check and validate that file is found
	if(!input_file_stream){
		std::cout << "Error while finding input.txt" << std::endl;
		return;
	}

	// Read until end of file
	for (std::string line; std::getline(input_file_stream, line);) {
		// inserting the line into a stream that helps us parse the content
		std::stringstream ss(line);


		//read the aircraft data
		int arrivalTime, id, x, y, z, speedX, speedY, speedZ;
		ss >> arrivalTime >> id >> x >> y >> z >> speedX >> speedY >> speedZ;

		int pos[3] = {x, y, z};
		int speed[3] = {speedX, speedY, speedZ};

		//cout << id << endl;
		Aircraft *aircraft = new Aircraft(id, arrivalTime, pos, speed);

		//Add to aircrafts vector
		aircrafts.push_back(aircraft);
	}

	return;
}
