#include <raylib.h>
<<<<<<< HEAD
#include <stdlib.h>
=======
#define INPUT_BUFFER_SIZE 2
>>>>>>> 2c918fa (Finished snake movement)

typedef struct Snake{
    int len;
    Vector2 dir;
    Vector2 input_buffer[2];
    int input_count;
    Rectangle segments[100];
    int segment_size;
} Snake;

Snake initSnake(){
    Snake snake = {0};
    snake.len = 3;
    snake.dir = (Vector2){1, 0};
    snake.segment_size = 50;
    for(int i = 0; i < 3; i++){
        snake.segments[i] = (Rectangle){340 - (i * 50), 335, snake.segment_size, snake.segment_size};
    }

    return snake;
}

void drawSnake(Snake *snake){
    for(int i = 0; i < snake->len; i++){
        DrawRectangleRec(snake->segments[i], GREEN);
    }
}

void queueSnake(Snake *snake, Vector2 new_dir){
    if(snake->input_count >= INPUT_BUFFER_SIZE){
        return;
    }
    
    Vector2 last_dir = snake->dir;

    if(snake->input_count > 0){
        last_dir = snake->input_buffer[snake->input_count - 1];
    }

    // prevent 180 turns
    if(new_dir.x == -last_dir.x && new_dir.y == -last_dir.y){
        return;
    }

    // ignore same direction
    if(new_dir.x == last_dir.x && new_dir.y == last_dir.y){
        return;
    }

    // add the input to buffer
    snake->input_buffer[snake->input_count] = new_dir;
    snake->input_count++;
}

void inputSnake(Snake *snake){
    int key = GetKeyPressed();

    while(!key == 0){
        switch(key){
            case KEY_W:
                queueSnake(snake, (Vector2){0, -1});
                break;
            case KEY_S:
                queueSnake(snake, (Vector2){0, 1});
                break;
            case KEY_D:
                queueSnake(snake, (Vector2){1, 0});
                break;
            case KEY_A:
                queueSnake(snake, (Vector2){-1, 0});
                break;
        }

        key = GetKeyPressed();
    }
}

void updateSnake(Snake *snake){
    // process the input buffer
    if(snake->input_count > 0){
        snake->dir = snake->input_buffer[0];

        for(int i = 0; i < snake->input_count - 1; i++){
            snake->input_buffer[i] = snake->input_buffer[i + 1];
        }
        
        snake->input_count--;
    }

    // work backwards, replace last segment with segment infront of it
    for(int i = snake->len - 1; i > 0; i--){
        snake->segments[i] = snake->segments[i - 1];
    }
    // head should lead the movement, domino effecting the body
    snake->segments[0].x += snake->dir.x * snake->segment_size;
    snake->segments[0].y += snake->dir.y * snake->segment_size;
}

typedef struct Apple{
    Rectangle body;
    Vector2 pos;
    int apple_counter;
} Apple;

Apple initApple(){
    Apple apple;
    apple.pos = (Vector2){940, 335};
    apple.apple_counter = 1;
    apple.body = (Rectangle){840, 335, 50, 50, GREEN};

    return apple;
}

void spawnApple(Apple *apple){
    if(apple->apple_counter == 0){

        apple->body.x = 40 + (GetRandomValue(0, 23) * 50);
        apple->body.y = 35 + (GetRandomValue(0, 12) * 50);

        apple->apple_counter += 1;
    }
}

void drawApple(Apple *apple){
    DrawRectangle(apple->body.x, apple->body.y, 50, 50, RED);
}

Rectangle top_edge = (Rectangle){0, 0, 1280, 35};
Rectangle bottom_edge = (Rectangle){0, 685, 1280, 35};
Rectangle left_edge = (Rectangle){0, 0, 40, 720};
Rectangle right_edge = (Rectangle){1240, 0, 40, 720};

int main(){
    
    InitWindow(1280, 720, "Snake");
    Snake snake = initSnake();
    Apple apple = initApple();

    float move_timer = 0.00f;
    float move_interval = 0.15f;

    while(!WindowShouldClose()){

        float dt = GetFrameTime();
        
        // snake movement
        move_timer += dt;

        if(move_timer >= move_interval){
            updateSnake(&snake);
            move_timer -= move_interval;
        }

        BeginDrawing();
        ClearBackground(BLACK);

        spawnApple(&apple);

        // display map
        DrawRectangleRec(top_edge, GRAY);
        DrawRectangleRec(bottom_edge, GRAY);
        DrawRectangleRec(left_edge, GRAY);
        DrawRectangleRec(right_edge, GRAY);

        inputSnake(&snake);
        drawSnake(&snake);
        drawApple(&apple);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}