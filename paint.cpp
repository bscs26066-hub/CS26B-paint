#include "picture.h"
#include "helper.h"
#include <iostream>
#include <fstream>
#include <cmath>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdint>
using namespace std;

Picture img;
void setPixel(Picture &p, int x, int y,
              int r, int g, int b)
{
    if (x >= 0 && x < p.W &&
        y >= 0 && y < p.H)
    {
        p.pic[y][x][0] = r;
        p.pic[y][x][1] = g;
        p.pic[y][x][2] = b;
    }
}
  void rectangle(Picture &p, int x1, int y1,
               int x2, int y2,
               int r, int g, int b)
{
    int y = y1;

    while (y <= y2)
    {
        int x = x1;

        while (x <= x2)
        {
            setPixel(p, x, y, r, g, b);
            x++;
        }

        y++;
    }
}
void border(Picture &p, int thickness,
            int r, int g, int b)
{
    if (thickness <= 0)
        return;

    if (thickness * 2 > p.W ||
        thickness * 2 > p.H)
        return;

    rectangle(p, 0, 0, p.W - 1,
              thickness - 1, r, g, b);

    rectangle(p, 0, p.H - thickness,
              p.W - 1, p.H - 1, r, g, b);

    rectangle(p, 0, 0, thickness - 1,
              p.H - 1, r, g, b);

    rectangle(p, p.W - thickness, 0,
              p.W - 1, p.H - 1, r, g, b);
}
void frame(Picture &p, int thickness)
{
    border(p, thickness, 0, 0, 0);

    int t = thickness + 5;

    if (t * 2 >= p.W || t * 2 >= p.H)
        return;

    rectangle(p, t, t, p.W - t - 1,
              t + 1, 255, 0, 0);

    rectangle(p, t, p.H - t - 2,
              p.W - t - 1, p.H - t - 1,
              255, 0, 0);

    rectangle(p, t, t, t + 1,
              p.H - t - 1, 255, 0, 0);

    rectangle(p, p.W - t - 2, t,
              p.W - t - 1, p.H - t - 1,
              255, 0, 0);
}
void mirror(Picture &p)
{
    int y = 0;

    while (y < p.H)
    {
        int x = 0;

        while (x < p.W / 2)
        {
            int other = p.W - 1 - x;

            for (int c = 0; c < 3; c++)
            {
                unsigned char temp = p.pic[y][x][c];

                p.pic[y][x][c] = p.pic[y][other][c];

                p.pic[y][other][c] = temp;
            }

            x++;
        }

        y++;
    }
}
void grey(Picture &p)
{
    int y = 0;

    while (y < p.H)
    {
        int x = 0;

        while (x < p.W)
        {
            int avg = (
                p.pic[y][x][0] +
                p.pic[y][x][1] +
                p.pic[y][x][2]
            ) / 3;

            p.pic[y][x][0] = avg;
            p.pic[y][x][1] = avg;
            p.pic[y][x][2] = avg;

            x++;
        }

        y++;
    }
}
void tint(Picture &p, int r, int g, int b)
{
    int y = 0;

    while (y < p.H)
    {
        int x = 0;

        while (x < p.W)
        {
            int nr = (p.pic[y][x][0] + r) / 2;
            int ng = (p.pic[y][x][1] + g) / 2;
            int nb = (p.pic[y][x][2] + b) / 2;

            p.pic[y][x][0] = nr;
            p.pic[y][x][1] = ng;
            p.pic[y][x][2] = nb;

            x++;
        }

        y++;
    }
}
void crop(Picture &p, int x1, int y1,
          int x2, int y2)
{
    if (x1 < 0 || y1 < 0 ||
        x2 >= p.W || y2 >= p.H ||
        x1 > x2 || y1 > y2)
        return;

    int newW = x2 - x1 + 1;
    int newH = y2 - y1 + 1;

    vector<unsigned char> temp(newW * newH * 3);

    int y = 0;

    while (y < newH)
    {
        int x = 0;

        while (x < newW)
        {
            for (int c = 0; c < 3; c++)
            {
                temp[(y * newW + x) * 3 + c] =
                    p.pic[y + y1][x + x1][c];
            }

            x++;
        }

        y++;
    }

    p.W = newW;
    p.H = newH;

    y = 0;

    while (y < newH)
    {
        int x = 0;

        while (x < newW)
        {
            for (int c = 0; c < 3; c++)
            {
                p.pic[y][x][c] =
                    temp[(y * newW + x) * 3 + c];
            }

            x++;
        }

        y++;
    }
}
void scale(Picture &p, int newW, int newH)
{
    if (newW <= 0 || newH <= 0 ||
        newW > 1000 || newH > 1000)
        return;

    vector<unsigned char> temp(newW * newH * 3);

    int y = 0;

    while (y < newH)
    {
        int x = 0;

        while (x < newW)
        {
            int oldX = x * p.W / newW;
            int oldY = y * p.H / newH;

            for (int c = 0; c < 3; c++)
            {
                temp[(y * newW + x) * 3 + c] =
                    p.pic[oldY][oldX][c];
            }

            x++;
        }

        y++;
    }

    p.W = newW;
    p.H = newH;

    y = 0;

    while (y < newH)
    {
        int x = 0;

        while (x < newW)
        {
            for (int c = 0; c < 3; c++)
            {
                p.pic[y][x][c] =
                    temp[(y * newW + x) * 3 + c];
            }

            x++;
        }

        y++;
    }
}
void stretch(Picture &p, int newW, int newH)
{
    scale(p, newW, newH);
}
bool loadBMP(Picture &p, string filename)
{
    ifstream file(filename, ios::binary);

    if (!file)
    {
        cout << "Cannot open image!" << endl;
        return false;
    }

    unsigned char header[54];

    file.read((char*)header, 54);

    if (!file || header[0] != 'B' ||
        header[1] != 'M')
        return false;

    int width = *(int*)&header[18];
    int height = *(int*)&header[22];

    int bits = header[28] | (header[29] << 8);

    if (bits != 24 || width <= 0 ||
        height == 0 || width > 1000 ||
        abs(height) > 1000 ||
        *(int*)&header[30] != 0)
        return false;

    bool topDown = (height < 0);

    int actualH = abs(height);
    int rowSize = (width * 3 + 3) & (~3);

    p.W = width;
    p.H = actualH;

    file.seekg(*(int*)&header[10], ios::beg);

    vector<unsigned char> row(rowSize);

    int y = 0;

    while (y < actualH)
    {
        file.read((char*)row.data(), rowSize);

        if (!file)
            return false;

        int targetY = topDown ? y : actualH - 1 - y;

        int x = 0;

        while (x < width)
        {
            p.pic[targetY][x][0] = row[x * 3 + 2];
            p.pic[targetY][x][1] = row[x * 3 + 1];
            p.pic[targetY][x][2] = row[x * 3];

            x++;
        }

        y++;
    }

    file.close();

    return true;
}
void line(Picture &p, int x1, int y1,
          int x2, int y2,
          int r, int g, int b)
{
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);

    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;

    int error = dx - dy;

    while (true)
    {
        setPixel(p, x1, y1, r, g, b);

        if (x1 == x2 && y1 == y2)
            break;

        int e2 = 2 * error;

        if (e2 > -dy)
        {
            error -= dy;
            x1 += sx;
        }

        if (e2 < dx)
        {
            error += dx;
            y1 += sy;
        }
    }
}
void circle(Picture &p, int cx, int cy,
            int radius, int r, int g, int b)
{
    int y = -radius;

    while (y <= radius)
    {
        int x = -radius;

        while (x <= radius)
        {
            if (x * x + y * y <= radius * radius)
            {
                setPixel(p, cx + x, cy + y, r, g, b);
            }

            x++;
        }

        y++;
    }
}
void triangle(Picture &p, int x1, int y1,
              int x2, int y2,
              int x3, int y3,
              int r, int g, int b)
{
    line(p, x1, y1, x2, y2, r, g, b);
    line(p, x2, y2, x3, y3, r, g, b);
    line(p, x3, y3, x1, y1, r, g, b);
}
void shape(Picture &p, int type,
           int x, int y,
           int r, int g, int b)
{
    if (type == 1)
    {
        rectangle(p, x, y, x + 60, y + 40,
                  r, g, b);
    }

    else if (type == 2)
    {
        circle(p, x, y, 30, r, g, b);
    }

    else if (type == 3)
    {
        triangle(p, x, y - 30,
                 x - 30, y + 30,
                 x + 30, y + 30,
                 r, g, b);
    }
}
void text(Picture &p, int x, int y,
          string message,
          int r, int g, int b)
{
    const int digits[10][7] = {
        {14,17,19,21,25,17,14},
        {4,12,4,4,4,4,14},
        {14,17,1,2,4,8,31},
        {30,1,1,14,1,1,30},
        {2,6,10,18,31,2,2},
        {31,16,16,30,1,1,30},
        {14,16,16,30,17,17,14},
        {31,1,2,4,8,8,8},
        {14,17,17,14,17,17,14},
        {14,17,17,15,1,1,14}
    };

    int startX = x;

    for (int i = 0; i < message.length(); i++)
    {
        if (message[i] == ' ')
        {
            startX += 6;
            continue;
        }

        if (message[i] < '0' || message[i] > '9')
            continue;

        int number = message[i] - '0';

        int row = 0;

        while (row < 7)
        {
            int col = 0;

            while (col < 5)
            {
                if (digits[number][row] &
                    (1 << (4 - col)))
                {
                    setPixel(p, startX + col,
                             y + row, r, g, b);
                }

                col++;
            }

            row++;
        }

        startX += 6;
    }
}
int read_number()
{
    int number;

    cout << "Enter a number: ";
    cin >> number;

    return number;
}

void arc(Picture &p, int cx, int cy,
         int radius, int startAngle, int endAngle,
         int r, int g, int b)
{
    int angle = startAngle;

    while (angle <= endAngle) {

        double rad = angle * 3.14159265 / 180.0;

        int x = cx + (int)(radius * cos(rad));
        int y = cy + (int)(radius * sin(rad));

        setPixel(p, x, y, r, g, b);

        angle++;
    }
}


int main() {
    img.W = 400;
    img.H = 300;

     int red = 0;
    int green = 0;
    int blue = 0;
    int brushSize = 2;
     int tool = 0;
    int startX = 0;
    int startY = 0;
    bool drawing = false;

    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] =255;
            img.pic[y][x][1] =255;
            img.pic[y][x][2] =255;
            x++;
        }
        y++;
    }

    cout << "Hold left mouse: paint | Click: print position | Q: quit\n";
     cout << "Press 1 for Black" << endl;
    cout << "Press 2 for Red" << endl;
    cout << "Press 3 for Blue" << endl;
    cout << "Press C to clear canvas" << endl;
    cout << "Press 4 to Increase Brush Size" << endl;
    cout << "Press 5 to Decrease Brush Size" << endl;
    cout << "Press E for Eraser" << endl;
    cout << "Press M for Mirror" << endl;
    cout << "Press G for Grey" << endl;
    cout << "Press T for Tint" << endl;
    cout << "Press B for Border" << endl;
    cout << "Press F for Frame" << endl;
    cout << "Press X for Crop" << endl;
    cout << "Press S for Scale" << endl;
    cout << "Press H for Stretch" << endl;
    cout << "Press D for Freehand" << endl;
    cout << "Press L for Line" << endl;
    cout << "Press R for Rectangle" << endl;
    cout << "Press O for Circle" << endl;
    cout << "Press Y for Triangle" << endl;
    cout << "Press A for Arc" << endl;
    cout << "Press N for Number Text" << endl;
    cout << "Press P for Predefined Shape" << endl;
    

    while (display(img, 60)) {
        
        if (is_key_pressed('Q')) {
            close_display();   
        }

         if (is_key_pressed('1')) {
            red = 0;
            green = 0;
            blue = 0;
        }
         if (is_key_pressed('2')) {
            red = 255;
            green = 0;
            blue = 0;
        }
         if (is_key_pressed('3')) {
            red = 0;
            green = 0;
            blue = 255;
        }
         if (is_key_pressed('C')) {
            int y = 0;
            while (y < img.H) {
                int x = 0;
                while (x < img.W) {
                    img.pic[y][x][0] = 255;
                    img.pic[y][x][1] = 255;
                    img.pic[y][x][2] = 255;
                    x++;
                }
                y++;
            }
        }


        
        if (is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
              startX = pos.x;
              startY = pos.y;
              drawing = true;

            cout << "Clicked at " << pos.x << ", " << pos.y
                << " after " << get_time() << " seconds\n";
        }

        
       if (is_mouse_left_down() && tool == 0) {

    Position pos = get_mouse_pos();

    int dy = -brushSize;
    while (dy <= brushSize) {

        int dx = -brushSize;
        while (dx <= brushSize) {

            int px = pos.x + dx;
            int py = pos.y + dy;

            if (px >= 0 && px < img.W && py >= 0 && py < img.H) {

                img.pic[py][px][0] = red;
                img.pic[py][px][1] = green;
                img.pic[py][px][2] = blue;

            }

            dx++;
        }

        dy++;
    }
}


if (drawing && !is_mouse_left_down()) {

    Position pos = get_mouse_pos();

    int endX = pos.x;
    int endY = pos.y;

    
    if (tool == 1) {
        line(img, startX, startY, endX, endY,
             red, green, blue);
    }

    
    else if (tool == 2) {

        int x1 = startX;
        int y1 = startY;
        int x2 = endX;
        int y2 = endY;

        
        if (x1 > x2) {
            int temp = x1;
            x1 = x2;
            x2 = temp;
        }

        if (y1 > y2) {
            int temp = y1;
            y1 = y2;
            y2 = temp;
        }

        rectangle(img, x1, y1, x2, y2,
                  red, green, blue);
    }

    
    else if (tool == 3) {

        int dx = endX - startX;
        int dy = endY - startY;

        int radius = (int)sqrt(dx * dx + dy * dy);

        circle(img, startX, startY, radius,
               red, green, blue);
    }

    
    else if (tool == 4) {

        triangle(img,
                 (startX + endX) / 2, startY,
                 startX, endY,
                 endX, endY,
                 red, green, blue);
    }

    drawing = false;
}

        if (is_key_pressed('4')) {
    brushSize++;
}

if (is_key_pressed('5')) {
    if (brushSize > 1) {
        brushSize--;
    }
}

if (is_key_pressed('E')) {
    red = 255;
    green = 255;
    blue = 255;
}

if (is_key_pressed('M')) {
    mirror(img);
}


if (is_key_pressed('G')) {
    grey(img);
}


if (is_key_pressed('T')) {
    tint(img, 100, 100, 255);
}


if (is_key_pressed('B')) {
    border(img, 5, 0, 0, 0);
}


if (is_key_pressed('F')) {
    frame(img, 5);
}


if (is_key_pressed('X')) {
    int x1 = img.W / 4;
    int y1 = img.H / 4;
    int x2 = (img.W * 3) / 4 - 1;
    int y2 = (img.H * 3) / 4 - 1;

    crop(img, x1, y1, x2, y2);
}


if (is_key_pressed('S')) {
    scale(img, 200, 150);
}


if (is_key_pressed('H')) {
    stretch(img, 600, 400);
}
// Select drawing tools

if (is_key_pressed('D')) {
    tool = 0;
}

if (is_key_pressed('L')) {
    tool = 1;
}

if (is_key_pressed('R')) {
    tool = 2;
}

if (is_key_pressed('O')) {
    tool = 3;
}

if (is_key_pressed('Y')) {
    tool = 4;
}

if (is_key_pressed('A')) {
    tool = 5;
}
if (is_key_pressed('P')) {
    shape(img, 1, 100, 100, red, green, blue);
}
if (is_key_pressed('N')) {

    int number = read_number();

    text(img, 10, 10, to_string(number),
         red, green, blue);
}
    }
    close_display();

    return 0;
}


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
*/