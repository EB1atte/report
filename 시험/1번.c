#include "raylib.h"
#include "stdio.h"


int main()
{
    InitWindow(800, 450, "AI Pong");
    SetTargetFPS(60);

    Rectangle player = {20, 175, 15, 100};
    Rectangle ai = {765, 175, 15, 100};

    Vector2 ball = {400, 225};
    Vector2 speed = {5, 4};

    int playerScore = 0;
    int aiScore = 0;

    while (!WindowShouldClose())
    {
        // 플레이어 이동
        if (IsKeyDown(KEY_UP) && player.y > 0)
            player.y -= 5;

        if (IsKeyDown(KEY_DOWN) && player.y < 350)
            player.y += 5;

        // AI가 공의 위치를 따라감
        if (ball.y > ai.y + 50 && ai.y < 350)
            ai.y += 3;

        if (ball.y < ai.y + 50 && ai.y > 0)
            ai.y -= 3;

        // 공 이동
        ball.x += speed.x;
        ball.y += speed.y;

        // 위아래 벽 충돌 처리
        if (ball.y <= 10 || ball.y >= 440)
            speed.y *= -1;

        // 패들과 공의 충돌 처리
        if (CheckCollisionCircleRec(ball, 10, player) && speed.x < 0)
            speed.x *= -1;

        if (CheckCollisionCircleRec(ball, 10, ai) && speed.x > 0)
            speed.x *= -1;

        // 점수 계산 및 공 초기화
        if (ball.x < 0 || ball.x > 800)
        {
            if (ball.x < 0)
                aiScore++;
            else
                playerScore++;

            ball = (Vector2){400, 225};
        }

        // 게임 화면 출력
        BeginDrawing();
        ClearBackground(BLACK);

        DrawRectangleRec(player, WHITE);
        DrawRectangleRec(ai, WHITE);
        DrawCircleV(ball, 10, WHITE);
        DrawLine(400, 0, 400, 450, GRAY);

        DrawText(TextFormat("%d", playerScore), 300, 20, 40, WHITE);
        DrawText(TextFormat("%d", aiScore), 480, 20, 40, WHITE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}