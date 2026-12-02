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
        virtual ~PieceGeneric() {}

        virtual void move_right() const = 0;
        virtual void move_left() const = 0;
        virtual void move_down() const = 0;
        virtual void rotate() const = 0;
        virtual void drop() const = 0;
    private:
        int x;
        int y;
};

class t_piece : public PieceGeneric {
    public:
        map<int, vector<std::tuple<int, int>>> rotations {
            {1, {{1, 0}, {0, 1}, {1, 1}, {2, 1}}},
            {2, {{0, 0}, {0, 1}, {0, 2}, {1, 1}}},
            {3, {{0, 0}, {1, 0}, {2, 0}, {1, 1}}},
            {4, {{1, 0}, {1, 1}, {1, 2}, {0, 1}}}
        };
        t_piece();
        t_piece(int x, int y, int rotate_pos);
        t_piece(const t_piece & rhs);

        virtual void move_right() const;
        virtual void move_left() const;
        virtual void move_down() const;
        virtual void rotate() const;
        virtual void drop() const;
    private:
        int x;
        int y;
        int rotate_pos;
};

class _piece : public PieceGeneric {
    public:
        map<int, vector<std::tuple<int, int>>> rotations {
            {1, {{0, 0}, {1, 0}, {2, 0}, {3, 0}}},
            {2, {{1, 0}, {1, 1}, {1, 2}, {1, 3}}},
            {3, {{0, 0}, {1, 0}, {2, 0}, {3, 0}}},
            {4, {{0, 0}, {0, 1}, {0, 2}, {0, 3}}}
        };
        _piece();
        _piece(int x, int y, int rotate_pos);
        _piece(const t_piece & rhs);

        virtual void move_right() const;
        virtual void move_left() const;
        virtual void move_down() const;
        virtual void rotate() const;
        virtual void drop() const;
    private:
        int x;
        int y;
        int rotate_pos;
};

class L_piece : public PieceGeneric {
    public:
        map<int, vector<std::tuple<int, int>>> rotations {
            {1, {{0, 1}, {1, 1}, {2, 1}, {2, 0}}},
            {2, {{0, 0}, {0, 1}, {0, 2}, {1, 2}}},
            {3, {{0, 0}, {1, 0}, {2, 0}, {0, 1}}},
            {4, {{0, 0}, {1, 0}, {1, 1}, {1, 2}}}
        };
        L_piece();
        L_piece(int x, int y, int rotate);
        L_piece(const t_piece & rhs);

        virtual void move_right() const;
        virtual void move_left() const;
        virtual void move_down() const;
        virtual void rotate() const;
        virtual void drop() const;
    private:
        int x;
        int y;
        int rotate_pos;
};

class back_L_piece : public PieceGeneric {
    public:
        map<int, vector<std::tuple<int, int>>> rotations {
            {1, {{0, 1}, {1, 1}, {2, 1}, {2, 0}}},
            {2, {{0, 0}, {1, 0}, {0, 1}, {0, 2}}},
            {3, {{0, 0}, {1, 0}, {2, 0}, {0, 1}}},
            {4, {{0, 0}, {1, 0}, {1, 1}, {1, 2}}}
        };
        back_L_piece();
        back_L_piece(int x, int y, int rotate_pos);
        back_L_piece(const t_piece & rhs);

        virtual void move_right() const;
        virtual void move_left() const;
        virtual void move_down() const;
        virtual void rotate() const;
        virtual void drop() const;
    private:
        int x;
        int y;
        int rotate_pos;
};

class square_piece : public PieceGeneric {
    public:
        square_piece();
        square_piece(int x, int y, int rotate_pos);
        square_piece(const t_piece & rhs);

        virtual void move_right() const;
        virtual void move_left() const;
        virtual void move_down() const;
        virtual void rotate() const;
        virtual void drop() const;
    private:
        int x;
        int y;
        int rotate_pos;
};

class z_piece : public PieceGeneric {
    public:
        map<int, vector<std::tuple<int, int>>> rotations {
            {1, {{0, 0}, {1, 0}, {1, 1}, {2, 1}}},
            {2, {{1, 0}, {1, 1}, {0, 1}, {0, 2}}}
        };
        z_piece();
        z_piece(int x, int y, int rotate_pos);
        z_piece(const t_piece & rhs);

        virtual void move_right() const;
        virtual void move_left() const;
        virtual void move_down() const;
        virtual void rotate() const;
        virtual void drop() const;
    private:
        int x;
        int y;
        int rotate_pos;
};

class s_piece : public PieceGeneric {
    public:
        map<int, vector<std::tuple<int, int>>> rotations {
            {1, {{0, 1}, {1, 1}, {1, 0}, {2, 0}}},
            {2, {{0, 0}, {0, 1}, {1, 1}, {1, 2}}}
        };
        s_piece();
        s_piece(int x, int y, int rotate_pos);
        s_piece(const t_piece & rhs);

        virtual void move_right() const;
        virtual void move_left() const;
        virtual void move_down() const;
        virtual void rotate() const;
        virtual void drop() const;
    private:
        int x;
        int y;
        int rotate_pos;
};

#endif