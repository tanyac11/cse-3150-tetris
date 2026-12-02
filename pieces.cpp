#include "pieces.h"
#include <iostream>
using namespace std;

PieceGeneric::PieceGeneric() : x(5), y(0), rotation(0) {}

PieceGeneric::PieceGeneric(const PieceGeneric &rhs) {
    x = rhs.x;
    y = rhs.y;
    rotation = rhs.rotation;
}

PieceGeneric ::  ~PieceGeneric()
{
  // delete piece, redraw over the squares w/ background color
}

int PieceGeneric::get_x() const {
    return x;
}
int PieceGeneric::get_y() const {
    return y;
}
int PieceGeneric::get_rotation() const {
    return rotation;
}
void PieceGeneric::set_x(int new_x_val) {
    x = new_x_val;
}
void PieceGeneric::set_y(int new_y_val) {
    y = new_y_val;
}
void PieceGeneric::set_rotation(int new_rotate) {
    rotation = new_rotate;
}

t_piece::t_piece() : x(4), y(0), rotate_pos(1) {}
t_piece::t_piece(int x, int y, int rotate_pos) : x(x), y(y), rotate_pos(rotate_pos) {}
t_piece::t_piece(const t_piece & rhs) {
    x = rhs.x;
    y = rhs.y;
    rotate_pos = rhs.rotate_pos;
}

void t_piece::move_right() {
    int og_x = get_x();
    int new_x = og_x + 1;
    if ((get_rotation() == 1) && (new_x > 0 || new_x < 7)) {
        //reject move
        set_x(new_x);
    }
}
void t_piece::move_left() {
    int og_x = get_x();
    int new_x = og_x - 1;
    if ((get_rotation() == 1) && (new_x > 0 || new_x < 7)) {
        //reject move
        set_x(new_x);
    }
}
void t_piece::move_down() {
    int og_y = get_y();
    int new_y = og_y + 1;
    if ((get_rotation() == 1) && (new_y > 0 || new_y < 19)) {
        //reject move
        set_x(new_y);
    }
}
void t_piece::rotate() {
    int new_rot = (get_rotation() + 1) % 4;
    //if pieces fit rotated then rotate
}
void t_piece::drop() {

}

//keep track of which cells are filled, 0=empty, 1=filled
vector<vector<int>> cell_tracker = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0} };