#include <raylib.h>
#define INPUT_BUFFER_SIZE 2

typedef struct Snake{
    int len;
    Vector2 dir;
    Vector2 input_buffer[2];
    int input_count;
    Rectangle segments[312];
    int segment_size;
} Snake;

Snake initSnake(){
    Snake snake = {0};
    snake.len = 3;
    snake.dir = (Vector2){1, 0};
    snake.segment_size = 50;
    for(int i = 0; i < snake.len; i++){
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
    int apple_counter;
} Apple;

Apple initApple(){
    Apple apple;
    apple.apple_counter = 1;
    apple.body = (Rectangle){840, 335, 50, 50};

    return apple;
}

void drawApple(Apple *apple){
    DrawRectangle(apple->body.x, apple->body.y, 50, 50, RED);
}

void updateApple(Apple *apple, Snake *snake){
    // make sure apple can't spawn inside the snake
    bool valid_pos;

    do{
        valid_pos = true;

        apple->body.x = 40 + GetRandomValue(0, 23) * 50;
        apple->body.y = 35 + GetRandomValue(0, 12) * 50;

        for(int i = 0; i < snake->len; i++){
            if(CheckCollisionRecs(apple->body, snake->segments[i])){
                valid_pos = false;
                break;
            }
        }

    }while(!valid_pos);

    apple->apple_counter += 1;
}

void gameEnd(){
    DrawText("GAME OVER", 400, 300, 75, WHITE);
    DrawText("Press Enter to play again!", 300, 500, 50, WHITE);
}

bool collisionCheck(Snake *snake, Apple *apple){
    // if snake is going outside of map limits
    if(snake->segments[0].x < 40 || snake->segments[0].x >= 1240
       || snake->segments[0].y >= 685 || snake->segments[0].y < 35){
        return true;
    }
    // self collision
    for(int i = 4; i < snake->len; i++){
        // snake can only collide with itself starting with the 5th segment
        if((snake->segments[0].x == snake->segments[i].x) &&
           (snake->segments[0].y) == snake->segments[i].y){
            return true;
        }
    }
    // apple collision
    if(snake->segments[0].x == apple->body.x && snake->segments[0].y == apple->body.y){
        snake->len++;
        apple->apple_counter--;
        updateApple(apple, snake);
    }
    return false;   
}

Rectangle top_edge = (Rectangle){0, 0, 1280, 35};
Rectangle bottom_edge = (Rectangle){0, 685, 1280, 35};
Rectangle left_edge = (Rectangle){0, 0, 40, 720};
Rectangle right_edge = (Rectangle){1240, 0, 40, 720};

int main(){
    
    InitWindow(1280, 720, "Snake");
    Snake snake = initSnake();
    Apple apple = initApple();
    bool game_over = false;

    float move_timer = 0.00f;
    float move_interval = 0.15f;

    while(!WindowShouldClose()){

        float dt = GetFrameTime();

        if(!game_over){
            // snake movement
            inputSnake(&snake);

            move_timer += dt;

            if(move_timer >= move_interval){
                // saving previous snake state to prevent it from clipping
                // wall or itself when the player loses
                Snake previous_snake = snake;

                updateSnake(&snake);
                move_timer -= move_interval;

                game_over = collisionCheck(&snake, &apple);

                if(game_over){
                    snake = previous_snake;
                }
            }
        }
        else if(IsKeyPressed(KEY_ENTER)){
            snake = initSnake();
            apple = initApple();

            move_timer = 0.00f;
            game_over = false;
        }

        BeginDrawing();
        ClearBackground(BLACK);

        // display map
        DrawRectangleRec(top_edge, GRAY);
        DrawRectangleRec(bottom_edge, GRAY);
        DrawRectangleRec(left_edge, GRAY);
        DrawRectangleRec(right_edge, GRAY);
        
        drawSnake(&snake);
        drawApple(&apple);

        if(game_over){
            gameEnd();
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}