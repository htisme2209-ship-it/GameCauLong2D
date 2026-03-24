/* ============================================================
 * main.c  -  Double buffer voi swapbuffers()
 *             Demo Mode - Giao dien hien dai
 * Linker: -lbgi -lgdi32 -lcomdlg32 -luuid -loleaut32 -lole32 -lm -lstdc++
 * ============================================================ */

#include <graphics.h>
#include <windows.h>
#include <stdlib.h>
#include "types.h"
#include "draw.h"
#include "logic.h"

static int     gameState  = ST_MENU;
static int     page       = 0;
static Player  p1, p2;
static Shuttle shuttle;

int main(void) {
    int result;

    /* Bat double buffer */
    initwindow(SCREEN_W, SCREEN_H,
               "CAU LONG 2D  |  P1: WASD   P2: Arrows   ESC: Thoat",
               0, 0, 0);

    setbkcolor(BLACK);
    cleardevice();

    srand((unsigned int)GetTickCount());
    khoiTaoGame(&p1, &p2, &shuttle);

    while (1) {
        setactivepage(1 - page);

        switch (gameState) {

        /* -- MENU -- */
        case ST_MENU:
            veMenu();
            if (GetAsyncKeyState(VK_RETURN) & 0x8000) {
                khoiTaoGame(&p1, &p2, &shuttle);
                gameState  = ST_PLAYING;
                Sleep(200);
            }
            break;

        /* -- PLAYING -- */
        case ST_PLAYING:
            xuLyInput(&p1, &p2, &shuttle);
            result = capNhatVatLy(&p1, &p2, &shuttle);
            if (result != 0) {
                gameState  = ST_GAMEOVER;
            }
            veNen();
            veNguoiChoi(&p1, LIGHTCYAN, 1);
            veNguoiChoi(&p2, LIGHTRED,  0);
            veCauLong(&shuttle);
            veHUD(&p1, &p2);

            if (GetAsyncKeyState('P') & 0x8000) {
                gameState  = ST_PAUSE;
                Sleep(200);
            }
            break;

        /* -- PAUSE -- */
        case ST_PAUSE:
            veNen();
            veNguoiChoi(&p1, LIGHTCYAN, 1);
            veNguoiChoi(&p2, LIGHTRED,  0);
            veCauLong(&shuttle);
            veHUD(&p1, &p2);
            vePause();

            if (GetAsyncKeyState('P') & 0x8000) {
                gameState  = ST_PLAYING;
                Sleep(200);
            }
            if (GetAsyncKeyState('R') & 0x8000) {
                khoiTaoGame(&p1, &p2, &shuttle);
                gameState  = ST_PLAYING;
                Sleep(200);
            }
            break;

        /* -- GAMEOVER -- */
        case ST_GAMEOVER:
            veNen();
            veNguoiChoi(&p1, LIGHTCYAN, 1);
            veNguoiChoi(&p2, LIGHTRED,  0);
            veHUD(&p1, &p2);
            veGameOver(&p1, &p2);

            if (GetAsyncKeyState('R') & 0x8000) {
                khoiTaoGame(&p1, &p2, &shuttle);
                gameState  = ST_PLAYING;
                Sleep(200);
            }
            break;
        }

        setvisualpage(1 - page);
        page = 1 - page;

        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) break;

        delay(FPS_DELAY);
    }

    closegraph();
    return 0;
}
