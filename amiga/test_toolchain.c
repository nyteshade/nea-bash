/* test_toolchain.c — Quick SAS/C 6.58 sanity check */
#ifdef __SASC
static const char amiga_ver[] = "$VER: test_toolchain 0.1 (29.3.2026)";
#endif

#include <exec/types.h>
#include <proto/exec.h>
#include <proto/dos.h>

int main(void)
{
    struct Library *DOSBase;

    DOSBase = OpenLibrary("dos.library", 36);
    if (DOSBase) {
        PutStr("Aye, SAS/C 6.58 is workin' bonnie!\n");
        CloseLibrary(DOSBase);
    }
    return 0;
}
