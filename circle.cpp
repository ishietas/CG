#include <graphics.h>
#include <iostream>
using namespace std;

void drawCircle(int xc, int yc, int r)
{
    int x = 0;
    int y = r;
    int d = 1 - r;

    while (x <= y)
    {
        // 8-way symmetry
        putpixel(xc + x, yc + y, WHITE);
        putpixel(xc - x, yc + y, WHITE);
        putpixel(xc + x, yc - y, WHITE);
        putpixel(xc - x, yc - y, WHITE);

        putpixel(xc + y, yc + x, WHITE);
        putpixel(xc - y, yc + x, WHITE);
        putpixel(xc + y, yc - x, WHITE);
        putpixel(xc - y, yc - x, WHITE);

        x++;

        if (d < 0)
        {
            d = d + 2 * x + 1;
        }
        else
        {
            y--;
            d = d + 2 * (x - y) + 1;
        }
    }
}

int main()
{
    int xc, yc, r;
    cout << "Enter center (xc yc): ";
    cin >> xc >> yc;

    cout << "Enter radius: ";
    cin >> r;

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char *)"");

    drawCircle(xc, yc, r);

    getch();
    closegraph();
    return 0;
}
