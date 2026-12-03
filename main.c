#include <raylib.h>
#include <stdbool.h>

typedef struct Snake{
    int len;
    Vector2 dir;
    Rectangle segments[100];
    int segment_size;
} Snake;

Snake initSnake(){
    Snake snake;
    snake.len = 3;
    snake.dir = (Vector2){0, 1};
    snake.segment_size = 50;
    for(int i = 0; i < 3; i++){
        snake.segments[i] = (Rectangle){340 - (i * 50), 335, snake.segment_size, snake.segment_size};
    }// 685 -> 635 x position

    return snake;
}

void drawSnake(Snake *snake){
    for(int i = 0; i < snake->len; i++){
        DrawRectangleRec(snake->segments[i], GREEN);
    }
}

void updateSnake(Snake *snake){
    for(int i = snake->len - 1; i > 0; i--){
        snake->segments[i] = snake->segments[i - 1];
    }
    snake->segments[0].x += snake->dir.x * snake->segment_size;
    snake->segments[0].y += snake->dir.y * snake->segment_size;

}

typedef struct Apple{

} Apple;

Rectangle top_edge = (Rectangle){0, 0, 1280, 35};
Rectangle bottom_edge = (Rectangle){0, 685, 1280, 35};
Rectangle left_edge = (Rectangle){0, 0, 40, 720};
Rectangle right_edge = (Rectangle){1240, 0, 40, 720};

int main(){
    
    InitWindow(1280, 720, "Snake");
    Snake snake = initSnake();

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
        // display map
        DrawRectangleRec(top_edge, GRAY);
        DrawRectangleRec(bottom_edge, GRAY);
        DrawRectangleRec(left_edge, GRAY);
        DrawRectangleRec(right_edge, GRAY);

        drawSnake(&snake);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}