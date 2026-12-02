#ifndef pieces_h
#define pieces_h

#include <vector>
#include <tuple>
#include <map>
using namespace std;

class PieceGeneric {
    public:
        PieceGeneric();
        PieceGeneric(const PieceGeneric &rhs);
        virtual ~PieceGeneric();

        virtual int get_col() const;
        virtual int get_row() const;
        virtual int get_rotation() const;
        virtual void set_col(int new_x_val);
        virtual void set_row(int new_y_val);
        virtual void set_rotation(int new_rotate);

        virtual void move_right() = 0;
        virtual void move_left() = 0;
        virtual void move_down() = 0;
        virtual void rotate() = 0;
        virtual void drop() = 0;
    private:
        int col;
        int row;
        int rotation;
};

class t_piece : public PieceGeneric {
    public:
        map<int, vector<std::tuple<int, int>>> rotations {
            {0, {{1, 0}, {0, 1}, {1, 1}, {2, 1}}},
            {1, {{0, 0}, {0, 1}, {0, 2}, {1, 1}}},
            {2, {{0, 0}, {1, 0}, {2, 0}, {1, 1}}},
            {3, {{1, 0}, {1, 1}, {1, 2}, {0, 1}}}
        };
        t_piece();
        t_piece(int col, int row, int rotate_pos);
        t_piece(const t_piece & rhs);

        virtual void move_right();
        virtual void move_left();
        virtual void move_down();
        virtual void rotate();
        virtual void drop();
    private:
        int col;
        int row;
        int rotate_pos;
};

class _piece : public PieceGeneric {
    public:
        map<int, vector<std::tuple<int, int>>> rotations {
            {0, {{0, 0}, {1, 0}, {2, 0}, {3, 0}}},
            {1, {{1, 0}, {1, 1}, {1, 2}, {1, 3}}},
            {2, {{0, 0}, {1, 0}, {2, 0}, {3, 0}}},
            {3, {{0, 0}, {0, 1}, {0, 2}, {0, 3}}}
        };
        _piece();
        _piece(int col, int row, int rotate_pos);
        _piece(const t_piece & rhs);

        virtual void move_right();
        virtual void move_left();
        virtual void move_down();
        virtual void rotate();
        virtual void drop();
    private:
        int col;
        int row;
        int rotate_pos;
};

class L_piece : public PieceGeneric {
    public:
        map<int, vector<std::tuple<int, int>>> rotations {
            {0, {{0, 1}, {1, 1}, {2, 1}, {2, 0}}},
            {1, {{0, 0}, {0, 1}, {0, 2}, {1, 2}}},
            {2, {{0, 0}, {1, 0}, {2, 0}, {0, 1}}},
            {3, {{0, 0}, {1, 0}, {1, 1}, {1, 2}}}
        };
        L_piece();
        L_piece(int col, int row, int rotate);
        L_piece(const t_piece & rhs);

        virtual void move_right();
        virtual void move_left();
        virtual void move_down();
        virtual void rotate();
        virtual void drop();
    private:
        int col;
        int row;
        int rotate_pos;
};

class back_L_piece : public PieceGeneric {
    public:
        map<int, vector<std::tuple<int, int>>> rotations {
            {0, {{0, 1}, {1, 1}, {2, 1}, {2, 0}}},
            {1, {{0, 0}, {1, 0}, {0, 1}, {0, 2}}},
            {2, {{0, 0}, {1, 0}, {2, 0}, {0, 1}}},
            {3, {{0, 0}, {1, 0}, {1, 1}, {1, 2}}}
        };
        back_L_piece();
        back_L_piece(int col, int row, int rotate_pos);
        back_L_piece(const t_piece & rhs);

        virtual void move_right();
        virtual void move_left();
        virtual void move_down();
        virtual void rotate();
        virtual void drop();
    private:
        int col;
        int row;
        int rotate_pos;
};

class square_piece : public PieceGeneric {
    public:
        square_piece();
        square_piece(int col, int row, int rotate_pos);
        square_piece(const t_piece & rhs);

        virtual void move_right();
        virtual void move_left();
        virtual void move_down();
        virtual void rotate();
        virtual void drop();
    private:
        int col;
        int row;
        int rotate_pos;
};

class z_piece : public PieceGeneric {
    public:
        map<int, vector<std::tuple<int, int>>> rotations {
            {0, {{0, 0}, {1, 0}, {1, 1}, {2, 1}}},
            {1, {{1, 0}, {1, 1}, {0, 1}, {0, 2}}}
        };
        z_piece();
        z_piece(int col, int row, int rotate_pos);
        z_piece(const t_piece & rhs);

        virtual void move_right();
        virtual void move_left();
        virtual void move_down();
        virtual void rotate();
        virtual void drop();
    private:
        int col;
        int row;
        int rotate_pos;
};

class s_piece : public PieceGeneric {
    public:
        map<int, vector<std::tuple<int, int>>> rotations {
            {0, {{0, 1}, {1, 1}, {1, 0}, {2, 0}}},
            {1, {{0, 0}, {0, 1}, {1, 1}, {1, 2}}}
        };
        s_piece();
        s_piece(int col, int row, int rotate_pos);
        s_piece(const t_piece & rhs);

        virtual void move_right();
        virtual void move_left();
        virtual void move_down();
        virtual void rotate();
        virtual void drop();
    private:
        int col;
        int row;
        int rotate_pos;
};

#endif