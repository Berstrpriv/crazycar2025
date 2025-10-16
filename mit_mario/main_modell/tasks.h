#ifndef TASKS_H
#define TASKS_H

#include "globals.h"

void send_udpupdate();
void backgroundTask(void *parameter);
void tofupdate(void *parameter);
void mpuupdate(void *parameter);
void predictupdate(void *parameter);

#endif