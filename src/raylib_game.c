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

//#include "raylib.h"

#if defined(PLATFORM_WEB)
    #include <emscripten/emscripten.h>      // Emscripten library
#endif

#include <stdio.h>                          // Required for: printf()
#include <stdlib.h>                         // Required for: 
#include <string.h>                         // Required for:
#include "../out/build/x64-Debug/_deps/raylib-src/src/raylib.h"

#include "cell.h"

#include "player.h"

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


typedef enum Direction {
	DIR_NONE,
	DIR_UP,
	DIR_DOWN,
	DIR_LEFT,
	DIR_RIGHT
} Direction;

// TODO: Define your custom data types here

//----------------------------------------------------------------------------------
// Global Variables Definition (local to this module)
//----------------------------------------------------------------------------------
static const int screenWidth = 720;
static const int screenHeight = 720;

static RenderTexture2D target = { 0 };  // Render texture to render our game
static int frameCounter = 0;

static int gameTick = 1; //game tick counter updates every 3 seconds
static float elapsedTime = 0.0f; //elapsed time counter

#define CELL_SIZE 90 // pixel Size of each cell in the grid
#define GRID_COUNT 64 // Total number of cells in the grid
static Cell grid[GRID_COUNT] = { 0 };


// TODO: Define global variables here, recommended to make them static

Player player = { 0 }; // Global player variable

char playerSpriteFilePath[] = "resources/assets/sprites/witch_sprite.png"; // Path to the player sprite image file

static Direction playerWishDirection = DIR_NONE; // Player's desired movement direction


//----------------------------------------------------------------------------------
// Module Functions Declaration
//----------------------------------------------------------------------------------
static void UpdateDrawFrame(void);      // Update and Draw one frame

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
    
    // TODO: Load resources / Initialize variables at this point
    
    // Render texture to draw, enables screen scaling
    // NOTE: If screen is scaled, mouse input should be scaled proportionally
    target = LoadRenderTexture(screenWidth, screenHeight);
    SetTextureFilter(target.texture, TEXTURE_FILTER_BILINEAR);

#if defined(PLATFORM_WEB)
    emscripten_set_main_loop(UpdateDrawFrame, 60, 1);
#else
    SetTargetFPS(60);     // Set our game frames-per-second
    //--------------------------------------------------------------------------------------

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

    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}

//--------------------------------------------------------------------------------------------
// Module Functions Definition
//--------------------------------------------------------------------------------------------


static void Draw2DGridLines(int cellSize, Color colour){
    for (int x = 0; x <= screenWidth; x += cellSize)
    {
        DrawLine(x, 0, x, screenHeight, colour);
    }

    for (int y = 0; y <= screenHeight; y += cellSize)
    {
        DrawLine(0, y, screenWidth, y, colour);
    }
}

static void OnGameTick() {
    //play a tick sfx
    printf("game tick \n");

    //move the character in the wish position
    switch (playerWishDirection) {
    case DIR_UP:
        player.position.y -= CELL_SIZE;
        break;
    case DIR_DOWN:
        player.position.y += CELL_SIZE;
        break;
    case DIR_LEFT:
        player.position.x -= CELL_SIZE;
        break;
    case DIR_RIGHT:
        player.position.x += CELL_SIZE;
        break;
    default:
        // No movement
        break;
    }

}


// Update and draw frame
void UpdateDrawFrame(void)
{
    // Update
    //----------------------------------------------------------------------------------
    // TODO: Update variables / Implement example logic at this point
   
    frameCounter++;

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
			OnGameTick(); // Call the function to handle game tick events
		    
        }
        
        
        // TODO: Draw your game screen here

        //Draw the game grid
        Draw2DGridLines(CELL_SIZE, WHITE);

        //draw the player
		DrawPlayer(&player, CELL_SIZE);

        //draw the enemies

        //for each cell, if they have a hex draw it 



		//----------DETECT INPUTS------------------------------
        //detect left click is pressed
		if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            printf("INPUT: left clicked\n");
        }

        if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
			printf("INPUT: right click pressed\n");
		}

        //W -> UP
        if (IsKeyPressed(KEY_W)) {
            printf("INPUT: Key W Pressed\n");
			playerWishDirection = DIR_UP; 
        }

        if (IsKeyReleased(KEY_W)) {
            printf("INPUT: Key W Released\n");
            playerWishDirection = DIR_NONE;
        }

        //S -> DOWN
        if (IsKeyPressed(KEY_S)) {
            printf("INPUT: Key S Pressed\n");
            playerWishDirection = DIR_DOWN;
        }

        if (IsKeyReleased(KEY_S)) {
            printf("INPUT: Key S Released\n");
            playerWishDirection = DIR_NONE;
        }

        //D -> RIGHT
        if (IsKeyPressed(KEY_D)) {
			printf("INPUT: Key D Pressed\n");
            playerWishDirection = DIR_RIGHT;
        }

        if (IsKeyReleased(KEY_D)) {
            printf("INPUT: Key D Released\n");
            playerWishDirection = DIR_NONE;
        }
        
		//A -> LEFT
        if (IsKeyPressed(KEY_A)) {
            printf("INPUT: Key A Pressed\n");
            playerWishDirection = DIR_LEFT;
        }

        if (IsKeyReleased(KEY_A)) {
            printf("INPUT: Key A Released\n");
            playerWishDirection = DIR_NONE;
        }


        
    EndTextureMode();
    
    // Render to screen (main framebuffer)
    BeginDrawing();
        ClearBackground(RAYWHITE);
        
        // Draw render texture to screen, scaled if required
        DrawTexturePro(target.texture, (Rectangle){ 0, 0, (float)target.texture.width, -(float)target.texture.height }, 
            (Rectangle){ 0, 0, (float)target.texture.width, (float)target.texture.height }, (Vector2){ 0, 0 }, 0.0f, WHITE);

        // TODO: Draw everything that requires to be drawn at this point, maybe UI?

    EndDrawing();
    //----------------------------------------------------------------------------------  
}

