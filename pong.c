/* pong.c - Pong: you (W/S) vs a simple AI. Build: gcc pong.c -o pong */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define W 60
#define H 24

static struct termios orig;
static void raw_on(void){ tcgetattr(0,&orig); struct termios t=orig;
    t.c_lflag&=~(ICANON|ECHO); tcsetattr(0,TCSANOW,&t);
    fcntl(0,F_SETFL,fcntl(0,F_GETFL)|O_NONBLOCK); }
static void raw_off(void){ tcsetattr(0,TCSANOW,&orig); printf("\033[?25h"); }

int main(void){
    double bx=W/2,by=H/2,vx=-1,vy=0.4;
    int p1=H/2-2,p2=H/2-2,pad=4,s1=0,s2=0,run=1;
    raw_on(); printf("\033[2J\033[?25l");
    while(run){
        char c; while(read(0,&c,1)==1){
            if(c=='w'&&p1>0)p1--; else if(c=='s'&&p1<H-pad)p1++; else if(c=='q')run=0; }
        bx+=vx; by+=vy;
        if(by<0){by=0;vy=-vy;} if(by>=H-1){by=H-2;vy=-vy;}
        if(bx<=1){ if(by>=p1&&by<p1+pad){vx=-vx; vy+=((by-(p1+pad/2.0))*0.2);} else {s2++; bx=W/2;by=H/2;vx=1;vy=0.4;} }
        if(bx>=W-2){ if(by>=p2&&by<p2+pad){vx=-vx; vy+=((by-(p2+pad/2.0))*0.2);} else {s1++; bx=W/2;by=H/2;vx=-1;vy=-0.4;} }
        int target=(int)by-pad/2; if(p2<target&&p2<H-pad)p2++; else if(p2>target&&p2>0)p2--; /* AI */
        printf("\033[H");
        for(int y=0;y<H;y++){
            for(int x=0;x<W;x++){
                if(x==0&&y>=p1&&y<p1+pad) putchar('|');
                else if(x==W-1&&y>=p2&&y<p2+pad) putchar('|');
                else if(x==(int)bx&&y==(int)by) putchar('O');
                else if(x==W/2) putchar(':');
                else putchar(' ');
            }
            putchar('\n');
        }
        printf(" you %d : %d cpu   (W/S to move, q=quit)\n", s1, s2);
        fflush(stdout);
        usleep(40000);
    }
    raw_off(); printf("\033[2J\033[H Final: you %d : %d cpu\n", s1, s2);
    return 0;
}
