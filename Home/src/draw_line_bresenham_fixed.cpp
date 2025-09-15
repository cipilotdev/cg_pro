#include <stdio.h> //printf, scanf
#include <stdlib.h> //getch()
#include <conio.h>
#include <graphics.h>

int main()
{
    int gm, gd = DETECT;
    char data[] = "C:\\MinGW\\lib\\libbgi.a"; //static file

    initgraph(&gd, &gm, data);
    cleardevice();

    int delta_x, delta_y, p;
    int x_mid, xa, ya, xb, yb;
    int y_mid, xtemp, ytemp;
    int x, y, i;
    int xmax, ymax;

    xmax = getmaxx();
    ymax = getmaxy();
    x_mid = xmax/2;
    y_mid = ymax/2;

    printf("Masukkan Nilai Koordinat Awal: ");
    scanf("%d %d",&xa, &ya);
    printf("Masukkan Nilai Koordinat Akhir: ");
    scanf("%d %d",&xb, &yb);
 
    delta_x = abs(xb - xa);
    delta_y = abs(yb - ya);

    // arah gerakan (step)
    if (xb - xa >= 0) xtemp = 1;
    else xtemp = -1;

    if (yb - ya >= 0) ytemp = 1; 
    else ytemp = -1;

    setcolor(RED);
    line(0, y_mid, xmax, y_mid);
    line(x_mid, 0, x_mid, ymax);

    x = xa;
    y = ya;
    putpixel(x + x_mid, y_mid - y, WHITE);
    i = 0;

    if (delta_y <= delta_x)
    {
        p = (2 * delta_y) - delta_x;
        do
        {
            if (p < 0)
            {
                x = x + xtemp;
                p = p + 2 * delta_y;
            }
            else
            {
                x = x + xtemp;
                y = y + ytemp;
                p = p + 2 * delta_y - 2 * delta_x;
            }
            putpixel(x + x_mid, y_mid - y, WHITE);
            i++;
        } while(i < delta_x);
    }
    else
    {
        p = (2 * delta_x) - delta_y;
        do
        {
            if (p < 0)
            {
                y = y + ytemp;
                p = p + 2 * delta_x;
            }
            else
            {
                x = x + xtemp;
                y = y + ytemp;
                p = p + 2 * delta_x - 2 * delta_y;
            }
            putpixel(x + x_mid, y_mid - y, WHITE);
            i++;
        } while(i < delta_y);
    }

    getch();
    closegraph();
    return 0;
}

