#include <switch.h>
#include <stdio.h>
#include <unistd.h>

static int s_nxlinkSock = -1;

static void nxlinkInit() {
	s_nxlinkSock = nxlinkStdio();
	if (s_nxlinkSock >= 0)
		printf("nxlink activated...\n");
}

static void nxlinkExit() {
	if (s_nxlinkSock >= 0) {
		close(s_nxlinkSock);
		s_nxlinkSock = -1;
	}
}

void userAppInit() {
	socketInitializeDefault(); // enable network
	nxlinkInit(); // enable debug log
	romfsInit(); // to find locale data
}

void userAppExit() {
	romfsExit();
	nxlinkExit();
	socketExit();
}
