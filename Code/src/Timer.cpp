#include "Timer.h"

Timer::Timer(int chid){
	if ((coid = ConnectAttach(0, 0, chid, 0, 0)) == -1){
		printf("Timer: Error in ConnectAttach\n");
	}

	SIGEV_PULSE_INIT(&event, coid, SIGEV_PULSE_PRIO_INHERIT, PULSE_FROM_TIMER, 0);

	if (timer_create(CLOCK_REALTIME, &event, &timerid) == -1) {
		printf("Timer: Error in timer_create()\n");
	}
}

Timer::Timer(int chid, int customPulse) {
	if ((coid = ConnectAttach(0, 0, chid, 0, 0)) == -1) {
		printf("Timer: Error in ConnectAttach\n");
	}

	SIGEV_PULSE_INIT(&event, coid, SIGEV_PULSE_PRIO_INHERIT, customPulse, 0);

	if (timer_create(CLOCK_REALTIME, &event, &timerid) == -1) {
		printf("Timer: Error in timer_create()\n");
	}
}

Timer::~Timer() {
	if (ConnectDetach(coid) == -1) {
		printf("Timer: Error in ConnectDetach\n");
	}

	if (timer_delete(timerid) == -1) {
		printf("Timer: Error in timer_delete()\n");
	}
}

// Relative timer
int Timer::setTimer(int offset, int period) {
  timer.it_value.tv_sec = offset / MILLISECONDS_TO_NANOSECONDS;
  timer.it_value.tv_nsec = (offset % MILLISECONDS_TO_NANOSECONDS) * SECONDS_TO_MILLISECONDS;
  timer.it_interval.tv_sec = period / MILLISECONDS_TO_NANOSECONDS;
  timer.it_interval.tv_nsec = (period % MILLISECONDS_TO_NANOSECONDS) * SECONDS_TO_MILLISECONDS;

  return timer_settime(timerid, 0, &timer, NULL);
}

