#include "raylib.h"
#include "game.h"

void DrawGameTitle(){
    // 標題
    DrawText("SNAKE", (GetScreenWidth() - MeasureText("SNAKE", 42)) / 2, 36, 42, WHITE);
}

void DrawScore(GameState *game){
    // 分數
    DrawText("SCORE", 50, 65, 20, COLOR_SNAKE);
    DrawText(TextFormat("%d", game->score), 140, 65, 20, COLOR_SNAKE);
}

void DrawMapController(GameState *game){
    // 地圖大小控制器
    DrawText("COLS", 78, 97, 16, COLOR_TEXT);
    DrawText("ROWS", 316, 97, 16, COLOR_TEXT);
    DrawRectangleRounded((Rectangle){ 125, 91, 34, 30 }, 0.25f, 4, COLOR_PANEL);
    DrawRectangleRounded((Rectangle){ 210, 91, 34, 30 }, 0.25f, 4, COLOR_PANEL);
    DrawRectangleRounded((Rectangle){ 365, 91, 34, 30 }, 0.25f, 4, COLOR_PANEL);
    DrawRectangleRounded((Rectangle){ 450, 91, 34, 30 }, 0.25f, 4, COLOR_PANEL);
    DrawText("+", 462, 95, 22, COLOR_TEXT);
    DrawText("-", 137, 95, 22, COLOR_TEXT);
    DrawText("+", 222, 95, 22, COLOR_TEXT);
    DrawText("-", 376, 95, 22, COLOR_TEXT);
    DrawText(TextFormat("%d", game->mapWidth), 173, 97, 18, COLOR_SNAKE);
    DrawText(TextFormat("%d", game->mapHeight), 411, 97, 18, COLOR_SNAKE);
}

void DrawMap(GameState *game){
    // 地圖底板與水平、垂直格線。
    const int boardWidth = game->mapWidth * 20;
    const int boardHeight = game->mapHeight * 20;
    const int boardX = (GetScreenWidth() - game->mapWidth * CELL_SIZE) / 2; //計算底板的X座標
    const int boardY = 156;                              //計算底板的Y座標

    DrawRectangle(boardX - 8, boardY - 8, boardWidth + 16, boardHeight + 16, COLOR_PANEL);

    for (int col = 0; col <= game->mapWidth; col++) {
        int x = boardX + col * CELL_SIZE;
        DrawLine(x, boardY, x, boardY + boardHeight, COLOR_GRID);
    }
    for (int row = 0; row <= game->mapHeight; row++) {
        int y = boardY + row * CELL_SIZE;
        DrawLine(boardX, y, boardX + boardWidth, y, COLOR_GRID);
    }
}

void DrawStartButton(){
    // 畫開始鍵
    DrawRectangleRounded((Rectangle){ 235, 630, 130, 40 }, 0.25f, 4, COLOR_PANEL);
    DrawText("Start", (GetScreenWidth() - MeasureText("Start", 22)) / 2, 640, 22, COLOR_TEXT);
}

void DrawMoveButton(){
    DrawRectangleRounded((Rectangle){ 140, 650, 100, 50 }, 0.25f, 4, COLOR_PANEL);  // left
    DrawRectangleRounded((Rectangle){ 250, 650, 100, 50 }, 0.25f, 4, COLOR_PANEL);  // down
    DrawRectangleRounded((Rectangle){ 360, 650, 100, 50 }, 0.25f, 4, COLOR_PANEL);  // right
    DrawRectangleRounded((Rectangle){ 250, 590, 100, 50 }, 0.25f, 4, COLOR_PANEL);  // up

    DrawText("<", 190 - MeasureText("<", 30)/2, 662, 30, COLOR_TEXT); // left
    DrawText(">", 410 - MeasureText(">", 30)/2, 662, 30, COLOR_TEXT); // right

    // down：將 "<" 逆時針旋轉 90 度 (-90.0f)
    DrawTextPro(GetFontDefault(), "<",
                (Vector2){300.0f, 662.0f + 30.0f / 2.0f}, // 目標中心點位置
                (Vector2){(float)MeasureText("<", 30) / 2.0f, 30.0f / 2.0f},    // 旋轉軸心（設在文字正中央）
                -90.0f, 30.0f, 3.0f, COLOR_TEXT);

    // top：將 "<" 順時針旋轉 90 度 (90.0f)
    DrawTextPro(GetFontDefault(), "<",
                (Vector2){298.0f, 602.0f + 30.0f / 2.0f}, // 目標中心點位置
                (Vector2){(float)MeasureText("<", 30) / 2.0f, 30.0f / 2.0f},    // 旋轉軸心（設在文字正中央）
                90.0f, 30.0f, 3.0f, COLOR_TEXT);

}

void placeItemToMap(GameState *game, int x, int y, MapItems item){
    const int boardX = (GetScreenWidth() - game->mapWidth * CELL_SIZE) / 2; //計算底板的X座標
    const int boardY = 156;
    int pixelX, pixelY;
    switch(item){
        case SNAKE_HEAD:{
            pixelX = boardX + x * CELL_SIZE + 2;
            pixelY = boardY + y * CELL_SIZE + 2;
            Rectangle segment = {pixelX, pixelY, CELL_SIZE - 4, CELL_SIZE - 4};
            DrawRectangleRounded(segment, 0.25f, 5, COLOR_SNAKE_HEAD);
            break;
        }
        case FOOD:
            pixelX = boardX + x * CELL_SIZE + CELL_SIZE / 2;
            pixelY = boardY + y * CELL_SIZE + CELL_SIZE / 2;
            DrawCircle(pixelX, pixelY, CELL_SIZE * 0.34f, RED);
            break;
    }

}

void ReadyScene(GameState *game){
    BeginDrawing();
    ClearBackground(COLOR_BACKGROUND);

    DrawGameTitle();
    DrawMapController(game);
    DrawMap(game);
    DrawStartButton();

    EndDrawing();

    // 偵測各按鈕事件
    Vector2 mousePos = GetMousePosition();  // 取得目前滑鼠座標
    bool colReduceIsHovered = CheckCollisionPointRec(mousePos, (Rectangle){ 125, 91, 34, 30 });  // 偵測滑鼠是否在"減少colum"鑑（懸停狀態）
    bool colAddIsHovered = CheckCollisionPointRec(mousePos, (Rectangle){ 210, 91, 34, 30 });  // 偵測滑鼠是否在"減少colum"鑑（懸停狀態）
    bool rowReduceIsHovered = CheckCollisionPointRec(mousePos, (Rectangle){ 365, 91, 34, 30 });  // 偵測滑鼠是否在"減少colum"鑑（懸停狀態）
    bool rowAddIsHovered = CheckCollisionPointRec(mousePos, (Rectangle){ 450, 91, 34, 30 });  // 偵測滑鼠是否在"減少colum"鑑（懸停狀態）
    bool startButtonIsHovered = CheckCollisionPointRec(mousePos, (Rectangle){235, 630, 130, 40}); // 偵測滑鼠是否在方塊範圍內（懸停狀態）

    if (colReduceIsHovered || colAddIsHovered || rowReduceIsHovered || rowAddIsHovered || startButtonIsHovered) {  // 偵測是否在懸停狀態
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND); // 變成手指圖示
    }else{
        SetMouseCursor(MOUSE_CURSOR_DEFAULT);       // 恢復預設箭頭
    }
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {  // 偵測是否在懸停狀態下「按下滑鼠左鍵」
        if(colReduceIsHovered && game->mapWidth > 8) game->mapWidth -= 1;
        if(colAddIsHovered && game->mapWidth < 24) game->mapWidth += 1;
        if(rowReduceIsHovered && game->mapHeight > 8) game->mapHeight -= 1;
        if(rowAddIsHovered && game->mapHeight < 22) game->mapHeight += 1;
        SetMouseCursor(MOUSE_CURSOR_DEFAULT);
    }
    if (game->waitForMouseRelease){
        if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) game->waitForMouseRelease = false;  //因為Start跟restart鍵在同位置，為了防止在按ReStart鍵時IsMouseButtonPressed函數沒有被更改回來導致直接進入playing時的防止機制
    }else if (startButtonIsHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        game->currentStatus = PLAYING;
    }
}

void PlayingScene(GameState *game){
    BeginDrawing();
    ClearBackground(COLOR_BACKGROUND);

    DrawScore(game);
    DrawMap(game);
    DrawMoveButton();

    // 以下為假物件，測試用
    placeItemToMap(game, 1, 2, SNAKE_HEAD);
    placeItemToMap(game, 1, 3, SNAKE_HEAD);
    placeItemToMap(game, 1, 4, SNAKE_HEAD);
    placeItemToMap(game, 3, 6, FOOD);
    
    EndDrawing();

    // 偵測MoveButton事件
    Vector2 mousePos = GetMousePosition();  // 取得目前滑鼠座標
    bool leftIsHovered = CheckCollisionPointRec(mousePos, (Rectangle){ 140, 650, 100, 50 });  // 偵測滑鼠是否在"left"鑑（懸停狀態）
    bool downIsHovered = CheckCollisionPointRec(mousePos, (Rectangle){ 250, 650, 100, 50 });  // 偵測滑鼠是否在"down"鑑（懸停狀態）
    bool rightIsHovered = CheckCollisionPointRec(mousePos, (Rectangle){ 360, 650, 100, 50 });  // 偵測滑鼠是否在"right"鑑（懸停狀態）
    bool upIsHovered = CheckCollisionPointRec(mousePos, (Rectangle){ 250, 590, 100, 50 });  // 偵測滑鼠是否在"up"鑑（懸停狀態）
    
    if (leftIsHovered || rightIsHovered || downIsHovered || upIsHovered) {  // 偵測是否在懸停狀態下
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND); // 變成手指圖示
    }else{
        SetMouseCursor(MOUSE_CURSOR_DEFAULT);       // 恢復預設箭頭
    }
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {  // 偵測是否在懸停狀態下「按下滑鼠左鍵」
        // if(leftIsHovered) GoLeft();
        // if(downIsHovered) GoDown();
        // if(rightIsHovered) GoRight();
        // if(upIsHovered) GoUp();
        SetMouseCursor(MOUSE_CURSOR_DEFAULT);
    }

}

void DefeatScene(GameState *game){
    BeginDrawing();
    ClearBackground(COLOR_BACKGROUND);

    DrawScore(game);
    DrawMap(game);

    DrawRectangle(100, 320, 400, 80, (Color){ 18, 25, 38, 225 });
    DrawText("GAME OVER", (GetScreenWidth() - MeasureText("GAME OVER", 34)) / 2, 345, 34, RED);
    DrawRectangleRounded((Rectangle){ 235, 630, 130, 40 }, 0.25f, 4, COLOR_PANEL);
    DrawText("ReStart", (GetScreenWidth() - MeasureText("ReStart", 22)) / 2, 640, 22, COLOR_TEXT);
    EndDrawing();

    // 偵測ReStartButton事件
    Vector2 mousePos = GetMousePosition();  // 取得目前滑鼠座標
    bool RestartButtonIsHovered = CheckCollisionPointRec(mousePos, (Rectangle){235, 630, 130, 40}); // 偵測滑鼠是否在方塊範圍內（懸停狀態）
    if (RestartButtonIsHovered){                                               // 偵測是否在懸停狀態下
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND); // 變成手指圖示
    }
    else{
        SetMouseCursor(MOUSE_CURSOR_DEFAULT); // 恢復預設箭頭
    }
    if (RestartButtonIsHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){ // 偵測是否在懸停狀態下「按下滑鼠左鍵」
        SetMouseCursor(MOUSE_CURSOR_DEFAULT);
        game->currentStatus = READY;
        game->waitForMouseRelease = true;
    }
}