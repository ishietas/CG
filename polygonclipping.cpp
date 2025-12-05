// polyclip.cpp
// Sutherland-Hodgman polygon clipping using graphics.h (WinBGIm)
//
// Compile on Windows with WinBGIm installed (example):
// g++ polyclip.cpp -o polyclip -lbgi -lgdi32 -lcomdlg32 -luuid -loleaut32 -lole32

#include <graphics.h>
#include <iostream>
#include <vector>
using namespace std;

struct Pt
{
    double x, y;
};

bool inside(const Pt &p, int edge, double xmin, double ymin, double xmax, double ymax)
{
    // edge: 0=left, 1=right, 2=bottom, 3=top
    if (edge == 0)
        return p.x >= xmin;
    if (edge == 1)
        return p.x <= xmax;
    if (edge == 2)
        return p.y >= ymin;
    return p.y <= ymax;
}

Pt intersect(const Pt &A, const Pt &B, int edge, double xmin, double ymin, double xmax, double ymax)
{
    Pt I;
    double x1 = A.x, y1 = A.y, x2 = B.x, y2 = B.y;
    double m = 0;
    bool vertical = false;
    if (abs(x2 - x1) > 1e-9)
        m = (y2 - y1) / (x2 - x1);
    else
        vertical = true;

    if (edge == 0)
    { // left x = xmin
        I.x = xmin;
        if (!vertical)
            I.y = y1 + m * (xmin - x1);
        else
            I.y = y1; // vertical line (x constant)
    }
    else if (edge == 1)
    { // right x = xmax
        I.x = xmax;
        if (!vertical)
            I.y = y1 + m * (xmax - x1);
        else
            I.y = y1;
    }
    else if (edge == 2)
    { // bottom y = ymin
        I.y = ymin;
        if (abs(y2 - y1) > 1e-9)
            I.x = x1 + (ymin - y1) / m;
        else
            I.x = x1;
    }
    else
    { // top y = ymax
        I.y = ymax;
        if (abs(y2 - y1) > 1e-9)
            I.x = x1 + (ymax - y1) / m;
        else
            I.x = x1;
    }
    return I;
}

vector<Pt> clipAgainstEdge(const vector<Pt> &poly, int edge, double xmin, double ymin, double xmax, double ymax)
{
    vector<Pt> out;
    if (poly.empty())
        return out;
    int n = poly.size();
    for (int i = 0; i < n; ++i)
    {
        Pt curr = poly[i];
        Pt prev = poly[(i + n - 1) % n];
        bool C = inside(curr, edge, xmin, ymin, xmax, ymax);
        bool P = inside(prev, edge, xmin, ymin, xmax, ymax);

        if (P && C)
        {
            // both inside -> keep curr
            out.push_back(curr);
        }
        else if (P && !C)
        {
            // leaving -> add intersection
            out.push_back(intersect(prev, curr, edge, xmin, ymin, xmax, ymax));
        }
        else if (!P && C)
        {
            // entering -> add intersection then curr
            out.push_back(intersect(prev, curr, edge, xmin, ymin, xmax, ymax));
            out.push_back(curr);
        }
        // else both outside -> nothing
    }
    return out;
}

vector<Pt> sutherlandHodgman(const vector<Pt> &poly, double xmin, double ymin, double xmax, double ymax)
{
    vector<Pt> res = poly;
    for (int edge = 0; edge < 4; ++edge)
    {
        res = clipAgainstEdge(res, edge, xmin, ymin, xmax, ymax);
        if (res.empty())
            break;
    }
    return res;
}

void drawPolygonG(const vector<Pt> &poly, int color)
{
    if (poly.size() < 2)
        return;
    setcolor(color);
    for (size_t i = 0; i < poly.size(); ++i)
    {
        int x1 = (int)round(poly[i].x), y1 = (int)round(poly[i].y);
        int x2 = (int)round(poly[(i + 1) % poly.size()].x), y2 = (int)round(poly[(i + 1) % poly.size()].y);
        line(x1, y1, x2, y2);
    }
}

int main()
{
    int n;
    cout << "Enter number of polygon vertices: ";
    cin >> n;
    vector<Pt> poly;
    cout << "Enter polygon vertices (x y) in screen coordinates (e.g., 100 150):\n";
    for (int i = 0; i < n; ++i)
    {
        Pt p;
        cin >> p.x >> p.y;
        poly.push_back(p);
    }

    double xmin, ymin, xmax, ymax;
    cout << "Enter clipping window (xmin ymin xmax ymax): ";
    cin >> xmin >> ymin >> xmax >> ymax;

    // Init graphics
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char *)"");

    // Draw original polygon (BLUE)
    drawPolygonG(poly, BLUE);

    // Draw clipping rectangle (RED)
    setcolor(RED);
    rectangle((int)round(xmin), (int)round(ymin), (int)round(xmax), (int)round(ymax));

    // Compute clipped polygon
    vector<Pt> clipped = sutherlandHodgman(poly, xmin, ymin, xmax, ymax);

    // Draw clipped polygon (GREEN) filled with floodfill for visibility
    if (!clipped.empty())
    {
        drawPolygonG(clipped, GREEN);
        // Try to fill: compute a seed point inside clipped polygon (average of vertices)
        double sx = 0, sy = 0;
        for (auto &p : clipped)
        {
            sx += p.x;
            sy += p.y;
        }
        sx /= clipped.size();
        sy /= clipped.size();
        // floodfill requires integer coords
        floodfill((int)round(sx), (int)round(sy), GREEN);
    }
    else
    {
        // If empty, show a message
        setcolor(WHITE);
        outtextxy(10, 10, (char *)"Clipped polygon is empty (fully outside).");
    }

    getch();
    closegraph();
    return 0;
}
