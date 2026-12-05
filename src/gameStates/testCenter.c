#include <math.h>
#include <stdint.h>
#include <stdlib.h>

#include "raylib.h"
#include "../globalFunctions.h"

static void *clayMemory = NULL;

// structs
Character player = {
    .position = { 16.0f, 182.0f },
    .width = 16.0f,
    .height = 16.0f,
    .spriteIndex = { 0.0f, 0.0f },
    .health = 10,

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

Character npc1 = {
    .position = { 16.0f, 160.0f },
    .width = 16.0f,
    .height = 16.0f,
    .spriteIndex = { 0.0f, 0.0f },
    .health = 10,

    .dirX = 0,
    .dirY = 0,
    .moveFrameCount = 4,
    .moveFrameCurrent = 1,
    .speed = 30.0f,
    .animTimerMax = 0.15f,

    .hitboxOffset = { 3.0f, 10.0f },
    .hitboxSize = { 10.0f, 6.0f },

    .name = "NPC 1"
};
// NPC 1 dialogue START
// At the top of testCenter.c:
const char *npc1FullText1 =
    "Hello, I am really happy to see you today!\n\n"
    "This is the test center level, only meant for the developers to tinker around in.\n\n"
    "I wish you the best with development. Goodbye!";

TextBox npc1TextBox = {
    // .textCount = sizeof(npc1Text) / sizeof(npc1Text[0]), // calculates the number of lines in the dialogue by dividing the total size of the array by the size of a single pointer which is 4 bytes on 32-bit systems and 8 bytes on 64-bit systems
    .i = 0,
    .isActive = false,
    .scrollWheel = { 0.0f, 0.0f },
    .boxHeight = 70,
    .boxWidth = 0
};
const char *npc1InputText[] = {
    "You too!",
    "Thanks!",
    "I appreciate the information",
    "lorem ipsum lorem ipsum lorem ipsum lorem ipsum lorem ipsum lorem ipsum lorem ipsum lorem ipsum lorem ipsum lorem ipsum "
};
InputBox npc1InputBox1 = {
    .i = 0,
    .textCount = sizeof(npc1InputText) / sizeof(npc1InputText[0]),
    .isActive = false,
    .scrollWheel = { 0.0f, 0.0f },
    .boxHeight = 70.0f,
    .boxWidth = 0.0f
};
const char *npc1FullText2a =
    "You selected option 1!";
const char *npc1FullText2b =
    "You selected option 2, 3, or 4!";
// NPC 1 dialogue END

Character npc2 = {
    .position = { 200.0f, 192.0f },
    .width = 16.0f,
    .height = 16.0f,
    .spriteIndex = { 0.0f, 0.0f },
    .health = 10,

    .dirX = -1,
    .dirY = 0,
    .moveFrameCount = 4,
    .moveFrameCurrent = 1,
    .speed = 30.0f,
    .animTimerMax = 0.15f,

    .hitboxOffset = { 3.0f, 10.0f },
    .hitboxSize = { 10.0f, 6.0f }
};

// List of all active characters in this level for character-to-character collision
Character *testCenterCharacters[] = { &player, &npc1, &npc2 }; // stores pointers to all characters in the level for collision detection
const int testCenterCharacterCount = sizeof(testCenterCharacters) / sizeof(testCenterCharacters[0]); // calculates the number of characters in the level by dividing the total size of the array by the size of a single pointer which is 4 bytes on 32-bit systems and 8 bytes on 64-bit systems

static Camera2D camera = { 0 };

// tile textures
static Texture2D testCenterTileset;
// sprite textures
static Texture2D testCenterSpriteSheet;
static Texture2D testCenterSpriteSheet2;
// Fonts
static Font mainFont;

void initTestCenter(void){
    testCenterTileset = LoadTexture("assets/tiles/testCenter/testTiles.png");
    testCenterSpriteSheet = LoadTexture("assets/tiles/testCenter/testCenterSpriteSheet.png");
    testCenterSpriteSheet2 = LoadTexture("assets/tiles/testCenter/testCenterSpriteSheet2.png");

    mainFont = LoadFont("../assets/PressStart2P-Regular.ttf");

    uint64_t clayMemorySize = Clay_MinMemorySize();
    clayMemory = malloc(clayMemorySize);
    Clay_Arena clayArena = Clay_CreateArenaWithCapacityAndMemory(clayMemorySize, clayMemory);

    Clay_Initialize(clayArena, (Clay_Dimensions){ 256, 144 }, (Clay_ErrorHandler){ 0 });
    initClayForFont(&mainFont);
}

void unloadTestCenter(void){
    UnloadTexture(testCenterTileset);
    UnloadTexture(testCenterSpriteSheet);
    UnloadTexture(testCenterSpriteSheet2);
    UnloadFont(mainFont);

    free(clayMemory);
}

#define MAP_WIDTH  32
#define MAP_HEIGHT 36

int testCenterTileMap[MAP_WIDTH * MAP_HEIGHT] = {
    12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 13, 13, 13, 13, 12, 12, 12, 12, 12, 12, 13, 12, 13, 12, 12, 13, 13, 12, 12, 12, 12, 12,
    12,  2,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  2, 12,
    12,  5,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  4, 12,
    12,  5,  0,  0,  0,  0,  0,  0,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  0,  0,  0,  0,  0,  4, 12,
    12,  5,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  4, 13,
    13,  5,  0,  0,  0, 11,  6,  6,  6,  6,  6,  6,  6,  6, 10,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  4, 13,
    12,  5,  0,  0,  0,  4, 15, 14, 14, 15, 15, 14, 14, 14,  5,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  4, 13,
    12,  5,  0,  0,  0,  4, 14, 12, 12, 14, 14, 13, 12, 15,  5,  0, 11,  6,  6,  6,  6,  6,  6,  6,  6, 10,  0,  0,  0,  0,  4, 13,
    13,  5,  0,  0,  0,  4, 14, 14, 15, 14, 15, 15, 14, 14,  5,  0,  4, 15, 14, 14, 15, 15, 14, 14, 14,  5,  0,  0,  0,  0,  4, 12,
    13,  5,  0,  0,  0,  8,  7,  7,  7,  7,  7,  7,  7,  7,  9,  0,  4, 14, 13, 12, 14, 14, 13, 12, 15,  5,  0,  0,  0,  0,  4, 13,
    13,  5,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  4, 14, 14, 15, 14, 15, 15, 14, 14,  5,  0,  0,  0,  0,  4, 12,
    12,  5,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  8,  7,  7,  7,  7,  7,  7,  7,  7,  9,  0,  0,  0,  0,  4, 13,
    12,  5,  0,  0,  0,  3,  2,  3,  2,  3,  3,  3,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  4, 12,
    12,  5,  0,  0,  0,  3,  3,  3,  2,  2,  3,  3,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  4, 12,
    12,  5,  0,  0,  0,  3,  2,  3,  3,  3,  3,  2,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  4, 12,
    12,  5,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  4, 13,
    12,  2,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  2, 12,
    12, 12, 12, 12, 12, 12, 12, 12, 13, 13, 13, 13, 12, 12, 14, 14, 15, 15, 13, 12, 13, 12, 12, 13, 13, 12, 12, 12, 12, 12, 12, 12,
    12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 13, 13, 13, 13, 15, 15, 14, 15, 12, 12, 13, 12, 13, 12, 12, 13, 13, 12, 12, 12, 12, 12,
    12,  2,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  2, 12,
    12,  5,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  4, 12,
    12,  5,  0,  0,  0,  0,  0,  0,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  0,  0,  0,  0,  0,  4, 12,
    12,  5,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  4, 13,
    13,  5,  0,  0,  0, 11,  6,  6,  6,  6,  6,  6,  6,  6, 10,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  4, 13,
    12,  5,  0,  0,  0,  4, 15, 14, 14, 15, 15, 14, 14, 14,  5,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  4, 13,
    12,  5,  0,  0,  0,  4, 14, 12, 12, 14, 14, 13, 12, 15,  5,  0, 11,  6,  6,  6,  6,  6,  6,  6,  6, 10,  0,  0,  0,  0,  4, 13,
    13,  5,  0,  0,  0,  4, 14, 14, 15, 14, 15, 15, 14, 14,  5,  0,  4, 15, 14, 14, 15, 15, 14, 14, 14,  5,  0,  0,  0,  0,  4, 12,
    13,  5,  0,  0,  0,  8,  7,  7,  7,  7,  7,  7,  7,  7,  9,  0,  4, 14, 13, 12, 14, 14, 13, 12, 15,  5,  0,  0,  0,  0,  4, 13,
    13,  5,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  4, 14, 14, 15, 14, 15, 15, 14, 14,  5,  0,  0,  0,  0,  4, 12,
    12,  5,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  8,  7,  7,  7,  7,  7,  7,  7,  7,  9,  0,  0,  0,  0,  4, 13,
    12,  5,  0,  0,  0,  3,  2,  3,  2,  3,  3,  3,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  4, 12,
    12,  5,  0,  0,  0,  3,  3,  3,  2,  2,  3,  3,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  4, 12,
    12,  5,  0,  0,  0,  3,  2,  3,  3,  3,  3,  2,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  0,  0,  0,  0,  0,  0,  0,  0,  4, 12,
    12,  5,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  4, 13,
    12,  2,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  2, 12,
    12, 12, 12, 12, 12, 12, 12, 12, 13, 13, 13, 13, 12, 12, 12, 12, 12, 12, 13, 12, 13, 12, 12, 13, 13, 12, 12, 12, 12, 12, 12, 12
};

// Solid tile IDs specific to this map
const int testCenterSolidTiles[] = { 12, 13 };
const int testCenterSolidCount = sizeof(testCenterSolidTiles) / sizeof(testCenterSolidTiles[0]);

void testCenterLogic(GameState *currentState, Vector2 mouse){ 
    if (!npc1TextBox.isActive && !npc1InputBox1.isActive) {
        movePlayer(&player, testCenterTileMap, MAP_HEIGHT, MAP_WIDTH, 8.0f, 8.0f, testCenterSolidTiles, testCenterSolidCount, testCenterCharacters, testCenterCharacterCount);

        Vector2 worldMouse = GetScreenToWorld2D(mouse, camera);
        updateAttackEllipse(&playerAttack, &player, worldMouse);

        // START of player attack collision detection with NPC 1
        if (CheckCollisionRecs((Rectangle){ playerAttack.circleCenter.x - playerAttack.circleRadius, 
            playerAttack.circleCenter.y - playerAttack.circleRadius, playerAttack.circleRadius * 2, playerAttack.circleRadius * 2 },
            (Rectangle){ npc1.position.x, npc1.position.y, npc1.width, npc1.height })) {
            if (playerAttack.isAttacking) {
                npc1.health -= 1;
                playerAttack.isAttacking = false; // Reset attack state after hitting
            }
        }
        // END of player attack collision detection with NPC 1

    } else {
        player.dirX = 0;
        player.dirY = 0;
        player.spriteIndex.y = 0.0f; // Idle standing frame
    }

    updateCamera(&camera, &player, 256, 144, MAP_WIDTH, MAP_HEIGHT, 8.0f, 8.0f);

    // START NPC 2 patrol logic: flip direction only when hitting either boundary
    if (npc2.position.x <= 150.0f) npc2.dirX = 1;
    if (npc2.position.x >= 200.0f) npc2.dirX = -1;
    moveCharacter(&npc2, testCenterTileMap, MAP_HEIGHT, MAP_WIDTH, 8.0f, 8.0f, testCenterSolidTiles, testCenterSolidCount, testCenterCharacters, testCenterCharacterCount);
    // END NPC 2 patrol logic: flip direction only when hitting either boundary


    // START OF TEXT BOX AND INPUT BOX TB0001-----------------------------------------------------------------\/
    // Logic for opening npc1 text box when player is in range and presses E
    if (npc1.health > 0 && npc1TextBox.i <= 0) { // only allow interaction if npc1 is alive and text box hasn't been read
        if (CheckCollisionRecs((Rectangle){ player.position.x, player.position.y, player.width, player.height },
            (Rectangle){ npc1.position.x, npc1.position.y, npc1.width - 4, npc1.height - 4 })) {
            // Conditional logic for text box and input box
            // since the first order of the text box is to press E to activate it, 
            // we need to put that at the bottom of the conditional then the second
            // step middle, then final step top because we use the E key for all of the selections
            if (npc1InputBox1.isActive) { // step 3: player presses E to advance the input box
                if (updateInputBox(&npc1InputBox1)) {
                    npc1TextBox.isActive = false;
                    if (npc1InputBox1.i == 0) {
                        npc1TextBox.i = 1;
                    } else if (npc1InputBox1.i == 1){
                        npc1TextBox.i = 2;
                    }
                }
            } else if (npc1TextBox.isActive) { // step 2: player presses E to advance the text box
                if (updateTextBox(&npc1TextBox, &npc1)) {
                    npc1InputBox1.isActive = true;
                    npc1InputBox1.i = 0;
                }
            } else if (IsKeyPressed(KEY_E)) { // step 1: player presses E to activate the text box
                npc1TextBox.isActive = true;
            }
        }
    }
    if (npc1.health > 0 && npc1TextBox.i == 1 && npc1InputBox1.i == 0) { // only allow interaction if npc1 is alive and text box hasn't been read
        if (CheckCollisionRecs((Rectangle){ player.position.x, player.position.y, player.width, player.height },
            (Rectangle){ npc1.position.x, npc1.position.y, npc1.width - 4, npc1.height - 4 })) {
            // Conditional logic for text box and input box
            // since the first order of the text box is to press E to activate it, 
            // we need to put that at the bottom of the conditional then the second
            // step middle, then final step top because we use the E key for all of the selections
            if (npc1TextBox.isActive) { // step 2: player presses E to quit the text box
                if (updateTextBox(&npc1TextBox, &npc1)) {
                    npc1TextBox.isActive = false;
                }
            } else if (IsKeyPressed(KEY_E) || IsKeyPressed(KEY_SPACE)) { // step 1: player presses E to activate the text box
                npc1TextBox.isActive = true;
            }
        }
    }
    if (npc1.health > 0 && npc1TextBox.i == 2 && npc1InputBox1.i == 1) { // only allow interaction if npc1 is alive and text box hasn't been read
        if (CheckCollisionRecs((Rectangle){ player.position.x, player.position.y, player.width, player.height },
            (Rectangle){ npc1.position.x, npc1.position.y, npc1.width - 4, npc1.height - 4 })) {
            // Conditional logic for text box and input box
            // since the first order of the text box is to press E to activate it, 
            // we need to put that at the bottom of the conditional then the second
            // step middle, then final step top because we use the E key for all of the selections
            if (npc1TextBox.isActive) { // step 2: player presses E to quit the text box
                if (updateTextBox(&npc1TextBox, &npc1)) {
                    npc1TextBox.isActive = false;
                }
            } else if (IsKeyPressed(KEY_E)/* || IsKeyPressed(KEY_SPACE) */) { // step 1: player presses E to activate the text box
                npc1TextBox.isActive = true;
            }
        }
    }
    // END OF TEXT BOX AND INPUT BOX TB0001
}

void testCenterRender(Vector2 mouse){
    BeginMode2D(camera);
        renderTileMap(testCenterTileMap, MAP_HEIGHT, MAP_WIDTH, 8.0f, 8.0f, testCenterTileset);
        // render characters in order of their Y position to create a layering effect
        if (npc1.health > 0) renderCharacter(&npc1, testCenterSpriteSheet2);
        if (npc2.health > 0) renderCharacter(&npc2, testCenterSpriteSheet2);
        
        // START Player
        renderCharacter(&player, testCenterSpriteSheet);
        renderAttackEllipse(&player, &playerAttack);
        // END Player

        // START determines layering of characters based on their Y position and whether they are colliding with each other        
        // Y-sort so whichever character is lower on screen renders in fronts
        renderCharacterOrder(&npc1, &player, testCenterSpriteSheet2, testCenterSpriteSheet,
                            (Vector2){ 0.0f, 0.0f }, (Vector2){ 0, 0 }, (Vector2){ 0.0f, 0.0f }, (Vector2){ 0, 0 });
        if (npc1.health > 0) DrawRectangleLines(npc1.position.x, npc1.position.y, npc1.width, npc1.height, GetColor(0xff0000ff)); // Draw attack hitbox for debugging
        renderCharacterOrder(&npc2, &player, testCenterSpriteSheet2, testCenterSpriteSheet,
                            (Vector2){ 0.0f, 0.0f }, (Vector2){ 0, 0 }, (Vector2){ 0.0f, 0.0f }, (Vector2){ 0, 0 });
        // END determining character layering order

        
    EndMode2D();

    // Display player position for debugging
    DrawTextEx(mainFont, TextFormat("%d %d", (int)player.position.x, (int)player.position.y), (Vector2){ 0, 0 }, 16.0f, 1.0f, GetColor(0xe000c0ff));
    
    // START OF TEXT BOX AND INPUT BOX TB0001-----------------------------------------------------------------\/
    // Logic for openting npc1 text box when player is in range and presses E
    if (CheckCollisionRecs((Rectangle){ player.position.x, player.position.y, player.width, player.height },
        (Rectangle){ npc1.position.x, npc1.position.y, npc1.width-4, npc1.height-4 })) {
    
        DrawTextEx(mainFont, TextFormat("NPC detected"), (Vector2){ 0, 18 }, 12.0f, 1.0f, GetColor(0xe000c0ff));
    }

    if (npc1TextBox.i <= 0) {
        renderTextBox(&npc1TextBox, &npc1, npc1FullText1, mainFont, mouse, GetColor(0xffffffff), GetColor(0xffffffff), GetColor(0x1f1f1fff));
        renderInputBox(&npc1InputBox1, npc1InputText, mainFont, mouse, GetColor(0x40f7aeff), GetColor(0xffffffff), GetColor(0x1f1f1fff));
    }
    if (npc1TextBox.i == 1) {
        renderTextBox(&npc1TextBox, &npc1, npc1FullText2a, mainFont, mouse, GetColor(0xffffffff), GetColor(0xffffffff), GetColor(0x1f1f1fff));
    }
    if (npc1TextBox.i >= 2) {
        renderTextBox(&npc1TextBox, &npc1, npc1FullText2b, mainFont, mouse, GetColor(0xffffffff), GetColor(0xffffffff), GetColor(0x1f1f1fff));
    }
    // END OF TEXT BOX AND INPUT BOX TB0001
    
    if (CheckCollisionRecs((Rectangle){ player.position.x, player.position.y, player.width, player.height }, 
        (Rectangle){ npc2.position.x, npc2.position.y, npc2.width-4, npc2.height-4 })) {
        
        DrawTextEx(mainFont, TextFormat("NPC detected"), (Vector2){ 0, 18 }, 12.0f, 1.0f, GetColor(0xe000c0ff));
    }
}