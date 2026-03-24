#ifndef LOGIC_H
#define LOGIC_H

/* ============================================================
 * logic.h  -  Khai bao cac ham xu ly logic game (demo mode)
 * ============================================================ */

#include "types.h"

/* Khoi tao/reset toan bo game (nguoi choi, cau, diem) */
void khoiTaoGame(Player *p1, Player *p2, Shuttle *s);

/* Dat lai cau sau khi ghi diem
 * nguoiGhiDiem: 1 = P1 ghi diem, 2 = P2 ghi diem
 */
void datLaiCau(Shuttle *s, int nguoiGhiDiem);

/* Cap nhat vat ly moi frame (cau + nguoi choi)
 * Tra ve:  0 = binh thuong
 *          1 = P1 thang   (score >= MAX_SCORE)
 *          2 = P2 thang
 */
int capNhatVatLy(Player *p1, Player *p2, Shuttle *s);

/* Xu ly phim bam moi frame (WASD / Arrow) */
void xuLyInput(Player *p1, Player *p2, Shuttle *s);

#endif /* LOGIC_H */
