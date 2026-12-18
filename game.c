static unsigned state;
void init(unsigned s) { state=s; }
static double rnd(void) {
    state=1664525u*state+1013904223u;
    return state/4294967296.0;
}

#ifdef __wasm__
__attribute__((import_module("env"),import_name("sin"))) extern double sin(double);
__attribute__((import_module("env"),import_name("cos"))) extern double cos(double);
#else
#include <math.h>
#endif
#define VM_TRIG
#include "vm.h"
double px(int i) {return mem[V_x+i];}
double py(int i) {return mem[V_y+i];}
int steps(void) {return (int)mem[V_n];}
int fly(double buses,double angle,double speed) {
    mem[V_buses]=buses;
    mem[V_angle]=angle;
    mem[V_speed]=speed;
    return run(FN_fly);
}
#ifndef __wasm__
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
static char answer[128];
static int yes(const char *question) {
    printf("%s? ",question);
    fflush(stdout);
    if (!fgets(answer,sizeof answer,stdin)) exit(0);
    return answer[0]=='Y';
}
static double ask(const char *question) {
    double v;
    do {
        printf("%s? ",question); fflush(stdout);
        if(!fgets(answer,sizeof answer,stdin)) exit(0);
    } while(sscanf(answer,"%lf",&v)!=1||!isfinite(v)||fabs(v)>1e6);
    return v;
}
int main(int argc,char **argv) {
    init(argc>1?strtoul(argv[1],0,10):(unsigned)time(NULL));
    const char parts[]="R.ARM L.ARM R.LEG L.LEG BACK  NECK  SKULL RIBS  KNEE  BUTT  FACE  PELVISPRIDE BIKE  ";
    int wins=0,total=0;
    puts("                    MOTORCYCLE JUMP\n                   CREATIVE COMPUTING\n                 MORRISTOWN, NEW JERSEY\n\n\n\nWE'RE AT THE SCENE OF THE BIG MOTORCYCLE JUMP!");
    for(;;) {
        double b=ask("HOW MANY BUSSES WILL YOU TRY TO JUMP"),a,s;
        printf("% .9g  BUSSES!  THAT'S % .9g  FEET!\n",b,b*15);
        for(;;) {
            a=ask("WHAT RAMP ANGLE WILL YOU USE");
            if(a>0&&a<90) break;
            printf("% .9g  DEGREES? THAT'S IMPOSSIBLE.  COME ON NOW, \n",a);
        }
        for(;;){
            s=ask("HOW FAST WILL YOU LEAVE THE RAMP");
            puts("      GOOD LUCK!");
            if(s>0) break;
            printf("A PRACTICE JUMP!\nOK, THIS TIME ");
        }
        puts("THERE HE GOES!!!!");
        int result=fly(b,a,s);
        for(int i=0;i<steps();i++) putchar('*');
        if(result==1) {wins++;puts("HE MADE IT !  GREAT JUMP, KILLER!");}
        else {
            if(result==2) puts("HE'S SHORT OF THE RAMP .....");
            if(result==3) puts("HE JUMPED TOO FAR!");
            if(result!=2) puts("HE MISSED THE RAMP.");
            puts("I THINK HE'S HURT......\nWELL, KILLER, THE DOCTOR SAYS YOU BROKE YOUR:");
            for(int i=14-(int)mem[V_count];i<14;i++)printf("%.6s\n",parts+6*(int)mem[V_injury+i]);
        }
        total++;
        if(!yes("WANT TO JUMP AGAIN")) break;
        puts("\n");
    }
    printf("YOU MADE IT  %d  OUT OF  %d  ATTEMPTS.\nBE CAREFUL, NOW.\n",wins,total);
    return 0;
}
#endif

