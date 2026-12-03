#define COLOR_BACKGROUND   CLITERAL(Color){ 18, 25, 38, 255 }
#define COLOR_PANEL   CLITERAL(Color){ 29, 40, 57, 255 }
#define COLOR_GRID   CLITERAL(Color){ 39, 53, 72, 255 }
#define COLOR_SNAKE   CLITERAL(Color){ 88, 220, 166, 255 }
#define COLOR_SNAKE_HEAD   CLITERAL(Color){ 155, 250, 199, 255 }
#define COLOR_TEXT   CLITERAL(Color){ 153, 170, 190, 255 }

#define GRIDE_SIZE 20
#define CELL_SIZE 20

typedef enum {
    READY,      
    PLAYING,  
    WIN,  
    DEFEAT
} GameStatus;

typedef enum {
    SNAKE_HEAD,
    SNAKE_BODY,
    FOOD,
} MapItems;

typedef struct {
    GameStatus currentStatus;
    int mapWidth;
    int mapHeight;
    int score;
    bool waitForMouseRelease;
} GameState;

void ReadyScene(GameState *game);
void PlayingScene(GameState *game);
void  DefeatScene(GameState *game);