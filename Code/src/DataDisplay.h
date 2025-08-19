#ifndef DataDisplay_H_
#define DataDisplay_H_

#include <string>
#include "Aircraft.h"
#include "Timer.h"

class DataDisplay {

public:
	DataDisplay();

	static void *startingPoint(void *thread){
		DataDisplay *self = static_cast<DataDisplay *>(thread);

		self->run();
	}

	void Join(void){
		pthread_join(thread_id, NULL);
	}

	int getchannelId() {
		return channelId;
	}
private:
	pthread_t thread_id;
	int channelId;
	int fd;
	void run();
	void receiveMessage();
	string generateGrid(MultipleAircraft &multipleAircraft);

};

#endif /* DataDisplay_H_ */
