#pragma once
#include <stdint.h>
#include <stddef.h>
enum VgaColor { VGA_BLACK=0, VGA_BLUE=1, VGA_GREEN=2, VGA_CYAN=3, VGA_RED=4, VGA_MAGENTA=5, VGA_BROWN=6, VGA_LIGHT_GREY=7, VGA_DARK_GREY=8, VGA_LIGHT_BLUE=9, VGA_LIGHT_GREEN=10, VGA_LIGHT_CYAN=11, VGA_LIGHT_RED=12, VGA_LIGHT_MAGENTA=13, VGA_LIGHT_BROWN=14, VGA_WHITE=15 };
class Terminal {
public:
    void init(); void clear(); void setColor(uint8_t fg, uint8_t bg);
    void write(const char* str); void writeChar(char c); void writeDec(int num);
    void backspace();
private:
    static const size_t WIDTH=80; static const size_t HEIGHT=25;
    size_t row=0; size_t col=0; uint8_t color=0x0F;
    uint16_t makeEntry(char c, uint8_t color);
};
