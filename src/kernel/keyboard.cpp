#include "keyboard.h"
#include "ports.h"
static const char kmap[128] = {0,27,'1','2','3','4','5','6','7','8','9','0','-','=','\b','\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',0,'a','s','d','f','g','h','j','k','l',';','\'','`',0,'\\','z','x','c','v','b','n','m',',','.','/',0,'*',0,' ',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
static const char kmap_shift[128] = {0,27,'!','@','#','$','%','^','&','*','(',')','_','+','\b','\t','Q','W','E','R','T','Y','U','I','O','P','{','}','\n',0,'A','S','D','F','G','H','J','K','L',':','"','~',0,'|','Z','X','C','V','B','N','M','<','>','?',0,'*',0,' ',0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
static bool shift=false;
static bool e0=false;
static uint8_t last_make=0;
void keyboard_init() { outb(0x64, 0xAE); }
bool keyboard_has_key() { return (inb(0x64) & 1) != 0; }
char keyboard_getchar() {
    uint8_t sc = inb(0x60);
    if (sc==0xE0) { e0=true; return 0; }
    if (e0) { e0=false; return 0; }
    if (sc==0x2A || sc==0x36) { shift=true; last_make=0; return 0; }
    if (sc==0xAA || sc==0xB6) { shift=false; last_make=0; return 0; }
    if (sc & 0x80) { if ((sc & 0x7F)==last_make) last_make=0; return 0; }
    if (sc>=128) return 0;
    if (sc==last_make) return 0;
    last_make=sc;
    return shift ? kmap_shift[sc] : kmap[sc];
}
