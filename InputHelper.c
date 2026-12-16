
#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <sys/mman.h>

#include <stdbool.h>
#include <string.h>

static struct termios saved_termios;
static bool term_is_saved = false;

#define KeyEventBuffSize 6

#define IH_SIGINT "^C"

struct KeyboardEvent {
	char buffer[KeyEventBuffSize];
	int buffer_position;
	bool read_input;

	bool BufferingSignal;
};

int ClearKeyboardBuffer(struct KeyboardEvent* event){
	event->buffer_position = 0;
	event->buffer[0] = 0;

	return 0;
};

int GetKeyboardEvent(int fd, struct KeyboardEvent* event){
	printf("event: %s\n",event->buffer);
	if (event->BufferingSignal == false || event->buffer[0] == 0){
		event->buffer_position = 0;
		memset(event->buffer + 1, 0, KeyEventBuffSize); 
	}
	
	if (event->buffer_position >= KeyEventBuffSize - 1){
		event->buffer_position = 0;
		memset(event->buffer + 1, 0, KeyEventBuffSize);
		event->BufferingSignal = false;
	}

	if (event->read_input == true){
		event->buffer_position = 0;
		memset(event->buffer, 0, KeyEventBuffSize);
		event->BufferingSignal = false;
		event->read_input = false;
	}

	event->buffer_position += read(fd, event->buffer + event->buffer_position, KeyEventBuffSize - event->buffer_position);
	tcflush(fd,TCIFLUSH);

	event -> BufferingSignal = false;
	if (event->buffer[0] == '^'){
		printf("signal detected!\n");
		event -> BufferingSignal = true;
	}

	return 0;
}

int tty_raw(int fd){
	struct termios buf;

	//Getting original terminal attributes
	if (tcgetattr(fd, &saved_termios) < 0){
		return -1;
	}

	buf = saved_termios;

	buf.c_lflag &= ~(ECHO | ICANON | IEXTEN); // turned off: echo, canonical, extended input processing, singnal chars
	
	buf.c_iflag &= ~(BRKINT | ICRNL | ISTRIP | IXON); // 

	buf.c_cflag &= ~(CSIZE | PARENB); // clear size bits, parity checking off

	buf.c_oflag &= ~(OPOST);

	buf.c_cc[VMIN] = 1;
	buf.c_cc[VTIME] = 0;

	if (tcsetattr(fd, TCSAFLUSH, &buf) < 0){
		return -1;
	}

	return 0;
}


int tty_reset(int fd){
	if (term_is_saved == true){
		if (tcsetattr(fd, TCSAFLUSH, &saved_termios) < 0){
			return -1;
		} 
	}
	return 0;
}

int ListeningLoop(int fd, struct KeyboardEvent* event){


	while(1){
		GetKeyboardEvent(fd, event);
	}
}

struct KeyboardEvent* StartListener(int fd){
	struct KeyboardEvent* event;
	tty_raw(fd);
	pid_t pid;
	
	event = mmap(NULL, sizeof(*event), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);

	pid = fork();
	if (pid == 0){
		
		ListeningLoop(fd, event);

		return event;
	}

	
	return event;
}

int StopListener(int fd){
	tty_reset(fd);


	return 0;
}
