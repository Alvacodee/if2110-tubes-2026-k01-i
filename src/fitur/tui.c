#include "fitur/tui.h"

#include <stdio.h>
#include <time.h>

#define INTRO_LINE_DELAY_MS 40

static const char *const BANNER[] = {
    " _   _                               _   _       _",
    "| \\ | | __ _ _ __   __ _  ___  _ __ | \\ | | ___ | |_ ___  ___",
    "|  \\| |/ _` | '_ \\ / _` |/ _ \\| '__||  \\| |/ _ \\| __/ _ \\/ __|",
    "| |\\  | (_| | | | | (_| | (_) | |   | |\\  | (_) | ||  __/\\__ \\",
    "|_| \\_|\\__,_|_| |_|\\__, |\\___/|_|   |_| \\_|\\___/ \\__\\___||___/",
    "                   |___/",
};

static void waitMs(int ms) {
    clock_t end = clock() + (clock_t)(ms * (long)CLOCKS_PER_SEC / 1000);
    while (clock() < end) {
    }
}

void tuiPlayIntro(void) {
    size_t lineCount = sizeof(BANNER) / sizeof(BANNER[0]);
    for (size_t i = 0; i < lineCount; i++) {
        printf(TUI_CYAN "%s" TUI_RESET "\n", BANNER[i]);
        fflush(stdout);
        waitMs(INTRO_LINE_DELAY_MS);
    }
    printf("\n");
}
