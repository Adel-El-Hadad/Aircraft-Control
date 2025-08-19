#ifndef OPERATOR_CONSOLE_H_
#define OPERATOR_CONSOLE_H_

//#include <queue>
#include <pthread.h>
#include <vector>
#include <string>

#include "Aircraft.h"

class OperatorConsole{
public:
	OperatorConsole();

	static void *startingPoint(void *thread){
		OperatorConsole *self = static_cast<OperatorConsole *>(thread);
		self->run();
	}

	void Join(void){
		pthread_join(thread_id, NULL);
	}

	void setCompSystemChid(int chid){
		compSystemChid = chid;
	}


private:
	pthread_t thread_id;
	atomic_bool readFromCin;
	static pthread_mutex_t mutex;

	int compSystemChid;

	void run();

	void sendCommmandToCompSystem(Message msg);

	static void parseMsg(std::vector<std::string> &dest, std::string &str);
};

#endif /*OPERATORDISPLAY_H_*/
