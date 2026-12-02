#include "pieces.h"
#include <iostream>
using namespace std;

//generic piece
PieceGeneric::PieceGeneric() : col(5), row(0), rotation(0) {}

PieceGeneric::PieceGeneric(const PieceGeneric &rhs) {
    col = rhs.col;
    row = rhs.row;
    rotation = rhs.rotation;
}

PieceGeneric :: ~PieceGeneric()
{
  // delete piece, redraw over the squares w/ background color
}

int PieceGeneric::get_col() const {
    return col;
}
int PieceGeneric::get_row() const {
    return row;
}
int PieceGeneric::get_rotation() const {
    return rotation;
}
void PieceGeneric::set_col(int new_x_val) {
    col = new_x_val;
}
void PieceGeneric::set_row(int new_y_val) {
    row = new_y_val;
}
void PieceGeneric::set_rotation(int new_rotate) {
    rotation = new_rotate;
}

//t-shape
t_piece::t_piece() : col(4), row(0), rotate_pos(1) {}
t_piece::t_piece(int col, int row, int rotate_pos) : col(col), row(row), rotate_pos(rotate_pos) {}
t_piece::t_piece(const t_piece & rhs) {
    col = rhs.col;
    row = rhs.row;
    rotate_pos = rhs.rotate_pos;
}

void t_piece::move_right() {
    int og_col = get_col();
    int new_col = og_col + 1;
    for (auto i : rotations[rotate_pos]) {
        if (cell_tracker[get_row() + get<1>(i)][get<0>(i) + new_col] == 1 || (get<0>(i) < 0 || get<0>(i) > 9)) { //cell is occupied reject move
            break;
        }
    }
    set_col(new_col);
    for (auto j : rotations[rotate_pos]) {
        cell_tracker[get_row() + get<1>(j)][get<0>(j) + new_col] = 1;
    }
}
void t_piece::move_left() {
    int og_col = get_col();
    int new_col = og_col - 1;
    for (auto i : rotations[rotate_pos]) {
        if (cell_tracker[get_row() + get<1>(i)][get<0>(i) + new_col] == 1 || (get<0>(i) < 0 || get<0>(i) > 9)) { //cell is occupied reject move
            break;
        }
    }
    set_col(new_col);
    for (auto j : rotations[rotate_pos]) {
        cell_tracker[get_row() + get<1>(j)][get<0>(j) + new_col] = 1;
    }
}
void t_piece::move_down() {
    int og_row = get_row();
    int new_row = og_row + 1;
    for (auto i : rotations[rotate_pos]) {
        if (cell_tracker[new_row + get<1>(i)][get<0>(i) + get_col()] == 1 || (get<1>(i) < 0 || get<1>(i) > 19)) { //cell is occupied reject move
            break;
        }
    }
    set_col(new_row);
    for (auto j : rotations[rotate_pos]) {
        cell_tracker[new_row + get<1>(j)][get<0>(j) + get_col()] = 1;
    }
}
void t_piece::rotate() {
    int new_rot = (get_rotation() + 1) % 4;
    //if pieces fit rotated then rotate
    for (auto i : rotations[new_rot]) {
        if (cell_tracker[get_row() + get<1>(i)][get<0>(i) + get_col()] == 1 || (get<0>(i) < 0 || get<0>(i) > 9 || get<1>(i) < 0 || get<1>(i) > 19)) { //cell is occupied reject move
            break;
        }
    }
    set_rotation(new_rot);
    for (auto j : rotations[new_rot]) {
        cell_tracker[get_row() + get<1>(j)][get<0>(j) + get_col()] = 1;
    }
}
void t_piece::drop() {
    int drop_row = 19;
    for (int i = 19; i <= 0; i--) {
        if (cell_tracker[i][get_col()] == 0) {
            for (auto j : rotations[rotate_pos]) {
                if (cell_tracker[i + get<1>(j)][get_col() + get<0>(j)] == 0) {
                    drop_row = i;
                } else {
                    break;
                }
            }
        }
    }
    set_row(drop_row);
    for (auto k : rotations[rotate_pos]) {
        cell_tracker[get_row() + get<1>(k)][get<0>(k) + get_col()] = 1;
    }
}


//_shape
_piece::_piece() : col(4), row(0), rotate_pos(1) {}
_piece::_piece(int col, int row, int rotate_pos) : col(col), row(row), rotate_pos(rotate_pos) {}
_piece::_piece(const _piece & rhs) {
    col = rhs.col;
    row = rhs.row;
    rotate_pos = rhs.rotate_pos;
}

void _piece::move_right() {
    int og_col = get_col();
    int new_col = og_col + 1;
    for (auto i : rotations[rotate_pos]) {
        if (cell_tracker[get_row() + get<1>(i)][get<0>(i) + new_col] == 1 || (get<0>(i) < 0 || get<0>(i) > 9)) { //cell is occupied reject move
            break;
        }
    }
    set_col(new_col);
    for (auto j : rotations[rotate_pos]) {
        cell_tracker[get_row() + get<1>(j)][get<0>(j) + new_col] = 1;
    }
}
void _piece::move_left() {
    int og_col = get_col();
    int new_col = og_col - 1;
    for (auto i : rotations[rotate_pos]) {
        if (cell_tracker[get_row() + get<1>(i)][get<0>(i) + new_col] == 1 || (get<0>(i) < 0 || get<0>(i) > 9)) { //cell is occupied reject move
            break;
        }
    }
    set_col(new_col);
    for (auto j : rotations[rotate_pos]) {
        cell_tracker[get_row() + get<1>(j)][get<0>(j) + new_col] = 1;
    }
}
void _piece::move_down() {
    int og_row = get_row();
    int new_row = og_row + 1;
    for (auto i : rotations[rotate_pos]) {
        if (cell_tracker[new_row + get<1>(i)][get<0>(i) + get_col()] == 1 || (get<1>(i) < 0 || get<1>(i) > 19)) { //cell is occupied reject move
            break;
        }
    }
    set_col(new_row);
    for (auto j : rotations[rotate_pos]) {
        cell_tracker[new_row + get<1>(j)][get<0>(j) + get_col()] = 1;
    }
}
void _piece::rotate() {
    int new_rot = (get_rotation() + 1) % 4;
    //if pieces fit rotated then rotate
    for (auto i : rotations[new_rot]) {
        if (cell_tracker[get_row() + get<1>(i)][get<0>(i) + get_col()] == 1 || (get<0>(i) < 0 || get<0>(i) > 9 || get<1>(i) < 0 || get<1>(i) > 19)) { //cell is occupied reject move
            break;
        }
    }
    set_rotation(new_rot);
    for (auto j : rotations[new_rot]) {
        cell_tracker[get_row() + get<1>(j)][get<0>(j) + get_col()] = 1;
    }
}
void _piece::drop() {
    int drop_row = 19;
    for (int i = 19; i <= 0; i--) {
        if (cell_tracker[i][get_col()] == 0) {
            for (auto j : rotations[rotate_pos]) {
                if (cell_tracker[i + get<1>(j)][get_col() + get<0>(j)] == 0) {
                    drop_row = i;
                } else {
                    break;
                }
            }
        }
    }
    set_row(drop_row);
    for (auto k : rotations[rotate_pos]) {
        cell_tracker[get_row() + get<1>(k)][get<0>(k) + get_col()] = 1;
    }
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