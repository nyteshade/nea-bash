/* test_init.c — Minimal test to verify bash can start on AmigaOS */

#ifdef __SASC
static const char amiga_ver[] = "$VER: test_init 0.1 (15.4.2026)";
#endif

#include <proto/exec.h>
#include <proto/dos.h>
#include <stdio.h>

int main(int argc, char **argv)
{
    printf("test_init: starting (argc=%d)\n", argc);

    if (argc > 0)
        printf("test_init: argv[0]=%s\n", argv[0]);

    printf("test_init: done\n");
    return 0;
}
