#include "raylib.h"
#include "raymath.h"
#include "gameStates/testCenter.h"
#include "globalFunctions.h"

#define MAX(a, b) ((a)>(b)? (a) : (b)) // taken from letterbox Raylib example
#define MIN(a, b) ((a)<(b)? (a) : (b))

#if defined(PLATFORM_WEB)
    #include <emscripten/emscripten.h>
#endif

// Global Variables Definition (local to this module)

// Module Functions Declaration

//----------------------------------------------------------------------------------
// Program main entry point
//----------------------------------------------------------------------------------
int main()
{
    // Initialization for the game window size not the game screen size, the game screen size is defined later in the code
    const int screenWidth = 1280;
    const int screenHeight = 720;

    // Enable config flags for resizable window and vertical synchro
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(screenWidth, screenHeight, "Project Copper");
    SetWindowMinSize(256, 144);

    // determines the true resolution of the game, this is what the game will be rendered at, and then scaled up to the window size
    int gameScreenWidth = 256;
    int gameScreenHeight = 144;

    // Render texture initialization, used to hold the rendering result so we can easily resize it
    RenderTexture2D target = LoadRenderTexture(gameScreenWidth, gameScreenHeight);
    SetTextureFilter(target.texture, TEXTURE_FILTER_POINT);  // Texture scale filter to use

    // Clay initialization
    Font globalFont = LoadFont("../resources/PressStart2P-Regular.ttf");

    uint64_t clayMemorySize = Clay_MinMemorySize();
    void *clayMemory = malloc(clayMemorySize);
    Clay_Arena clayArena = Clay_CreateArenaWithCapacityAndMemory(clayMemorySize, clayMemory);
    Clay_Initialize(clayArena, (Clay_Dimensions){ 256, 144 }, (Clay_ErrorHandler){ 0 });
    initClayForFont(&globalFont);

    // global structs
    
    // Inventory stuff
    InventoryMenu inventoryMenu = {
        .isActive = false,

        .section = LEFT,
        .pageIndex = 0,
        .pageIndexLength = 2,
        .itemsPerPage = 3,
        .itemsIndex = 0,
        .itemsPage1Index = 0,
        .itemsPage2Index = 0,

        .optionsIndex = 0,

        .item1Color = GRAY,
        .item2Color = GRAY,
        .item3Color = GRAY,

        .option1Color = GRAY,
        .option2Color = GRAY,
        .option3Color = GRAY
    };

    InventoryItem inventoryItems[9] = {
        { .name = "Health Pack 1", .description = "Lorem ipsum dolor sit amet, consectetur adipiscing elit Lorem ipsum dolor sit amet, consectetur adipiscing elit Lorem ipsum dolor sit amet, consectetur adipiscing elit ", .quantity = 3, .inUse = false },
        { .name = "Health Pack 2", .description = "Restores 2 health points", .quantity = 2, .inUse = false },
        { .name = "Health Pack 3", .description = "Restores 3 health points", .quantity = 1, .inUse = false },
        { .name = "Health Pack 4", .description = "Restores 4 health points", .quantity = 1, .inUse = false },
        { .name = "Health Pack 5", .description = "Restores 5 health points", .quantity = 1, .inUse = false },
        { .name = "Health Pack 6", .description = "Restores 6 health points", .quantity = 1, .inUse = false },
        { .name = "Health Pack 7", .description = "Restores 7 health points", .quantity = 1, .inUse = false },
        { .name = "Health Pack 8", .description = "Restores 8 health points", .quantity = 8, .inUse = false },
        { .name = "Health Pack 9", .description = "Restores 9 health points", .quantity = 1, .inUse = false }
    };

    // player
    Character player = {
        .position = { 16.0f, 182.0f },
        .width = 16.0f,
        .height = 16.0f,
        .spriteIndex = { 0.0f, 0.0f },
        .health = 1,

        .dirX = 0,
        .dirY = 0,
        .moveFrameCount = 4,
        .moveFrameCurrent = 1,
        .speed = 50.0f,
        .animTimerMax = 0.15f,

        .hitboxOffset = { 3.0f, 10.0f },
        .hitboxSize = { 10.0f, 6.0f }
    };
    AttackEllipse playerAttack = {
        .radiusH = 11.0f,
        .radiusV = 12.0f,
        .offset = { 8.0f, 8.0f },
        .showDebug = true,
        .circleCenter = { 0.0f, 0.0f },
        .circleRadius = 5.0f,
        .isAttacking = false
    };

    // instantiations for data types ex. enums and structs
    GameState currentState = TEST_CENTER;

    int previousState = -1; // used to check if the gamestate has changed, if it has then it will unload the previous gamestate's textures and load the new one

#if defined(PLATFORM_WEB)
    emscripten_set_main_loop(UpdateDrawFrame, 60, 1);
#else
    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Update
        float scale = MIN((float)GetScreenWidth()/gameScreenWidth, (float)GetScreenHeight()/gameScreenHeight); // Compute required framebuffer scaling

        // Update virtual mouse (clamped mouse value behind game screen)
        Vector2 mouse = GetMousePosition();
        Vector2 virtualMouse = { 0 };
        virtualMouse.x = (mouse.x - (GetScreenWidth() - (gameScreenWidth*scale))*0.5f)/scale;
        virtualMouse.y = (mouse.y - (GetScreenHeight() - (gameScreenHeight*scale))*0.5f)/scale;
        virtualMouse = Vector2Clamp(virtualMouse, (Vector2){ 0, 0 }, (Vector2){ (float)gameScreenWidth, (float)gameScreenHeight });
        
        // switches through gamestate textures during runtime
        if (currentState != previousState){
            switch(previousState){
                case MENU:
                    break;
                case TEST_CENTER:
                    unloadTestCenter();
                    break;
                default:
                    break;
            }
            switch(currentState){
                case MENU:
                    break;
                case TEST_CENTER:
                    initTestCenter();
                    break;
                default:
                    break;
            }
            previousState = currentState;
        }
        // switches through gamestate logic
        updateInventoryMenu(&inventoryMenu, inventoryItems);
        
        if (!inventoryMenu.isActive) {
            switch(currentState){
                case MENU:
                    break;
                case TEST_CENTER:
                    testCenterLogic(&currentState, &player, &playerAttack, virtualMouse);
                    break;
                default:
                    break;
            }
        }

        // Draw everything in the render texture, note this will not be rendered on screen, yet
        BeginTextureMode(target);
            ClearBackground(BLACK); // Clear the render texture buffer before drawing

            // switches through gamestate rendering
            switch(currentState){
                case MENU:
                    break;
                case TEST_CENTER:
                    testCenterRender(&player, &playerAttack, virtualMouse);
                    break;
                default:
                    break;
            }
            renderInventoryMenu(&inventoryMenu, inventoryItems, "Inventory", globalFont, virtualMouse, WHITE, WHITE, GetColor(0x1f1f1fff));
            
            // misc debugging
            // DrawTextEx(globalFont, TextFormat("options index: %d", inventoryMenu.optionsIndex), (Vector2){ 0, 126 }, 8.0f, 1.0f, WHITE);
        
        EndTextureMode();

        // Draw
        BeginDrawing();
            ClearBackground(BLACK); // Clear screen background

            DrawTexturePro(target.texture, (Rectangle){ 0.0f, 0.0f, (float)target.texture.width, (float)-target.texture.height },
                (Rectangle){ (GetScreenWidth() - ((float)gameScreenWidth*scale))*0.5f, (GetScreenHeight() - ((float)gameScreenHeight*scale))*0.5f,
                (float)gameScreenWidth*scale, (float)gameScreenHeight*scale }, (Vector2){ 0, 0 }, 0.0f, WHITE);
        EndDrawing();
    }
#endif

    // De-Initialization
    //--------------------------------------------------------------------------------------
    // unloads the current gamestate's textures before closing the program
    switch(currentState){
        case MENU:
            break;
        case TEST_CENTER:
            unloadTestCenter();
            break;
        default:
            break;
    }
    // unloads global textures
    UnloadFont(globalFont);
    free(clayMemory);

    UnloadRenderTexture(target);    // Unload render texture
    CloseWindow();                  // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}