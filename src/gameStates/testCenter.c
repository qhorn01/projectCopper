#include <math.h>
#include <stdint.h>
#include <stdlib.h>

#include "raylib.h"
#include "../globalFunctions.h"


Sprite npc1 = {
    .position = { 16.0f, 160.0f },
    .width = 16.0f,
    .height = 16.0f,
    .spriteIndex = { 0.0f, 0.0f },
    .health = 20,
    .healthMax = 20,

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
DialogueGraph npc1Dialogue = { 0 };

TextBox npc1TextBox = {
    // .textCount = sizeof(npc1Text) / sizeof(npc1Text[0]), // calculates the number of lines in the dialogue by dividing the total size of the array by the size of a single pointer which is 4 bytes on 32-bit systems and 8 bytes on 64-bit systems
    .i = 0,
    .isActive = false,
    .scrollWheel = { 0.0f, 0.0f },
    .fontSize = 8,
    .boxHeight = 60,
    .boxWidth = 0
};
InputBox npc1InputBox1 = {
    .i = 0,
    .isActive = false,
    .scrollWheel = { 0.0f, 0.0f },
    .fontSize = 8,
    .boxHeight = 40.0f,
    .boxWidth = 0.0f
};
// NPC 1 dialogue END

Sprite npc2 = {
    .position = { 200.0f, 192.0f },
    .width = 16.0f,
    .height = 16.0f,
    .spriteIndex = { 0.0f, 0.0f },
    .health = 10,
    .healthMax = 10,

    .dirX = -1,
    .dirY = 0,
    .moveFrameCount = 4,
    .moveFrameCurrent = 1,
    .speed = 30.0f,
    .animTimerMax = 0.15f,

    .hitboxOffset = { 3.0f, 10.0f },
    .hitboxSize = { 10.0f, 6.0f },

    .name = "NPC 2"
};

static Camera2D camera = { 0 };

// tile textures
static Texture2D testCenterTileset;
// sprite textures
static Texture2D testCenterSpriteSheet;
static Texture2D testCenterSpriteSheet2;

Font mainFont;

void initTestCenter(void){
    testCenterTileset = LoadTexture("assets/tiles/testCenter/testTiles.png");
    testCenterSpriteSheet = LoadTexture("assets/tiles/testCenter/testCenterSpriteSheet.png");
    testCenterSpriteSheet2 = LoadTexture("assets/tiles/testCenter/testCenterSpriteSheet2.png");
    mainFont = LoadFont("../resources/PressStart2P-Regular.ttf");

    if (!loadDialogueJSON(&npc1Dialogue, "assets/dialogue/npc1.json")) {
        TraceLog(LOG_ERROR, "Failed to load assets/dialogue/npc1.json");
    }
}

void unloadTestCenter(void){
    UnloadTexture(testCenterTileset);
    UnloadTexture(testCenterSpriteSheet);
    UnloadTexture(testCenterSpriteSheet2);

    UnloadFont(mainFont);

    unloadDialogueJSON(&npc1Dialogue);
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

void testCenterLogic(GameState *currentState, Sprite *player, AttackEllipse *playerAttack, Weapon weapons[], Vector2 mouse){ 
    Sprite *testCenterSprites[] = { player, &npc1, &npc2 };
    const int testCenterSpriteCount = sizeof(testCenterSprites) / sizeof(testCenterSprites[0]);

    if (!npc1TextBox.isActive && !npc1InputBox1.isActive) {
        movePlayer(player, testCenterTileMap, MAP_HEIGHT, MAP_WIDTH, 8.0f, 8.0f, testCenterSolidTiles, testCenterSolidCount, testCenterSprites, testCenterSpriteCount);
        updateCamera(&camera, player, 256, 144, MAP_WIDTH, MAP_HEIGHT, 8.0f, 8.0f);

        Vector2 worldMouse = GetScreenToWorld2D(mouse, camera);
        updateAttackEllipse(playerAttack, player, worldMouse);

        // START of player attack collision detection with NPC 1
        attackSprite(playerAttack, &npc1, weapons);
        attackSprite(playerAttack, &npc2, weapons);
        /*
        if (CheckCollisionRecs((Rectangle){ playerAttack->circleCenter.x - playerAttack->circleRadius, 
            playerAttack->circleCenter.y - playerAttack->circleRadius, playerAttack->circleRadius * 2, playerAttack->circleRadius * 2 },
            (Rectangle){ npc1.position.x, npc1.position.y, npc1.width, npc1.height })) {
            
            if (playerAttack->isAttacking && playerAttack->attackIndex != 0 && npc1.health > 0) {
                npc1.health -= weapons[playerAttack->attackIndex].damageAmount;
                // playerAttack->isAttacking = false; // Reset attack state after hitting
                
                if (npc1.health < 0) npc1.health = 0;
            }
        }
        */
        // END of player attack collision detection with NPC 1

    } else {
        player->dirX = 0;
        player->dirY = 0;
        player->spriteIndex.y = 0.0f; // Idle standing frame
    }


    // START NPC 2 patrol logic: flip direction only when hitting either boundary
    if (npc2.position.x <= 150.0f) npc2.dirX = 1;
    if (npc2.position.x >= 200.0f) npc2.dirX = -1;
    moveSprite(&npc2, testCenterTileMap, MAP_HEIGHT, MAP_WIDTH, 8.0f, 8.0f, testCenterSolidTiles, testCenterSolidCount, testCenterSprites, testCenterSpriteCount);
    // END NPC 2 patrol logic: flip direction only when hitting either boundary


    // START OF TEXT BOX AND INPUT BOX TB0001-----------------------------------------------------------------\/
    // Logic for opening npc1 text box when player is in range and presses E
    updateDialogue(&npc1Dialogue, &npc1TextBox, &npc1InputBox1, player, &npc1);
    // END OF TEXT BOX AND INPUT BOX TB0001
}

void testCenterRender(Sprite *player, AttackEllipse *playerAttack, Vector2 mouse){
    BeginMode2D(camera);
        renderTileMap(testCenterTileMap, MAP_HEIGHT, MAP_WIDTH, 8.0f, 8.0f, testCenterTileset);
        // render sprites in order of their Y position to create a layering effect
        renderSprite(&npc1, testCenterSpriteSheet2);
        renderSpriteHealth(playerAttack, &npc1, 0, -6, 16, 4);

        renderSprite(&npc2, testCenterSpriteSheet2);
        renderSpriteHealth(playerAttack, &npc2, 0, -6, 16, 4);
    
        // START Player
        renderSprite(player, testCenterSpriteSheet);
        renderAttackEllipse(player, playerAttack);
        // END Player

        // START determines layering of sprites based on their Y position and whether they are colliding with each other
        // Y-sort so whichever sprite is lower on screen renders in fronts
        renderSpriteOrder(&npc1, player, testCenterSpriteSheet2, testCenterSpriteSheet,
                            (Vector2){ 0.0f, 0.0f }, (Vector2){ 0, 0 }, (Vector2){ 0.0f, 0.0f }, (Vector2){ 0, 0 });
        renderSpriteOrder(&npc2, player, testCenterSpriteSheet2, testCenterSpriteSheet,
                            (Vector2){ 0.0f, 0.0f }, (Vector2){ 0, 0 }, (Vector2){ 0.0f, 0.0f }, (Vector2){ 0, 0 });
        // END determining sprite layering order

        
    EndMode2D();

    
    // START OF TEXT BOX AND INPUT BOX TB0001-----------------------------------------------------------------\/
    // Logic for openting npc1 text box when player is in range and presses E
    renderDialogue(&npc1Dialogue, &npc1TextBox, &npc1InputBox1, &npc1, mainFont, mouse, GetColor(0xffffffff), GetColor(0x40f7aeff), GetColor(0xffffffff), GetColor(0x1f1f1fff));
    // END OF TEXT BOX AND INPUT BOX TB0001
    
    if (CheckCollisionRecs((Rectangle){ player->position.x, player->position.y, player->width, player->height }, 
        (Rectangle){ npc1.position.x, npc1.position.y, npc1.width-4, npc1.height-4 })) {
        
        DrawTextEx(mainFont, TextFormat("NPC detected"), (Vector2){ 0, 18 }, 12.0f, 1.0f, GetColor(0xe000c0ff));
    }
    if (CheckCollisionRecs((Rectangle){ player->position.x, player->position.y, player->width, player->height }, 
        (Rectangle){ npc2.position.x, npc2.position.y, npc2.width-4, npc2.height-4 })) {
        
        DrawTextEx(mainFont, TextFormat("NPC detected"), (Vector2){ 0, 18 }, 12.0f, 1.0f, GetColor(0xe000c0ff));
    }
    
    // DEBUGGING TEXT
    // Display player position for debugging
    DrawTextEx(mainFont, TextFormat("%d %d", (int)player->position.x, (int)player->position.y), (Vector2){ 0, 0 }, 16.0f, 1.0f, GetColor(0xe000c0ff));
    DrawTextEx(mainFont, TextFormat("%s Health: %d", npc1.name, npc1.health), (Vector2){ 120, 0 }, 8.0f, 1.0f, GetColor(0xe000c0ff));
    DrawTextEx(mainFont, TextFormat("%s Health: %d", npc2.name, npc2.health), (Vector2){ 120, 10 }, 8.0f, 1.0f, GetColor(0xe000c0ff));
}