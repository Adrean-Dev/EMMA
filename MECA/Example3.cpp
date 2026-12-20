// First simple game using MECA (For Windows x86_64). Enjoy yourself!

#include <meca.h>
#include <logger.h>
#include <iostream>
#include <conio.h>
#include <vector>

#define FPS 60
#define SCR_WIDTH 64
#define SCR_HEIGHT 32

#define SNAKE_SPEED 1000000

enum eventType {
    EXIT,
    W_KEY,
    A_KEY,
    S_KEY,
    D_KEY,
    NULL_KEY,
    UNKNOWN
};

bool running = true;
float dt = 0.0f;
char Vbuffer[SCR_HEIGHT][SCR_WIDTH+1];
std::vector<eventType> evts;

meca::entityID snake_head = meca::create_entity();

struct Sprite {
    unsigned int x;
    unsigned int y;
    char texture;
};
struct Velocity {
    unsigned int x;
    unsigned int y;
};

void input() {
    if(kbhit()) {
        switch(getch()) {
            case 27:
            evts.push_back(EXIT);
            break;
            case 'w':
            evts.push_back(W_KEY);
            break;
            case 'a':
            evts.push_back(A_KEY);
            break;
            case 's':
            evts.push_back(S_KEY);
            break;
            case 'd':
            evts.push_back(D_KEY);
            break;
            default:
            evts.push_back(NULL_KEY);
        }
    }
}
void logic() {
    Sprite &snake_sp = meca::get_component<Sprite>(snake_head);
    if((meca::get_component<Velocity>(snake_head).y == -1) && (snake_sp.y > 0)) {
        snake_sp.y -= SNAKE_SPEED*dt+1;
    }
    if((meca::get_component<Velocity>(snake_head).x == -1) && (snake_sp.y > 0)) {
        snake_sp.x -= SNAKE_SPEED*dt+1;
    }
    if((meca::get_component<Velocity>(snake_head).y == 1)  && (snake_sp.y < SCR_HEIGHT-1)) {
        snake_sp.y += SNAKE_SPEED*dt+1;
    }
    if((meca::get_component<Velocity>(snake_head).x == 1)  && (snake_sp.x < SCR_WIDTH-1)) {
        snake_sp.x += SNAKE_SPEED*dt+1;
    }

    if(evts.empty()) return;
    switch(evts.back()) {
        case EXIT:
        running = false;
        break;
        case W_KEY:
        meca::get_component<Velocity>(snake_head).y = -1;
        meca::get_component<Velocity>(snake_head).x = 0;
        break;
        case A_KEY:
        meca::get_component<Velocity>(snake_head).x = -1;
        meca::get_component<Velocity>(snake_head).y = 0;
        break;
        case S_KEY:
        meca::get_component<Velocity>(snake_head).y = 1;
        meca::get_component<Velocity>(snake_head).x = 0;
        break;
        case D_KEY:
        meca::get_component<Velocity>(snake_head).x = 1;
        meca::get_component<Velocity>(snake_head).y = 0;
        break;
    }
    evts.pop_back();
}
void render() {
    std::cout << "\033[H";

    for(Sprite &sprite : meca::component_iterator<Sprite>()) {
        Vbuffer[sprite.y][sprite.x] = sprite.texture;
    }

    std::cout<<"##################################################################\n";
    for(int i = 0; i < SCR_HEIGHT; i++) {
        std::cout<<"#";
        std::cout<<Vbuffer[i];
        std::cout<<"#\n";
    }
    std::cout<<"##################################################################"<<std::endl;
}
void clr_Vbuffer() {
    for(int i = 0; i < SCR_HEIGHT; i++) {
        for(int j = 0; j < SCR_WIDTH; j++) {
            Vbuffer[i][j] = ' ';
        }
    }
}

int main() {
    std::cout << "===========================================\nWELCOME TO THE SNAKE GAME (MacMa's version)\n===========================================" << std::endl;
    std::cout << "\nPress any key to start!" << std::endl;
    getch();

    meca::create_component<Sprite>(snake_head, {10, 10, '$'});
    meca::create_component<Velocity>(snake_head, {0, 0});

    float timer = 0.0f;
    auto last = TimeShot();
    while(running) {
        auto now = TimeShot();
        auto delta_time = elapsed_time(last, now, LOGGER_MICRO_SECONDS); last = now; dt = (float)delta_time/1000000;

        if(timer >= (float)1/FPS) timer = 0.0f; else {
            timer += dt;
            continue;
        }

        input();
        logic();
        render();
        clr_Vbuffer();
    }
}