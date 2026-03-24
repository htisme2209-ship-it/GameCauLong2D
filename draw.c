#include <graphics.h>
#include <stdio.h>
#include <math.h>
#include "types.h"
#include "draw.h"

/* ---- Tien ich: in chu khong bi o den ---- */
static void txt(int x,int y,const char*s,int fg,int bg){
    setbkcolor(bg); 
	setcolor(fg);
    outtextxy(x,y,(char*)s);
    setbkcolor(BLACK);
}

static void txts(int x,int y,const char*s,int fg,int bg,int style,int sz){
    setbkcolor(bg);
	 setcolor(fg);
    settextstyle(style,HORIZ_DIR,sz);
    outtextxy(x,y,(char*)s);
    setbkcolor(BLACK);
    settextstyle(DEFAULT_FONT,HORIZ_DIR,1);
}

/* ---- Ve hop 3D hien dai ---- */
static void panel(int x1,int y1,int x2,int y2,int bg,int border){
    setfillstyle(SOLID_FILL,DARKGRAY); bar(x1+4,y1+4,x2+4,y2+4);
    setfillstyle(SOLID_FILL,bg);       bar(x1,y1,x2,y2);
    setcolor(border); rectangle(x1,y1,x2,y2);
    setcolor(WHITE);
    line(x1+1,y1+1,x2-1,y1+1); line(x1+1,y1+1,x1+1,y2-1);
    setcolor(DARKGRAY);
    line(x1+2,y2-1,x2-1,y2-1); line(x2-1,y1+2,x2-1,y2-1);
}

static void accentLine(int x1,int y1,int x2,int y2,int c){
    setcolor(c); setlinestyle(SOLID_LINE,0,3);
    line(x1,y1,x2,y2); setlinestyle(SOLID_LINE,0,1);
}

static void keyBtn(int x,int y,int w,int h,
                   const char*label,int bgc,int fgc){
    setfillstyle(SOLID_FILL,DARKGRAY); bar(x+3,y+3,x+w+3,y+h+3);
    setfillstyle(SOLID_FILL,bgc); bar(x,y,x+w,y+h);
    setcolor(fgc); rectangle(x,y,x+w,y+h);
    setcolor(WHITE); line(x+1,y+1,x+w-1,y+1); line(x+1,y+1,x+1,y+h-1);
    setcolor(DARKGRAY); line(x+2,y+h-1,x+w-1,y+h-1); line(x+w-1,y+2,x+w-1,y+h-1);
    txt(x+4, y+(h-8)/2, label, fgc, bgc);
}

/* ============================================================
 * veNen - Nen san cau long hien dai
 * FIX: Mo rong phai san tu x=956 -> x=1156 de can giua SCREEN_W=1200
 * ============================================================ */
void veNen(void){
    int i;

    setfillstyle(SOLID_FILL,BLACK); bar(0,0,SCREEN_W,SCREEN_H);

    /* --- Khan dai 2 ben (44px moi ben, doi xung) --- */
    for(i=0;i<GROUND_Y;i+=20){
        int c = (i/20 % 2 == 0) ? DARKGRAY : BLACK;
        setfillstyle(SOLID_FILL,c);
        bar(0,i,44,i+20);
    }
    setcolor(YELLOW); setlinestyle(SOLID_LINE,0,2);
    line(44,0,44,GROUND_Y); setlinestyle(SOLID_LINE,0,1);

    /* FIX: Curtain phai bat dau tu SCREEN_W-44=1156 (truoc la 956) */
    for(i=0;i<GROUND_Y;i+=20){
        int c = (i/20 % 2 == 0) ? DARKGRAY : BLACK;
        setfillstyle(SOLID_FILL,c);
        bar(1156,i,SCREEN_W,i+20);
    }
    setcolor(YELLOW); setlinestyle(SOLID_LINE,0,2);
    line(1156,0,1156,GROUND_Y); setlinestyle(SOLID_LINE,0,1);

    /* === TRAN NHA (FIX: mo rong den 1156) === */
    setfillstyle(SOLID_FILL,DARKGRAY); bar(44,0,1156,48);
    setfillstyle(SOLID_FILL,BLACK);    bar(44,42,1156,50);

    /* === DEN PHA (FIX: 3 den tai x=200, 600, 1000) === */
    /* Den 1 */
    setfillstyle(SOLID_FILL,YELLOW); setcolor(YELLOW);
    fillellipse(200,14,12,8);
    setfillstyle(SOLID_FILL,WHITE); fillellipse(200,14,6,4);
    setcolor(DARKGRAY);
    line(188,20,100,GROUND_Y-142);  line(212,20,300,GROUND_Y-142);
    setcolor(YELLOW);
    line(194,20,130,GROUND_Y-142);  line(206,20,270,GROUND_Y-142);

    /* Den 2 (FIX: x=600 = NET_X, truoc la 500) */
    setfillstyle(SOLID_FILL,YELLOW); setcolor(YELLOW);
    fillellipse(600,14,12,8);
    setfillstyle(SOLID_FILL,WHITE); fillellipse(600,14,6,4);
    setcolor(DARKGRAY);
    line(588,20,510,GROUND_Y-142); line(612,20,690,GROUND_Y-142);
    setcolor(YELLOW);
    line(594,20,530,GROUND_Y-142); line(606,20,670,GROUND_Y-142);

    /* Den 3 (FIX: x=1000, truoc la 800) */
    setfillstyle(SOLID_FILL,YELLOW); setcolor(YELLOW);
    fillellipse(1000,14,12,8);
    setfillstyle(SOLID_FILL,WHITE); fillellipse(1000,14,6,4);
    setcolor(DARKGRAY);
    line(988,20,900,GROUND_Y-142); line(1012,20,1100,GROUND_Y-142);
    setcolor(YELLOW);
    line(994,20,920,GROUND_Y-142); line(1006,20,1080,GROUND_Y-142);

    /* === BIEN QUANG CAO LED === */
    /* Banner trai (giu nguyen) */
    setfillstyle(SOLID_FILL,BLACK); bar(120,24,460,48);
    setcolor(CYAN); setlinestyle(SOLID_LINE,0,2);
    rectangle(120,24,460,48); setlinestyle(SOLID_LINE,0,1);
    setfillstyle(SOLID_FILL,CYAN);
    fillellipse(124,28,2,2); fillellipse(456,28,2,2);
    fillellipse(124,44,2,2); fillellipse(456,44,2,2);
    txts(138,28,">> CAU LONG 2D - TRAN DAU HOT <<",LIGHTCYAN,BLACK,BOLD_FONT,1);

    /* Banner phai (FIX: dich sang phai, tu 540-880 -> 740-1080) */
    setfillstyle(SOLID_FILL,BLACK); bar(740,24,1080,48);
    setcolor(LIGHTRED); setlinestyle(SOLID_LINE,0,2);
    rectangle(740,24,1080,48); setlinestyle(SOLID_LINE,0,1);
    setfillstyle(SOLID_FILL,LIGHTRED);
    fillellipse(744,28,2,2); fillellipse(1076,28,2,2);
    fillellipse(744,44,2,2); fillellipse(1076,44,2,2);
    txts(758,28,">> WELCOME TO BADMINTON ARENA <<",LIGHTRED,BLACK,BOLD_FONT,1);

    /* === NEN SAU SAN (FIX: mo rong den 1156) === */
    setfillstyle(SOLID_FILL,BLACK); bar(44,50,1156,GROUND_Y-142);

    /* === SAN GO (FIX: mo rong den 1154) === */
    setfillstyle(SOLID_FILL,BROWN); bar(46,GROUND_Y-142,1154,GROUND_Y);

    setcolor(DARKGRAY);
    for(i=GROUND_Y-142;i<GROUND_Y;i+=14) line(46,i,1154,i);
    for(i=46;i<1154;i+=55){
        int offset = ((i/55) % 2 == 0) ? 0 : 7;
        setcolor(DARKGRAY);
        line(i,GROUND_Y-142+offset,i,GROUND_Y);
    }
    for(i=GROUND_Y-142;i<GROUND_Y;i+=28){
        setfillstyle(SOLID_FILL,6);
        bar(46,i,1154,i+2);
    }

    /* === DUONG KE SAN (FIX: phai tu 950->1150, service line phai 742->942) === */
    setcolor(WHITE); setlinestyle(SOLID_LINE,0,3);
    rectangle(50,GROUND_Y-140,1150,GROUND_Y-1);
    line(50,GROUND_Y-70,1150,GROUND_Y-70);
    setlinestyle(SOLID_LINE,0,2);
    line(258,GROUND_Y-140,258,GROUND_Y-1);
    line(942,GROUND_Y-140,942,GROUND_Y-1);  /* FIX: 742 -> 942 (doi xung voi 258) */
    setlinestyle(SOLID_LINE,0,1);

    /* FIX: Duong giua dut khuc tai NET_X=600 (truoc la 500) */
    setcolor(LIGHTGRAY);
    for(i=GROUND_Y-140;i<GROUND_Y;i+=8) line(NET_X,i,NET_X,i+4);

    /* FIX: Vach vang mo rong den 1100 */
    setfillstyle(SOLID_FILL,YELLOW); bar(100,GROUND_Y-4,1100,GROUND_Y-2);

    /* === DUOI SAN === */
    setfillstyle(SOLID_FILL,DARKGRAY); bar(0,GROUND_Y,SCREEN_W,SCREEN_H);
    setcolor(YELLOW); setlinestyle(SOLID_LINE,0,3);
    line(0,GROUND_Y,SCREEN_W,GROUND_Y); setlinestyle(SOLID_LINE,0,1);

    /* === LUOI === */
    setfillstyle(SOLID_FILL,LIGHTGRAY); setcolor(WHITE);
    bar(NET_X-5,NET_TOP_Y-30,NET_X+5,GROUND_Y);
    rectangle(NET_X-5,NET_TOP_Y-30,NET_X+5,GROUND_Y);

    setfillstyle(SOLID_FILL,WHITE); setcolor(YELLOW);
    fillellipse(NET_X,NET_TOP_Y-30,10,10);
    setcolor(WHITE); fillellipse(NET_X,NET_TOP_Y-30,7,7);

    setcolor(LIGHTGRAY);
    for(i=NET_TOP_Y;i<=GROUND_Y;i+=8) line(NET_X-8,i,NET_X+8,i);
    line(NET_X-8,NET_TOP_Y,NET_X-8,GROUND_Y);
    line(NET_X+8,NET_TOP_Y,NET_X+8,GROUND_Y);
    line(NET_X-4,NET_TOP_Y,NET_X-4,GROUND_Y);
    line(NET_X+4,NET_TOP_Y,NET_X+4,GROUND_Y);

    accentLine(NET_X-10,NET_TOP_Y,NET_X+10,NET_TOP_Y,YELLOW);

    /* FIX: Dot goc san phai tai x=1150 (truoc la 950) */
    setfillstyle(SOLID_FILL,YELLOW);
    fillellipse(50,GROUND_Y-140,4,4);
    fillellipse(1150,GROUND_Y-140,4,4);
    fillellipse(50,GROUND_Y-1,4,4);
    fillellipse(1150,GROUND_Y-1,4,4);
}

/* ============================================================
 * veNguoiChoi
 * ============================================================ */
void veNguoiChoi(Player *p, int mau, int isLeft){
    int x=(int)p->x, y=(int)p->y;
    int mauDam=(mau==LIGHTCYAN)?BLUE:RED;
    int swOff=0, vx, vy;
    char ns[3];

    if(p->swinging) swOff=(p->swingTimer>9)?(isLeft?26:-26):(isLeft?13:-13);

    /* Bong */
    setfillstyle(SOLID_FILL,DARKGRAY); setcolor(DARKGRAY);
    fillellipse(x,y+46,20,5);

    /* Chan */
    setcolor(mau); 
	setlinestyle(SOLID_LINE,0,4);
    line(x-7,y+14,x-12,y+38);
	line(x+7,y+14,x+12,y+38);
    setlinestyle(SOLID_LINE,0,1);

    /* Giay */
    setfillstyle(SOLID_FILL,BLACK); setcolor(BLACK);
    fillellipse(x-12,y+42,13,6); fillellipse(x+12,y+42,13,6);
    setcolor(WHITE);
    line(x-18,y+41,x-6,y+41); line(x+6,y+41,x+18,y+41);
    setcolor(mau);
    line(x-12,y+38,x-12,y+44); line(x+12,y+38,x+12,y+44);

    /* Quan */
    {int q[8]={x-12,y+14,x+12,y+14,x+10,y+32,x-10,y+32};
     setfillstyle(SOLID_FILL,mauDam); setcolor(mauDam); fillpoly(4,q);
     setcolor(mau); line(x,y+14,x,y+32);}

    /* Ao */
    {int t[8]={x-14,y-30,x+14,y-30,x+12,y+14,x-12,y+14};
     setfillstyle(SOLID_FILL,mauDam); setcolor(mauDam); fillpoly(4,t);
     setfillstyle(SOLID_FILL,mau); bar(x-14,y-14,x+14,y-6);
     setbkcolor(mauDam); setcolor(WHITE); settextstyle(BOLD_FONT,HORIZ_DIR,1);
     sprintf(ns,"%d",isLeft?1:2); outtextxy(x-4,y-24,ns);
     setbkcolor(BLACK);}

    /* Dau */
    setfillstyle(SOLID_FILL,LIGHTGRAY); setcolor(DARKGRAY);
    fillellipse(x,y-44,16,16);
    setfillstyle(SOLID_FILL,BLACK); setcolor(BLACK);
    arc(x,y-48,10,170,16);
    setlinestyle(SOLID_LINE,0,3); arc(x,y-48,10,170,13);
    setlinestyle(SOLID_LINE,0,1);
    setfillstyle(SOLID_FILL,BLACK); fillellipse(x+(isLeft?7:-7),y-46,2,3);
    setfillstyle(SOLID_FILL,WHITE); setcolor(WHITE);
    fillellipse(x+(isLeft?8:-8),y-47,1,1);
    setcolor(BLACK);
    arc(x+(isLeft?3:-3), y-39, 200, 340, 5);

    /* Tay */
    setcolor(LIGHTGRAY); setlinestyle(SOLID_LINE,0,3);
    if(isLeft){line(x-12,y-22,x-28,y-5); line(x+12,y-22,x+32+swOff,y-7);}
    else{line(x+12,y-22,x+28,y-5); line(x-12,y-22,x-32+swOff,y-7);}
    setlinestyle(SOLID_LINE,0,1);

    /* Vot */
    if(isLeft)
	{setcolor(BROWN);
	setlinestyle(SOLID_LINE,0,3);
        line(x+32+swOff,y-7,x+46+swOff,y-26);vx=x+58+swOff;vy=y-38;}
    else{setcolor(BROWN);setlinestyle(SOLID_LINE,0,3);
        line(x-32+swOff,y-7,x-46+swOff,y-26);vx=x-58+swOff;vy=y-38;}
    setlinestyle(SOLID_LINE,0,1);

    setcolor(mau); setlinestyle(SOLID_LINE,0,3);
    ellipse(vx,vy,0,360,15,20); setlinestyle(SOLID_LINE,0,1);
    setcolor(LIGHTGRAY);
    {int d; for(d=-12;d<=12;d+=5)line(vx+d,vy-19,vx+d,vy+19);
             for(d=-17;d<=17;d+=5)line(vx-14,vy+d,vx+14,vy+d);}
    setcolor(mau);
    ellipse(vx,vy,0,360,12,17);
}

/* ============================================================
 * veCauLong
 * ============================================================ */
void veCauLong(Shuttle *s){
    int x,y,i,cx,cy; float angle,backAngle,fa,spd;
    if(!s->active) return;

    x=(int)s->x; y=(int)s->y;
    spd=(float)sqrt(s->vx*s->vx+s->vy*s->vy);
    angle=(spd>0.5f)?(float)atan2(s->vy,s->vx):(-PI/2.0f);
    backAngle=angle+PI;

    /* Trail khi bay nhanh */
    if(spd > 5.0f){
        int trailLen = (int)(spd * 1.5f);
        int tx = x - (int)(trailLen * cosf(angle));
        int ty = y - (int)(trailLen * sinf(angle));
        setcolor(DARKGRAY);
        line(x,y,tx,ty);
        if(spd > 8.0f){
            int tx2 = x - (int)(trailLen * 0.7f * cosf(angle+0.15f));
            int ty2 = y - (int)(trailLen * 0.7f * sinf(angle+0.15f));
            int tx3 = x - (int)(trailLen * 0.7f * cosf(angle-0.15f));
            int ty3 = y - (int)(trailLen * 0.7f * sinf(angle-0.15f));
            line(x,y,tx2,ty2);
            line(x,y,tx3,ty3);
        }
    }

    /* Long cau */
    setcolor(WHITE);
    for(i=-3;i<=3;i++){fa=backAngle+(float)i*0.18f;
        line(x,y,x+(int)(19*(float)cos(fa)),y+(int)(19*(float)sin(fa)));}
    cx=x+(int)(16*(float)cos(backAngle));
    cy=y+(int)(16*(float)sin(backAngle));
    setcolor(LIGHTGRAY); setlinestyle(SOLID_LINE,0,2);
    ellipse(cx,cy,0,360,9,7); setlinestyle(SOLID_LINE,0,1);

    /* Dau cau */
    setfillstyle(SOLID_FILL,WHITE); setcolor(DARKGRAY); fillellipse(x,y,7,7);
    setfillstyle(SOLID_FILL,YELLOW); setcolor(YELLOW);   fillellipse(x,y,4,4);
    setfillstyle(SOLID_FILL,WHITE);
    fillellipse(x-2,y-2,1,1);
}

/* ============================================================
 * veHUD
 * FIX: Dich Panel P2 sang phai (+200px), VS circle tai x=600
 * ============================================================ */
void veHUD(Player *p1, Player *p2){
    char buf[64];

    /* Navbar */
    setfillstyle(SOLID_FILL, BLACK); bar(0,0,SCREEN_W,55);
    setfillstyle(SOLID_FILL,DARKGRAY); bar(0,0,SCREEN_W,3);
    accentLine(0,55,SCREEN_W,55,YELLOW);

    /* FIX: Tieu de dich phai de can giua (350->450) */
    txts(450,6,"BADMINTON 2D",YELLOW,BLACK,BOLD_FONT,2);
    txt(505,30,"ARENA  BATTLE",DARKGRAY,BLACK);

    /* P1 Panel (giu nguyen) */
    panel(20, 60, 300, 115, BLACK, LIGHTCYAN);
    setfillstyle(SOLID_FILL, BLUE); setcolor(LIGHTCYAN);
    fillellipse(50, 88, 20, 20);
    setfillstyle(SOLID_FILL,LIGHTCYAN);
    fillellipse(50, 88, 16, 16);
    txts(42, 79, "P1", BLACK, LIGHTCYAN, BOLD_FONT, 1);
    txt(80, 67, "NGUOI CHOI 1", LIGHTCYAN, BLACK);

    /* Thanh diem P1 */
    setfillstyle(SOLID_FILL, DARKGRAY); bar(80, 82, 240, 105);
    setcolor(BLUE); rectangle(80, 82, 240, 105);
    if(p1->score > 0){
        int w = (int)(p1->score * 160.0f / MAX_SCORE);
        setfillstyle(SOLID_FILL, CYAN);
        bar(81, 83, 81+w, 104);
    }
    {int j; setcolor(BLACK);
    for(j=1;j<MAX_SCORE;j++){
        int vx = 80 + j*160/MAX_SCORE;
        line(vx, 82, vx, 105);
    }}
    sprintf(buf, "%d", p1->score);
    txts(255, 72, buf, YELLOW, BLACK, BOLD_FONT, 3);

    /* FIX: P2 Panel dich sang phai 200px (700->900, 980->1180) */
    panel(900, 60, 1180, 115, BLACK, LIGHTRED);
    setfillstyle(SOLID_FILL, RED); setcolor(LIGHTRED);
    fillellipse(930, 88, 20, 20);
    setfillstyle(SOLID_FILL,LIGHTRED);
    fillellipse(930, 88, 16, 16);
    txts(922, 79, "P2", BLACK, LIGHTRED, BOLD_FONT, 1);
    txt(960, 67, "NGUOI CHOI 2", LIGHTRED, BLACK);

    setfillstyle(SOLID_FILL, DARKGRAY); bar(960, 82, 1120, 105);
    setcolor(RED); rectangle(960, 82, 1120, 105);
    if(p2->score > 0){
        int w = (int)(p2->score * 160.0f / MAX_SCORE);
        setfillstyle(SOLID_FILL, LIGHTRED);
        bar(961, 83, 961+w, 104);
    }
    {int j; setcolor(BLACK);
    for(j=1;j<MAX_SCORE;j++){
        int vx = 960 + j*160/MAX_SCORE;
        line(vx, 82, vx, 105);
    }}
    sprintf(buf, "%d", p2->score);
    txts(1135, 72, buf, YELLOW, BLACK, BOLD_FONT, 3);

    /* FIX: VS circle tai x=600 (truoc la 500) */
    setfillstyle(SOLID_FILL,BLACK);
    fillellipse(600, 88, 28, 28);
    setcolor(YELLOW); setlinestyle(SOLID_LINE,0,3);
    circle(600, 88, 28);
    setlinestyle(SOLID_LINE,0,1);
    circle(600, 88, 22);
    txts(584, 78, "VS", YELLOW, BLACK, BOLD_FONT, 2);

    /* Footer */
    setfillstyle(SOLID_FILL, BLACK); bar(0, SCREEN_H-22, SCREEN_W, SCREEN_H);
    accentLine(0, SCREEN_H-22, SCREEN_W, SCREEN_H-22, YELLOW);
    txt(20, SCREEN_H-17, "P1: W(Nhay) A/D(Di chuyen) S(Danh)", LIGHTCYAN, BLACK);
    txt(400, SCREEN_H-17, "|", YELLOW, BLACK);
    txt(420, SCREEN_H-17, "P2: UP(Nhay) <-/->(Di chuyen) DOWN(Danh)", LIGHTRED, BLACK);
    /* FIX: Dich P:Pause sang phai (910->1100) */
    txt(1100, SCREEN_H-17, "P:Pause", DARKGRAY, BLACK);
}

/* ============================================================
 * veMenu
 * FIX: Cot P2 dich sang phai 200px, VS va nut Enter can giua x=600
 * ============================================================ */
void veMenu(void){
    int i;
    char buf[80];
    int p1_left, p1_right, p2_left, p2_right, box_top, box_bottom;

    setfillstyle(SOLID_FILL, BLACK);
//	 bar(0,0,SCREEN_W,SCREEN_H);

    /* Vien trang tri */
    for(i=0;i<SCREEN_H;i+=30){
        int c = (i/30 % 2 == 0) ? DARKGRAY : BLACK;
        setfillstyle(SOLID_FILL,c);
        bar(0,i,8,i+30);
        bar(SCREEN_W-8,i,SCREEN_W,i+30);
    }


    /* FIX: Header mo rong den 1150 */
    setfillstyle(SOLID_FILL, BLACK);
	 bar(50,20,1150,160);
    setcolor(YELLOW); 
	setlinestyle(SOLID_LINE,0,3);
    rectangle(50,20,1150,160); 
	setlinestyle(SOLID_LINE,0,1);

    setcolor(RED);
    line(50,20,100,20);  
	 line(50,20,50,65);
    line(1150,20,1100,20); line(1150,20,1150,65);
    line(50,160,100,160);  line(50,160,50,115);
    line(1150,160,1100,160); line(1150,160,1150,115);
    setfillstyle(SOLID_FILL, YELLOW);
    fillellipse(50,20,5,5);   fillellipse(1150,20,5,5);
    fillellipse(50,160,5,5);  fillellipse(1150,160,5,5);

    txts(70,35,"CAU LONG 2D",YELLOW,BLACK,BOLD_FONT,7);

    txts(70,100,"BADMINTON ARENA  -  DEMO",LIGHTGRAY,BLACK,BOLD_FONT,2);

    /* FIX: Vot icon dich sang phai (870->1070, 910->1110) */
    setcolor(YELLOW);
    ellipse(1070,60,0,360,18,24);
    line(1070,84,1055,130);
    ellipse(1110,65,0,360,18,24);
    line(1110,89,1125,130);

    accentLine(10,175,SCREEN_W-10,175,YELLOW);

    /* FIX: 2 cot: P1 giu nguyen, P2 dich phai 200px (532-978 -> 732-1178) */
    p1_left = 22;  p1_right = 468;
    p2_left = 732; p2_right = 1178;   /* FIX: truoc la 532 va 978 */
    box_top = 185; box_bottom = 450;

    /* P1 */
    setfillstyle(SOLID_FILL, BLACK); bar(p1_left, box_top, p1_right, box_bottom);
    setcolor(LIGHTCYAN); setlinestyle(SOLID_LINE,0,2);
    rectangle(p1_left, box_top, p1_right, box_bottom); setlinestyle(SOLID_LINE,0,1);

    setfillstyle(SOLID_FILL, BLUE); bar(p1_left+1, box_top+1, p1_right-1, box_top+38);
    setfillstyle(SOLID_FILL, LIGHTCYAN); fillellipse(p1_left+28, box_top+20, 16, 16);
    txts(p1_left+20, box_top+11, "1", BLACK, LIGHTCYAN, BOLD_FONT, 1);
    txts(p1_left+55, box_top+10, "NGUOI CHOI 1", WHITE, BLUE, BOLD_FONT, 1);

    setfillstyle(SOLID_FILL, DARKGRAY); bar(p1_right-120, box_top+45, p1_right-12, box_top+67);
    setcolor(CYAN); rectangle(p1_right-120, box_top+45, p1_right-12, box_top+67);
    txt(p1_right-112, box_top+50, "WASD Keys", CYAN, DARKGRAY);

    txt(p1_left+18, box_top+52, "DIEU KHIEN:", LIGHTCYAN, BLACK);

    keyBtn(p1_left+18, box_top+78,  50, 24, "W",   DARKGRAY, WHITE);
    txt(p1_left+80, box_top+83, "NHAY len cao",     LIGHTGRAY, BLACK);
    keyBtn(p1_left+18, box_top+110, 50, 24, "A",   DARKGRAY, WHITE);
    txt(p1_left+80, box_top+115, "Di chuyen TRAI",  LIGHTGRAY, BLACK);
    keyBtn(p1_left+18, box_top+142, 50, 24, "D",   DARKGRAY, WHITE);
    txt(p1_left+80, box_top+147, "Di chuyen PHAI",  LIGHTGRAY, BLACK);
    keyBtn(p1_left+18, box_top+174, 50, 24, "S",   YELLOW,  BLACK);
    txt(p1_left+80, box_top+179, "DANH cau",        WHITE,   BLACK);

    setcolor(DARKGRAY); line(p1_left+12, box_bottom-60, p1_right-12, box_bottom-60);
    txt(p1_left+18, box_bottom-50, "TIP: Nhan S khi gan cau de danh", LIGHTGRAY, BLACK);
    txt(p1_left+18, box_bottom-35, "TIP: Nhay W + danh S = smash!", LIGHTCYAN, BLACK);
    txt(p1_left+18, box_bottom-20, "TIP: Di chuyen linh hoat phia san", LIGHTGRAY, BLACK);

    /* P2 */
    setfillstyle(SOLID_FILL, BLACK); bar(p2_left, box_top, p2_right, box_bottom);
    setcolor(LIGHTRED); setlinestyle(SOLID_LINE,0,2);
    rectangle(p2_left, box_top, p2_right, box_bottom); setlinestyle(SOLID_LINE,0,1);

    setfillstyle(SOLID_FILL, RED); bar(p2_left+1, box_top+1, p2_right-1, box_top+38);
    setfillstyle(SOLID_FILL, LIGHTRED); fillellipse(p2_left+28, box_top+20, 16, 16);
    txts(p2_left+20, box_top+11, "2", BLACK, LIGHTRED, BOLD_FONT, 1);
    txts(p2_left+55, box_top+10, "NGUOI CHOI 2", WHITE, RED, BOLD_FONT, 1);

    setfillstyle(SOLID_FILL, DARKGRAY); bar(p2_right-120, box_top+45, p2_right-12, box_top+67);
    setcolor(LIGHTRED); rectangle(p2_right-120, box_top+45, p2_right-12, box_top+67);
    txt(p2_right-112, box_top+50, "Arrow Keys", LIGHTRED, DARKGRAY);

    txt(p2_left+18, box_top+52, "DIEU KHIEN:", LIGHTRED, BLACK);

    keyBtn(p2_left+18, box_top+78,  70, 24, "UP",   DARKGRAY, WHITE);
    txt(p2_left+100, box_top+83, "NHAY len cao",     LIGHTGRAY, BLACK);
    keyBtn(p2_left+18, box_top+110, 70, 24, "<-",   DARKGRAY, WHITE);
    txt(p2_left+100, box_top+115, "Di chuyen TRAI",  LIGHTGRAY, BLACK);
    keyBtn(p2_left+18, box_top+142, 70, 24, "->",   DARKGRAY, WHITE);
    txt(p2_left+100, box_top+147, "Di chuyen PHAI",  LIGHTGRAY, BLACK);
    keyBtn(p2_left+18, box_top+174, 70, 24, "DOWN", YELLOW,  BLACK);
    txt(p2_left+100, box_top+179, "DANH cau",        WHITE,   BLACK);

    setcolor(DARKGRAY); line(p2_left+12, box_bottom-60, p2_right-12, box_bottom-60);
    txt(p2_left+18, box_bottom-50, "TIP: Nhan DOWN khi gan cau de danh", LIGHTGRAY, BLACK);
    txt(p2_left+18, box_bottom-35, "TIP: Nhay UP + DOWN = smash!", LIGHTRED, BLACK);
    txt(p2_left+18, box_bottom-20, "TIP: Di chuyen linh hoat phia san", LIGHTGRAY, BLACK);

    /* FIX: VS can giua x=600 (truoc la 500) */
    accentLine(600, box_top, 600, box_bottom, YELLOW);
    setfillstyle(SOLID_FILL, BLACK); setcolor(YELLOW);
    fillellipse(600, (box_top+box_bottom)/2, 26, 26);
    setcolor(YELLOW); setlinestyle(SOLID_LINE,0,2);
    circle(600, (box_top+box_bottom)/2, 26);
    setlinestyle(SOLID_LINE,0,1);
    circle(600, (box_top+box_bottom)/2, 20);
    txts(584, (box_top+box_bottom)/2 - 8, "VS", YELLOW, BLACK, BOLD_FONT, 2);

    /* FIX: Thanh thong tin mo rong den 1178 (truoc la 978) */
    setfillstyle(SOLID_FILL, DARKGRAY); bar(22, 455, 1178, 490);
    setcolor(YELLOW); setlinestyle(SOLID_LINE,0,2);
    rectangle(22, 455, 1178, 490); setlinestyle(SOLID_LINE,0,1);
    txt(35,  462, "CHE DO:", YELLOW, DARKGRAY);
    txt(100, 462, "2 Nguoi choi cung ban phim", WHITE, DARKGRAY);
    sprintf(buf, "Nguoi dau tien dat %d diem se CHIEN THANG!", MAX_SCORE);
    txt(35,  475, buf, LIGHTCYAN, DARKGRAY);
    /* FIX: Text phai dich sang 600->700 */
    txt(700, 462, "SAN: Badminton Arena", LIGHTGRAY, DARKGRAY);
    txt(700, 475, "LUAT: Bo quoc te (don gian hoa)", LIGHTGRAY, DARKGRAY);

    /* FIX: Nut Enter dich phai 100px (336-656 -> 436-756) */
    setfillstyle(SOLID_FILL, DARKGRAY); bar(440, 510, 760, 548);
    setfillstyle(SOLID_FILL, YELLOW);   bar(436, 506, 756, 544);
    setcolor(WHITE);  rectangle(436, 506, 756, 544);
    setcolor(BROWN);  rectangle(437, 507, 755, 543);
    txts(470, 514, "ENTER: BAT DAU", BLACK, YELLOW, BOLD_FONT, 2);

    /* Footer */
    setcolor(DARKGRAY); line(10, 558, SCREEN_W-10, 558);
    txt(15,  565, "P = Pause", DARKGRAY, BLACK);
    txt(150, 565, "|", YELLOW, BLACK);
    txt(165, 565, "R = Restart", DARKGRAY, BLACK);
    txt(310, 565, "|", YELLOW, BLACK);
    txt(325, 565, "ESC = Quit", DARKGRAY, BLACK);
    /* FIX: Dev text dich phai (700->800) */
    txt(800, 565, "Dev by Student  |  CAU LONG 2D v1.0", DARKGRAY, BLACK);
}

/* ============================================================
 * veGameOver  -  Giao dien ket thuc hien dai, can giua 1200x720
 * ============================================================ */
void veGameOver(Player *p1, Player *p2){
    char buf[64];
    int isP1Win   = (p1->score >= MAX_SCORE);
    int mauWin    = isP1Win ? LIGHTCYAN : LIGHTRED;
    int bgWin     = isP1Win ? BLUE      : RED;
    int mauLoser  = isP1Win ? LIGHTRED  : LIGHTCYAN;
    int i, j, w;

    /* ---- Overlay toan man hinh ---- */
    setfillstyle(SOLID_FILL, BLACK); bar(0,0,SCREEN_W,SCREEN_H);
    setcolor(DARKGRAY);
    for(i=0;i<SCREEN_H;i+=3) line(0,i,SCREEN_W,i);

    /* ==== OUTER PANEL ==== */
    /* Shadow */
    setfillstyle(SOLID_FILL, DARKGRAY); bar(158, 48, 1058, 668);
    /* Panel nen */
    setfillstyle(SOLID_FILL, BLACK); bar(150, 40, 1050, 660);
    /* Vien vang 3px */
    setcolor(YELLOW); setlinestyle(SOLID_LINE,0,3);
    rectangle(150, 40, 1050, 660);
    setlinestyle(SOLID_LINE,0,1);
    /* Vien trong mong */
    setcolor(DARKGRAY); rectangle(155, 45, 1045, 655);

    /* ==== HEADER BAR ==== */
    setfillstyle(SOLID_FILL, bgWin); bar(151, 41, 1049, 130);
    /* Duong ke cheo trang tri */
    setcolor(mauWin);
    for(j=155; j<1045; j+=24) {
        line(j, 41, j+16, 130);
    }
    /* Chu "GAME OVER" */
    txts(300, 55, "GAME  OVER", YELLOW, bgWin, BOLD_FONT, 5);
    /* Dot trang tri 2 ben */
    setfillstyle(SOLID_FILL, YELLOW);
    fillellipse(195, 86, 10, 10); fillellipse(213, 86, 6, 6);
    fillellipse(1005,86, 10, 10); fillellipse(987, 86, 6, 6);
    /* Duong ke duoi header */
    accentLine(151, 133, 1049, 133, YELLOW);
    setcolor(mauWin); setlinestyle(SOLID_LINE,0,1);
    line(151,136,1049,136);

    /* ==== VUONG MIEN LON (can giua x=600) ==== */
    /* Than vuong mien */
    setcolor(YELLOW); setlinestyle(SOLID_LINE,0,3);
    /* Day vuong mien */
    line(530,205,670,205);
    /* 3 mui nhan */
    line(530,205,530,165);  /* Trai thang */
    line(530,165,565,185);  /* Mui trai */
    line(565,185,600,155);  /* Mui giua trai */
    line(600,155,635,185);  /* Mui giua phai */
    line(635,185,670,165);  /* Mui phai */
    line(670,165,670,205);  /* Phai thang */
    setlinestyle(SOLID_LINE,0,1);
    /* To mau vuong mien */
    {
        int crown[14]={530,205, 530,165, 565,185, 600,155, 635,185, 670,165, 670,205};
        setfillstyle(SOLID_FILL, YELLOW); fillpoly(7, crown);
    }
    /* Vien vang sang */
    setcolor(WHITE); setlinestyle(SOLID_LINE,0,2);
    line(532,202,668,202);
    setlinestyle(SOLID_LINE,0,1);
    /* Da quy tren vuong mien */
    setfillstyle(SOLID_FILL,WHITE);  fillellipse(600,158,7,7);   /* Dinh */
    setfillstyle(SOLID_FILL,CYAN);   fillellipse(600,158,5,5);
    setfillstyle(SOLID_FILL,WHITE);  fillellipse(536,168,5,5);   /* Trai */
    setfillstyle(SOLID_FILL,LIGHTRED); fillellipse(536,168,3,3);
    setfillstyle(SOLID_FILL,WHITE);  fillellipse(664,168,5,5);   /* Phai */
    setfillstyle(SOLID_FILL,LIGHTRED); fillellipse(664,168,3,3);
    setfillstyle(SOLID_FILL,YELLOW); fillellipse(565,187,4,4);
    setfillstyle(SOLID_FILL,YELLOW); fillellipse(635,187,4,4);

    /* ==== BANNER NGUOI THANG ==== */
    setfillstyle(SOLID_FILL, bgWin);
    bar(200, 215, 1000, 255);
    setcolor(mauWin); setlinestyle(SOLID_LINE,0,2);
    rectangle(200,215,1000,255); setlinestyle(SOLID_LINE,0,1);
    /* Vien sang trong */
    setcolor(WHITE); line(201,216,999,216); line(201,216,201,254);
    if(isP1Win)
        txts(255, 224, "** NGUOI CHOI 1 CHIEN THANG! **", YELLOW, bgWin, BOLD_FONT, 3);
    else
        txts(255, 224, "** NGUOI CHOI 2 CHIEN THANG! **", YELLOW, bgWin, BOLD_FONT, 3);

    /* ==== BANG DIEM - nam trong outer panel x=150..1050 ====
     * P1: x=165..535  |  khoang 130px (vong ":")  |  P2: x=665..1035
     * moi panel rong 370px
     * ========================================================= */
    #define P1L  200
    #define P1R  535
    #define P2L  665
    #define P2R  1000
    #define PNW  (P1R-P1L)   /* panel width = 370 */
    #define PTY  270          /* panel top y */
    #define PBY  450          /* panel bot y */

    /* --- P1 Shadow + Khung --- */
    setfillstyle(SOLID_FILL,DARKGRAY);
	 bar(P1L+8,PTY+8,P1R+8,PBY+8);
    panel(P1L, PTY, P1R, PBY, BLACK, LIGHTCYAN);
    /* Header P1 */
    setfillstyle(SOLID_FILL, BLUE); bar(P1L+1,PTY+1,P1R-1,PTY+42);
    setcolor(WHITE); line(P1L+1,PTY+1,P1R-1,PTY+1); line(P1L+1,PTY+1,P1L+1,PTY+41);
    setfillstyle(SOLID_FILL,LIGHTCYAN); fillellipse(P1L+28,PTY+22,20,20);
    txts(P1L+19,PTY+12,"P1",BLACK,LIGHTCYAN,BOLD_FONT,1);
    txts(P1L+60,PTY+12,"NGUOI CHOI 1",WHITE,BLUE,BOLD_FONT,1);
    /* So diem P1 (can giua panel) */
    sprintf(buf,"%d",p1->score);
    txts(P1L+160,PTY+50, buf, isP1Win?YELLOW:LIGHTRED, BLACK, BOLD_FONT, 8);
    /* Nhan WIN/LOSE P1 */
    if(isP1Win){
        setfillstyle(SOLID_FILL,YELLOW);
        setcolor(BLACK); \
		rectangle(P1L+10,PBY-50,P1L+180,PBY-25);
        txts(P1L+18,PBY-46,"CHIEN THANG",BLACK,YELLOW,BOLD_FONT,1);
    } else {
        setfillstyle(SOLID_FILL,DARKGRAY);
        setcolor(LIGHTRED);
		 rectangle(P1L+18,PBY-46,P1L+151,PBY-26);
        txts(P1L+18,PBY-46,"THUA CUOC",LIGHTRED,DARKGRAY,BOLD_FONT,1);
    }
    /* Thanh tien trinh diem P1 */
    setfillstyle(SOLID_FILL,DARKGRAY); bar(P1L+10,PBY-18,P1R-10,PBY-6);
    setcolor(BLUE); 
	rectangle(P1L+10,PBY-18,P1R-10,PBY-6);
    if(p1->score>0){
        w=(int)(p1->score*(float)(P1R-P1L-22)/MAX_SCORE);
        setfillstyle(SOLID_FILL,CYAN);
		 bar(P1L+11,PBY-17,P1L+11+w,PBY-7);
    }

    /* ==== VONG ":" TRUNG TAM (x=600) ==== */
    setfillstyle(SOLID_FILL,BLACK); 
	fillellipse(600,360,38,38);
    setcolor(YELLOW); setlinestyle(SOLID_LINE,0,3);
    circle(600,360,38); setlinestyle(SOLID_LINE,0,1);
    setcolor(DARKGRAY); circle(600,360,30);
    txts(595,340,":",YELLOW,BLACK,BOLD_FONT,4);

    /* --- P2 Shadow + Khung --- */
    setfillstyle(SOLID_FILL,DARKGRAY); bar(P2L+8,PTY+8,P2R+8,PBY+8);
    panel(P2L, PTY, P2R, PBY, BLACK, LIGHTRED);
    /* Header P2 */
    setfillstyle(SOLID_FILL, RED); bar(P2L+1,PTY+1,P2R-1,PTY+42);
    setcolor(WHITE); line(P2L+1,PTY+1,P2R-1,PTY+1); line(P2L+1,PTY+1,P2L+1,PTY+41);
    setfillstyle(SOLID_FILL,LIGHTRED); fillellipse(P2L+28,PTY+22,20,20);
    txts(P2L+19,PTY+12,"P2",BLACK,LIGHTRED,BOLD_FONT,1);
    txts(P2L+60,PTY+12,"NGUOI CHOI 2",WHITE,RED,BOLD_FONT,1);
    /* So diem P2 */
    sprintf(buf,"%d",p2->score);
    txts(P2L+160,PTY+50, buf, isP1Win?LIGHTRED:YELLOW, BLACK, BOLD_FONT, 8);
    /* Nhan WIN/LOSE P2 */
    if(!isP1Win){
        setfillstyle(SOLID_FILL,YELLOW); 
        setcolor(BLACK); rectangle(P2L+10,PBY-50,P2L+180,PBY-25);
        txts(P2L+18,PBY-46,"CHIEN THANG",BLACK,YELLOW,BOLD_FONT,1);
    } else {
        setfillstyle(SOLID_FILL,DARKGRAY);
        setcolor(LIGHTCYAN); rectangle(P2L+10,PBY-50,P2L+150,PBY-25);
        txts(P2L+18,PBY-46,"THUA CUOC",LIGHTCYAN,DARKGRAY,BOLD_FONT,1);
    }
    /* Thanh tien trinh diem P2 */
    setfillstyle(SOLID_FILL,DARKGRAY); bar(P2L+10,PBY-18,P2R-10,PBY-6);
    setcolor(RED); rectangle(P2L+10,PBY-18,P2R-10,PBY-6);
    if(p2->score>0){
        w=(int)(p2->score*(float)(P2R-P2L-22)/MAX_SCORE);
        setfillstyle(SOLID_FILL,LIGHTRED); bar(P2L+11,PBY-17,P2L+11+w,PBY-7);
    }

    /* ==== HAI NUT HANH DONG (doi xung, nam trong outer panel) ==== */
    /* Nut R - CHOI LAI: x=P1L..P1R */
    setfillstyle(SOLID_FILL,DARKGRAY); bar(P1L+6,463,P1R+6,523);
    setfillstyle(SOLID_FILL,CYAN);     bar(P1L,  457,P1R,  517);
    setcolor(WHITE); setlinestyle(SOLID_LINE,0,2);
    rectangle(P1L,457,P1R,517); setlinestyle(SOLID_LINE,0,1);
    setcolor(WHITE); line(P1L+1,458,P1R-1,458); line(P1L+1,458,P1L+1,516);
    setcolor(DARKGRAY); line(P1L+2,516,P1R-1,516); line(P1R-1,459,P1R-1,516);
    txts(P1L+60,465,"[R]  CHOI LAI",BLACK,CYAN,BOLD_FONT,2);
    txt( P1L+70,497,"Bat dau tran dau moi",DARKGRAY,CYAN);

    /* Nut ESC - THOAT: x=P2L..P2R */
    setfillstyle(SOLID_FILL,DARKGRAY); bar(P2L+6,463,P2R+6,523);
    setfillstyle(SOLID_FILL,RED);      bar(P2L,  457,P2R,  517);
    setcolor(WHITE); setlinestyle(SOLID_LINE,0,2);
    rectangle(P2L,457,P2R,517); setlinestyle(SOLID_LINE,0,1);
    setcolor(WHITE); line(P2L+1,458,P2R-1,458); line(P2L+1,458,P2L+1,516);
    setcolor(DARKGRAY); line(P2L+2,516,P2R-1,516); line(P2R-1,459,P2R-1,516);
    txts(P2L+55,465,"[ESC]  THOAT",WHITE,RED,BOLD_FONT,2);
    txt( P2L+70,497,"Thoat khoi tro choi",LIGHTGRAY,RED);

    /* ==== FOOTER ==== */
    setfillstyle(SOLID_FILL,DARKGRAY); bar(151,533,1049,655);
    setcolor(YELLOW); setlinestyle(SOLID_LINE,0,2);
    line(151,533,1049,533); setlinestyle(SOLID_LINE,0,1);
    txt(200,548,"Nhan R de choi lai hoac ESC de thoat",LIGHTGRAY,DARKGRAY);
    sprintf(buf,"TONG KET: P1 [%d]  vs  P2 [%d]", p1->score, p2->score);
    txt(200,568, buf, YELLOW, DARKGRAY);
}

/* ============================================================
 * vePause
 * FIX: Dich panel sang phai +100px de can giua x=600
 * ============================================================ */
void vePause(void){
    int i;

    /* Overlay */
    setcolor(DARKGRAY);
    for(i=0;i<SCREEN_H;i+=2) line(0,i,SCREEN_W,i);

    /* FIX: Panel +100 (250-750 -> 350-850) */
    panel(350,170,850,430,BLACK,YELLOW);
    setcolor(YELLOW); setlinestyle(SOLID_LINE,0,2);
    rectangle(354,174,846,426); setlinestyle(SOLID_LINE,0,1);

    /* Header */
    setfillstyle(SOLID_FILL,DARKGRAY); bar(351,171,849,230);
    setfillstyle(SOLID_FILL,YELLOW);
    bar(430,183,465,223);
    setcolor(WHITE); rectangle(430,183,465,223);
    setfillstyle(SOLID_FILL,YELLOW);
    bar(480,183,515,223);
    setcolor(WHITE); rectangle(480,183,515,223);
    txts(535,191,"PAUSE",YELLOW,DARKGRAY,BOLD_FONT,4);
    accentLine(358,234,842,234,YELLOW);

    /* Options (+100) */
    setfillstyle(SOLID_FILL,DARKGRAY); bar(390,250,810,280);
    setcolor(CYAN); rectangle(390,250,810,280);
    keyBtn(400, 254, 50, 22, "P", CYAN, BLACK);
    txts(470,256,"Tiep tuc choi",WHITE,DARKGRAY,DEFAULT_FONT,2);

    setfillstyle(SOLID_FILL,DARKGRAY); bar(390,290,810,320);
    setcolor(YELLOW); rectangle(390,290,810,320);
    keyBtn(400, 294, 50, 22, "R", YELLOW, BLACK);
    txts(470,296,"Choi lai tu dau",WHITE,DARKGRAY,DEFAULT_FONT,2);

    setfillstyle(SOLID_FILL,DARKGRAY); bar(390,330,810,360);
    setcolor(LIGHTRED); rectangle(390,330,810,360);
    keyBtn(400, 334, 50, 22, "ESC", LIGHTRED, BLACK);
    txts(470,336,"Thoat game",LIGHTGRAY,DARKGRAY,DEFAULT_FONT,2);

    /* Footer (+100) */
    setcolor(DARKGRAY); line(358,400,842,400);
    txt(380,408,"Game dang tam dung  -  Nhan P de tiep tuc",DARKGRAY,BLACK);
}
