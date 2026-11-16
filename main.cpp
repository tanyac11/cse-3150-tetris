//Sets up all the Allegro game window and handles closing the window

#include <allegro5/allegro.h>
#include <iostream>

int main() {
    //initializes allegro
    if (!al_init()) {
        std::cerr << "Failed to initialize Allegro.\n";
        return 1;
    }

    //creates the game window
    ALLEGRO_DISPLAY* display = al_create_display(600,800);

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

    //Keeps the window open until user closes it
    bool running = true;

    while (running) {
        ALLEGRO_EVENT event;
        al_wait_for_event(queue, &event);

        if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            running = false;
        }
    }

    // Cleans up
    al_destroy_event_queue(queue);
    al_destroy_display(display);

    return 0;
}