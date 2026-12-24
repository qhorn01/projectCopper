#ifndef BARKER_SECTOR_H
#define BARKER_SECTOR_H

#include "raylib.h"
#include "../../../globalFunctions.h"

void initBarkerSector(void);
void unloadBarkerSector(void);

void barkerSectorUpdate(Sprite *player, AttackEllipse *playerAttack, Bullet *bullet,  Weapon weapons[], Vector2 mouse);
void barkerSectorRender(Sprite *player, AttackEllipse *playerAttack, Bullet *bullet, Font font, Vector2 mouse);

#endif