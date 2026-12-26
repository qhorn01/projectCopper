#include "raylib.h"
#include "raymath.h"
#include "gameStates/testCenter.h"
#include "gameStates/ironWall/barkerSquare/barkerSector.h"
#include "globalFunctions.h"

#define MAX(a, b) ((a)>(b)? (a) : (b)) // taken from letterbox Raylib example
#define MIN(a, b) ((a)<(b)? (a) : (b))

#if defined(PLATFORM_WEB)
    #include <emscripten/emscripten.h>
#endif

// Global Variables Definition (local to this module)
bool pause = false;
bool disableAttackHud = false;
bool disableInventoryHud = false;
bool disableSpeedStamina = false;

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

// instantiations for data types ex. enums and structs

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
        { .name = "Health Pack 1", .description = "Restores 1 health point", .statChange1 = 1, .quantity = 12, .inUse = false },
        { .name = "Item 2", .description = "Nothing", .quantity = 2, .inUse = false },
        { .name = "Item 3", .description = "Even more nothing", .quantity = 1, .inUse = false },
        { .name = "Item 4", .description = "Just testing", .quantity = 1, .inUse = false },
        { .name = "Item 5", .description = "poop", .quantity = 1, .inUse = false },
        { .name = "Item 6", .description = "testing", .quantity = 1, .inUse = false },
        { .name = "Item 7", .description = "Connor Zilisch was robbed of the 2025 Nascar Xfinity Championship", .quantity = 1, .inUse = false },
        { .name = "Item 8", .description = "I am so sorry you had to read these...", .quantity = 8, .inUse = false },
        { .name = "Item 9", .description = "End of list", .quantity = 1, .inUse = false }
    };

    Weapon weapons[4] = {
        { .name = "Unequipped", .damageAmount = 0, .rechargeSpeed = 1000, .radiusH = 0.0f, .radiusV = 0.0f, .circleRadius = 0.0f },
        { .name = "Dagger", .damageAmount = 2, .rechargeSpeed = 45, .radiusH = 11.0f, .radiusV = 12.0f, .circleRadius = 5.0f },
        { .name = "Whip", .damageAmount = 3, .rechargeSpeed = 30, .radiusH = 11.0f + 15.0f, .radiusV = 12.0f + 15.0f, .circleRadius = 4.0f },
        { .name = "Pistol", .damageAmount = 10, .rechargeSpeed = 10, .radiusH = 0.0f, .radiusV = 0.0f, .circleRadius = 5.0f }
    };

    Bullet bullet = {
        .position = {0},
        .velocity = {0},
        .maxDistance = {50, 50},
        .speed = 300.0f,
        .width = 1,
        .height = 1,
        .isActive = false
    };

    AttackEllipse playerAttack = {
        .radiusH = 11.0f, // horizontal radius of the ellipse that the circle will orbit around
        .radiusV = 12.0f, // vertical radius of the ellipse that the circle will orbit around
        .offset = { 8.0f, 8.0f },

        .isCharging = false,
        .showDebug = true,
        .animTimer = 0.0,

        .rechargeAmount = 32,
        
        .circleCenter = { 0.0f, 0.0f },
        .circleRadius = 5.0f, // the circle that orbits the ellipse and is the actual hitbox for the attack
        .isAttacking = false,
        .attackIndex = 1 // default to the "Hands" weapon
    };

    // player
    Sprite player = {
        .position = { 16.0f, 182.0f },
        .width = 16.0f,
        .height = 16.0f,
        .spriteIndex = { 0.0f, 0.0f },
        .health = 15,
        .healthMax = 20,

        .dirX = 0,
        .dirY = 0,
        .moveFrameCount = 4,
        .moveFrameCurrent = 1,
        .animTimerMax = 0.15f,

        .speed = 50.0f,
        .defaultSpeed = 50.0f,
        .sprintSpeed = 100.0f,
        .speedRecharge = 2.0f,
        .stamina = 10.0f,
        .maxStamina = 10.0f,

        .hitboxOffset = { 2.0f, 10.0f },
        .hitboxSize = { 12.0f, 6.0f }
    };

    // Textures
    static Texture2D weaponIcons;

    // enums
    GameState currentState = BARKER_SECTOR;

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
        weaponIcons = LoadTexture("assets/sprites/weapons/weaponsIcons.png");
        if (currentState != previousState){
            switch(previousState){
                case MENU:
                    break;
                case TEST_CENTER:
                    unloadTestCenter();
                    break;
                case BARKER_SECTOR:
                    unloadBarkerSector();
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
                case BARKER_SECTOR:
                    initBarkerSector();
                    break;
                default:
                    break;
            }
            previousState = currentState;
        }

        // global game logic
        if (!disableSpeedStamina){
            player.speed = playerSpeed(&player); // determines if player is sprinting or not
        }
        if (!disableInventoryHud){
            updateInventoryMenu(&inventoryMenu, &player, inventoryItems);
        }
        if (!disableAttackHud){
            updateWeapon(weapons, &playerAttack, &bullet, virtualMouse, &player);
        }
        

        // switches through gamestate logic
        if (!inventoryMenu.isActive) {
            switch(currentState){
                case MENU:
                    break;
                case TEST_CENTER:
                    testCenterLogic(&currentState, &player, &playerAttack, weapons, virtualMouse, &bullet);
                    break;
                case BARKER_SECTOR:
                    barkerSectorUpdate(&player, &playerAttack, &bullet, weapons, virtualMouse);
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
                    testCenterRender(&player, &playerAttack, &bullet, virtualMouse);
                    break;
                case BARKER_SECTOR:
                    barkerSectorRender(&player, &playerAttack, &bullet, globalFont, virtualMouse);
                    break;
                default:
                    break;
            }

            // global rendering
            renderPlayerStats(&player, 0, 0, 50, 5, VERTICAL);
            if (!disableInventoryHud){
                renderInventoryMenu(&inventoryMenu, inventoryItems, "Inventory", globalFont, virtualMouse, WHITE, WHITE, GetColor(0x1f1f1fff));
            }
            if (!disableAttackHud){
                renderWeaponDisplay(weapons, &playerAttack, weaponIcons);
            }

            // misc debugging
                // DrawTextEx(globalFont, TextFormat("Health: %d", player.health), (Vector2){ 0, 126 }, 8.0f, 1.0f, BROWN);
                // DrawTextEx(globalFont, TextFormat("weapons index: %d %s", playerAttack.attackIndex, weapons[playerAttack.attackIndex].name), (Vector2){ 0, 126 }, 8.0f, 1.0f, WHITE);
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
    UnloadTexture(weaponIcons);

    switch(currentState){
        case MENU:
            break;
        case TEST_CENTER:
            unloadTestCenter();
            break;
        case BARKER_SECTOR:
            unloadBarkerSector();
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