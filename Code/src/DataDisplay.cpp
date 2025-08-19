#include "DataDisplay.h"
using namespace std;
DataDisplay::DataDisplay(){
	channelId = -1;
	fd = -1;

	//start thread
	pthread_create(&thread_id, NULL, startingPoint, (void *)this);
}

void DataDisplay::run() {
	if ((channelId = ChannelCreate(0)) == -1) {
			cout << "channel creation failed. Exiting thread." << endl;
			return;
	}

	// Open log file
	fd = creat("./DataDisplay_log.txt", S_IRUSR | S_IWUSR | S_IXUSR);
	if (fd == -1) {
		cout << "DataDataDisplay: " << "Failed to open logfile. Errno is " << errno << endl;
	}

	receiveMessage(); //start to listen for messages

		// Close log file
		if (fd != -1) {
			close(fd);
		}
}

void DataDisplay::receiveMessage(){
	int rcvid; //receive id
	Message msg; //stores message
	stringstream ss;

	while(true) {
		rcvid = MsgReceive(channelId, &msg, sizeof(msg), NULL);

		switch (msg.internal.command) {
		case COMMAND_SHOW_AIRCRAFT: {
			MsgReply(rcvid, EOK, 0, 0); // Sends basic ACK

			int pos[3], speed[3];
			for (int i = 0; i < 3; i++){
				pos[i] = msg.internal.body.single.details.pos[i];
				speed[i]= msg.internal.body.single.details.speed[i];

			}

			ss.clear();
			ss.str("");
			ss << "Aircraft ID: " << msg.internal.body.single.details.aircraftId
				<< "  " << "Position: " << "<" << pos[0] << "," << pos[1] << "," << pos[2] << ">"
				<< "  " << "Speed: " << "<" << speed[0] << "," << speed[1] << "," << speed[2] << ">"
				<< endl;

			cout << ss.str(); // output the string
			break;
		}

		case COMMAND_DISPLAY_GRID: {
			cout << generateGrid(msg.internal.body.multiple);
			MsgReply(rcvid, EOK, 0, 0); // Sends basic ACK
			break;
		}

		case COMMAND_SAVE_GRID: {
		// command to save a copy of the grid
			string grid = generateGrid(msg.internal.body.multiple);
			MsgReply(rcvid, EOK, 0, 0); // Sends basic ACK

			if (fd != -1) {
			//checks if file is open
				char *buffer = new char[grid.length() + 1];
				strncpy(buffer, grid.c_str(), grid.length() + 1);
				write(fd, buffer, grid.length() + 1);
				write(fd, "\n", 1);
				delete[] buffer;
			} else {
				cout << "DataDisplay: Received a log command but the log file is not opened." << endl;
			}

			break;
		}
		}
	}
}


string DataDisplay::generateGrid(MultipleAircraft &multipleAircraft) {
	constexpr int rowSize = 25;
	constexpr int columnSize = 25;
	constexpr int cellSize = 4000; //100000/25 = 4000

	// since the grid should be 100000ft x 100000ft
	string grid[rowSize][columnSize];
	for (int i = 0; i < multipleAircraft.numberOfAircrafts; i++) {
			for (int j = 0; j < rowSize; j++) {
				if (multipleAircraft.pos[i][1] >= (cellSize * j) && multipleAircraft.pos[i][1] < (cellSize * (j + 1))) {
					for (int k = 0; k < columnSize; k++) {
						if (multipleAircraft.pos[i][0] >= (cellSize * k) && multipleAircraft.pos[i][0] < (cellSize * (k + 1))) {
							if (grid[j][k] != "") {
								grid[j][k] += ",";
							}
							grid[j][k] += to_string(multipleAircraft.id[i]);
						}
					}
				}
			}
		}

	stringstream output;
		for (int i = 0; i < rowSize; i++) {
			output << endl;
			for (int j = 0; j < columnSize; j++) {
				if (grid[i][j] == "") {
					output << "| ";
				} else {
					output << "|" + grid[i][j];
				}
			}
		}

		output << endl;
		return output.str();

}

















