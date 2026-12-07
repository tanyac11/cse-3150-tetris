//Sets up all the Allegro game window and handles closing the window

#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <vector>
#include <tuple>
#include <memory>
#include <iostream>
#include <random>
#include "pieces.h"
#include "pieces.cpp"
using namespace std;

//initialize the random number engine
random_device rd;
mt19937 gen(rd());
//define the range
uniform_int_distribution<int> dist(1, 7);

std::unique_ptr<PieceGeneric> generate_rand_shape() {
    int rand_shape = dist(gen);
    std::unique_ptr<PieceGeneric> curr_piece;
    switch(rand_shape) {
        case 1: 
            curr_piece = std::make_unique<t_piece>();
            break;
        case 2:
            curr_piece = std::make_unique<_piece>();
            break;
        case 3:
            curr_piece = std::make_unique<L_piece>();
            break;
        case 4:
            curr_piece = std::make_unique<back_L_piece>();
            break;
        case 5:
            curr_piece = std::make_unique<square_piece>();
            break;
        case 6:
            curr_piece = std::make_unique<z_piece>();
            break;
        case 7:
            curr_piece = std::make_unique<s_piece>();
            break;
    }
    return curr_piece;
}

int main(int argc, char **argv) {

    //initializes allegro
    if (!al_init()) {
        std::cerr << "Failed to initialize Allegro.\n";
        return 1;
    }

    if (!al_install_keyboard()) {
        stdd::cerr << "Failed to initialize keyboard. \n";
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


    
    //Creates timer for the blocks to free fall
    ALLEGRO_TIMER * timer = al_create_timer(0.5);
    if(!timer){
        std::cerr <<"Failed to create a timer.\n";
        al_destroy_event_quene(quene);
        al_destroy_event_quene(display);
        return 1;
    }
    al_register_event_source(queue, al_get_timer_event_source(timer));
    al_regist_event_timer(timer);
    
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

    auto curr_piece = generate_rand_shape();
    // //t shape = 1
    // const std::vector<Cell> t_shape{{1, 0}, {0, 1}, {1, 1}, {2, 1}};
    // //-shape = 2
    // const std::vector<Cell> _shape{{0, 1}, {1, 1}, {2, 1}, {3, 1}};
    // //L shape = 3
    // const std::vector<Cell> Lshape{{0, 0}, {0, 1}, {0, 2}, {1, 2}};
    // //back L shape = 4
    // const std::vector<Cell> backLshape{{1, 0}, {1, 1}, {1, 2}, {0, 2}};
    // //square shape = 5
    // const std::vector<Cell> squareShape{{0, 0}, {1, 0}, {0, 1}, {1, 1}};
    // //z shape = 6
    // const std::vector<Cell> z_shape{{0, 0}, {1, 0}, {1, 1}, {2, 1}};
    // //s shape = 7
    // const std::vector<Cell> s_shape{{0, 1}, {1, 1}, {1, 0}, {2, 0}};

    auto DrawBoard = [&](const std::unique_ptr<PieceGeneric>& p) {
        //clear board
        al_clear_to_color(al_map_rgb(12, 12, 18));
        //draw empty board
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (cell_tracker[r][c] == 1) {
                    drawCell(c, r, al_map_rgb(140, 140, 150));
                } else {
                    drawCell(c, r, al_map_rgb(35, 35, 45));
                }
            }
        }

        for (tuple<int, int> cell : p->rotations[p->get_rotation()]) {
            drawCell (p->get_col() + get<0>(cell), p->get_row() + get<1>(cell), p->get_color());
        }

        //flip display
        al_flip_display();
    };

    DrawBoard(curr_piece);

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
                curr_piece->move_right();
            } else if (event.keyboard.keycode == ALLEGRO_KEY_LEFT) {
                curr_piece->move_left();
            } else if (event.keyboard.keycode == ALLEGRO_KEY_DOWN) {
                curr_piece->move_down();
            } else if (event.keyboard.keycode == ALLEGRO_KEY_UP) {
                curr_piece->rotate();
            } else if (event.keyboard.keycode == ALLEGRO_KEY_SPACE) {
                curr_piece->drop();
                curr_piece->lock();
                int linesCleared = line_clears();
                curr_piece = generate_rand_shape();
            }
        }
        DrawBoard(curr_piece);//redraw

    }

    // Cleans up
    al_destroy_event_queue(queue);
    al_destroy_display(display);
    al_destory_timer(timer);
    al_destory_event_quene(queue);
    al_destroy_display(display);
    
    return 0;
}
