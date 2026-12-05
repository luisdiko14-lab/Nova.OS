#include <stdint.h>
#include <stddef.h>

#define VGA ((volatile uint16_t *)0xB8000)
#define W 80
#define H 25
#define ATTR(f,b) ((uint8_t)(((b) << 4) | (f)))
#define WHITE 15
#define CYAN 11
#define BLUE 1
#define DARK 0
#define GRAY 7
#define GREEN 10
#define RED 12

static uint8_t color = ATTR(WHITE, DARK);
static uint16_t cursor = 0;
static char note[1800];
static unsigned note_len = 0;

static inline void outb(uint16_t port, uint8_t value) {
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}
static inline uint8_t inb(uint16_t port) {
    uint8_t value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}
static void wait(void) { for (volatile unsigned i=0; i<1800000; ++i) __asm__ volatile("pause"); }

static void serial_init(void) {
    outb(0x3f9, 0x00); outb(0x3fb, 0x80); outb(0x3f8, 0x01);
    outb(0x3f9, 0x00); outb(0x3fb, 0x03); outb(0x3fa, 0xc7);
    outb(0x3fc, 0x0b);
}
static void serial_char(char c) {
    for (unsigned i=0; i<100000 && !(inb(0x3fd)&0x20); ++i) {}
    outb(0x3f8, (uint8_t)c);
}
static void serial(const char *s) { while (*s) serial_char(*s++); }

static void clear(uint8_t attr) {
    color=attr; cursor=0;
    for (unsigned i=0;i<W*H;i++) VGA[i]=(uint16_t)(' ' | ((uint16_t)attr<<8));
}
static void put(char c) {
    if (c=='\n') { cursor=((cursor/W)+1)*W; }
    else if (c=='\r') { cursor=(cursor/W)*W; }
    else if (c=='\b') { if(cursor%W) cursor--; VGA[cursor]=(uint16_t)(' '|((uint16_t)color<<8)); }
    else if (cursor < W*H) { VGA[cursor]=(uint16_t)((uint8_t)c|((uint16_t)color<<8)); cursor++; }
    if(cursor>=W*H) cursor=(H-1)*W;
}
static void puts(const char *s) { while(*s) put(*s++); }
static void at(unsigned x,unsigned y,uint8_t attr,const char *s) {
    unsigned p=y*W+x;
    while(*s && p<W*H) { VGA[p]=(uint16_t)((uint8_t)*s++|((uint16_t)attr<<8)); p++; }
}
static void center(unsigned y,uint8_t attr,const char *s) {
    unsigned n=0; while(s[n]) n++;
    at(n<W?(W-n)/2:0,y,attr,s);
}
static void bar(unsigned y,uint8_t attr) {
    for(unsigned x=0;x<W;x++) VGA[y*W+x]=(uint16_t)(' '|((uint16_t)attr<<8));
}
static void reboot(void) {
    serial("NOVA-Lite: restart requested\r\n");
    __asm__ volatile("cli");
    for(unsigned i=0;i<100000;i++) if(!(inb(0x64)&2)) break;
    outb(0x64,0xfe);
    for(volatile unsigned i=0;i<1000000;i++) {}
    __asm__ volatile("int $0x19");
    for(;;) __asm__ volatile("hlt");
}
static const char keymap[128] = {
    0,27,'1','2','3','4','5','6','7','8','9','0','-','=','\b','\t',
    'q','w','e','r','t','y','u','i','o','p','[',']','\n',0,'a','s',
    'd','f','g','h','j','k','l',';','\'','`',0,'\\','z','x','c','v',
    'b','n','m',',','.','/',0,'*',0,' '
};
static int key(void) {
    if(!(inb(0x64)&1)) return -1;
    uint8_t sc=inb(0x60);
    if(sc&0x80) return -1;
    if(sc<sizeof(keymap)) return keymap[sc];
    return -1;
}
static void wait_key(void) { while(key()<0) __asm__ volatile("pause"); }

static void boot_animation(void) {
    clear(ATTR(CYAN,DARK));
    center(5,ATTR(CYAN,DARK),"N O V A - L I T E");
    center(7,ATTR(WHITE,DARK),"A tiny OS. A fresh start.");
    center(12,ATTR(GRAY,DARK),"INITIALIZING THE NOVA CORE");
    for(unsigned p=0;p<=30;p++) {
        at(24,15,ATTR(GRAY,DARK),"[");
        for(unsigned i=0;i<30;i++) at(25+i,15,i<p?ATTR(GREEN,DARK):ATTR(GRAY,DARK),i<p?"#":"-");
        at(55,15,ATTR(GRAY,DARK),"]");
        wait();
    }
    center(18,ATTR(GREEN,DARK),"READY");
    wait();
}
static void desktop(void) {
    clear(ATTR(WHITE,BLUE));
    bar(0,ATTR(WHITE,DARK));
    at(2,0,ATTR(CYAN,DARK),"NOVA-Lite");
    at(66,0,ATTR(GRAY,DARK),"x86_64 DEMO");
    center(7,ATTR(WHITE,BLUE),"Welcome to NOVA-Lite");
    center(9,ATTR(CYAN,BLUE),"Simple. Fast. Yours.");
    at(24,12,ATTR(WHITE,BLUE),"+----------------------+");
    at(24,13,ATTR(WHITE,BLUE),"|  [N]  Notepad         |");
    at(24,14,ATTR(WHITE,BLUE),"|  [T]  Terminal        |");
    at(24,15,ATTR(WHITE,BLUE),"|  [ESC] Quick Menu     |");
    at(24,16,ATTR(WHITE,BLUE),"|  [R]  Restart         |");
    at(24,17,ATTR(WHITE,BLUE),"+----------------------+");
    bar(24,ATTR(WHITE,DARK));
    at(2,24,ATTR(WHITE,DARK),"N: Notepad  T: Terminal  ESC: Quick Menu  R: Restart");
}
static void quick_menu(void) {
    at(24,7,ATTR(WHITE,DARK),"+------------------------------+");
    at(24,8,ATTR(WHITE,DARK),"|          QUICK MENU          |");
    at(24,9,ATTR(WHITE,DARK),"+------------------------------+");
    at(24,11,ATTR(CYAN,DARK),"  N   Open Notepad");
    at(24,12,ATTR(CYAN,DARK),"  T   Open Terminal");
    at(24,13,ATTR(CYAN,DARK),"  D   Return to Desktop");
    at(24,14,ATTR(RED,DARK),"  R   Restart NOVA-Lite");
    at(24,16,ATTR(GRAY,DARK),"  ESC Close menu");
}
static void notepad(void);
static int same(const char *a, const char *b) {
    while (*a && *b && *a == *b) { a++; b++; }
    return *a == 0 && *b == 0;
}
static void terminal(void) {
    char line[64];
    unsigned len=0, row=4;
    clear(ATTR(GRAY,DARK));
    bar(0,ATTR(WHITE,BLUE));
    at(2,0,ATTR(WHITE,BLUE),"NOVA Terminal");
    at(61,0,ATTR(GRAY,BLUE),"ESC: Desktop");
    at(2,2,ATTR(GREEN,DARK),"NOVA-Lite Shell 1.0");
    at(2,3,ATTR(GRAY,DARK),"Type help for commands.");
    for (;;) {
        at(2,row,ATTR(CYAN,DARK),"nova>");
        for (unsigned i=0;i<64;i++) at(8+i,row,ATTR(WHITE,DARK)," ");
        for (unsigned i=0;i<len;i++) { char s[2]={line[i],0}; at(8+i,row,ATTR(WHITE,DARK),s); }
        int k=key();
        if(k<0) { __asm__ volatile("pause"); continue; }
        if(k==27) return;
        if(k=='\b') { if(len) len--; continue; }
        if(k=='\n') {
            line[len]=0;
            row++;
            if(same(line,"help")) {
                at(2,row++,ATTR(WHITE,DARK),"help  about  clear  desktop  notepad  reboot");
            } else if(same(line,"about")) {
                at(2,row++,ATTR(WHITE,DARK),"NOVA-Lite is a tiny standalone x86 OS demo.");
                at(2,row++,ATTR(WHITE,DARK),"No Linux or Debian backend is running.");
            } else if(same(line,"clear")) {
                clear(ATTR(GRAY,DARK)); bar(0,ATTR(WHITE,BLUE));
                at(2,0,ATTR(WHITE,BLUE),"NOVA Terminal");
                row=2;
            } else if(same(line,"desktop")) return;
            else if(same(line,"notepad")) { notepad(); return; }
            else if(same(line,"reboot")) reboot();
            else if(len) at(2,row++,ATTR(RED,DARK),"Unknown command. Type help.");
            len=0;
            if(row>21) { at(2,23,ATTR(GRAY,DARK),"Press ESC to return to desktop."); }
            continue;
        }
        if(k>=32 && k<=126 && len<sizeof(line)-1) line[len++]=(char)k;
    }
}
static void notepad(void) {
    clear(ATTR(WHITE,DARK));
    bar(0,ATTR(WHITE,BLUE));
    at(2,0,ATTR(WHITE,BLUE),"NOVA-Lite Notepad");
    at(58,0,ATTR(GRAY,BLUE),"ESC: Back");
    at(1,2,ATTR(CYAN,DARK),"A tiny place for your thoughts.");
    at(1,3,ATTR(GRAY,DARK),"Type to write. Backspace erases. Enter makes a new line.");
    cursor=5*W;
    for(unsigned i=0;i<note_len;i++) put(note[i]);
    for(;;) {
        int c=key();
        if(c<0) { __asm__ volatile("pause"); continue; }
        if(c==27) return;
        if(c=='\b') { if(note_len){note_len--;note[note_len]=0; if(cursor>5*W){cursor--;VGA[cursor]=(uint16_t)(' '|((uint16_t)color<<8));}} }
        else if(c=='\n') { if(note_len<sizeof(note)-1){note[note_len++]='\n';put('\n');} }
        else if(c>=32 && c<=126 && note_len<sizeof(note)-1) { note[note_len++]=(char)c; put((char)c); }
    }
}
/* PS/2 mouse input: noVNC touch taps are forwarded as pointer clicks. */
static int mouse_x=40, mouse_y=12;
static uint8_t mouse_packet[3], mouse_buttons=0;
static unsigned mouse_cycle=0;
static int mouse_click=0;
static void mouse_write(uint8_t v) {
    for(unsigned i=0;i<100000 && (inb(0x64)&2);i++) {}
    outb(0x64,0xD4);
    for(unsigned i=0;i<100000 && (inb(0x64)&2);i++) {}
    outb(0x60,v);
}
static void mouse_init(void) {
    for(unsigned i=0;i<100000 && (inb(0x64)&2);i++) {}
    outb(0x64,0xA8);
    mouse_write(0xF6);
    for(unsigned i=0;i<100000;i++) if(inb(0x64)&1) (void)inb(0x60);
    mouse_write(0xF4);
    for(unsigned i=0;i<100000;i++) if(inb(0x64)&1) (void)inb(0x60);
}
static void mouse_poll(void) {
    while(inb(0x64)&1) {
        uint8_t status=inb(0x64), v=inb(0x60);
        if(!(status&0x20)) continue;
        if(mouse_cycle==0 && !(v&8)) continue;
        mouse_packet[mouse_cycle++]=v;
        if(mouse_cycle==3) {
            mouse_cycle=0;
            mouse_x+=(int)(int8_t)mouse_packet[1]/4;
            mouse_y-=(int)(int8_t)mouse_packet[2]/4;
            if(mouse_x<0)mouse_x=0;
            if(mouse_x>79)mouse_x=79;
            if(mouse_y<0)mouse_y=0;
            if(mouse_y>24)mouse_y=24;
            uint8_t now=mouse_packet[0]&7;
            if((now&1)&&!(mouse_buttons&1)) mouse_click=1;
            mouse_buttons=now;
        }
    }
}
static int take_click(void) {
    mouse_poll();
    if(!mouse_click)return 0;
    mouse_click=0;
    return 1;
}
static void installer_page(unsigned p) {
    clear(ATTR(WHITE,BLUE)); bar(0,ATTR(WHITE,DARK));
    at(2,0,ATTR(CYAN,DARK),"NOVA-Lite Setup");
    at(60,0,ATTR(GRAY,DARK),"TOUCH / CLICK");
    center(3,ATTR(WHITE,BLUE),"Welcome to NOVA-Lite");
    center(5,ATTR(CYAN,BLUE),"A small OS experience");
    if(p==0) {
        center(10,ATTR(WHITE,BLUE),"+------------------------------------------+");
        center(11,ATTR(WHITE,BLUE),"|             INSTALL NOVA-LITE            |");
        center(12,ATTR(WHITE,BLUE),"|       Start the guided setup preview     |");
        center(13,ATTR(WHITE,BLUE),"+------------------------------------------+");
    } else {
        at(12,8,ATTR(WHITE,BLUE),"Setup preview - no disk changes are made");
        if(p==1) {
            at(16,11,ATTR(CYAN,BLUE),"Language: English");
            at(16,13,ATTR(CYAN,BLUE),"Region / timezone: Default");
            at(16,15,ATTR(CYAN,BLUE),"Keyboard: US (preview)");
        } else if(p==2) {
            at(16,11,ATTR(CYAN,BLUE),"Network: Ethernet / Wi-Fi (preview)");
            at(16,13,ATTR(CYAN,BLUE),"Disk: Automatic / Manual (simulated)");
            at(16,15,ATTR(CYAN,BLUE),"User account: Local account (preview)");
        } else if(p==3) {
            at(16,11,ATTR(GREEN,BLUE),"Ready to install NOVA-Lite");
            at(16,13,ATTR(WHITE,BLUE),"This installation is simulated.");
            at(16,15,ATTR(WHITE,BLUE),"No disk is partitioned or formatted.");
        } else {
            at(16,11,ATTR(GREEN,BLUE),"Setup preview complete!");
            at(16,13,ATTR(WHITE,BLUE),"Select FINISH to open the desktop.");
        }
    }
    at(20,20,ATTR(WHITE,DARK),"< BACK");
    at(52,20,ATTR(WHITE,DARK),"NEXT / FINISH >");
    at(2,24,ATTR(WHITE,DARK),"Tap the bottom buttons or press B / N / Enter.");
}
static void installer(void) {
    unsigned p=0;
    for(;;) {
        installer_page(p);
        for(;;) {
            mouse_poll();
            int c=key();
            if(take_click() && mouse_y>=19) {
                if(mouse_x<40 && p>0) p--;
                else if(p<4) p++;
                else return;
                break;
            }
            if(c==27 || c=='d' || c=='D') return;
            if(c=='n'||c=='N'||c==' '||c=='\n') { if(p<4)p++; else return; break; }
            if(c=='b'||c=='B') { if(p>0)p--; break; }
            __asm__ volatile("pause");
        }
    }
}

void kernel_main(uint32_t magic, uint32_t mbi) {
    (void)mbi;
    serial_init();
    serial("NOVA-Lite: kernel entry\r\n");
    if(magic!=0x36d76289) serial("NOVA-Lite: warning - unexpected multiboot2 magic\r\n");
    mouse_init();
    boot_animation();
    installer();
    desktop();
    serial("NOVA-Lite desktop ready\r\n");
    for(;;) {
        mouse_poll();
        int c=key();
        if(take_click()) {
            if(mouse_y>=12 && mouse_y<=17 && mouse_x>=24 && mouse_x<=48) { notepad(); desktop(); continue; }
            if(mouse_y>=23) { quick_menu(); continue; }
        }
        if(c<0) { __asm__ volatile("pause"); continue; }
        if(c=='n'||c=='N') { notepad(); desktop(); }
        else if(c=='t'||c=='T') { terminal(); desktop(); }
        else if(c==27) {
            quick_menu();
            for(;;) {
                int m=key(); if(m<0){__asm__ volatile("pause");continue;}
                if(m==27||m=='d'||m=='D') { desktop(); break; }
                if(m=='n'||m=='N') { notepad(); desktop(); break; }
                if(m=='t'||m=='T') { terminal(); desktop(); break; }
                if(m=='r'||m=='R') reboot();
            }
        } else if(c=='r'||c=='R') reboot();
    }
}
