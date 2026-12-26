#ifndef GLOBAL_FUNCTIONS_H
#define GLOBAL_FUNCTIONS_H

#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#include "raylib.h"
#include "../lib/clay.h"
#include "../lib/cJSON.h"

void initClayForFont(Font *font);
void Clay_Raylib_Render(Clay_RenderCommandArray renderCommands, Font *fonts);

// global variables
extern bool pause;
extern bool disableAttackHud;
extern bool disableInventoryHud;
extern bool disableSpeedStamina;

// enums
typedef enum { // defined in main.c
    MENU,
    TEST_CENTER, // for debugging and testing only
    BARKER_SECTOR
} GameState; // changes different testCenter ex. main menu, rooms, levels, minigames, etc.

typedef enum {
    LEFT,
    RIGHT,
    MIDDLE,
    TOP,
    BOTTOM
} MenuSection;

typedef enum {
    HORIZONTAL,
    VERTICAL
} Orientation;

typedef enum { // switches through attack types in one function for sprites/npcs
    PROJECTILE, // sprite attacks with a projectile like a gun
    MID_RANGE, // sprite attacks from a specific distance like a whip
    CLOSE_RANGE // sprite attacks close up like with a dagger
} AttackType;

// structs
typedef struct {
    MenuSection section; // section of menu navigation

    int pageIndex; // current page index in the inventory menu
    int pageIndexLength; // highest zero-based page index
    int itemsPerPage; // how many items appear per page
    int itemsIndex; // index for all items in the inventory, used for navigation and selection
    int itemsPage1Index; // index for items on the first page of the inventory, used for navigation and selection
    int itemsPage2Index; // index for items on the second page of the inventory, used for navigation and selection

    int optionsIndex;

    Color item1Color;
    Color item2Color;
    Color item3Color;

    Color option1Color;
    Color option2Color;
    Color option3Color;

    bool isActive;
} InventoryMenu;

typedef struct {
    const char *name; // name of the item
    const char *description; // description of the item
    int quantity; // quantity of the item
    
    int statChange1;
    int statChange2;
    int statChange3;
    int statChange4;
    
    bool inUse; // whether the item is currently in use
} InventoryItem;

typedef struct {
    Vector2 position; // x and y position of Sprite
    Vector2 spriteIndex; // x, y index on sprite sheet
    int width; // width of Sprite
    int height; // height of Sprite
    int health; // health of Sprite
    int healthMax; // maximum health of Sprite
    bool isEnemy; // determines if sprite attacks player or not
    
    int dirX; // direction of Sprite's movement in x-axis (-1, 0, 1)
    int dirY; // direction of Sprite's movement in y-axis (-1, 0, 1)
    int moveFrameCount; // number of frames for Sprite's movement animation
    int moveFrameCurrent; // current frame of Sprite's movement animation
    float animTimerMax; // maximum time for animation frame

    float speed; // speed of Sprite
    float defaultSpeed; // default speed of sprite when not sprinting
    float sprintSpeed; // speed of Sprite when sprinting
    float stamina; // how long the Sprite will sprint
    float maxStamina; // determines what the stamina bar needs to recharge to
    float speedRecharge;
    bool isSpeedCharging;

    // Custom collision hitbox relative to sprite top-left
    Vector2 hitboxOffset; // x = 3.0f, y = 10.0f
    Vector2 hitboxSize;   // x = 10.0f (width), y = 6.0f (height)

    const char *name;
} Sprite; // item that can be dragged across the screen with the mouse and dropped at a specific location on the screen

typedef struct {
    const char *name; // name of weapon
    int damageAmount; // amount of damage the weapon does | amount of health it takes away from a sprite when hit
    
    float rechargeSpeed; // the speed at which the weapons recharge

    float radiusH; // horizontal radius of the ellipse that the circle will orbit around
    float radiusV; // vertical radius of the ellipse that the circle will orbit around

    float circleRadius; // radius of the circle that orbits the ellipse and is the actual hitbox for the attack
} Weapon;

typedef struct {
    Vector2 position;
    Vector2 velocity;
    Vector2 origin;
    Vector2 maxDistance;
    float speed;
    int width;
    int height;
    int damageAmount;
    bool isActive;
} Bullet;

typedef struct {
    float radiusH;        // Horizontal radius of the ellipse (e.g., 14.0f)
    float radiusV;        // Vertical radius of the ellipse (e.g., 9.0f)
    Vector2 offset;       // Offset from owner->position to ellipse center (e.g., { 8.0f, 12.0f })
    bool isCharging;      // checks if the attack is recharging to determine whether or not the player can start attacking again
    bool showDebug;       // Toggle ellipse & hitbox visibility
    float animTimer;
    
    float rechargeAmount; // the max width/height of the recharge for weapons

    Vector2 circleCenter; // Current world-space center of the orbiting attack circle
    float circleRadius;   // Radius of the attack hitbox circle (e.g., 5.0f)
    bool isAttacking;     // True while an attack swing is active

    int attackIndex; // index of the currently selected attack in the weapons array | stored here instead of the weapon struct to allow for multiple weapons to be used with the same attack ellipse
} AttackEllipse;

typedef struct {
    int i; // index of next lines of text to be displayed
    bool isActive; // whether the dialogue box is currently active and should be rendered
    Vector2 scrollWheel;
    float fontSize;
    float boxHeight;
    float boxWidth;
} TextBox; // dialogue box that displays text on the screen

typedef struct {
    int i; // index of the answer line currently being displayed
    int textCount; // total number of possible inputs a player can select/answer
    bool isActive; // whether the input box is currently active and should be rendered
    Vector2 scrollWheel;
    float fontSize;
    float boxHeight;
    float boxWidth;
} InputBox;

typedef struct {
    char *label;
    int next;
    bool openNext;
    char *action;
} DialogueChoice;

typedef struct {
    int id;
    char *text;
    int next;
    bool openNext;
    DialogueChoice *choices;
    int choiceCount;
    char *action;
} DialogueNode;

typedef struct {
    DialogueNode *nodes;
    int nodeCount;
    int currentNode;
} DialogueGraph;

void itemUse(InventoryItem items[], Sprite *player, int itemIndex);
void updateInventoryMenu(InventoryMenu *im, Sprite *player, InventoryItem items[]);
void renderInventoryMenu(InventoryMenu *im, InventoryItem items[], const char *text, Font font, Vector2 mouse, Color textColor, Color outlineColor, Color backgroundColor);

// START weapon/attack related functions
void updateWeapon(Weapon weapon[], AttackEllipse *attack, Bullet *bullet, Vector2 mouse, Sprite *player);
void renderWeaponDisplay(Weapon weapon[], AttackEllipse *attack, Texture2D weaponIcons);
void updateAttackEllipse(AttackEllipse *attack, const Sprite *owner, Vector2 worldAimTarget, Bullet *bullet, int *map, int mapHeight, int mapWidth, float tileWidth, float tileHeight, const int *solidTiles, int solidTileCount);
void renderAttackEllipse(const Sprite *owner, const AttackEllipse *attack, Bullet *bullet);

void attackSprite(AttackEllipse *attack, Sprite *sprite, Weapon weapon[], Bullet *bullet);
void renderSpriteHealth(AttackEllipse *attack, Sprite *sprite, int offsetX, int offsetY, int healthBarWidth, int healthBarHeight);
float playerSpeed(Sprite *player);
void renderPlayerStats(Sprite *player, int x, int y, int barWidth, int barHeight, Orientation orientation);
void enemyAttackSprite(AttackType attackType, Sprite *enemySprite, Sprite *playerSprite, 
                       AttackEllipse *attack, Bullet *bullet, float stopDistance, float stopDistanceOffset,
                       float rechargeSpeed1, float rechargeSpeed2, float rechargeSpeed3,
                       int *map, int mapHeight, int mapWidth, float tileWidth, float tileHeight,
                       const int *solidTiles, int solidTileCount);
void enemyAttackSpriteRender(Bullet *bullet);
// END weapon/attack related functions

void renderTileMap(int *map, int mapHeight, int mapWidth, float tileWidth, float tileHeight, Texture2D tileset);

void moveSprite(Sprite *sprite, int *map, int mapHeight, int mapWidth, float tileWidth, float tileHeight, const int *solidTiles, int solidTileCount, Sprite *sprites[], int spriteCount);
void movePlayer(Sprite *player, int *map, int mapHeight, int mapWidth, float tileWidth, float tileHeight, const int *solidTiles, int solidTileCount, Sprite *sprites[], int spriteCount);
void renderSprite(Sprite *sprite, Texture2D spriteSheet);
void renderSpriteOrder(Sprite *sprite, Sprite *player, Texture2D spriteSheet, Texture2D playerSpriteSheet,
                       Vector2 spritePositionOffset, Vector2 spriteSizeOffset, Vector2 playerPositionOffset, Vector2 playerHitboxPositionOffset, Vector2 playerHitboxSizeOffset);

// START text/input box functions
bool updateTextBox(TextBox *tb, Sprite *owner);
void renderTextBox(TextBox *tb, Sprite *owner, const char *text, Font font, Vector2 mouse, Color textColor, Color outlineColor, Color backgroundColor);
bool updateInputBox(InputBox *ib);
void renderInputBox(InputBox *ib, const char *text[], Font font, Vector2 mouse, Color textColor, Color outlineColor, Color backgroundColor);
    // json related functions \/
bool loadDialogueJSON(DialogueGraph *dg, const char *filePath);
void unloadDialogueJSON(DialogueGraph *dg);
void runDialogueAction(const char *action, Sprite *player, Sprite *npc);
void updateDialogue(DialogueGraph *dg, TextBox *tb, InputBox *ib, Sprite *player, Sprite *npc);
void renderDialogue(const DialogueGraph *dg, TextBox *tb, InputBox *ib, Sprite *npc, Font font, Vector2 mouse, Color textColor, Color choiceColor, Color outlineColor, Color backgroundColor);
// END text/input box functions

void updateCamera(Camera2D *camera, Sprite *target, int screenWidth, int screenHeight, int mapWidth, int mapHeight, float tileWidth, float tileHeight);

bool checkTileCollision(Rectangle hitbox, int *map, int mapHeight, int mapWidth, float tileWidth, float tileHeight, const int *solidTiles, int solidTileCount);
Rectangle getSpriteHitbox(Sprite *sprite);
bool checkSpriteCollision(Rectangle hitbox, const Sprite *self, Sprite *sprites[], int spriteCount);

#endif