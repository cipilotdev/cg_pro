#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <graphics.h>

int main() {
    int gm, gd = DETECT;
    char data[] = "C:\\MinGW\\lib\\libbgi.a"; // path ke static lib WinBGI

    initgraph(&gd, &gm, data);
    cleardevice();

    int xa, ya, xb, yb;
    int dx, dy, p;
    int x, y;
    int x_mid, y_mid, xmax, ymax;

    xmax = getmaxx();
    ymax = getmaxy();
    x_mid = xmax / 2;
    y_mid = ymax / 2;

    // Input titik
    printf("Masukkan koordinat awal (xa ya): ");
    scanf("%d %d", &xa, &ya);
    printf("Masukkan koordinat akhir (xb yb): ");
    scanf("%d %d", &xb, &yb);

    // Hitung delta
    dx = abs(xb - xa);
    dy = abs(yb - ya);

    // Tentukan arah gerak (positif / negatif)
    int sx = (xb >= xa) ? 1 : -1;
    int sy = (yb >= ya) ? 1 : -1;

    // Gambar sumbu X dan Y
    setcolor(RED);
    line(0, y_mid, xmax, y_mid);
    line(x_mid, 0, x_mid, ymax);

    // Algoritma Bresenham
    x = xa;
    y = ya;
    putpixel(x + x_mid, y_mid - y, WHITE);

    if (dx > dy) {  
        // slope < 1
        p = 2 * dy - dx;
        for (int i = 0; i < dx; i++) {
            if (p >= 0) {
                y += sy;
                p -= 2 * dx;
            }
            x += sx;
            p += 2 * dy;
            putpixel(x + x_mid, y_mid - y, WHITE);
            printf("(%d, %d)\n", x, y);
        }
    } else {        
        // slope >= 1
        p = 2 * dx - dy;
        for (int i = 0; i < dy; i++) {
            if (p >= 0) {
                x += sx;
                p -= 2 * dy;
            }
            y += sy;
            p += 2 * dx;
            putpixel(x + x_mid, y_mid - y, WHITE);
            printf("(%d, %d)\n", x, y);
        }
    }

    getch();
    closegraph();
    return 0;
}

