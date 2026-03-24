#ifndef DRAW_H
#define DRAW_H

/* ============================================================
 * draw.h  -  Khai bao cac ham ve do hoa (WinBGIm) - Demo Mode
 * ============================================================ */

#include "types.h"

/* Ve nen: bau troi, san, luoi, den pha, khan dai */
void veNen(void);

/* Ve nguoi choi
 * mau    : LIGHTCYAN hoac LIGHTRED
 * isLeft : 1 = P1 (vot ben phai), 0 = P2 (vot ben trai)
 */
void veNguoiChoi(Player *p, int mau, int isLeft);

/* Ve cau long (shuttlecock) */
void veCauLong(Shuttle *s);

/* Ve HUD: thanh diem, thong tin nguoi choi */
void veHUD(Player *p1, Player *p2);

/* Ve man hinh menu */
void veMenu(void);

/* Ve man hinh ket thuc */
void veGameOver(Player *p1, Player *p2);

/* Ve man hinh tam dung */
void vePause(void);

#endif /* DRAW_H */
