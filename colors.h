#ifndef colors_H
#define colors_H

// https://gist.github.com/RabaDabaDoba/145049536f815903c79944599c6f952a

// REGULAR COLORS
#define C_BLACK   "\x1b[0;30m"
#define C_RED     "\x1b[0;31m"
#define C_GREEN   "\x1b[0;32m"
#define C_YELLOW  "\x1b[0;33m"
#define C_BLUE    "\x1b[0;34m"
#define C_PURPLE  "\x1b[0;35m"
#define C_CYAN    "\x1b[0;36m"
#define C_WHITE   "\x1b[0;37m"

// BRIGHT COLORS
#define C_BBLACK  "\x1b[0;90m"
#define C_BRED    "\x1b[0;91m"
#define C_BGREEN  "\x1b[0;92m"
#define C_BYELLOW "\x1b[0;93m"
#define C_BBLUE   "\x1b[0;94m"
#define C_BPURPLE "\x1b[0;95m"
#define C_BCYAN   "\x1b[0;96m"
#define C_BWHITE  "\x1b[0;97m"

// BOLD COLORS
#define C_HBLACK  "\x1b[1;30m"
#define C_HRED    "\x1b[1;31m"
#define C_HGREEN  "\x1b[1;32m"
#define C_HYELLOW "\x1b[1;33m"
#define C_HBLUE   "\x1b[1;34m"
#define C_HPURPLE "\x1b[1;35m"
#define C_HCYAN   "\x1b[1;36m"
#define C_HWHITE  "\x1b[1;37m"

// BACKGROUND COLORS
#define BG_BLACK   "\x1b[40m"
#define BG_RED     "\x1b[41m"
#define BG_GREEN   "\x1b[42m"
#define BG_YELLOW  "\x1b[43m"
#define BG_BLUE    "\x1b[44m"
#define BG_PURPLE  "\x1b[45m"
#define BG_CYAN    "\x1b[46m"
#define BG_WHITE   "\x1b[47m"

// BRIGHT BACKGROUNDS
#define BG_BBLACK   "\x1b[100m"
#define BG_BRED     "\x1b[101m"
#define BG_BGREEN   "\x1b[102m"
#define BG_BYELLOW  "\x1b[103m"
#define BG_BBLUE    "\x1b[104m"
#define BG_BPURPLE  "\x1b[105m"
#define BG_BCYAN    "\x1b[106m"
#define BG_BWHITE   "\x1b[107m"

// Util
#define CURSOR_ENABLE  "\e[?25h"
#define CURSOR_DISABLE "\e[?25l"
#define CURSOR_HOME    "\033[H"
#define CURSOR_CLEAR_LINE "\033[K"

#define C_RESET "\e[0m"

#endif