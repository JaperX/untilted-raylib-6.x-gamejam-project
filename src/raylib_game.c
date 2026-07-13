/*******************************************************************************************
*
*   raylib gamejam template
*
*   Code licensed under an unmodified zlib/libpng license, which is an OSI-certified,
*   BSD-like license that allows static linking with closed source software
*
*   Copyright (c) 2022-2026 Ramon Santamaria (@raysan5)
*
********************************************************************************************/

#if defined(PLATFORM_WEB)
    #include <emscripten/emscripten.h>      // Emscripten library
#endif

#include <stdio.h>                          // Required for: printf()
#include <stdlib.h>                         // Required for: 
#include <string.h>                         // Required for:
#include "raylib.h"

#include "Vector2int.h"
#include "cell.h"
#include "player.h"
#include "enemy.h"
#include "direction.h"
#include "grid.h"


//note from jasper
// im aware this code is such spaghetti 
// i did like most of it in the last couple hours before deadline
// many such cases

//----------------------------------------------------------------------------------
// Defines and Macros
//----------------------------------------------------------------------------------
// Simple log system to avoid printf() calls if required
// NOTE: Avoiding those calls, also avoids const strings memory usage
#define SUPPORT_LOG_INFO
#if defined(SUPPORT_LOG_INFO)
    #define LOG(...) printf(__VA_ARGS__)
#else
    #define LOG(...)
#endif

//----------------------------------------------------------------------------------
// Types and Structures Definition
//----------------------------------------------------------------------------------
typedef enum { 
    SCREEN_LOGO = 0, 
    SCREEN_TITLE, 
    SCREEN_GAMEPLAY, 
    SCREEN_ENDING
} GameScreen;

typedef enum {
    GAMESTATE_MENU,
    GAMESTATE_INGAME,
    GAMESTATE_DEAD
} GameState;
 

// TODO: Define your custom data types here

//----------------------------------------------------------------------------------
// Global Variables Definition (local to this module)
//----------------------------------------------------------------------------------
static const int screenWidth = 720;
static const int screenHeight = 720;

static RenderTexture2D target = { 0 };  // Render texture to render our game
static int frameCounter = 0;

static float gameTick = 0.5; //game tick counter updates every gameTick seconds
static float elapsedTime = 0.0f; //elapsed time counter
static int elapsedGameTicks = 0; 

static Grid grid = { 0 };

//when the player chooses to activate the hexses
//when the player chooses to activate the hexses
//queue it to happen next game tick -> will return to false when the tick is over
bool queueActivateHexes = false;


//---- file resources ---
char playerSpriteFilePath[] = "resources/assets/sprites/playerSprite.png"; // Path to the player sprite image file
char enemySpriteFilePath[] = "resources/assets/sprites/enemy_sprite.png"; // Path to the enemy sprite image file
char longenemySpriteFilePath[] = "resources/assets/sprites/1x2_enemy_sprite.png";

char harmHexActiveFilePath[] = "resources/assets/sprites/harm-hex_active_sprite.png";
Texture2D harmHexActiveSprite;
char harmHexInactiveFilePath[] = "resources/assets/sprites/harm-hex_inactive_sprite.png";
Texture2D harmHexInactiveSprite;

char spreadHexActiveFilePath[] = "resources/assets/sprites/spread-hex_active_sprite.png";
Texture2D spreadHexActiveSprite;
char spreadHexInactiveFilePath[] = "resources/assets/sprites/spread-hex_inactive_sprite.png";
Texture2D spreadHexInactiveSprite;

char raylibLogoSpriteFilePath[] = "resources/assets/sprites/Raylib_logo.png";
Texture2D raylibLogoSprite;

char heartSpriteFilePath[] = "resources/assets/sprites/heartSprite.png";
Texture2D heartSprite;

char backgroundMusicFilePath[] = "resources/assets/audio/backgroundMusic.mp3";
static Music backgroundMusic = { 0 };

char enemyHitSFXFilePath[] = "resources/assets/audio/enemyHitSFX.mp3";
Sound enemyHitSFX;
char playerHitSFXFilePath[] = "resources/assets/audio/playerHitSFX.mp3";
Sound playerHitSFX;
char moveSFXFilePath[] = "resources/assets/audio/moveSFX.mp3";
Sound moveSFX;

char heartPickupSFXFilePath[] = "resources/assets/audio/heartPickupSFX.mp3";
Sound heartPickupSFX;
char loseSFXFilePath[] = "resources/assets/audio/loseSFX.mp3";
Sound loseSFX;
char winRoundSFXFilePath[] = "resources/assets/audio/winRoundSFX.mp3";
Sound winRoundSFX;

//----------------------

// TODO: Define global variables here, recommended to make them static

Player player = { 0 }; // Global player variable

#define MAX_ENEMIES 8
Enemy enemies[MAX_ENEMIES] = { 0 }; // Array to hold enemies

static bool debugMode = false;

HexType selectedHexType = HEX_HARM; // The currently selected hex type for placement
Texture2D selectedHexSprite;

int gameRound = 1; // the number of rounds gotten up to

#define PLAYER_MAX_HEALTH 6

GameState gameState = GAMESTATE_MENU; //start in the main menu

#define HEART_MOVE_SPAWN_GOAL 10
#define ENABLE_AUDIO 1

bool muteMusic = false;



//----------------------------------------------------------------------------------
// Module Functions Declaration
//----------------------------------------------------------------------------------
static void UpdateDrawFrame(void);      // Update and Draw one frame
static void StartNewRound();
static void OnGameTick();

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------


int main(void)
{
#if !defined(_DEBUG)
    SetTraceLogLevel(LOG_NONE);         // Disable raylib trace log messages
#endif

    // Initialization
    //--------------------------------------------------------------------------------------
    InitWindow(screenWidth, screenHeight, "Jaspers raylib gamejam project");
#if ENABLE_AUDIO
    InitAudioDevice();
#endif

    // TODO: Load resources / Initialize variables at this point
    
    // Render texture to draw, enables screen scaling
    // NOTE: If screen is scaled, mouse input should be scaled proportionally
    target = LoadRenderTexture(screenWidth, screenHeight);
    SetTextureFilter(target.texture, TEXTURE_FILTER_BILINEAR);

    raylibLogoSprite = LoadTexture(raylibLogoSpriteFilePath);

    //generate the grid
    printf("Generating Grid \n");
    grid = CreateGrid(); //create an 8x8 grid of each cell 90px x 90px (8 x 90 = 720)


    //create the player
    player = CreatePlayer(
        (Vector2int) { 0 , 0 }, 
        LoadTexture(playerSpriteFilePath), 
        grid,
        PLAYER_MAX_HEALTH);

    //load the Hex sprites
    harmHexActiveSprite = LoadTexture(harmHexActiveFilePath);
    harmHexInactiveSprite = LoadTexture(harmHexInactiveFilePath);
    spreadHexActiveSprite = LoadTexture(spreadHexActiveFilePath);
    spreadHexInactiveSprite = LoadTexture(spreadHexInactiveFilePath);
    // New harm hexes start inactive; this asset exists in the web resources.
    selectedHexSprite = harmHexInactiveSprite;
    heartSprite = LoadTexture(heartSpriteFilePath);

    //load the music and SFX
#if ENABLE_AUDIO
    backgroundMusic = LoadMusicStream(backgroundMusicFilePath);
    backgroundMusic.looping = true;
    SetMusicVolume(backgroundMusic, 0.5f);

    enemyHitSFX = LoadSound(enemyHitSFXFilePath);
    playerHitSFX = LoadSound(playerHitSFXFilePath);
    moveSFX = LoadSound(moveSFXFilePath);
    heartPickupSFX = LoadSound(heartPickupSFXFilePath);
    winRoundSFX = LoadSound(winRoundSFXFilePath);
    loseSFX = LoadSound(loseSFXFilePath);
#endif

#if defined(PLATFORM_WEB)
    emscripten_set_main_loop(UpdateDrawFrame, 60, 1);
#else
    SetTargetFPS(60);     // Set our game frames-per-second

	int currentCellIndex = 0;
    //generate the grid
    printf("Generating Grid \n");
    for (int x = 0; x < screenWidth; x += CELL_SIZE){
        for (int y = 0; y < screenHeight; y += CELL_SIZE){
			grid[currentCellIndex] = CreateCell((Vector2) { x, y }, CELL_SIZE);
            currentCellIndex++;
        }
    }

    //create the player
    player = CreatePlayer((Vector2) { 0, 0 }, LoadTexture(playerSpriteFilePath));
    //load the players texture
    Texture2D playerTexture = LoadTexture(playerSpriteFilePath);
    player.sprite = playerTexture;


    // Main game loop
    while (!WindowShouldClose())    // Detect window close button
    {
        UpdateDrawFrame();
    }
#endif

    // De-Initialization
    //--------------------------------------------------------------------------------------
    UnloadRenderTexture(target);
    
    // TODO: Unload all loaded resources at this point
    // 
    // unload the player texture
    if (player.sprite.id != 0) UnloadTexture(player.sprite);

    //unload the enemy textures
	for (int i = 0; i < MAX_ENEMIES; i++) {
		if (enemies[i].sprite.id != 0) UnloadTexture(enemies[i].sprite);
	}

    //unload loaded Hex Textures
    UnloadTexture(harmHexInactiveSprite);
    UnloadTexture(harmHexActiveSprite);

    UnloadTexture(spreadHexInactiveSprite);
    UnloadTexture(spreadHexActiveSprite);
#if ENABLE_AUDIO
    UnloadMusicStream(backgroundMusic);
    UnloadSound(enemyHitSFX);
    UnloadSound(playerHitSFX);
    UnloadSound(moveSFX);
    UnloadSound(heartPickupSFX);
    UnloadSound(winRoundSFX);
    UnloadSound(loseSFX);
    CloseAudioDevice();
#endif

    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}

//--------------------------------------------------------------------------------------------
// Module Functions Definition
//--------------------------------------------------------------------------------------------

void StartNewRound() {
    //reset the grid
    ResetGrid(&grid);


    //remove all enemies, 
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].sprite.id != 0) {
            UnloadTexture(enemies[i].sprite);
        }

        enemies[i] = (Enemy){ 0 };
    }

    //restart the player 
    MovePlayerTo(&player, &grid, (Vector2int) { 4, 4 });
    player.health = PLAYER_MAX_HEALTH;

    int enemyCount = gameRound;
    if (enemyCount > MAX_ENEMIES) enemyCount = MAX_ENEMIES;
    //generate new enemies
    for (int i = 0; i < enemyCount; i++) {
        int randSpawnX = rand() % GRID_COLUMNS;
        int randSpawnY = rand() % GRID_ROWS;

        enemies[i] = CreateEnemy((Vector2int) {randSpawnX, randSpawnY}, (Vector2int) { 1, 1 }, LoadTexture(enemySpriteFilePath), & grid, 1);
    }

    PlaySound(winRoundSFX);
}

static void Draw2DGridLines(int cellSize, Color colour){
    for (int x = 0; x <= screenWidth; x += cellSize){
        DrawLine(x, 0, x, screenHeight, colour);
    }

    for (int y = 0; y <= screenHeight; y += cellSize){
        DrawLine(0, y, screenWidth, y, colour);
    }
}

bool ExistsAliveEnemy() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        Enemy* enemy = &enemies[i];
        if (enemy->health > 0) return true;
    }
    return false;

}

static void OnGameTick() {
    //play a tick sfx
    printf("game tick %i\n", elapsedGameTicks);
    elapsedGameTicks++;

    //for every enemy, move them towards the player
    for (int i = 0; i < MAX_ENEMIES; i++) {
        Enemy* enemy = &enemies[i];

        // Skip inactive/unused enemies (no sprite or dead)
        if (!enemy || enemy->sprite.id == 0 || enemy->health <= 0) continue;

        Direction dirToPlayer = GetDirectionToPlayer(enemy, &player);
        Vector2int enemyNextPos = GetEnemyNextPosition(enemy, dirToPlayer);

        // if the enemy will move into the player's cell, damage them
        Enemy enemyAtNextPosition = *enemy;
        enemyAtNextPosition.coordinate = enemyNextPos;
        MoveEnemyTo(enemy, enemyNextPos, &grid);

        //if the enemy is next to the player, damage them

        if (enemyNextPos.x == player.coordinate.x && enemyNextPos.y == player.coordinate.y) {
            DamagePlayer(&player, 1);
            if (player.health <= 0) PlaySound(loseSFX);
            PlaySound(playerHitSFX);
            printf("Player damaged by enemy %d! New health: %d\n", i, player.health);
        }
    }


    //if this game tick the player wants to activate the hexes, activate them and damage shit n that
    //can only activate hexes once per tick
    if (queueActivateHexes == true) {
        printf("activating all hexes now \n");
        //TODO
        //for each hex, add up all their adjacent hexes, the number of adjacent hexes is the amount of 
        //damage dealt

        queueActivateHexes = false;

        for (int i = 0; i < grid.count; i++) {
            Cell* cell = &grid.cells[i];

            for (int j = 0; j < MAX_ENEMIES; j++) {
                Enemy* enemy = &enemies[j];
                Vector2int cellCoord = cell->coordinate;
                if (cell->isActive && EnemyOccupiesCoordinate(enemy, cellCoord))
                {
                    DamageEnemy(enemy, 1);
                    PlaySound(enemyHitSFX);

                }
                    
            }
            if (cell->isActive) {
                cell->isActive = false;
                RemoveHexFromCell(cell);
            }
        }
    }

    //for all enemies, if theyre dead remeove them from the game
    for (int i = 0; i < MAX_ENEMIES; i++) {
        Enemy* enemy = &enemies[i];
        if (enemy->dead == true) {
            RemoveEnemy(enemy, &grid);
        }
    }

    //if all the enemies are now dead, you won 
    if (!ExistsAliveEnemy()) {
        printf("you won the round! \n");
        gameRound++;
        StartNewRound();
    }

    
    //spawn a heart every x game moves
    if (elapsedGameTicks >= HEART_MOVE_SPAWN_GOAL) {
        elapsedGameTicks = 0;
        SetCellHeart(&grid, rand() % grid.count); 
    }

}

// Update and draw frame
void UpdateDrawFrame(void)
{
        // Update
        //----------------------------------------------------------------------------------
        // TODO: Update variables / Implement example logic at this point

        frameCounter++;

#if ENABLE_AUDIO
        if (IsKeyPressed(KEY_M)) {
            muteMusic = !muteMusic;
            SetMusicVolume(backgroundMusic, muteMusic ? 0.0f : 0.5f);
        }

        if (IsMusicStreamPlaying(backgroundMusic)) {
            UpdateMusicStream(backgroundMusic);
        }
#endif

        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        // Render game screen to a texture, 
        // it could be useful for scaling or further shader postprocessing
        BeginTextureMode(target);
        ClearBackground(BLACK);

        // Update the elapsed time counter and GameTick logic
        elapsedTime += GetFrameTime();
        if (elapsedTime >= gameTick) {
            elapsedTime = 0.0f; // Reset the elapsed time counter

        }

        // TODO: Draw your game screen here

        switch (gameState) {
        case GAMESTATE_MENU:
            //DRAW THE MAIN MENU
            DrawText("Grid Hex", 90, 100, 130, PURPLE);


            DrawText(" - enemies move when you move", 30, 260, 25, WHITE);
            DrawText(" - enemies damage you when adjacent", 30, 300, 25, WHITE);
            DrawText(" - when you move you place a hex", 30, 340, 25, WHITE);
            DrawText(" - activate joined hexes to damage enemies", 30, 380, 25, WHITE);

            DrawText(" move:        WASD", 30, 480, 25, LIGHTGRAY);
            DrawText(" actiavte:   SPACE", 30, 530, 25, LIGHTGRAY);

            DrawText("press r to start the game", 20, screenHeight - 110, 40, RED);

            DrawText("by JaperX", 15, screenHeight-40, 35, DARKGRAY);
            DrawTextureEx(raylibLogoSprite, (Vector2) { 600, 600 }, 0, 0.4, WHITE);
            
            if (IsKeyPressed(KEY_R)) {
#if ENABLE_AUDIO
                // Browsers require a user gesture before starting audio.
                if (!IsMusicStreamPlaying(backgroundMusic)) {
                    PlayMusicStream(backgroundMusic);
                }
#endif
                gameState = GAMESTATE_INGAME;
                //start the game
                StartNewRound(); //this creates enemies
                OnGameTick();
           }

            break;
        
        case GAMESTATE_INGAME:
            //Draw the game grid
            Draw2DGridLines(CELL_SIZE, DARKPURPLE);


            //draw the enemies
            for (int i = 0; i < 8; i++) {
                DrawEnemy(&enemies[i], CELL_SIZE);
            }

            //draw the player
            DrawPlayer(&player, CELL_SIZE);


            //for each cell, if they have a hex draw it 
            DrawGameGrid(&grid);

            //for each cell, if they have a heart pickup draw the heartSprite
            for (int i = 0; i < grid.count; i++) {
                Cell* cell = &grid.cells[i];
                if (cell->hasHeartPickup) {
                    DrawTexture(heartSprite, cell->coordinate.x * grid.cellSize + grid.cellSize / 2, cell->coordinate.y* grid.cellSize + grid.cellSize / 2, WHITE);
                }
            }



            //draw the background for the UI

            DrawRectangle(0, screenHeight - CELL_SIZE, screenWidth, CELL_SIZE, GRAY);

            //TODO display the round number
            DrawText(TextFormat("Round %i", gameRound), 580, screenHeight - 45, 30, WHITE);

            //draw the health bar
            for (int i = 0; i < player.health; i++) {
                DrawRectangle((i * CELL_SIZE), screenHeight - CELL_SIZE, CELL_SIZE, CELL_SIZE, VIOLET);
                DrawRectangleLines(i * CELL_SIZE, screenHeight - CELL_SIZE, CELL_SIZE, CELL_SIZE, RED);
                DrawTexture(heartSprite, i* CELL_SIZE, screenHeight - CELL_SIZE, WHITE);
            }

            //----------DETECT INPUTS------------------------------
            //if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            //    //printf("INPUT: left clicked\n");
            //    //place the selected Hex on player current cell
            //    Cell* playerCell = GetCellAtPosition(&grid, player.coordinate);
            //    UpdateCellHexType(playerCell, selectedHexType, selectedHexSprite);

            //}

            if (IsKeyPressed(KEY_SPACE) && !queueActivateHexes) {
                //printf("INPUT: right click pressed\n");
                //activate all current hex's on the grid
                queueActivateHexes = true;
                ActivateAllAdjacentCells(&grid, GetCellAtPosition(&grid, player.coordinate));

            }

            if (
                IsKeyPressed(KEY_W) ||
                IsKeyPressed(KEY_S) ||
                IsKeyPressed(KEY_D) ||
                IsKeyPressed(KEY_A) 
                )
            {
                Cell* playerCell = GetCellAtPosition(&grid, player.coordinate);
                UpdateCellHexType(playerCell, selectedHexType, selectedHexSprite);
                OnGameTick(); //game only moves when player moves
                SetSoundPitch(moveSFX, GetRandomValue(500, 1500) / 1000.0f);
                PlaySound(moveSFX);
            }


            //W -> UP
            if (IsKeyPressed(KEY_W)) {
                //printf("INPUT: Key W Pressed\n");
                Vector2int selectedPos = { player.coordinate.x, player.coordinate.y - 1 };
                Cell* selectedCell = GetCellAtPosition(&grid, selectedPos);
                if (selectedCell && selectedCell->hasHeartPickup) {
                    HealPlayer(&player, 1, PLAYER_MAX_HEALTH);
                    PlaySound(heartPickupSFX);
                    RemoveHeartFromCell(&grid, selectedPos);
                }
                MovePlayerTo(&player, &grid, selectedPos);
                
            }

            if (IsKeyReleased(KEY_W)) {
                //printf("INPUT: Key W Released\n");
            }

            //S -> DOWN
            if (IsKeyPressed(KEY_S)) {
                Vector2int selectedPos = { player.coordinate.x, player.coordinate.y + 1 };
                Cell* selectedCell = GetCellAtPosition(&grid, selectedPos);
                if (selectedCell && GetCellAtPosition(&grid, selectedPos)->hasHeartPickup) {
                    HealPlayer(&player, 1, PLAYER_MAX_HEALTH);
                    PlaySound(heartPickupSFX);
                    RemoveHeartFromCell(&grid, selectedPos);
                }
                MovePlayerTo(&player, &grid, selectedPos);
            }

            if (IsKeyReleased(KEY_S)) {
                //printf("INPUT: Key S Released\n");
            }

            //D -> RIGHT
            if (IsKeyPressed(KEY_D)) {
                Vector2int selectedPos = { player.coordinate.x + 1, player.coordinate.y };
                Cell* selectedCell = GetCellAtPosition(&grid, selectedPos);
                if (selectedCell && GetCellAtPosition(&grid, selectedPos)->hasHeartPickup) {
                    HealPlayer(&player, 1, PLAYER_MAX_HEALTH);
                    PlaySound(heartPickupSFX);
                    RemoveHeartFromCell(&grid, selectedPos);
                }
                MovePlayerTo(&player, &grid, selectedPos);
            }

            if (IsKeyReleased(KEY_D)) {
                //printf("INPUT: Key D Released\n");
            }

            //A -> LEFT
            if (IsKeyPressed(KEY_A)) {
                //printf("INPUT: Key W Pressed\n");
                Vector2int selectedPos = { player.coordinate.x - 1, player.coordinate.y };
                Cell* selectedCell = GetCellAtPosition(&grid, selectedPos);
                if (selectedCell && GetCellAtPosition(&grid, selectedPos)->hasHeartPickup) {
                    HealPlayer(&player, 1, PLAYER_MAX_HEALTH);
                    PlaySound(heartPickupSFX);
                    RemoveHeartFromCell(&grid, selectedPos);
                }
                MovePlayerTo(&player, &grid, selectedPos);
            }

            if (IsKeyReleased(KEY_A)) {
                //printf("INPUT: Key A Released\n");
            }

            //if (IsKeyPressed(KEY_ZERO)) {
            //    selectedHexType = HEX_EMPTY;
            //    selectedHexSprite = (Texture2D){ 0 };
            //    printf("selected hex type: EMPTY\n");
            //}

            //if (IsKeyPressed(KEY_ONE)) {
            //    selectedHexType = HEX_HARM;
            //    selectedHexSprite = harmHexInactiveSprite;
            //    printf("selected hex type: HARM\n");
            //}

            //if (IsKeyPressed(KEY_TWO)) {
            //    selectedHexType = HEX_SPREAD;
            //    selectedHexSprite = spreadHexInactiveSprite;
            //    printf("selected hex type: SPREAD\n");
            //}

            //if the play is dead
            if (player.health <= 0) {
                gameState = GAMESTATE_DEAD;
            }
            
            break;

        case GAMESTATE_DEAD:
            //display the game over screen
            DrawRectangle(0, 0, screenWidth, screenHeight, DARKPURPLE);

            DrawText("GAME OVER", 50, 100, 100, RED);

            DrawText(TextFormat("You survived %i rounds", gameRound), 50, 500, 40, BLACK);
            DrawText("press r to restart", 50, 600, 40, BLACK);

            if (IsKeyPressed(KEY_R)) {
                gameState = GAMESTATE_INGAME;
                player.health = PLAYER_MAX_HEALTH;
                gameRound = 1;
                StartNewRound();
            }
            break;
        }


        EndTextureMode();

        // Render to screen (main framebuffer)
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Draw render texture to screen, scaled if required
        DrawTexturePro(target.texture, (Rectangle) { 0, 0, (float)target.texture.width, -(float)target.texture.height },
            (Rectangle) {
            0, 0, (float)target.texture.width, (float)target.texture.height
        }, (Vector2) { 0, 0 }, 0.0f, WHITE);

        // TODO: Draw everything that requires to be drawn at this point, maybe UI?

        EndDrawing();
        //----------------------------------------------------------------------------------  
}
    
