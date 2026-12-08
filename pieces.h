#ifndef pieces_h
#define pieces_h

#include <vector>
#include <tuple>
#include <map>
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
using namespace std;

class PieceGeneric {
    public:
        map<int, vector<std::tuple<int, int>>> rotations {
            {0, {{0, 0}, {0, 0}, {0, 0}, {0,0}}},
            {1, {{0, 0}, {0, 0}, {0, 0}, {0,0}}},
            {2, {{0, 0}, {0, 0}, {0, 0}, {0,0}}},
            {3, {{0, 0}, {0, 0}, {0, 0}, {0,0}}}
        };
        ALLEGRO_COLOR color = al_map_rgb(100, 100, 100);
        PieceGeneric();
        virtual ~PieceGeneric();

        virtual int get_col() const;
        virtual int get_row() const;
        virtual int get_rotation() const;
        virtual ALLEGRO_COLOR get_color() const;
        virtual void set_col(int new_x_val);
        virtual void set_row(int new_y_val);
        virtual void set_rotation(int new_rotate);
        virtual void set_color(ALLEGRO_COLOR new_color);

        virtual void move_right();
        virtual void move_left();
        virtual void move_down();
        virtual void rotate();
        virtual void drop();
        virtual void lock();

        //functions for piece projection and game over
        int get_drop_row() const;
        bool can_spawn() const;
        
        bool can_move_down() const;
    private:
        int col;
        int row;
        int rotate_pos;
        bool piece_fits(int new_col, int new_row, int new_rot) const;
};

class t_piece : public PieceGeneric {
    public:
        t_piece();
};

class _piece : public PieceGeneric {
    public:
        _piece();
};

class L_piece : public PieceGeneric {
    public:
        L_piece();
};

class back_L_piece : public PieceGeneric {
    public:
        back_L_piece();
};

class square_piece : public PieceGeneric {
    public:
        square_piece();
};

class z_piece : public PieceGeneric {
    public:
        z_piece();
};

class s_piece : public PieceGeneric {
    public:
        s_piece();
};

int line_clears();

#endif
