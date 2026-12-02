//Sets up all the Allegro game window and handles closing the window

#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <vector>
#include <iostream>
using namespace std;

struct Cell {
    int x;
    int y;
};

int main(int argc, char **argv) {
    //initializes allegro
    if (!al_init()) {
        std::cerr << "Failed to initialize Allegro.\n";
        return 1;
    }

    if (!al_install_keyboard()) {
        stdd:cerr << "Failed to initialize keyboard. \n";
        return 1;
    }

    if (!al_init_primitives_addon()) {
        std::cerr << "Failed to initialize primitives. \n";
        return 1;
    }

    //creates the game window
    ALLEGRO_DISPLAY* display = al_create_display(1200,1600);

    if (!display) {
        std::cerr << "Failed to create a window.\n";
        return 1;
    }

    al_set_window_title(display, "CSE 3150 Tetris");

    //Creates an event queue
    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();

    if (!queue) {
        al_destroy_display(display);
        return 1;
    }

    al_register_event_source(queue, al_get_display_event_source(display));
    al_register_event_source(queue, al_get_keyboard_event_source());

    constexpr int cols = 10;
    constexpr int rows = 20;
    constexpr int cellsz = 40;

    //center board
    const int boardX = (al_get_display_width(display) - cols * cellsz) / 2;
    const int boardY = (al_get_display_height(display) - rows * cellsz) / 2;

    //make cord into rect on screen
    auto drawCell = [&](int col, int row, ALLEGRO_COLOR color) {
        float x = boardX + col * cellsz;
        float y = boardY + row * cellsz;
        al_draw_filled_rectangle(x + 1, y + 1, x + cellsz - 1, y + cellsz - 1, color);
    };

    //t shape
    const std::vector<Cell> t_shape{{1, 0}, {0, 1}, {1, 1}, {2, 1}};
    //-shape
    const std::vector<Cell> _shape{{0, 1}, {1, 1}, {2, 1}, {3, 1}};
    //L shape
    const std::vector<Cell> Lshape{{0, 0}, {0, 1}, {0, 2}, {1, 2}};
    //back L shape
    const std::vector<Cell> backLshape{{1, 0}, {1, 1}, {1, 2}, {0, 2}};
    //square shape
    const std::vector<Cell> squareShape{{0, 0}, {1, 0}, {0, 1}, {1, 1}};
    //z shape
    const std::vector<Cell> z_shape{{0, 0}, {1, 0}, {1, 1}, {2, 1}};
    //s shape
    const std::vector<Cell> s_shape{{0, 1}, {1, 1}, {1, 0}, {2, 0}};

    auto DrawBoard = [&](int pieceCol, int pieceRow) {
        //clear board
        al_clear_to_color(al_map_rgb(12, 12, 18));
        //draw empty board
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                drawCell(c, r, al_map_rgb(35, 35, 45));
            }
        }
        //draw piece w/ curr pos
        for (const Cell& cell : t_shape) {
            drawCell (pieceCol + cell.x, pieceRow + cell.y, al_map_rgb(180, 80, 230));
        }
        for (const Cell& cell : _shape) {
            drawCell (pieceCol + cell.x + 2, pieceRow + cell.y + 2, al_map_rgb(130, 250, 255));
        }
        for (const Cell& cell : Lshape) {
            drawCell (pieceCol + cell.x + 5, pieceRow + cell.y + 5, al_map_rgb(0, 100, 255));
        }
        for (const Cell& cell : backLshape) {
            drawCell (pieceCol + cell.x + 8, pieceRow + cell.y + 2, al_map_rgb(255, 150, 0));
        }
        for (const Cell& cell : squareShape) {
            drawCell (pieceCol + cell.x + 2, pieceRow + cell.y + 5, al_map_rgb(255, 230, 0));
        }
        for (const Cell& cell : z_shape) {
            drawCell (pieceCol + cell.x + 5, pieceRow + cell.y + 5, al_map_rgb(255, 40, 0));
        }
        for (const Cell& cell : s_shape) {
            drawCell (pieceCol + cell.x + 8, pieceRow + cell.y + 5, al_map_rgb(0, 255, 100));
        }
        //flip display
        al_flip_display();
    };

    int pieceCol = 3;
    int pieceRow = 2;

    DrawBoard(pieceCol, pieceRow);

    //Keeps the window open until user closes it
    bool running = true;

    while (running) {
        ALLEGRO_EVENT event;
        al_wait_for_event(queue, &event);


        if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            running = false;
        }

        else if (event.type == ALLEGRO_EVENT_KEY_DOWN) {
            if (event.keyboard.keycode == ALLEGRO_KEY_RIGHT) {
                pieceCol += 1;
                int new_col = pieceCol;
                if (new_col < 0 || new_col > 9) {
                    //reject move
                    pieceCol -= 1;
                }
                // if (all cells fit) {
                    //move right
                    DrawBoard(pieceCol, pieceRow);
                //}
            } else if (event.keyboard.keycode == ALLEGRO_KEY_LEFT) {
                pieceCol -= 1;
                int new_col = pieceCol;
                if (new_col < 0 || new_col > 9) {
                    //reject move
                    pieceCol += 1;
                }
                // if (all cells fit) {
                    //move right
                    DrawBoard(pieceCol, pieceRow);
                //}
            } else if (event.keyboard.keycode == ALLEGRO_KEY_DOWN) {
                pieceRow += 1;
                int new_row = pieceRow;
                if (new_row < 0 || new_row > 19) {
                    //reject move
                    pieceRow -= 1;
                }
                // if (all cells fit) {
                    //move right
                    DrawBoard(pieceCol, pieceRow);
                //}
            }

        }

    }

    // Cleans up
    al_destroy_event_queue(queue);
    al_destroy_display(display);

    return 0;
}
