#ifndef TYPES_H
#define TYPES_H

/* ============================================================
 * types.h  -  Hang so, macro va cac cau truc du lieu chung
 * ============================================================ */

#include <math.h>

/* ---------- Kich thuoc man hinh ---------- */
#define SCREEN_W   1200
#define SCREEN_H   720

/* ---------- Vat ly san ---------- */
#define GROUND_Y   560        /* Y mat dat                   */
#define NET_X      600        /* X luoi                      */
#define NET_TOP_Y  380        /* Dinh luoi                   */
#define GRAVITY    0.35f
#define MAX_SCORE  7          /* Diem de thang               */
#define PI         3.14159265f
#define FPS_DELAY  16         /* ~62 FPS                     */

/* ---------- Trang thai game ---------- */
#define ST_MENU     0
#define ST_PLAYING  1
#define ST_PAUSE    2
#define ST_GAMEOVER 3

/* ============================================================
 * Cau truc: Nguoi choi
 * ============================================================ */
typedef struct {
    float x, y;         /* Vi tri trung tam than            */
    float vy;           /* Van toc doc (nhay)               */
    int   onGround;     /* Dang dung tren dat?              */
    int   score;        /* Diem so                          */
    int   swinging;     /* Dang danh cau?                   */
    int   swingTimer;   /* Dem nguoc animation danh cau     */
} Player;

/* ============================================================
 * Cau truc: Cau long (shuttlecock)
 * ============================================================ */
typedef struct {
    float x, y;      /* Vi tri                              */
    float vx, vy;    /* Van toc                             */
    int   active;    /* Con bay khong?                      */
} Shuttle;

#endif /* TYPES_H */
