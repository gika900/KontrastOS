#pragma once
#include <stdint.h>
// Real GUI - Framebuffer 1024x768x32 in C++
void fb_init(uint32_t addr, uint32_t pitch, uint32_t w, uint32_t h, uint32_t bpp);
void fb_clear(uint32_t color);
void fb_rect(int x, int y, int w, int h, uint32_t color);
void fb_rect_border(int x, int y, int w, int h, uint32_t color);
void fb_text(int x, int y, const char* str, uint32_t color, int scale);
void fb_draw_install_media(int sel);
void fb_draw_setup_oobe(int sel);
void fb_draw_install_progress(int percent);
uint32_t fb_rgb(uint8_t r, uint8_t g, uint8_t b);
