/* INCLUDES */
#include<stdio.h> // io functions: printf(), perror()
#include<ctype.h> // iscntrl()
#include<stdlib.h> //exit(), atexit()
#include<termios.h> //struct termios, c flags, c_cc, tcgetattr, tcsetattr, TCSAFLUSH
#include<unistd.h> // read(), STDIN_FILENO
#include<errno.h> // errno, EAGAIN


/*DATA*/
struct termios orig_termios; // Stores the original terminal state so we can restore it when the program exits

/*FUNCTIONS / TERMINAL SETTINGS*/

//Handles system errors by printing a description of error and exits
void die(const char *s){
	perror(s); // looks at the error 's'-> errno and prints human readable description of the system error
	exit(1); // terminates the program with -1
}

// Reverts back into Canonical Mode after closing the editor
void disableRawMode(){
	//TCSAFLUSH waits for all output pending to be written, and discards all unread input before applying orig_termios
	if(tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios) == -1){
	// tcsetattr sets to terminal (here, the original settings)
		die("tcsetattr"); // for any system error i.e. if(-1 == -1) calls the error function and reports tcsetattr as the reason
	}
}

// Switches Terminal from Canonical Mode to Raw Mode by configuring settings
void enableRawMode(){
	// Fetches the current terminal attributes and saves them to our global backup structure
	if(tcgetattr(STDIN_FILENO, &orig_termios) == -1){
		die("tcgetattr");
	}
	atexit(disableRawMode);
	//atexit funtion is called when main program return 0 at the end

	// Copy original settings into a working struct that we can modify safely
	struct termios raw = orig_termios;

	// Desc of all flags are given at the end
    raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
    raw.c_oflag &= ~(OPOST);
    raw.c_cflag |= (CS8);
	raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);
	raw.c_cc[VMIN] = 0; // VMIN = 0 -> returns without needing any input byte (0 for now, 1 is more suitable for editor)
	raw.c_cc[VTIME] = 1; // VTIME = 1 -> sets a timeout for 0.1 seconds then returns
	if(tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1){
		die("tcsetattr");
	}
}

/*INIT*/
int main(){

	enableRawMode(); //Enables raw mode at the start.
	
	while(1){
		char c = '\0'; /* Reason: 
		                          1. Handles the repeated output caused by VMIN = 0 and VTIME = 1 (0.1 sec timeout).
		                             Prevents the previously typed input character from looping repeatedly when read() returns 0.
		                          2. 'c' contains an arbitrary stack garbage value at creation. Initializing prevents undefined behavior
		                             (e.g., if garbage coincidentally matched ASCII 'q', the program would exit immediately). */
		if(read(STDIN_FILENO, &c, 1) == -1 && errno != EAGAIN){
			// Note: EAGAIN error means "no data available right now, try again later". We ignore it to keep spinning.
			// reads STD input of 1 byte and stores it in 'c'
			// read() return -> 1 if 1 byte inputted | 0 if End Of File | -1 if error during read
			die("read");
		}
		
		if(iscntrl(c)){ // iscntrl -> <ctype.h> (it check whether the char 'c' is a control char or not)
						// control char are from ASCII value 1 - 32 and 127 | non-cntrl char are from 33-126
			printf("%d\r\n", c);	// \r -> carriage return | \n -> new line
									// \r puts the cursor at the start of line and \n puts the cursor line below	
		}
		else{
			printf(" %d (' %c ')\r\n", c, c);
		}
		if(c == 'q'){ // 'q' is the exit button for now
			break;
		}
		
	}

	return 0;
}

/* INPUT FLAGS (c_iflag): Modifies how the terminal processor handles data coming from the keyboard */
    // BRKINT: Turns off sending a SIGINT signal when a break condition occurs (like Ctrl+C on old lines)
    // ICRNL:  Stops translating Carriage Returns (\r / 13) into Newlines (\n / 10). Fixes 'Enter' key reading as 13.
    // INPCK:  Disables input parity checking (largely obsolete but kept for strict raw mode completeness)
    // ISTRIP: Stops stripping the 8th bit off every incoming byte (ensures 8-bit characters pass raw)
    // IXON:   Disables software flow control. Stops Ctrl+S (suspend output) and Ctrl+Q (resume output) from hijacking data.

    /* OUTPUT FLAGS (c_oflag): Modifies how data sent by the program is rendered on the screen */
    // OPOST: Disables all output processing. Stops automatic translation of '\n' into '\r\n'.
    // With OPOST off, printf("\n") only drops down one line; it does not return the cursor to column 0.
   
    /* CONTROL FLAGS (c_cflag): Modifies physical hardware line properties */
    // CS8: Sets the character size to 8 bits per byte. Uses the bitwise OR assignment (|=) to turn this flag ON.

    /* LOCAL FLAGS (c_lflag): Controls driver-level user interaction rules */
    // ECHO:   Stops printing typed characters back to the screen automatically.
    // ICANON: Disables canonical mode. Input is processed byte-by-byte instantly without waiting for 'Enter'.
    // IEXTEN: Disables extended input processing. Stops Ctrl+V (literal character insertion) processing.
    // ISIG:   Disables terminal signals. Stops Ctrl+C (SIGINT) and Ctrl+Z (SIGTSTP) from killing/suspending the program.

    /* CONTROL CHARACTERS (c_cc): Array managing special driver parameters and thresholds */
    //raw.c_cc[VMIN] = 0;  // Minimum number of bytes read() needs to see before returning. 0 means it never blocks waiting for bytes.
    //raw.c_cc[VTIME] = 1; // Read timeout threshold measured in tenths of a second. 1 = 100 milliseconds.
                         // Combined with VMIN=0, read() waits up to 0.1s. If no key is pressed, it returns 0.
