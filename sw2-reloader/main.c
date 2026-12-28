#include <stdio.h>
#include <sys/stat.h>
#include <switch.h>

static void ensure_dir(const char *path) {
    mkdir(path, 0777);
}

static void touch_file(const char *path) {
    FILE *f = fopen(path, "wb");
    if (f) {
        fputc(1, f);
        fclose(f);
    }
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    consoleInit(NULL);

    ensure_dir("sdmc:/config");
    ensure_dir("sdmc:/config/nx-ovlloader");
    ensure_dir("sdmc:/config/ultrahand");
    ensure_dir("sdmc:/config/ultrahand/flags");

    touch_file("sdmc:/config/ultrahand/flags/RELOADING.flag");
    touch_file("sdmc:/config/nx-ovlloader/reload_flag.bin");

    printf("\n\n  Ultrahand Reload requested.\n");
    printf("  nx-ovlloader will restart cleanly on next overlay cycle.\n");
    consoleUpdate(NULL);

    svcSleepThread(1500000000ULL);
    consoleExit(NULL);
    return 0;
}
