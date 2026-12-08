#include "pieces.h"
#include <iostream>
using namespace std;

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

//generic piece
PieceGeneric::PieceGeneric() : col(4), row(0), rotate_pos(0) {}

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
    return rotate_pos;
}
ALLEGRO_COLOR PieceGeneric::get_color() const {
    return color;
}
void PieceGeneric::set_col(int new_x_val) {
    col = new_x_val;
}
void PieceGeneric::set_row(int new_y_val) {
    row = new_y_val;
}
void PieceGeneric::set_rotation(int new_rotate) {
    rotate_pos = new_rotate;
}
void PieceGeneric::set_color(ALLEGRO_COLOR newColor) {
    color = newColor;
}

bool PieceGeneric::piece_fits(int newCol, int newRow, int newRot) const {
    for (auto i : rotations.at(newRot)) {
        int cell_col = newCol + get<0>(i);
        int cell_row = newRow + get<1>(i);

        if (cell_col < 0 || cell_col >= 10 || cell_row < 0 || cell_row >= 20) {
            //move goes outside of board
            return false;
        }

        if(cell_tracker[cell_row][cell_col] == 1) {
            //cell is already occupied
            return false;
        }
    }
    return true;
}

void PieceGeneric::move_right() {
    int new_col = get_col() + 1;
    if (piece_fits(new_col, get_row(), get_rotation())) {
        set_col(new_col);
    }
    // for (auto j : rotations[rotate_pos]) {
    //     active_tracker[get_row() + get<1>(j)][get<0>(j) + new_col] = 1;
    // }
}
void PieceGeneric::move_left() {
    int new_col = get_col() - 1;
    if (piece_fits(new_col, get_row(), get_rotation())) {
        set_col(new_col);
    }
    // for (auto j : rotations[rotate_pos]) {
    //     active_tracker[get_row() + get<1>(j)][get<0>(j) + new_col] = 1;
    // }
}
void PieceGeneric::move_down() {
    int new_row = get_row() + 1;
    if (piece_fits(get_col(), new_row, get_rotation())) {
        set_row(new_row);
    }
    // for (auto j : rotations[rotate_pos]) {
    //     active_tracker[new_row + get<1>(j)][get<0>(j) + get_col()] = 1;
    // }
}
bool PieceGeneric::can_move_down() const{
    return piece_fits(get_col(), get_row() + 1, get_rotation());
}
void PieceGeneric::rotate() {
    int new_rot = (get_rotation() + 1) % 4;
    //if pieces fit rotated then rotate
    if (piece_fits(get_col(), get_row(), new_rot)) {
        set_rotation(new_rot);
    }
    // for (auto j : rotations[new_rot]) {
    //     active_tracker[get_row() + get<1>(j)][get<0>(j) + get_col()] = 1;
    // }
}

//finds where the current piece will land
int PieceGeneric::get_drop_row() const {
    int drop_row = get_row();

    while (piece_fits(get_col(), drop_row + 1, get_rotation()))
    {
        drop_row++;
    }
    
    return drop_row;
}

//checks if a new piece has room to spawn
bool PieceGeneric::can_spawn() const {
    return piece_fits(get_col(), get_row(), get_rotation());
}
void PieceGeneric::drop() {
    int drop_row = get_row();
    while(piece_fits(get_col(), drop_row + 1, get_rotation())) {
        drop_row += 1;
    }
    // for (int i = 19; i <= 0; i--) {
    //     if (cell_tracker[i][get_col()] == 0) {
    //         for (auto j : rotations[rotate_pos]) {
    //             if (cell_tracker[i + get<1>(j)][get_col() + get<0>(j)] == 0) {
    //                 drop_row = i;
    //             } else {
    //                 break;
    //             }
    //         }
    //     }
    // }
    set_row(drop_row);
    // for (auto k : rotations[rotate_pos]) {
    //     cell_tracker[get_row() + get<1>(k)][get<0>(k) + get_col()] = 1;
    // }
}

void PieceGeneric::lock() {
    for (const auto& cell : rotations.at(get_rotation())) {
        int boardCol = get_col() + get<0>(cell);
        int boardRow = get_row() + get<1>(cell);

        cell_tracker[boardRow][boardCol] = 1;
    }
}

//t-shape
t_piece::t_piece() {
    rotations = {
            {0, {{1, 0}, {0, 1}, {1, 1}, {2, 1}}},
            {1, {{0, 0}, {0, 1}, {0, 2}, {1, 1}}},
            {2, {{0, 0}, {1, 0}, {2, 0}, {1, 1}}},
            {3, {{1, 0}, {1, 1}, {1, 2}, {0, 1}}}
    };
    set_col(4);
    set_row(0);
    set_rotation(0);
    set_color(al_map_rgb(210, 180, 244));
}
//_shape
_piece::_piece() {
    rotations = {
            {0, {{0, 0}, {1, 0}, {2, 0}, {3, 0}}},
            {1, {{1, 0}, {1, 1}, {1, 2}, {1, 3}}},
            {2, {{0, 0}, {1, 0}, {2, 0}, {3, 0}}},
            {3, {{0, 0}, {0, 1}, {0, 2}, {0, 3}}}
    };
    set_col(4);
    set_row(0);
    set_rotation(0);
    set_color(al_map_rgb(168, 220, 231));
}
//L shape
L_piece::L_piece() {
    rotations = {
            {0, {{0, 1}, {1, 1}, {2, 1}, {2, 0}}},
            {1, {{0, 0}, {0, 1}, {0, 2}, {1, 2}}},
            {2, {{0, 0}, {1, 0}, {2, 0}, {0, 1}}},
            {3, {{0, 0}, {1, 0}, {1, 1}, {1, 2}}}
    };
    set_col(4);
    set_row(0);
    set_rotation(0);
    set_color(al_map_rgb(244, 184, 210));
}
//back L shape
back_L_piece::back_L_piece() {
    rotations = {
            {0, {{0, 1}, {1, 1}, {2, 1}, {2, 0}}},
            {1, {{0, 0}, {1, 0}, {0, 1}, {0, 2}}},
            {2, {{0, 0}, {1, 0}, {2, 0}, {0, 1}}},
            {3, {{0, 0}, {1, 0}, {1, 1}, {1, 2}}}
    };
    set_col(4);
    set_row(0);
    set_rotation(0);
    set_color(al_map_rgb(168, 186, 244));
}
//square shape
square_piece::square_piece() {
    rotations = {
            {0, {{0, 0}, {1, 0}, {0, 1}, {1, 1}}},
            {1, {{0, 0}, {1, 0}, {0, 1}, {1, 1}}},
            {2, {{0, 0}, {1, 0}, {0, 1}, {1, 1}}},
            {3, {{0, 0}, {1, 0}, {0, 1}, {1, 1}}}
    };
    set_col(4);
    set_row(0);
    set_rotation(0);
    set_color(al_map_rgb(248, 223, 160));
}
//z shape
z_piece::z_piece() {
    rotations = {
            {0, {{0, 0}, {1, 0}, {1, 1}, {2, 1}}},
            {1, {{1, 0}, {1, 1}, {0, 1}, {0, 2}}},
            {2, {{0, 0}, {1, 0}, {1, 1}, {2, 1}}},
            {3, {{1, 0}, {1, 1}, {0, 1}, {0, 2}}}
    };
    set_col(4);
    set_row(0);
    set_rotation(0);
    set_color(al_map_rgb(244, 166, 166));
}
//s shape
s_piece::s_piece() {
    rotations = {
            {0, {{0, 1}, {1, 1}, {1, 0}, {2, 0}}},
            {1, {{0, 0}, {0, 1}, {1, 1}, {1, 2}}},
            {2, {{0, 1}, {1, 1}, {1, 0}, {2, 0}}},
            {3, {{0, 0}, {0, 1}, {1, 1}, {1, 2}}}
    };
    set_col(4);
    set_row(0);
    set_rotation(0);
    set_color(al_map_rgb(182, 228, 189));
}

int line_clears() {
    int cleared = 0;
    int row =19;

    while (row >= 0) {
        bool full = true;

        for (int col = 0; col < 10; col++) {
            if (cell_tracker[row][col] == 0) {
                full = false;
                break;
            }
        }

        if (full) {
            for (int r = row; r > 0; r--) {
                cell_tracker[r] = cell_tracker[r - 1];
            }

            cell_tracker[0] = std::vector<int>(10, 0);
            cleared += 1;
        } else {
            row -= 1;
        }
    }
    return cleared;
}
