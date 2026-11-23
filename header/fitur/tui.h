#ifndef FITUR_TUI_H
#define FITUR_TUI_H

#define TUI_RESET "\033[0m"
#define TUI_BOLD "\033[1m"
#define TUI_RED "\033[31m"
#define TUI_GREEN "\033[32m"
#define TUI_YELLOW "\033[33m"
#define TUI_CYAN "\033[36m"

// Menampilkan banner baris demi baris dengan jeda singkat
void tuiPlayIntro(void);

// Judul di dalam kotak, misalnya untuk HELP dan MENU
void tuiPrintBox(const char *title);

void tuiPrintSection(const char *title);

#endif
