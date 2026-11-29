#ifndef GLOBAL_FUNCTIONS_H
#define GLOBAL_FUNCTIONS_H

#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#include "raylib.h"

typedef enum { // defined in main.c
    MENU,
    TEST_CENTER // for debugging and testing only
} GameState; // changes different testCenter ex. main menu, rooms, levels, minigames, etc.

typedef struct {
    Vector2 position; // x and y position of Character
    Vector2 spriteIndex; // x, y index on sprite sheet
    int width; // width of Character
    int height; // height of Character
    int health; // health of Character
    
    int dirX; // direction of Character's movement in x-axis (-1, 0, 1)
    int dirY; // direction of Character's movement in y-axis (-1, 0, 1)
    int moveFrameCount; // number of frames for Character's movement animation
    int moveFrameCurrent; // current frame of Character's movement animation
    float speed; // speed of Character
    float animTimerMax; // maximum time for animation frame

    // Custom collision hitbox relative to sprite top-left
    Vector2 hitboxOffset; // x = 3.0f, y = 10.0f
    Vector2 hitboxSize;   // x = 10.0f (width), y = 6.0f (height)
} Character; // item that can be dragged across the screen with the mouse and dropped at a specific location on the screen

typedef struct {
    int i; // index of the dialogue line currently being displayed
    const int textCount; // total number of lines in the dialogue
    bool isActive; // whether the dialogue box is currently active and should be rendered
    bool isRead; // permanently marks the player read the message
    bool isFinished; // marks the player just finished reading at that moment to determine if something should happen after reading. Not permanently true
} TextBox; // dialogue box that displays text on the screen

typedef struct {
    int i; // index of the answer line currently being displayed
    const int textCount; // total number of possible inputs a player can select/answer
    bool isActive; // whether the input box is currently active and should be rendered
} InputBox;

void renderTileMap(int *map, int mapHeight, int mapWidth, float tileWidth, float tileHeight, Texture2D tileset);
void renderCharacter(Character *Character, Texture2D spriteSheet);
void renderCharacterOrder(Character *character, Character *player, Texture2D characterSpriteSheet, Texture2D playerSpriteSheet,
                          Vector2 characterPositionOffset, Vector2 characterSizeOffset, Vector2 playerPositionOffset, Vector2 playerSizeOffset);

void updateTextBox(TextBox *tb);
void renderTextBox(TextBox *tb, const char *text[], Font font);
void updateInputBox(InputBox *ib);
void renderInputBox(InputBox *ib, const char *text[], Font font);

void updateCamera(Camera2D *camera, Character *target, int screenWidth, int screenHeight, int mapWidth, int mapHeight, float tileWidth, float tileHeight);

bool checkTileCollision(Rectangle hitbox, int *map, int mapHeight, int mapWidth, float tileWidth, float tileHeight, const int *solidTiles, int solidTileCount);
Rectangle getCharacterHitbox(Character *character);
bool checkCharacterCollision(Rectangle hitbox, Character *self, Character *characters[], int characterCount);

void moveCharacter(Character *character, int *map, int mapHeight, int mapWidth, float tileWidth, float tileHeight, const int *solidTiles, int solidTileCount, Character *characters[], int characterCount);
void movePlayer(Character *player, int *map, int mapHeight, int mapWidth, float tileWidth, float tileHeight, const int *solidTiles, int solidTileCount, Character *characters[], int characterCount);

#endif