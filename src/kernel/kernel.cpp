#include "vga.h"
#include "gdt.h"
#include "idt.h"
#include "keyboard.h"
#include "pe.h"
#include "gui_fb.h"
#include "ports.h"
Terminal* g_term = nullptr;
static void delay_ms(int ms) { for (volatile long i=0;i<ms*80000;i++); }
static void fb_parse(uint32_t mbi) {
    uint32_t* p = (uint32_t*)mbi; uint32_t total = p[0]; uint32_t off = 8;
    while (off < total) {
        uint32_t* tag = (uint32_t*)((uint8_t*)mbi + off);
        uint32_t type = tag[0]; uint32_t size = tag[1];
        if (type==8) { fb_init(tag[2], tag[4], tag[5], tag[6], tag[7] & 0xFF); return; }
        off += (size+7)&~7;
    }
}
static void fb_draw_boot(const char* typed) {
    fb_clear(fb_rgb(10,10,20));
    fb_rect(262,300,500,120,fb_rgb(255,255,255));
    fb_rect_border(262,300,500,120,fb_rgb(180,180,180));
    fb_text(282,320,"KONTRAST OS",fb_rgb(20,20,20),3);
    fb_text(282,350,"Type: boot now PRL32",fb_rgb(60,60,60),2);
    fb_rect(282,380,460,30,fb_rgb(240,240,240));
    fb_text(292,388,typed,fb_rgb(0,0,0),2);
    fb_text(282,430,"Press ENTER",fb_rgb(100,100,100),2);
}
extern "C" void kernel_main(uint32_t magic, uint32_t mbi) {
    (void)magic;
    fb_parse(mbi);
    // BOOT PROMPT - IN FRAMEBUFFER, NOT TEXT MODE
    char typed[128]={0}; int len=0;
    fb_draw_boot(typed);
    while (1) {
        if (!keyboard_has_key()) { asm volatile("pause"); continue; }
        char c = keyboard_getchar(); if (!c) continue;
        if (c=='\n') {
            typed[len]=0;
            if (typed[0]=='b' && typed[1]=='o') break;
            len=0; typed[0]=0; fb_draw_boot(typed); continue;
        } else if (c=='\b') { if(len>0){len--; typed[len]=0; fb_draw_boot(typed);} }
        else if (len<100) { typed[len++]=c; typed[len]=0; fb_draw_boot(typed); }
    }
    int sel=0; fb_draw_install_media(sel);
    while (1) {
        if (!keyboard_has_key()) { asm volatile("pause"); continue; }
        char c = keyboard_getchar(); if (!c) continue;
        if (c=='w' || c=='W') { if(sel>0) sel--; fb_draw_install_media(sel); }
        else if (c=='s' || c=='S') { if(sel<3) sel++; fb_draw_install_media(sel); }
        else if (c=='\n') { if (sel==3) break; else { sel++; if(sel>3) sel=3; fb_draw_install_media(sel); } }
    }
    for (int pct=0; pct<=100; pct++) { fb_draw_install_progress(pct); delay_ms(1500); }
    fb_clear(fb_rgb(20,20,20)); fb_text(300,300,"Rebooting...",fb_rgb(255,255,255),3); delay_ms(2000);
    sel=0; fb_draw_setup_oobe(sel);
    while (1) {
        if (!keyboard_has_key()) { asm volatile("pause"); continue; }
        char c = keyboard_getchar(); if (!c) continue;
        if (c=='w' || c=='W') { if(sel>0) sel--; fb_draw_setup_oobe(sel); }
        else if (c=='s' || c=='S') { if(sel<5) sel++; fb_draw_setup_oobe(sel); }
        else if (c=='\n') break;
    }
    fb_clear(fb_rgb(0,120,255)); fb_text(300,300,"Welcome to KontrastOS!",fb_rgb(255,255,255),4);
    while(1){asm volatile("hlt");}
}
