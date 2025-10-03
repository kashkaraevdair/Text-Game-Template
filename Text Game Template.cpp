#include <iostream> 
#include <vector>
#include <cstdlib>
#include <thread>  
#include <chrono>
#include <windows.h>
#include <conio.h>

//SETTINGS
const int WIDTH = 63;
const int HEIGHT = 40;
const int FPS = 15;
const char EMPTY_CHAR = 219; // <-- 219 is a █ character

//END SETTINGS

int waitTime = 1000 / FPS;

//ENTITY BASE CLASS
class Entity {
public:
    virtual int getX() = 0;

    virtual int getY() = 0;

    virtual void update() = 0;

    virtual char getChar() = 0;

    virtual ~Entity() = default;
};

/*
-for a static entity just dont add an update class/dont move it in update method

-update method is called every frame



EXAMPLE OF AN ENTITY CLASS

class Player : public Entity {
public:
    int x = WIDTH / 3; <-- Start X
    int y = HEIGHT / 2; <-- Start Y

    int getX() override { return x; }
    int getY() override { return y; }
    char getChar() override { return '@'; }

    void update() override {

        if (y < HEIGHT - 1) {
            y++; <-- *0,0 is top left*
        }
    }
};

*/

//GLOBAL VARS
std::vector<Entity*> entities;

//METHODS
std::string drawFrame();
void addEntity(Entity* entity);
void clearScreen();
//END METHODS

int main() {
    //EXAMPLE OF SPAWNING ENTITY
    // Player* player = new Player();
    // addEntity(player);
    //Game loop

    while (true) { // <-- if you want multiple game states add a bool to control this loop

        //PRE FRAME
        // |
        // |
        // V

        //INPUT HANDLING
        char key = 0;
        if (_kbhit()) {
            key = _getch();
            //EXAMPLE OF INPUT HANDLING
            // if (key == ' ' || key == 'w') {
            //     jump();
            // }
        }

        //UPDATE ENTITIES
        for (Entity* entity : entities) {
            entity->update();
        }
        // CLEARS SCREEN BEFORE DRAWING
        clearScreen();

        //DRAW FRAME
        std::string frame = drawFrame();
        std::cout << frame;

        //END PRE FRAME


        //POST FRAME
        std::this_thread::sleep_for(std::chrono::milliseconds(waitTime));
        //END POST FRAME


    }

    // DO NOT REMOVE (CLEAN UP)
    for (Entity* entity : entities) {
        delete entity;
    }
}

//ADDS ENTITY TO VECTOR
void addEntity(Entity* entity) { entities.push_back(entity); }

//DRAWS FRAME
std::string drawFrame() {
    std::string frame = "";
    /*
    SUDO CODE

    for y from 0 to HEIGHT
        for x from 0 to WIDTH
            char c is EMPTY_CHAR
            for entity in entities
                if entity x equals x and entity y equals y
                    c is now entity.char
                    break
            frame.add(c)
        frame.add("next line")

    */

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {

            //Check for chars
            char c = EMPTY_CHAR;
            for (Entity* e : entities) {

                if (e->getX() == x && e->getY() == y) {
                    c = e->getChar();
                    break;
                }

            }

            frame.push_back(c);
        }
        frame.push_back('\n');
    }
    return frame;
}

void clearScreen() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos = { 0, 0 };
    SetConsoleCursorPosition(hOut, pos);
}

