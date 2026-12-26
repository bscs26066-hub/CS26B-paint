#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.

int main() {
    img.W = 400;
    img.H = 300;

     int red = 0;
    int green = 0;
    int blue = 0;
    int brushSize = 2;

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
    

    while (display(img, 60)) {
        // is_key_pressed: true only ONCE per key press
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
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


        // is_mouse_left_pressed: true only in the one frame the button goes down
        if (is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            cout << "Clicked at " << pos.x << ", " << pos.y
                << " after " << get_time() << " seconds\n";
        }

        // is_mouse_left_down: true in EVERY frame while the button is held
       if (is_mouse_left_down()) {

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
    }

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