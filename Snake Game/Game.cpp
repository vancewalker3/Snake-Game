#include <cstdio>
#include <cstdlib>


using namespace std;

// Game constants
const int width = 20;
const int height = 20;

// Directions
enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN };

struct Point {
    int x, y;
};

// Game state
bool gameOver;
Point snake;
Point fruit;
vector<Point> tail;
int score;
Direction dir;

void Setup() {
    gameOver = false;
    dir = STOP;
    snake.x = width / 2;
    snake.y = height / 2;
    fruit.x = rand() % width;
    fruit.y = rand() % height;
    score = 0;
    tail.clear();
}

void Draw() {
    system("clear"); // Use "cls" on Windows

    // Top border
    for (int i = 0; i < width + 2; i++) printf("|");
    printf("\n");

    for (int yPos = 0; yPos < height; yPos++) {
        for (int xPos = 0; xPos < width; xPos++) {
            if (xPos == 0) printf("|");

            if (xPos == snake.x && yPos == snake.y)
                printf("O"); // snake head
            else if (xPos == fruit.x && yPos == fruit.y)
                printf("F"); // fruit
            else {
                bool printed = false;
                for (auto segment : tail) {
                    if (segment.x == xPos && segment.y == yPos) {
                        printf("o");
                        printed = true;
                        break;
                    }
                }
                if (!printed) printf(" ");
            }

            if (xPos == width - 1) printf("#");
        }
        printf("\n");
    }

    // Bottom border
    for (int i = 0; i < width + 2; i++) printf("#");
    printf("\n");

    printf("Score: %d\n", score);
}

void Input() {
    char move;
    printf("Enter direction (w/a/s/d, x to quit): ");
    scanf(" %c", &move); // space before %c to skip whitespace

    switch (move) {
    case 'a': dir = LEFT; break;
    case 'd': dir = RIGHT; break;
    case 'w': dir = UP; break;
    case 's': dir = DOWN; break;
    case 'x': gameOver = true; break;
    }
}

void Logic() {
    // Move tail
    if (!tail.empty()) {
        tail.insert(tail.begin(), snake);
        tail.pop_back();
    }

    // Move head
    switch (dir) {
    case LEFT: snake.x--; break;
    case RIGHT: snake.x++; break;
    case UP: snake.y--; break;
    case DOWN: snake.y++; break;
    default: break;
    }

    // Wrap around walls
    if (snake.x >= width) snake.x = 0;
    else if (snake.x < 0) snake.x = width - 1;
    if (snake.y >= height) snake.y = 0;
    else if (snake.y < 0) snake.y = height - 1;

    // Check collision with tail
    for (auto segment : tail)
        if (segment.x == snake.x && segment.y == snake.y)
            gameOver = true;

    // Check fruit
    if (snake.x == fruit.x && snake.y == fruit.y) {
        score += 10;
        fruit.x = rand() % width;
        fruit.y = rand() % height;
        tail.push_back({ snake.x, snake.y }); // grow tail
    }
}

int main() {
    Setup();
    while (!gameOver) {
        Draw();
        Input();
        Logic();
        this_thread::sleep_for(chrono::milliseconds(200));
    }
    printf("Game Over!\n");
    return 0;
}