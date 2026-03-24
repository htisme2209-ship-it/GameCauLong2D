/* ============================================================
 * logic.c  -  Xu ly logic game: vat ly, phim bam, diem so
 *             (Demo mode - khong co he thong skill)
 * ============================================================ */

#include <windows.h>   /* GetAsyncKeyState */
#include <math.h>
#include <stdlib.h>
#include "types.h"
#include "logic.h"

/* ============================================================
 * khoiTaoGame  -  Dat lai trang thai toan bo
 * ============================================================ */
void khoiTaoGame(Player *p1, Player *p2, Shuttle *s) {
    /* --- Nguoi choi 1 (ben trai) --- */
    p1->x = 300;  p1->y = (float)(GROUND_Y - 43);
    p1->vy = 0.0f;
    p1->onGround   = 1;
    p1->score      = 0;
    p1->swinging   = 0;
    p1->swingTimer = 0;

    /* --- Nguoi choi 2 (ben phai) --- */
    p2->x = 900;  p2->y = (float)(GROUND_Y - 43);
    p2->vy = 0.0f;
    p2->onGround   = 1;
    p2->score      = 0;
    p2->swinging   = 0;
    p2->swingTimer = 0;

    /* --- Cau long --- */
    s->x = 340.0f;   s->y  = (float)(GROUND_Y - 220);
    s->vx = 4.0f;    s->vy = -7.0f;
    s->active      = 1;
}

/* ============================================================
 * datLaiCau  -  Phong cau tu phia nguoi vua ghi diem
 * ============================================================ */
void datLaiCau(Shuttle *s, int nguoiGhiDiem) {
    if (nguoiGhiDiem == 1) {
        s->x  = 860.0f;
        s->vx = -3.5f;
    } else {
        s->x  = 340.0f;
        s->vx =  3.5f;
    }
    s->y      = (float)(GROUND_Y - 200);
    s->vy     = -6.0f;
    s->active = 1;
}

/* ============================================================
 * capNhatVatLy  -  Vat ly moi frame
 * ============================================================ */
int capNhatVatLy(Player *p1, Player *p2, Shuttle *s) {
    float d;
    int   rx, ry;

    /* ---- Timer danh cau ---- */
    if (p1->swinging && --p1->swingTimer <= 0) p1->swinging = 0;
    if (p2->swinging && --p2->swingTimer <= 0) p2->swinging = 0;

    /* ====== CAU LONG ====== */
    if (s->active) {

        /* Trong luc + ma sat khong khi */
        s->vy += GRAVITY;
        s->vx *= 0.9995f;
        s->x  += s->vx;
        s->y  += s->vy;

        /* Va tuong trai/phai */
        if (s->x < 68.0f)  { s->x = 68.0f;  s->vx =  fabsf(s->vx) * 0.7f; }
        if (s->x > 1132.0f) { s->x = 1132.0f; s->vx = -fabsf(s->vx) * 0.7f; }
        /* Va tran */
        if (s->y < 62.0f)  { s->y = 62.0f;  s->vy =  fabsf(s->vy) * 0.8f; }

        /* Va luoi */
        if (s->x > (float)(NET_X - 8) && s->x < (float)(NET_X + 8)
            && s->y > (float)NET_TOP_Y) {
            s->vx = -s->vx * 0.55f;
            s->vy *=  0.75f;
            s->x   = (s->vx > 0.0f) ? (float)(NET_X + 9)
                                     : (float)(NET_X - 9);
        }

        /* Cau roi xuong dat -> ghi diem */
        if (s->y >= (float)(GROUND_Y - 10)) {
            s->active = 0;
            if (s->x < (float)NET_X) {
                p2->score++;
                if (p2->score >= MAX_SCORE) return 2;
                datLaiCau(s, 2);
            } else {
                p1->score++;
                if (p1->score >= MAX_SCORE) return 1;
                datLaiCau(s, 1);
            }
        }

        /* ---- Va cham vot P1 (vot ben phai) ---- */
        if (p1->swinging) {
            int swExtra = (p1->swingTimer > 9) ? 22 : 10;
            rx = (int)p1->x + 52 + swExtra;
            ry = (int)p1->y - 34;
            d  = sqrtf(powf(s->x - (float)rx, 2)
                     + powf(s->y - (float)ry, 2));
            if (d < 24.0f) {
                s->vx = 4.5f + (float)(rand() % 3);
                s->vy = -9.5f - (float)(rand() % 4);
                p1->swinging = 0;
            }
        }

        /* ---- Va cham vot P2 (vot ben trai) ---- */
        if (p2->swinging) {
            int swExtra = (p2->swingTimer > 9) ? 22 : 10;
            rx = (int)p2->x - 52 - swExtra;
            ry = (int)p2->y - 34;
            d  = sqrtf(powf(s->x - (float)rx, 2)
                     + powf(s->y - (float)ry, 2));
            if (d < 24.0f) {
                s->vx = -4.5f - (float)(rand() % 3);
                s->vy = -9.5f - (float)(rand() % 4);
                p2->swinging = 0;
            }
        }
    }

    /* ====== TRONG LUC NGUOI CHOI ====== */
    if (!p1->onGround) {
        p1->vy += GRAVITY;
        p1->y  += p1->vy;
        if (p1->y >= (float)(GROUND_Y - 43)) {
            p1->y = (float)(GROUND_Y - 43);
            p1->vy = 0.0f;
            p1->onGround = 1;
        }
    }
    if (!p2->onGround) {
        p2->vy += GRAVITY;
        p2->y  += p2->vy;
        if (p2->y >= (float)(GROUND_Y - 43)) {
            p2->y = (float)(GROUND_Y - 43);
            p2->vy = 0.0f;
            p2->onGround = 1;
        }
    }

    /* ====== GIOI HAN VI TRI ====== */
    if (p1->x <  72.0f)                p1->x =  72.0f;
    if (p1->x > (float)(NET_X - 50))   p1->x = (float)(NET_X - 50);
    if (p2->x < (float)(NET_X + 50))   p2->x = (float)(NET_X + 50);
    if (p2->x >  1128.0f)              p2->x =  1128.0f;

    return 0;   /* Chua ai thang */
}

/* ============================================================
 * xuLyInput  -  Phim bam: WASD / Arrow
 * ============================================================ */
void xuLyInput(Player *p1, Player *p2, Shuttle *s) {

    /* --- Nguoi choi 1: WASD --- */
    if (GetAsyncKeyState('A') & 0x8000) p1->x -= 4.5f;
    if (GetAsyncKeyState('D') & 0x8000) p1->x += 4.5f;
    if ((GetAsyncKeyState('W') & 0x8000) && p1->onGround) {
        p1->vy = -11.5f;
        p1->onGround = 0;
    }
    if ((GetAsyncKeyState('S') & 0x8000) && !p1->swinging) {
        p1->swinging   = 1;
        p1->swingTimer = 18;
    }

    /* --- Nguoi choi 2: Arrow keys --- */
    if (GetAsyncKeyState(VK_LEFT)  & 0x8000) p2->x -= 4.5f;
    if (GetAsyncKeyState(VK_RIGHT) & 0x8000) p2->x += 4.5f;
    if ((GetAsyncKeyState(VK_UP) & 0x8000) && p2->onGround) {
        p2->vy = -11.5f;
        p2->onGround = 0;
    }
    if ((GetAsyncKeyState(VK_DOWN) & 0x8000) && !p2->swinging) {
        p2->swinging   = 1;
        p2->swingTimer = 18;
    }
}
