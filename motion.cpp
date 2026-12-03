#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

int main() {
    int x = 200, y = 380, r = 20;
    int w = 600, h = 400;
    int vy = 0, g = 1;
    int pillarX = w, pillarY = 0, pillarSpeed = 2;
    int score = 0;

    initgraph(w, h);
    setbkcolor(BLACK);
    cleardevice();

    while (true) {
        if (_kbhit()) {
            char input = _getch();  // Capture the input from the keyboard
            if (input == ' ') {
                vy = -20;
            }
        }

        vy = vy + g;
        y = y + vy;

        if (y > h - r) {
            y = h - r;
            vy = 0;
        }

        pillarX -= pillarSpeed;

        if (pillarX < 0) {
            pillarX = w;
            pillarY = rand() % (h - 100);
        }

        if (pillarX < x + r && pillarX + 20 > x - r && y > pillarY && y < pillarY + 100) {
            score++;
        }

        cleardevice();

        setfillstyle(SOLID_FILL, BLUE);
        fillellipse(x, y, r, r);

        setfillstyle(SOLID_FILL, RED);
        floodfill(pillarX + 1, pillarY + 1, WHITE);

        char scoreText[20];
        sprintf_s(scoreText, sizeof(scoreText), "Score: %d", score);  // Use sprintf_s for safety

        outtextxy(10, 10, scoreText);  // Display the score

        Sleep(10);
    }

    closegraph();
    return 0;
}

