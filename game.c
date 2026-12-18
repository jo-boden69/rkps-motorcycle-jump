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
static double x[4096],y[4096];
static int n, injury[14], count;
double px(int i) {return x[i];}
double py(int i) {return y[i];}
int steps(void) {return n;}
// 1 success, 2 short, 3 long, 4 slipped off the ramp
int fly(double buses,double angle,double speed) {
    double target=buses*15,a=angle*.01745,ground=6,fall=0,drag=0;
    double h=6,d=0;
    speed*=1.5;
    n=0; x[0]=0; y[0]=6;
    do {
        speed-=drag;
        double f=speed*.1,r=f*sin(a);
        fall+=32*.1;
        h=h+r-fall*.1;
        d+=f*cos(a);
        drag=speed/120*32*.1;
        if(d>=target) ground-=r;
        if(ground<0) ground=0;
        if(n<4095){n++;x[n]=d;y[n]=h;}
    } while(h>ground);
    int status;
    double damage;
    if(d<target) {
        status=2;
        damage=(target-d)/5*2+rnd()*5+.5;
    } else {
        if(d<=target+20 && (d-target)/30+rnd()<=.8) return 1;
        status=d>target+20?3:4;
        damage=(d+20-target)/20+rnd()*5;
    }
    count=damage>14?14:damage<1?1:(int)damage;
    for(int i=0;i<14;i++) injury[i]=i;
    for(int k=14;k>14-count;k--) {
        int v=(int)(rnd()*1000)%k, t=injury[v];
        injury[v]=injury[k-1];injury[k-1]=t;
    }
    return status;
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
        for(int i=0;i<n;i++) putchar('*');
        if(result==1) {wins++;puts("HE MADE IT !  GREAT JUMP, KILLER!");}
        else {
            if(result==2) puts("HE'S SHORT OF THE RAMP .....");
            if(result==3) puts("HE JUMPED TOO FAR!");
            if(result!=2) puts("HE MISSED THE RAMP.");
            puts("I THINK HE'S HURT......\nWELL, KILLER, THE DOCTOR SAYS YOU BROKE YOUR:");
            for(int i=14-count;i<14;i++)printf("%.6s\n",parts+6*injury[i]);
        }
        total++;
        if(!yes("WANT TO JUMP AGAIN")) break;
        puts("\n");
    }
    printf("YOU MADE IT  %d  OUT OF  %d  ATTEMPTS.\nBE CAREFUL, NOW.\n",wins,total);
    return 0;
}
#endif

