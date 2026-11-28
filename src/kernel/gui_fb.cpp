#include "gui_fb.h"
static uint32_t* fb=0; static uint32_t fb_pitch=0; static uint32_t fb_w=0; static uint32_t fb_h=0;
uint32_t fb_rgb(uint8_t r, uint8_t g, uint8_t b) { return (r<<16)|(g<<8)|b; }
void fb_init(uint32_t addr, uint32_t pitch, uint32_t w, uint32_t h, uint32_t bpp) { fb=(uint32_t*)addr; fb_pitch=pitch; fb_w=w; fb_h=h; (void)bpp; }
void fb_clear(uint32_t color) { for (uint32_t y=0;y<fb_h;y++) for (uint32_t x=0;x<fb_w;x++) fb[y*(fb_pitch/4)+x]=color; }
void fb_rect(int x, int y, int w, int h, uint32_t color) { for (int yy=y; yy<y+h && yy<(int)fb_h; yy++) for (int xx=x; xx<x+w && xx<(int)fb_w; xx++) if (xx>=0 && yy>=0) fb[yy*(fb_pitch/4)+xx]=color; }
void fb_pixel(int x, int y, uint32_t c) { if (x>=0 && x<(int)fb_w && y>=0 && y<(int)fb_h) fb[y*(fb_pitch/4)+x]=c; }
void fb_rounded_rect(int x, int y, int w, int h, int r, uint32_t color) {
    for (int yy=y; yy<y+h; yy++) for (int xx=x; xx<x+w; xx++) {
        int dx=0, dy=0;
        if (xx<x+r && yy<y+r) { dx=x+r-xx; dy=y+r-yy; }
        else if (xx>=x+w-r && yy<y+r) { dx=xx-(x+w-r-1); dy=y+r-yy; }
        else if (xx<x+r && yy>=y+h-r) { dx=x+r-xx; dy=yy-(y+h-r-1); }
        else if (xx>=x+w-r && yy>=y+h-r) { dx=xx-(x+w-r-1); dy=yy-(y+h-r-1); }
        else { fb_pixel(xx,yy,color); continue; }
        if (dx*dx+dy*dy <= r*r) fb_pixel(xx,yy,color);
    }
}
void fb_shadow(int x, int y, int w, int h, int r) { fb_rounded_rect(x+6,y+6,w,h,r,fb_rgb(0,0,0)); }
// NEW FONT - 7x11, thin, clean, like Segoe / Inter - NOT 8x16 blocky
// Each glyph 11 rows, 7 bits - lowercase friendly, rounded shapes
static const uint8_t FN_A[11]={0x00,0x1C,0x22,0x22,0x3E,0x22,0x22,0x22,0x22,0x00,0x00};
static const uint8_t FN_B[11]={0x00,0x3C,0x22,0x22,0x3C,0x22,0x22,0x22,0x3C,0x00,0x00};
static const uint8_t FN_C[11]={0x00,0x1C,0x22,0x20,0x20,0x20,0x20,0x22,0x1C,0x00,0x00};
static const uint8_t FN_D[11]={0x00,0x3C,0x22,0x22,0x22,0x22,0x22,0x22,0x3C,0x00,0x00};
static const uint8_t FN_E[11]={0x00,0x3E,0x20,0x20,0x3C,0x20,0x20,0x20,0x3E,0x00,0x00};
static const uint8_t FN_F[11]={0x00,0x3E,0x20,0x20,0x3C,0x20,0x20,0x20,0x20,0x00,0x00};
static const uint8_t FN_G[11]={0x00,0x1C,0x22,0x20,0x20,0x2E,0x22,0x22,0x1E,0x00,0x00};
static const uint8_t FN_H[11]={0x00,0x22,0x22,0x22,0x3E,0x22,0x22,0x22,0x22,0x00,0x00};
static const uint8_t FN_I[11]={0x00,0x1C,0x08,0x08,0x08,0x08,0x08,0x08,0x1C,0x00,0x00};
static const uint8_t FN_J[11]={0x00,0x0E,0x04,0x04,0x04,0x04,0x04,0x24,0x18,0x00,0x00};
static const uint8_t FN_K[11]={0x00,0x22,0x24,0x28,0x30,0x28,0x24,0x22,0x22,0x00,0x00};
static const uint8_t FN_L[11]={0x00,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x3E,0x00,0x00};
static const uint8_t FN_M[11]={0x00,0x22,0x36,0x2A,0x2A,0x22,0x22,0x22,0x22,0x00,0x00};
static const uint8_t FN_N[11]={0x00,0x22,0x32,0x2A,0x26,0x22,0x22,0x22,0x22,0x00,0x00};
static const uint8_t FN_O[11]={0x00,0x1C,0x22,0x22,0x22,0x22,0x22,0x22,0x1C,0x00,0x00};
static const uint8_t FN_P[11]={0x00,0x3C,0x22,0x22,0x3C,0x20,0x20,0x20,0x20,0x00,0x00};
static const uint8_t FN_Q[11]={0x00,0x1C,0x22,0x22,0x22,0x22,0x22,0x26,0x1A,0x00,0x00};
static const uint8_t FN_R[11]={0x00,0x3C,0x22,0x22,0x3C,0x28,0x24,0x22,0x22,0x00,0x00};
static const uint8_t FN_S[11]={0x00,0x1C,0x22,0x20,0x1C,0x02,0x22,0x22,0x1C,0x00,0x00};
static const uint8_t FN_T[11]={0x00,0x3E,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x00,0x00};
static const uint8_t FN_U[11]={0x00,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x1C,0x00,0x00};
static const uint8_t FN_V[11]={0x00,0x22,0x22,0x22,0x22,0x22,0x14,0x14,0x08,0x00,0x00};
static const uint8_t FN_W[11]={0x00,0x22,0x22,0x22,0x22,0x2A,0x2A,0x2A,0x14,0x00,0x00};
static const uint8_t FN_X[11]={0x00,0x22,0x22,0x14,0x08,0x08,0x14,0x22,0x22,0x00,0x00};
static const uint8_t FN_Y[11]={0x00,0x22,0x22,0x14,0x08,0x08,0x08,0x08,0x08,0x00,0x00};
static const uint8_t FN_Z[11]={0x00,0x3E,0x02,0x04,0x08,0x10,0x20,0x20,0x3E,0x00,0x00};
static const uint8_t FN_0[11]={0x00,0x1C,0x22,0x26,0x2A,0x32,0x22,0x22,0x1C,0x00,0x00};
static const uint8_t FN_1[11]={0x00,0x08,0x18,0x08,0x08,0x08,0x08,0x08,0x1C,0x00,0x00};
static const uint8_t FN_2[11]={0x00,0x1C,0x22,0x02,0x04,0x08,0x10,0x20,0x3E,0x00,0x00};
static const uint8_t FN_3[11]={0x00,0x3E,0x04,0x08,0x0C,0x02,0x02,0x22,0x1C,0x00,0x00};
static const uint8_t FN_4[11]={0x00,0x04,0x0C,0x14,0x24,0x3E,0x04,0x04,0x04,0x00,0x00};
static const uint8_t FN_5[11]={0x00,0x3E,0x20,0x3C,0x02,0x02,0x22,0x22,0x1C,0x00,0x00};
static const uint8_t FN_6[11]={0x00,0x0C,0x10,0x20,0x3C,0x22,0x22,0x22,0x1C,0x00,0x00};
static const uint8_t FN_7[11]={0x00,0x3E,0x02,0x04,0x08,0x10,0x10,0x10,0x10,0x00,0x00};
static const uint8_t FN_8[11]={0x00,0x1C,0x22,0x22,0x1C,0x22,0x22,0x22,0x1C,0x00,0x00};
static const uint8_t FN_9[11]={0x00,0x1C,0x22,0x22,0x22,0x1E,0x02,0x04,0x18,0x00,0x00};
static const uint8_t FN_DOT[11]={0,0,0,0,0,0,0,0,0,0x0C,0x0C};
static const uint8_t FN_COLON[11]={0,0,0x0C,0x0C,0,0,0,0,0x0C,0x0C,0};
static const uint8_t FN_DASH[11]={0,0,0,0,0,0x3E,0,0,0,0,0};
static const uint8_t FN_SLASH[11]={0,0x02,0x02,0x04,0x04,0x08,0x08,0x10,0x10,0,0};
static const uint8_t FN_LPAREN[11]={0,0x04,0x08,0x10,0x10,0x10,0x10,0x10,0x08,0x04,0};
static const uint8_t FN_RPAREN[11]={0,0x10,0x08,0x04,0x04,0x04,0x04,0x04,0x08,0x10,0};
static const uint8_t FN_GT[11]={0,0x10,0x08,0x04,0x02,0x04,0x08,0x10,0,0,0};
static const uint8_t FN_PCT[11]={0,0x30,0x31,0x02,0x04,0x08,0x10,0x23,0x26,0,0};
static const uint8_t FN_SPACE[11]={0,0,0,0,0,0,0,0,0,0,0};
static const uint8_t* font_for(char c) {
    if (c>='a' && c<='z') c-=32;
    switch(c){case 'A':return FN_A;case 'B':return FN_B;case 'C':return FN_C;case 'D':return FN_D;case 'E':return FN_E;case 'F':return FN_F;case 'G':return FN_G;case 'H':return FN_H;case 'I':return FN_I;case 'J':return FN_J;case 'K':return FN_K;case 'L':return FN_L;case 'M':return FN_M;case 'N':return FN_N;case 'O':return FN_O;case 'P':return FN_P;case 'Q':return FN_Q;case 'R':return FN_R;case 'S':return FN_S;case 'T':return FN_T;case 'U':return FN_U;case 'V':return FN_V;case 'W':return FN_W;case 'X':return FN_X;case 'Y':return FN_Y;case 'Z':return FN_Z;case '0':return FN_0;case '1':return FN_1;case '2':return FN_2;case '3':return FN_3;case '4':return FN_4;case '5':return FN_5;case '6':return FN_6;case '7':return FN_7;case '8':return FN_8;case '9':return FN_9;case '.':return FN_DOT;case ':':return FN_COLON;case '-':return FN_DASH;case '/':return FN_SLASH;case '(':return FN_LPAREN;case ')':return FN_RPAREN;case '>':return FN_GT;case '%':return FN_PCT;default:return FN_SPACE;}
}
void fb_text(int x, int y, const char* str, uint32_t color, int scale) {
    int cx=x;
    while (*str) {
        if (*str==' ') { cx+=7*scale; str++; continue; }
        const uint8_t* f=font_for(*str++);
        for (int row=0; row<11; row++) for (int col=0; col<7; col++) if (f[row] & (1<<(6-col))) fb_rect(cx+col*scale, y+row*scale, scale, scale, color);
        cx+=8*scale;
    }
}
void fb_rect_border(int x, int y, int w, int h, uint32_t color) { fb_rect(x,y,w,2,color); fb_rect(x,y+h-2,w,2,color); fb_rect(x,y,2,h,color); fb_rect(x+w-2,y,2,h,color); }
void fb_draw_install_media(int sel) {
    fb_clear(fb_rgb(28,10,55));
    fb_shadow(262,110,500,540,20);
    fb_rounded_rect(262,110,500,540,20,fb_rgb(255,255,255));
    fb_rounded_rect(262,110,500,52,20,fb_rgb(18,18,22)); fb_rect(262,146,500,16,fb_rgb(18,18,22));
    fb_text(282,126,"KONTRAST OS  SETUP",fb_rgb(255,255,255),2);
    fb_rounded_rect(282,180,52,52,12,fb_rgb(0,120,255)); fb_text(296,192,"K",fb_rgb(255,255,255),2);
    fb_text(350,182,"Kontrast OS",fb_rgb(18,18,22),3);
    fb_text(350,218,"PRL32  -  32-bit",fb_rgb(120,120,120),1);
    fb_text(282,270,"Language to install:",fb_rgb(70,70,70),2);
    fb_rounded_rect(282,294,460,40,10, sel==0?fb_rgb(210,235,255):fb_rgb(242,242,242)); fb_text(296,304,"English (United States)",fb_rgb(20,20,20),1);
    fb_text(282,350,"Time and currency format:",fb_rgb(70,70,70),2);
    fb_rounded_rect(282,374,460,40,10, sel==1?fb_rgb(210,235,255):fb_rgb(242,242,242)); fb_text(296,384,"English (United States)",fb_rgb(20,20,20),1);
    fb_text(282,430,"Keyboard or input method:",fb_rgb(70,70,70),2);
    fb_rounded_rect(282,454,460,40,10, sel==2?fb_rgb(210,235,255):fb_rgb(242,242,242)); fb_text(296,464,"US",fb_rgb(20,20,20),1);
    fb_text(282,514,"Enter your language and preferences",fb_rgb(130,130,130),1);
    fb_rounded_rect(560,580,182,42,12, sel==3?fb_rgb(0,120,255):fb_rgb(170,170,170)); fb_text(612,592,"Next >",fb_rgb(255,255,255),2);
}
void fb_draw_setup_oobe(int sel) {
    fb_clear(fb_rgb(235,235,235));
    fb_shadow(312,110,400,540,20);
    fb_rounded_rect(312,110,400,540,20,fb_rgb(255,255,255));
    fb_rounded_rect(452,135,110,110,55,fb_rgb(0,120,255)); fb_text(488,168,"O",fb_rgb(255,255,255),3);
    fb_text(342,275,"Is this the right",fb_rgb(20,20,20),2); fb_text(342,298,"country or region?",fb_rgb(20,20,20),2);
    const char* cs[6]={"Romania","Ukraine","United Kingdom","United States","Germany","France"};
    for (int i=0;i<6;i++) { int y=330+i*32; if (i==sel) { fb_rounded_rect(342,y,340,26,8,fb_rgb(0,120,255)); fb_text(352,y+6,cs[i],fb_rgb(255,255,255),1); } else fb_text(352,y+6,cs[i],fb_rgb(40,40,40),1); }
    fb_rounded_rect(560,560,160,42,12,fb_rgb(0,120,255)); fb_text(620,572,"Yes",fb_rgb(255,255,255),2);
}
void fb_draw_install_progress(int percent) {
    fb_clear(fb_rgb(15,15,20));
    fb_text(300,300,"Installing KontrastOS PRL32...",fb_rgb(255,255,255),2);
    fb_rounded_rect(300,350,424,28,14,fb_rgb(60,60,60)); if (percent>0) fb_rounded_rect(300,350,424*percent/100,28,14,fb_rgb(0,180,80));
    char buf[16]; int n=0; if (percent>=100){buf[0]='1';buf[1]='0';buf[2]='0';n=3;} else if (percent>=10){buf[0]='0'+percent/10;buf[1]='0'+percent%10;n=2;} else {buf[0]='0'+percent;n=1;} buf[n]=0;
    fb_text(300,400,buf,fb_rgb(255,255,255),2); fb_text(340,400,"%",fb_rgb(255,255,255),2);
}
