#include "Radar.h"

Radar::Radar() {

}

Radar::Radar(vector<Aircraft *> &aircrafts) {
	this->aircrafts = aircrafts;
}

bool Radar::locateAircraft(int aircraftId, RadarResponse *out){
	for (size_t i = 0; i < aircrafts.size(); i++) {
			if (aircrafts[i]->getId() == aircraftId && !aircrafts[i]->isDone()) {
				*out = locateAircraft(aircrafts[i]);
				return true;
			}
		}
		return false;
}


RadarResponse Radar::locateAircraft(Aircraft* aircraft) {
	// Connect to aircraft
	int coid = ConnectAttach(0, 0, aircraft->getchannelId(), _NTO_SIDE_CHANNEL, 0);

	//Constructing a message
	SingleAircraft ac = {aircraft->getId()};
	InternalCommand ic = {
			COMMAND_RADAR_LOCATE,
			ac // one aircraft
	};
	Message msg;
	msg.internal = ic;

	RadarResponse res;
	MsgSend(coid, &msg, sizeof(msg), &res, sizeof(res));

	ConnectDetach(coid);
	return res;
}

vector<pair<int, RadarResponse>> Radar::locateAll(void) {
	vector<pair<int, RadarResponse>> response;
	for (size_t i = 0; i < aircrafts.size(); i++) {
		if(!aircrafts[i]->isDone()){
			RadarResponse res = locateAircraft(aircrafts[i]);
			response.push_back(std::make_pair(aircrafts[i]->getId(), res));
		}
	}
	return response;
}


