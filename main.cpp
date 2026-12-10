//Sets up all the Allegro game window and handles closing the window

#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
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
        std::cerr << "Failed to initialize keyboard. \n";
        return 1;
    }

    if (!al_init_primitives_addon()) {
        std::cerr << "Failed to initialize primitives. \n";
        return 1;
    }

    //initializes the font addon
    al_init_font_addon();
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


    //creates the font for displaying the score
    ALLEGRO_FONT* font = al_create_builtin_font();

    if (!font) {
        al_destroy_event_queue(queue);
        al_destroy_display(display);
        return 1;
    }
    
  //Free fall timer + (speed up as the game progresses)
    
    constexpr double baseFallInterval = 0.5; //base fallrate
    constexpr double fallRateIncrease = 0.08; 

    ALLEGRO_TIMER* fallTimer = al_create_timer(0.5);
    if(!fallTimer){
        al_destroy_font(font);
        al_destroy_event_queue(queue);
        al_destroy_display(display);
        return 1;
    }
    al_register_event_source(queue, al_get_display_event_source(display));
    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_timer_event_source(fallTimer));
    al_start_timer(fallTimer);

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
    //keeps track of the player's score
    int score = 0;
    
    //keeps track of whether the game has ended
    bool gameOver = false;auto calc_line_score = [](int lines) -> int {
        switch (lines) {
            case 1:  return 100;
            case 2:  return 300;
            case 3:  return 500;
            case 4:  return 800;
            default: return lines * 100;
        }
    };


    auto update_fall_speed = [&](){
        int speed_increase = score / 1000;
        double new_interval = baseFallInterval - speed_increase * fallRateIncrease;
        if(new_interval < 0.1){
            new_interval = 0.1;
        }
        al_set_timer_speed(fallTimer, new_interval);
    };

   auto lock_piece = [&](){
        curr_piece->lock();
        int linesCleared = line_clears();
        score += calc_line_score(linesCleared);
        update_fall_speed();
        curr_piece = generate_rand_shape();

        if(!curr_piece->can_spawn()){
            gameOver = true;
        }
    };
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
        al_clear_to_color(al_map_rgb(33, 26, 48));
        //draw empty board
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (cell_tracker[r][c] == 1) {
                    drawCell(c, r, al_map_rgb(158, 135, 188));
                } else {
                    drawCell(c, r, al_map_rgb(67, 53, 79));
                }
            }
        }

        al_draw_rectangle(boardX - 3, boardY - 3, 
                          boardX + cols * cellsz + 3,
                          boardY + rows * cellsz + 3,
                          al_map_rgb(210, 180, 244), 3);

        if (!gameOver) {
            //finds where the piece willl land
            int ghostRow = p->get_drop_row();

            //draw the project piece
            for (tuple<int, int> cell : p->rotations[p->get_rotation()]) {
    
                float x = boardX + (p->get_col() + get<0>(cell)) * cellsz;
                float y = boardY + (ghostRow + get<1>(cell)) * cellsz;

                al_draw_rectangle(x + 3, y + 3,
                                  x + cellsz - 3, y + cellsz - 3,
                                  p->get_color(), 2);
            }

            //draw the current piece
            for (tuple<int, int> cell : p->rotations[p->get_rotation()]) {
                drawCell(p->get_col() + get<0>(cell),
                         p->get_row() + get<1>(cell),
                         p->get_color());
            }
        }

//displays the game title
ALLEGRO_TRANSFORM titleTransform;
al_identity_transform(&titleTransform);
al_scale_transform(&titleTransform, 5, 6);
al_translate_transform(&titleTransform, boardX + 200, boardY - 50);
al_use_transform(&titleTransform);

al_draw_text(font, al_map_rgb(210, 180, 244),
             0, 0, ALLEGRO_ALIGN_CENTER, "TETRIS");

al_identity_transform(&titleTransform);
al_use_transform(&titleTransform);

//draws the score panel
al_draw_filled_rectangle(boardX + 420, boardY - 20,
                         boardX + 740, boardY + 100,
                         al_map_rgb(67, 53, 79));

//makes the text larger
ALLEGRO_TRANSFORM oldTransform = *al_get_current_transform();
ALLEGRO_TRANSFORM textTransform;

al_identity_transform(&textTransform);
al_scale_transform(&textTransform, 2.5, 3);
al_translate_transform(&textTransform, boardX + 440, boardY);
al_use_transform(&textTransform);

//displays the score
al_draw_text(font, al_map_rgb(210, 180, 244),
             0, 0, 0, "SCORE");

al_draw_textf(font, al_map_rgb(255, 255, 255),
              0, 20, 0, "%d", score);

//displays the keyboard controls
al_draw_text(font, al_map_rgb(210, 180, 244),
             0, 70, 0, "CONTROLS");

al_draw_text(font, al_map_rgb(255, 255, 255),
             0, 90, 0, "Left/Right: Move");

al_draw_text(font, al_map_rgb(255, 255, 255),
             0, 110, 0, "Up: Rotate");

al_draw_text(font, al_map_rgb(255, 255, 255),
             0, 130, 0, "Down: Move down");

al_draw_text(font, al_map_rgb(255, 255, 255),
             0, 150, 0, "Space: Drop");

al_draw_text(font, al_map_rgb(255, 255, 255),
             0, 170, 0, "R: Restart");

al_use_transform(&oldTransform);

//displays the game over screen
if (gameOver) {
    al_draw_filled_rectangle(boardX, boardY + 300,
                             boardX + 400, boardY + 460,
                             al_map_rgb(33, 26, 48));

    al_draw_rectangle(boardX, boardY + 300,
                      boardX + 400, boardY + 460,
                      al_map_rgb(210, 180, 244), 3);

    //makes the game over text larger
    al_identity_transform(&textTransform);
    al_scale_transform(&textTransform, 2.5, 2.5);
    al_translate_transform(&textTransform, boardX + 200, boardY + 320);
    al_use_transform(&textTransform);

    al_draw_text(font, al_map_rgb(244, 184, 210),
             0, 0, ALLEGRO_ALIGN_CENTER, "GAME OVER");

    al_draw_textf(font, al_map_rgb(255, 255, 255),
              0, 15, ALLEGRO_ALIGN_CENTER, "Final Score: %d", score);

    al_draw_text(font, al_map_rgb(255, 255, 255),
             0, 30, ALLEGRO_ALIGN_CENTER, "Press R to restart");

    al_use_transform(&oldTransform);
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
        else if (event.type == ALLEGRO_EVENT_TIMER && event.timer.source == fallTimer && !gameOver){
            if(curr_piece->can_move_down()){
                curr_piece ->move_down();
            } 
            else{
                lock_piece();
            }
        }
        else if (event.type == ALLEGRO_EVENT_KEY_DOWN &&
         (!gameOver || event.keyboard.keycode == ALLEGRO_KEY_R)) {
            if (event.keyboard.keycode == ALLEGRO_KEY_RIGHT) {
                curr_piece->move_right();
            } else if (event.keyboard.keycode == ALLEGRO_KEY_LEFT) {
                curr_piece->move_left();
            } else if (event.keyboard.keycode == ALLEGRO_KEY_DOWN) {
                curr_piece->move_down();
            } else if (event.keyboard.keycode == ALLEGRO_KEY_UP) {
                curr_piece->rotate();
            } else if (event.keyboard.keycode == ALLEGRO_KEY_SPACE) {
                int dropDist = curr_piece->get_drop_row() - curr_piece->get_row();
                curr_piece->drop();
                score += dropDist * 2;
                lock_piece();
            }
        else if (event.keyboard.keycode == ALLEGRO_KEY_R) {
            //clears the board and resets the score
            cell_tracker = vector<vector<int>>(rows, vector<int>(cols, 0));
            score = 0;
            gameOver = false;
            curr_piece = generate_rand_shape();
        }
        }
        DrawBoard(curr_piece);//redraw

    }

    // Cleans up
    al_destroy_font(font);
    al_destroy_event_queue(queue);
    al_destroy_display(display);
    al_destroy_timer(fallTimer);    
    return 0;
}
