/* sys/ioctl.h — AmigaOS stub */
/* No ioctl on AmigaOS. Provides empty definitions so code compiles. */

#ifndef _AMIGA_SYS_IOCTL_H_
#define _AMIGA_SYS_IOCTL_H_

/* Window size structure — used by bash for LINES/COLUMNS */
struct winsize {
    unsigned short ws_row;
    unsigned short ws_col;
    unsigned short ws_xpixel;
    unsigned short ws_ypixel;
};

/* ioctl request codes — stubs */
#define TIOCGWINSZ 0x5413
#define TIOCSWINSZ 0x5414

extern int amiga_ioctl(int fd, unsigned long request, ...);
#define ioctl amiga_ioctl

#endif
