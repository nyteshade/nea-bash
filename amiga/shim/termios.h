/* termios.h — AmigaOS stub */
/* Minimal definitions so code that checks HAVE_TERMIOS_H compiles.
   Real terminal control will use console.device in Phase 5. */

#ifndef _AMIGA_TERMIOS_H_
#define _AMIGA_TERMIOS_H_

/* Stub — not functional yet */

typedef unsigned int tcflag_t;
typedef unsigned char cc_t;
typedef unsigned int speed_t;

#define NCCS 32

struct termios {
    tcflag_t c_iflag;
    tcflag_t c_oflag;
    tcflag_t c_cflag;
    tcflag_t c_lflag;
    cc_t     c_cc[NCCS];
};

/* Control characters */
#define VEOF     0
#define VEOL     1
#define VERASE   2
#define VKILL    3
#define VINTR    4
#define VQUIT    5
#define VMIN     6
#define VTIME    7

/* c_lflag bits */
#define ECHO    0x0001
#define ECHOE   0x0002
#define ECHOK   0x0004
#define ECHONL  0x0008
#define ICANON  0x0010
#define ISIG    0x0020
#define TOSTOP  0x0040

/* c_iflag bits */
#define ICRNL   0x0001
#define IGNCR   0x0002
#define INLCR   0x0004
#define IXON    0x0008
#define IXOFF   0x0010

/* c_oflag bits */
#define OPOST   0x0001

/* tcsetattr actions */
#define TCSANOW   0
#define TCSADRAIN 1
#define TCSAFLUSH 2

extern int amiga_tcgetattr(int fd, struct termios *t);
extern int amiga_tcsetattr(int fd, int action, const struct termios *t);
extern speed_t amiga_cfgetospeed(const struct termios *t);

#define tcgetattr amiga_tcgetattr
#define tcsetattr amiga_tcsetattr
#define cfgetospeed amiga_cfgetospeed

#endif
