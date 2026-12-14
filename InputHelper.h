#ifndef InputHelper_H
#define InputHelper_H


#include <stdio.h>
#include <termios.h>
#include <unistd.h>

#include <stdbool.h>

#define KeyEventBuffSize 6

#define IH_SIGINT "^C"

struct KeyboardEvent {
	char buffer[KeyEventBuffSize];
	int buffer_position;

	bool BufferingSignal;
};

int GetKeyboardEvent(int fd, struct KeyboardEvent* event);

int tty_raw(int fd);

int tty_reset(int fd);

#endif
