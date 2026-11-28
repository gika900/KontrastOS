#include "vga.h"
uint16_t Terminal::makeEntry(char c, uint8_t color) { return (uint16_t)c | (uint16_t)color << 8; }
void Terminal::init() { row=0; col=0; setColor(VGA_WHITE, VGA_BLACK); clear(); }
void Terminal::clear() { uint16_t* b=(uint16_t*)0xB8000; for(size_t y=0;y<HEIGHT;y++) for(size_t x=0;x<WIDTH;x++) b[y*WIDTH+x]=makeEntry(' ',color); row=0; col=0; }
void Terminal::setColor(uint8_t fg, uint8_t bg) { color=fg|bg<<4; }
void Terminal::writeChar(char c) { uint16_t* b=(uint16_t*)0xB8000; if(c=='\n'){col=0; if(row<HEIGHT-1) row++; else clear(); return;} if(c=='\b'){ backspace(); return; } b[row*WIDTH+col]=makeEntry(c,color); if(++col==WIDTH){col=0; if(row<HEIGHT-1) row++; else clear();} }
void Terminal::backspace() { uint16_t* b=(uint16_t*)0xB8000; if(col==0){ if(row==0) return; row--; col=WIDTH-1; } else { col--; } b[row*WIDTH+col]=makeEntry(' ',color); }
void Terminal::write(const char* str) { while(*str) writeChar(*str++); }
void Terminal::writeDec(int num) { if(num==0){writeChar('0');return;} char buf[12]; int i=0; bool neg=num<0; if(neg) num=-num; while(num>0){buf[i++]='0'+(num%10);num/=10;} if(neg) writeChar('-'); while(i>0) writeChar(buf[--i]); }
