#include <graphics.h>
#include <iostream>
#include <vector>
using namespace std;

struct Point
{
    int x, y;
};

void drawPolygon(const vector<Point> &poly)
{
    setcolor(BLUE);
    int n = poly.size();
    for (int i = 0; i < n; i++)
    {
        int x1 = poly[i].x, y1 = poly[i].y;
        int x2 = poly[(i + 1) % n].x, y2 = poly[(i + 1) % n].y;
        line(x1, y1, x2, y2);
    }
}

void scanlineFill(const vector<Point> &poly)
{
    int n = poly.size();
    int ymax = poly[0].y, ymin = poly[0].y;

    // Find ymax and ymin
    for (int i = 1; i < n; i++)
    {
        if (poly[i].y > ymax)
            ymax = poly[i].y;
        if (poly[i].y < ymin)
            ymin = poly[i].y;
    }

    for (int y = ymin; y <= ymax; y++)
    {
        vector<int> inter_x;

        // Find intersections of scanline with polygon edges
        for (int i = 0; i < n; i++)
        {
            int x1 = poly[i].x, y1 = poly[i].y;
            int x2 = poly[(i + 1) % n].x, y2 = poly[(i + 1) % n].y;

            if (y1 == y2)
                continue; // skip horizontal edges

            if (y >= min(y1, y2) && y < max(y1, y2))
            {
                // Find intersection x coordinate
                int x = x1 + (float)(y - y1) * (x2 - x1) / (y2 - y1);
                inter_x.push_back(x);
            }
        }

        // Sort intersections
        sort(inter_x.begin(), inter_x.end());

        // Fill between pairs
        setcolor(YELLOW);
        for (int i = 0; i < inter_x.size(); i += 2)
        {
            line(inter_x[i], y, inter_x[i + 1], y);
        }
    }
}

int main()
{
    int n;
    cout << "Enter number of polygon vertices: ";
    cin >> n;

    vector<Point> poly(n);
    cout << "Enter vertices (x y):\n";
    for (int i = 0; i < n; i++)
        cin >> poly[i].x >> poly[i].y;

    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char *)"");

    drawPolygon(poly);
    scanlineFill(poly);

    getch();
    closegraph();
    return 0;
}