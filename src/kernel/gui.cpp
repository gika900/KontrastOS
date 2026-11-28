#include "gui.h"
#include "vga.h"
extern Terminal* g_term;
void gui_draw_installer(int selected) { if (!g_term) return; g_term->clear(); g_term->setColor(VGA_WHITE, VGA_BLACK); g_term->write("  KONTRAST OS INSTALLER - PRL32\n"); }
void gui_draw_message(const char* msg) { if (!g_term) return; g_term->clear(); g_term->setColor(VGA_WHITE, VGA_BLACK); g_term->write("\n  "); g_term->write(msg); g_term->write("\n"); }
void gui_draw_install_media(int selected) {
    if (!g_term) return;
    g_term->clear();
    g_term->setColor(VGA_WHITE, VGA_BLACK);
    g_term->write("\n");
    g_term->write("  +----------------------------------------------+\n");
    g_term->setColor(VGA_BLACK, VGA_WHITE);
    g_term->write("   KontrastOS Setup                               \n");
    g_term->setColor(VGA_WHITE, VGA_BLACK);
    g_term->write("  |                                              |\n");
    g_term->write("  |   K  KONTRAST OS                             |\n");
    g_term->write("  |                                              |\n");
    g_term->write("  |   Language to install:                       |\n");
    if (selected==0) { g_term->setColor(VGA_BLACK, VGA_LIGHT_CYAN); g_term->write("  |   [ English (United States)   v ]            |\n"); g_term->setColor(VGA_WHITE, VGA_BLACK); }
    else g_term->write("  |   [ English (United States)   v ]            |\n");
    g_term->write("  |                                              |\n");
    g_term->write("  |   Time and currency format:                  |\n");
    if (selected==1) { g_term->setColor(VGA_BLACK, VGA_LIGHT_CYAN); g_term->write("  |   [ English (United States)   v ]            |\n"); g_term->setColor(VGA_WHITE, VGA_BLACK); }
    else g_term->write("  |   [ English (United States)   v ]            |\n");
    g_term->write("  |                                              |\n");
    g_term->write("  |   Keyboard or input method:                  |\n");
    if (selected==2) { g_term->setColor(VGA_BLACK, VGA_LIGHT_CYAN); g_term->write("  |   [ US   v ]                                 |\n"); g_term->setColor(VGA_WHITE, VGA_BLACK); }
    else g_term->write("  |   [ US   v ]                                 |\n");
    g_term->write("  |                                              |\n");
    g_term->write("  |   Enter language and preferences             |\n");
    g_term->write("  |   and click Next to continue.                |\n");
    g_term->write("  |                                              |\n");
    if (selected==3) { g_term->setColor(VGA_BLACK, VGA_WHITE); g_term->write("  |                        [ Next > ]           |\n"); g_term->setColor(VGA_WHITE, VGA_BLACK); }
    else g_term->write("  |                        [ Next > ]           |\n");
    g_term->write("  |                                              |\n");
    g_term->write("  +----------------------------------------------+\n");
    g_term->write("\n  W/S to move, ENTER = Next\n");
}
void gui_draw_setup_oobe(int selected) {
    if (!g_term) return;
    g_term->clear();
    g_term->setColor(VGA_BLACK, VGA_WHITE);
    g_term->write("  KONTRAST OS SETUP - PRL32                       \n");
    g_term->setColor(VGA_WHITE, VGA_BLACK);
    g_term->write("\n  +----------------------------------------------+\n");
    g_term->write("  |  Is this the right country or region?      |\n");
    g_term->write("  |                                            |\n");
    g_term->write("  |   (O)  Globe                               |\n");
    g_term->write("  |                                            |\n");
    const char* countries[6] = {"Romania","Ukraine","United Kingdom","United States","Germany","France"};
    for (int i=0;i<6;i++) {
        if (i==selected) { g_term->setColor(VGA_WHITE, VGA_BLUE); g_term->write("  |   "); g_term->write(countries[i]); g_term->write("\n"); g_term->setColor(VGA_WHITE, VGA_BLACK); }
        else { g_term->write("  |   "); g_term->write(countries[i]); g_term->write("\n"); }
    }
    g_term->write("  |                                            |\n");
    g_term->write("  |                            [ Yes ]          |\n");
    g_term->write("  |                                            |\n");
    g_term->write("  +----------------------------------------------+\n");
    g_term->write("\n  W/S to move, ENTER = Yes\n");
}
