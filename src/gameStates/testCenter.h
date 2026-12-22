#ifndef TEST_CENTER_H
#define TEST_CENTER_H

#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include "raylib.h"
#include "../globalFunctions.h"

void initTestCenter(void);
void unloadTestCenter(void);

void testCenterLogic(GameState *currentState, Sprite *player, AttackEllipse *playerAttack, Weapon weapons[], Vector2 mouse, Bullet *bullet);
void testCenterRender(Sprite *player, AttackEllipse *playerAttack, Bullet *bullet, Vector2 mouse);

#endif