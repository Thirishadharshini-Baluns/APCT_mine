#include <stdio.h>
#include <stdlib.h>
#include "phidget22.h"

void CCONV setStateDone(PhidgetHandle phid, void *ctx, PhidgetReturnCode res) {
	sleep(1);
       PhidgetDigitalOutput_setState(phid, 0);
	// Async call completed
}

int main() {
	PhidgetReturnCode res;
	PhidgetDigitalOutputHandle ch;

	PhidgetDigitalOutput_create(&ch);

        Phidget_setIsHubPortDevice((PhidgetHandle)ch, 1);
        Phidget_setHubPort((PhidgetHandle)ch, 0);


	res = Phidget_openWaitForAttachment((PhidgetHandle)ch, PHIDGET_TIMEOUT_DEFAULT);
	if (res != EPHIDGET_OK)
		return 1; // Exit in error

	PhidgetDigitalOutput_setState_async(ch, 1, setStateDone, NULL);
	// NOTE: Make sure to wait for async call to complete before closing the channel
	sleep(1);
//	getchar();
	PhidgetDigitalOutput_delete(&ch);

	return 0;
}
