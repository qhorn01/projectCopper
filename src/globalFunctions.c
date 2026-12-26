#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "raylib.h"
#include "globalFunctions.h"

#define CLAY_IMPLEMENTATION
#include "../lib/clay.h"
#include "../lib/clay_renderer_raylib.c"
#include "../lib/cJSON.h"

#pragma GCC diagnostic pop
/*
This .c file contains functions that correspond with specific structs
Everytime you see something like "Item struct:" that indicates that all
functions below it are to only be used for that specified struct
*/

void initClayForFont(Font *font) {
    Clay_SetMeasureTextFunction(Raylib_MeasureText, font);
}

void itemUse(InventoryItem items[], Sprite *player, int itemIndex){
    switch (itemIndex) {
        case 0:
            player->health += items[itemIndex].statChange1;
            break;
        default:
            break;
    }
}

void updateInventoryMenu(InventoryMenu *im, Sprite *player, InventoryItem items[]) {
    if (IsKeyPressed(KEY_I)) {
        pause = !pause; // pauses the game when inventory is showing
        im->isActive = !im->isActive; // Toggle inventory menu visibility. The !im means "not im"
        disableAttackHud = !disableAttackHud;
        disableSpeedStamina = !disableSpeedStamina;
    }

    // determines if you are selecting an item or what to do with an item
    if (im->isActive){
        if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_A)){
            if (im->section == LEFT){
                im->section = RIGHT;
            } else if (im->section == RIGHT){
                im->section = LEFT;
            }
        }

        // Items section | updates the selected item/page index based on key presses
        if (im->section == LEFT){
                if (IsKeyPressed(KEY_S)){
                    if (im->itemsIndex > im->pageIndex * im->itemsPerPage + im->itemsPerPage - 1){
                        im->itemsIndex = 0;
                    } else {
                        im->itemsIndex++;
                    }
                }else if (IsKeyPressed(KEY_W)){
                    if (im->itemsIndex < 0){
                        im->itemsIndex = im->pageIndex * im->itemsPerPage + im->itemsPerPage - 1;
                    } else {
                        im->itemsIndex--;
                    }
                }

                if (im->itemsIndex >= 0) {
                    im->pageIndex = im->itemsIndex / im->itemsPerPage;
                }

                int totalItems = (im->pageIndexLength + 1) * im->itemsPerPage;

                if (totalItems > 0) {
                    im->itemsIndex %= totalItems; // Wrap the itemsIndex to stay within the valid range of items
                    if (im->itemsIndex < 0) {
                        im->itemsIndex += totalItems;
                    }
                    im->pageIndex = im->itemsIndex / im->itemsPerPage;
                }

                if (im->itemsIndex >= 0 && im->optionsIndex >= 0) {
                    int selectedItem = im->itemsIndex % im->itemsPerPage; // Calculate the selected item index within the current page (0, 1, or 2)
                    int selectedOption = im->optionsIndex % 3; // Calculate the selected option index within the options (0, 1, or 2)

                    im->item1Color = selectedItem == 0 ? GREEN : GRAY;
                    im->item2Color = selectedItem == 1 ? GREEN : GRAY;
                    im->item3Color = selectedItem == 2 ? GREEN : GRAY;
                    
                    im->option1Color = selectedOption == 0 ? YELLOW : GRAY;
                    im->option2Color = selectedOption == 1 ? YELLOW : GRAY;
                    im->option3Color = selectedOption == 2 ? YELLOW : GRAY;
                }
            }
            // Options section | use, remove, give
            if (im->section == RIGHT){
                if (IsKeyPressed(KEY_S)){
                    if (im->optionsIndex > 1){
                        im->optionsIndex = 0;
                    } else {
                        im->optionsIndex++;
                    }
                }else if (IsKeyPressed(KEY_W)){
                    if (im->optionsIndex < 1){
                        im->optionsIndex = 2;
                    } else {
                        im->optionsIndex--;
                    }
                } else if (IsKeyPressed(KEY_SPACE)){ // uses item and decreases the quantity when used by one
                    if (im->optionsIndex == 0){ // USE
                        switch(im->itemsIndex){
                            case 0: // use first item in inventory
                                if (items[im->itemsIndex].quantity <= 0){
                                items[im->itemsIndex].quantity = 0;
                                } else if (items[im->itemsIndex].quantity > 0 && player->health < player->healthMax){
                                    itemUse(items, player, im->itemsIndex);
                                    items[im->itemsIndex].quantity--;
                                }
                                break;
                            case 1: // use second item in inventory
                                if (items[im->itemsIndex].quantity <= 0){
                                    items[im->itemsIndex].quantity = 0;
                                } else {
                                    items[im->itemsIndex].quantity--;
                                }
                                break;
                            case 2: // use third item in inventory
                                if (items[im->itemsIndex].quantity <= 0){
                                    items[im->itemsIndex].quantity = 0;
                                } else {
                                    items[im->itemsIndex].quantity--;
                                }
                                break;
                            case 3: // use fourth item in inventory
                                if (items[im->itemsIndex].quantity <= 0){
                                    items[im->itemsIndex].quantity = 0;
                                } else {
                                    items[im->itemsIndex].quantity--;
                                }
                                break;
                            case 4: // use fifth item in inventory
                                if (items[im->itemsIndex].quantity <= 0){
                                    items[im->itemsIndex].quantity = 0;
                                } else {
                                    items[im->itemsIndex].quantity--;
                                }
                                break;
                            case 5: // use sixth item in inventory
                                if (items[im->itemsIndex].quantity <= 0){
                                    items[im->itemsIndex].quantity = 0;
                                } else {
                                    items[im->itemsIndex].quantity--;
                                }
                                break;
                            case 6: // use seventh item in inventory
                                if (items[im->itemsIndex].quantity <= 0){
                                    items[im->itemsIndex].quantity = 0;
                                } else {
                                    items[im->itemsIndex].quantity--;
                                }
                                break;
                            case 7: // use eighth item in inventory
                                if (items[im->itemsIndex].quantity <= 0){
                                    items[im->itemsIndex].quantity = 0;
                                } else {
                                    items[im->itemsIndex].quantity--;
                                }
                                break;
                            case 8: // use ninth item in inventory
                                if (items[im->itemsIndex].quantity <= 0){
                                    items[im->itemsIndex].quantity = 0;
                                } else {
                                    items[im->itemsIndex].quantity--;
                                }
                                break;
                            default:
                                break;
                        }
                    }
                }

                if (im->itemsIndex >= 0 && im->optionsIndex >= 0) {
                    int selectedItem = im->itemsIndex % im->itemsPerPage; // Calculate the selected item index within the current page (0, 1, or 2)
                    int selectedOption = im->optionsIndex % 3; // Calculate the selected option index within the options (0, 1, or 2)

                    im->item1Color = selectedItem == 0 ? YELLOW : GRAY;
                    im->item2Color = selectedItem == 1 ? YELLOW : GRAY;
                    im->item3Color = selectedItem == 2 ? YELLOW : GRAY;

                    im->option1Color = selectedOption == 0 ? GREEN : GRAY;
                    im->option2Color = selectedOption == 1 ? GREEN : GRAY;
                    im->option3Color = selectedOption == 2 ? GREEN : GRAY;
                }
            }
    }
    
}

// chars for clay text
char pageText[64];

char item1NameText[64];
char item2NameText[64];
char item3NameText[64];

char item1qty[64];
char item2qty[64];
char item3qty[64];

char itemDesc[64*3];

void renderInventoryMenu(InventoryMenu *im, InventoryItem items[], const char *text, Font font, Vector2 mouse, Color textColor, Color outlineColor, Color backgroundColor){
if (!im->isActive) return;

    // uses chars to then use in clay
    snprintf(pageText, sizeof(pageText), "Page %d, %d", im->pageIndex + 1, im->itemsIndex + 1); // keeps track of what page you are on
    
    snprintf(item1NameText, sizeof(item1NameText), "%s", items[im->pageIndex * im->itemsPerPage].name);
    snprintf(item2NameText, sizeof(item2NameText), "%s", items[im->pageIndex * im->itemsPerPage + 1].name);
    snprintf(item3NameText, sizeof(item3NameText), "%s", items[im->pageIndex * im->itemsPerPage + 2].name);

    snprintf(item1qty, sizeof(item1qty), "%d", items[im->pageIndex * im->itemsPerPage].quantity);
    snprintf(item2qty, sizeof(item2qty), "%d", items[im->pageIndex * im->itemsPerPage + 1].quantity);
    snprintf(item3qty, sizeof(item3qty), "%d", items[im->pageIndex * im->itemsPerPage + 2].quantity);

    snprintf(itemDesc, sizeof(itemDesc), "%s", items[im->itemsIndex].description);

    float scrollWheel = GetMouseWheelMove();

    Clay_SetLayoutDimensions((Clay_Dimensions){ 256, 144 });
    Clay_SetPointerState((Clay_Vector2){ mouse.x, mouse.y }, IsMouseButtonDown(MOUSE_BUTTON_LEFT));
    Clay_UpdateScrollContainers(true, (Clay_Vector2){ scrollWheel, scrollWheel }, GetFrameTime());

    Clay_BeginLayout();

    CLAY(CLAY_ID("InventoryOuterScreen"), { // This is the outermost container that covers the entire screen and allows for scrolling of the dialogue box
        .layout = {
            .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_GROW(0) },
            .padding = { 4, 4, 4, 4 },
            .childAlignment = { .y = CLAY_ALIGN_Y_BOTTOM }
        }
    }) {
        CLAY(CLAY_ID("InventoryBoxParent"), {
            .layout = {
                .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_GROW(0) },
                .layoutDirection = CLAY_TOP_TO_BOTTOM
            },
            .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a }
        }){
            CLAY(CLAY_ID("ItemsBoxParent"), {
            .layout = {
                .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_GROW(0) },
                .layoutDirection = CLAY_LEFT_TO_RIGHT
            },
            .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
            }){
                CLAY(CLAY_ID("ItemsBoxList"), {
                .layout = {
                    .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_GROW(0) },
                    .layoutDirection = CLAY_TOP_TO_BOTTOM
                },
                .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
                .border = {
                    .color = { outlineColor.r, outlineColor.g, outlineColor.b, outlineColor.a },
                    .width = { 1, 1, 1, 1} // first number is left, second is top, third is right, fourth is bottom
                }
                }){
                    CLAY(CLAY_ID("Header"), {
                    .layout = {
                        .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_FIXED(14) },
                        .layoutDirection = CLAY_LEFT_TO_RIGHT,
                        .childAlignment = {
                            .x = CLAY_ALIGN_X_LEFT,
                            .y = CLAY_ALIGN_Y_CENTER
                        }
                    },
                    .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
                    .border = {
                        .color = { outlineColor.r, outlineColor.g, outlineColor.b, outlineColor.a },
                        .width = { 1, 1, 1, 1} // first number is left, second is top, third is right, fourth is bottom
                    }
                    }){
                        CLAY(CLAY_ID("Page#"), {
                        .layout = {
                            .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_GROW(0) },
                            .layoutDirection = CLAY_LEFT_TO_RIGHT,
                            .childAlignment = {
                                .x = CLAY_ALIGN_X_LEFT,
                                .y = CLAY_ALIGN_Y_CENTER
                            },
                            .padding = { 4, 0, 0, 0 }
                        },
                        .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
                        .border = {
                            .color = { outlineColor.r, outlineColor.g, outlineColor.b, outlineColor.a },
                            .width = { 0, 1, 0, 0} // first number is left, second is top, third is right, fourth is bottom
                            }
                        }
                    ){
                       Clay_String textToDisplay = {
                            .length = (int32_t)strlen(pageText),
                            .chars = pageText
                        };
                        CLAY_TEXT(
                            textToDisplay,
                            CLAY_TEXT_CONFIG({
                                .fontId = 0,
                                .fontSize = 8,
                                .textColor = { textColor.r, textColor.g, textColor.b, textColor.a }
                            })
                        );
                        }
                        CLAY(CLAY_ID("Qty"), {
                        .layout = {
                            .sizing = { CLAY_SIZING_FIXED(30), CLAY_SIZING_GROW(0) },
                            .layoutDirection = CLAY_LEFT_TO_RIGHT,
                            .childAlignment = {
                                .x = CLAY_ALIGN_X_CENTER,
                                .y = CLAY_ALIGN_Y_CENTER
                            }
                        },
                        .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
                        .border = {
                            .color = { outlineColor.r, outlineColor.g, outlineColor.b, outlineColor.a },
                            .width = { 0, 0, 0, 0} // first number is left, second is top, third is right, fourth is bottom
                            }
                        }
                    ){
                        CLAY_TEXT(
                            CLAY_STRING("qty"),
                            CLAY_TEXT_CONFIG({
                                .fontId = 0,
                                .fontSize = 8,
                                .textColor = { textColor.r, textColor.g, textColor.b, textColor.a }
                            })
                        );
                        }
                    }
                    CLAY(CLAY_ID("Item1PARENT"), {
                    .layout = {
                        .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_GROW(0) },
                        .layoutDirection = CLAY_LEFT_TO_RIGHT
                    },
                    .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
                    .border = {
                        .color = { im->item1Color.r, im->item1Color.g, im->item1Color.b, im->item1Color.a },
                        .width = { 2, 2, 1, 1} // first number is left, second is right, third is top, fourth is bottom
                    }
                    }){
                        CLAY(CLAY_ID("Item1Name"), {
                        .layout = {
                            .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_GROW(0) },
                            .layoutDirection = CLAY_LEFT_TO_RIGHT,
                            .padding = { 4, 4, 2, 2 }, // left, right, top, bottom
                            .childAlignment = {
                                .x = CLAY_ALIGN_X_LEFT,
                                .y = CLAY_ALIGN_Y_CENTER
                            }
                        },
                        .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
                        .border = {
                            .color = { im->item1Color.r, im->item1Color.g, im->item1Color.b, im->item1Color.a },
                            .width = { 0, 1, 0, 0} // first number is left, second is right, third is top, fourth is bottom
                        }
                        }){
                            Clay_String textToDisplay = {
                            .length = (int32_t)strlen(item1NameText),
                            .chars = item1NameText
                            };
                            CLAY_TEXT(
                                textToDisplay,
                                CLAY_TEXT_CONFIG({
                                    .fontId = 0,
                                    .fontSize = 8,
                                    .textColor = { textColor.r, textColor.g, textColor.b, textColor.a }
                                })
                            );
                        }
                       CLAY(CLAY_ID("Item1Qty"), {
                        .layout = {
                            .sizing = { CLAY_SIZING_FIXED(30), CLAY_SIZING_GROW(0) },
                            .layoutDirection = CLAY_LEFT_TO_RIGHT,
                            .padding = { 4, 4, 2, 2 }, // left, right, top, bottom
                            .childAlignment = {
                                .x = CLAY_ALIGN_X_CENTER,
                                .y = CLAY_ALIGN_Y_CENTER
                            }
                        },
                        .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
                        }){
                           Clay_String textToDisplay = {
                            .length = (int32_t)strlen(item1qty),
                            .chars = item1qty
                            };
                            CLAY_TEXT(
                                textToDisplay,
                                CLAY_TEXT_CONFIG({
                                    .fontId = 0,
                                    .fontSize = 8,
                                    .textColor = { textColor.r, textColor.g, textColor.b, textColor.a }
                                })
                            ); 
                        }
                    }
                    CLAY(CLAY_ID("Item2PARENT"), {
                    .layout = {
                        .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_GROW(0) },
                        .layoutDirection = CLAY_LEFT_TO_RIGHT
                    },
                    .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
                    .border = {
                        .color = { im->item2Color.r, im->item2Color.g, im->item2Color.b, im->item2Color.a },
                        .width = { 2, 2, 1, 1} // first number is left, second is right, third is top, fourth is bottom
                    }
                    }){
                        CLAY(CLAY_ID("Item2Name"), {
                        .layout = {
                            .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_GROW(0) },
                            .layoutDirection = CLAY_LEFT_TO_RIGHT,
                            .padding = { 4, 4, 2, 2 }, // left, right, top, bottom
                            .childAlignment = {
                                .x = CLAY_ALIGN_X_LEFT,
                                .y = CLAY_ALIGN_Y_CENTER
                            }
                        },
                        .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
                        .border = {
                            .color = { im->item2Color.r, im->item2Color.g, im->item2Color.b, im->item2Color.a },
                            .width = { 0, 1, 0, 0} // first number is left, second is right, third is top, fourth is bottom
                        }
                        }){
                            Clay_String textToDisplay = {
                            .length = (int32_t)strlen(item2NameText),
                            .chars = item2NameText
                            };
                            CLAY_TEXT(
                                textToDisplay,
                                CLAY_TEXT_CONFIG({
                                    .fontId = 0,
                                    .fontSize = 8,
                                    .textColor = { textColor.r, textColor.g, textColor.b, textColor.a }
                                })
                            );
                        }
                       CLAY(CLAY_ID("Item2Qty"), {
                        .layout = {
                            .sizing = { CLAY_SIZING_FIXED(30), CLAY_SIZING_GROW(0) },
                            .layoutDirection = CLAY_LEFT_TO_RIGHT,
                            .padding = { 4, 4, 2, 2 }, // left, right, top, bottom
                            .childAlignment = {
                                .x = CLAY_ALIGN_X_CENTER,
                                .y = CLAY_ALIGN_Y_CENTER
                            }
                        },
                        .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
                        }){
                            Clay_String textToDisplay = {
                            .length = (int32_t)strlen(item2qty),
                            .chars = item2qty
                            };
                            CLAY_TEXT(
                                textToDisplay,
                                CLAY_TEXT_CONFIG({
                                    .fontId = 0,
                                    .fontSize = 8,
                                    .textColor = { textColor.r, textColor.g, textColor.b, textColor.a }
                                })
                            );
                        }
                    }
                    CLAY(CLAY_ID("Item3PARENT"), {
                    .layout = {
                        .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_GROW(0) },
                        .layoutDirection = CLAY_LEFT_TO_RIGHT
                    },
                    .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
                    .border = {
                        .color = { im->item3Color.r, im->item3Color.g, im->item3Color.b, im->item3Color.a },
                        .width = { 2, 2, 1, 2 } // first number is left, second is right, third is top, fourth is bottom
                    }
                    }){
                        CLAY(CLAY_ID("Item3Name"), {
                        .layout = {
                            .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_GROW(0) },
                            .layoutDirection = CLAY_LEFT_TO_RIGHT,
                            .padding = { 4, 4, 2, 2 }, // left, right, top, bottom
                            .childAlignment = {
                                .x = CLAY_ALIGN_X_LEFT,
                                .y = CLAY_ALIGN_Y_CENTER
                            }
                        },
                        .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
                        .border = {
                            .color = { im->item3Color.r, im->item3Color.g, im->item3Color.b, im->item3Color.a },
                            .width = { 0, 1, 0, 0} // first number is left, second is right, third is top, fourth is bottom
                        }
                        }){
                            Clay_String textToDisplay = {
                            .length = (int32_t)strlen(item3NameText),
                            .chars = item3NameText
                            };
                            CLAY_TEXT(
                                textToDisplay,
                                CLAY_TEXT_CONFIG({
                                    .fontId = 0,
                                    .fontSize = 8,
                                    .textColor = { textColor.r, textColor.g, textColor.b, textColor.a }
                                })
                            );
                        }
                       CLAY(CLAY_ID("Item3Qty"), {
                        .layout = {
                            .sizing = { CLAY_SIZING_FIXED(30), CLAY_SIZING_GROW(0) },
                            .layoutDirection = CLAY_LEFT_TO_RIGHT,
                            .padding = { 4, 4, 2, 2 }, // left, right, top, bottom
                            .childAlignment = {
                                .x = CLAY_ALIGN_X_CENTER,
                                .y = CLAY_ALIGN_Y_CENTER
                            }
                        },
                        .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
                        }){
                            Clay_String textToDisplay = {
                            .length = (int32_t)strlen(item3qty),
                            .chars = item3qty
                            };
                            CLAY_TEXT(
                                textToDisplay,
                                CLAY_TEXT_CONFIG({
                                    .fontId = 0,
                                    .fontSize = 8,
                                    .textColor = { textColor.r, textColor.g, textColor.b, textColor.a }
                                })
                            );
                        }
                    }
                }
            CLAY(CLAY_ID("ItemsBoxOptionsParent"), {
            .layout = {
                .sizing = { CLAY_SIZING_FIXED(80), CLAY_SIZING_GROW(0) },
                .layoutDirection = CLAY_TOP_TO_BOTTOM,
                .padding = { 0, 1, 1, 1 }
            },
            .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
            .border = {
                .color = { outlineColor.r, outlineColor.g, outlineColor.b, outlineColor.a },
                .width = { 0, 1, 1, 1} // first number is left, second is top, third is right, fourth is bottom
            }
            }){
                CLAY(CLAY_ID("ItemsBoxOption1"), {
                .layout = {
                    .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_GROW(0) },
                    .padding = { 1, 1, 1, 1 },
                    .childAlignment = {
                        .x = CLAY_ALIGN_X_CENTER,
                        .y = CLAY_ALIGN_Y_CENTER
                    }
                },
                .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
                .border = {
                    .color = { im->option1Color.r, im->option1Color.g, im->option1Color.b, im->option1Color.a },
                    .width = { 1, 1, 1, 1} // first number is left, second is top, third is right, fourth is bottom
                }
                }){
                    CLAY_TEXT(
                            CLAY_STRING("USE"),
                            CLAY_TEXT_CONFIG({
                                .fontId = 0,
                                .fontSize = 8,
                                .textColor = { textColor.r, textColor.g, textColor.b, textColor.a }
                            })
                        );
                }
                CLAY(CLAY_ID("ItemsBoxOption2"), {
                .layout = {
                    .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_GROW(0) },
                    .padding = { 1, 1, 1, 1 },
                    .childAlignment = {
                        .x = CLAY_ALIGN_X_CENTER,
                        .y = CLAY_ALIGN_Y_CENTER
                    }
                },
                .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
                .border = {
                    .color = { im->option2Color.r, im->option2Color.g, im->option2Color.b, im->option2Color.a },
                    .width = { 1, 1, 1, 1} // first number is left, second is top, third is right, fourth is bottom
                }
                }){
                    CLAY_TEXT(
                            CLAY_STRING("REMOVE"),
                            CLAY_TEXT_CONFIG({
                                .fontId = 0,
                                .fontSize = 8,
                                .textColor = { textColor.r, textColor.g, textColor.b, textColor.a }
                            })
                        );
                }
                CLAY(CLAY_ID("ItemsBoxOption3"), {
                .layout = {
                    .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_GROW(0) },
                    .padding = { 1, 1, 1, 1 },
                    .childAlignment = {
                        .x = CLAY_ALIGN_X_CENTER,
                        .y = CLAY_ALIGN_Y_CENTER
                    }
                },
                .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
                .border = {
                    .color = { im->option3Color.r, im->option3Color.g, im->option3Color.b, im->option3Color.a },
                    .width = { 1, 1, 1, 1} // first number is left, second is top, third is right, fourth is bottom
                }
                }){
                    CLAY_TEXT(
                            CLAY_STRING("GIVE"),
                            CLAY_TEXT_CONFIG({
                                .fontId = 0,
                                .fontSize = 8,
                                .textColor = { textColor.r, textColor.g, textColor.b, textColor.a }
                            })
                        );
                }
                }
            }
        CLAY(CLAY_ID("DescriptionBox"), {
        .layout = {
            .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_FIXED(50) },
            .layoutDirection = CLAY_TOP_TO_BOTTOM,
            .padding = { 2, 2, 2, 2 },
            .childAlignment = {
                        .x = CLAY_ALIGN_X_LEFT,
                        .y = CLAY_ALIGN_Y_TOP
                        }
        },
        .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
        .border = {
                .color = { outlineColor.r, outlineColor.g, outlineColor.b, outlineColor.a },
                .width = { 1, 1, 0, 1} // first number is left, second is top, third is right, fourth is bottom
            }
        }) {
            Clay_String textToDisplay = {
            .length = (int32_t)strlen(itemDesc),
            .chars = itemDesc
            };
            CLAY_TEXT(
                textToDisplay,
                CLAY_TEXT_CONFIG({
                    .fontId = 0,
                    .fontSize = 8,
                    .textColor = { textColor.r, textColor.g, textColor.b, textColor.a }
                })
            );
        }
        }
    }

    Clay_RenderCommandArray renderCommands = Clay_EndLayout(GetFrameTime());
    Clay_Raylib_Render(renderCommands, &font);    
}

void renderTileMap(int *map, int mapHeight, int mapWidth, float tileWidth, float tileHeight, Texture2D tileset) {
    // Prevent division-by-zero crash if texture failed to load or tile dimensions are invalid
    if (tileset.id <= 0 || tileWidth <= 0.0f || tileHeight <= 0.0f) return;

    // Calculate how many tiles fit across one row of your PNG
    int columns = tileset.width / (int)tileWidth;
    if (columns <= 0) return;

    for (int y = 0; y < mapHeight; y++) {
        for (int x = 0; x < mapWidth; x++) {
            
            int tileIndex = map[(y * mapWidth) + x];

            // Skip empty cells if you leave any blank spaces in Tiled (-1)
            if (tileIndex < 0) continue;

            // Calculate both X (column) and Y (row) on the grid sheet
            Rectangle sourceRec = { 
                (float)((tileIndex % columns) * tileWidth),  // X moves right across columns
                (float)((tileIndex / columns) * tileHeight), // Y moves down each time a row finishes
                tileWidth,
                tileHeight
            };

            Vector2 position = { x * tileWidth, y * tileHeight };

            DrawTextureRec(tileset, sourceRec, position, WHITE);
        }
    }
}

void renderSprite(Sprite *sprite, Texture2D spriteSheet){ // renders sprite to screen
    if (spriteSheet.id <= 0 || sprite->health <= 0) return; // Prevent division-by-zero crash if texture failed to load
    DrawTextureRec(spriteSheet, 
                    (Rectangle){ 
                        sprite->spriteIndex.x * sprite->width, 
                        sprite->spriteIndex.y * sprite->height,
                        sprite->width, 
                        sprite->height },
                        (Vector2){ roundf(sprite->position.x), roundf(sprite->position.y) }, 
                        WHITE);
}

void renderSpriteOrder(Sprite *sprite, Sprite *player, Texture2D spriteSheet, Texture2D playerSpriteSheet,
                       Vector2 spritePositionOffset, Vector2 spriteSizeOffset, Vector2 playerPositionOffset, Vector2 playerHitboxPositionOffset, Vector2 playerHitboxSizeOffset) {
    // This function is a placeholder for rendering sprites in a specific order based on their Y position.
    // The actual implementation would depend on the specific game logic and sprite management.
    if (sprite->position.y < player->position.y + playerPositionOffset.y &&
            CheckCollisionRecs((Rectangle){ player->position.x + playerHitboxPositionOffset.x, player->position.y + playerHitboxPositionOffset.y,
                                            player->width + playerHitboxSizeOffset.x, player->height + playerHitboxSizeOffset.y }, 
            (Rectangle){ sprite->position.x + spritePositionOffset.x, sprite->position.y + spritePositionOffset.y,
                         sprite->width + spriteSizeOffset.x, sprite->height + spriteSizeOffset.y })) {
            
            renderSprite(sprite, spriteSheet);
            renderSprite(player, playerSpriteSheet);
            
    } else if (sprite->position.y > player->position.y + playerPositionOffset.y &&
        CheckCollisionRecs((Rectangle){ player->position.x + playerHitboxPositionOffset.x, player->position.y + playerHitboxPositionOffset.y,
                                        player->width + playerHitboxSizeOffset.x, player->height + playerHitboxSizeOffset.y }, 
        (Rectangle){ sprite->position.x + spritePositionOffset.x, sprite->position.y + spritePositionOffset.y,
                        sprite->width + spriteSizeOffset.x, sprite->height + spriteSizeOffset.y })){
        
        renderSprite(player, playerSpriteSheet);
        renderSprite(sprite, spriteSheet);
    }
}

void updateWeapon(Weapon weapon[], AttackEllipse *attack, Bullet *bullet, Vector2 mouse, Sprite *player){
    // delta time
    float dt = GetFrameTime();
    // Update the attack index based on mouse wheel movement
    float wheel = GetMouseWheelMove();

    if (!attack->isCharging){
        // Increment or decrement the attack index based on the wheel movement | attack index is used to determine which weapon is used
        if (wheel > 0){
            if (attack->attackIndex >= 3) {
                attack->attackIndex = 0; // Wrap around to the first weapon if the index exceeds the number of weapons
            } else {
                attack->attackIndex++;
            }
        } else if (wheel < 0){
            if (attack->attackIndex <= 0) {
                attack->attackIndex = 3; // Wrap around to the last weapon if the index goes below zero
            } else {
                attack->attackIndex--;
            }
        }
    }

    // updates the ellipse and the circle that orbits around it
    attack->radiusH = weapon[attack->attackIndex].radiusH;
    attack->radiusV = weapon[attack->attackIndex].radiusV;
    attack->circleRadius = weapon[attack->attackIndex].circleRadius;

    // animates the recharge square  
    if (attack->isCharging == true){
        attack->animTimer += (weapon[attack->attackIndex].rechargeSpeed * dt);
        if (attack->animTimer >= attack->rechargeAmount){
            attack->animTimer = 0.0f;
            attack->isCharging = false;
        }
    }

    // allows the player to attack if the weapon is not recharging and vice versa
    if (attack->attackIndex == 3){ // for gun
        if (!attack->isCharging && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            bullet->isActive = true;
            attack->isCharging = true;
            attack->isAttacking = true;
        }

        if (attack->isAttacking){
            bullet->position.x = player->position.x + player->width / 2.0f;
            bullet->position.y = player->position.y + player->height / 2.0f;
            bullet->origin = bullet->position;
        }
    } else if (attack->attackIndex != 0) { // not gun
    
        if (!attack->isCharging && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        attack->isAttacking = true;
        attack->isCharging = true;
        } else if (attack->isCharging) {
            attack->isAttacking = false;
        }
    }
}

void renderWeaponDisplay(Weapon weapon[], AttackEllipse *attack, Texture2D weaponIcons){
    DrawRectangle(224, 112, 32, 32, DARKGRAY);

    // the green rectangle represents the charge amount on your weapon
    if (attack->isCharging && attack->attackIndex > 0){
        DrawRectangle(224, 112, attack->animTimer, 32, GREEN);
    } else {
        DrawRectangle(224, 112, 32, 32, GREEN);
    }
    DrawTextureRec(weaponIcons, 
                    (Rectangle){ 
                        32, 
                        attack->attackIndex * 32,
                        32, 
                        32 },
                        (Vector2){ 224, 112 }, 
                        WHITE);
}

void updateAttackEllipse(AttackEllipse *attack, const Sprite *owner, Vector2 worldAimTarget, Bullet *bullet, int *map, int mapHeight, int mapWidth, float tileWidth, float tileHeight, const int *solidTiles, int solidTileCount) {
    float dt = GetFrameTime(); // Scale bullet movement by elapsed frame time.
    if (attack->attackIndex == 3) {
        attack->circleCenter = worldAimTarget; // Keep the gun's aim marker under the cursor.

        if (bullet->isActive) {
            if (attack->isAttacking) { // Set direction only once, when a new shot is fired.
                Vector2 direction = Vector2Subtract(worldAimTarget, bullet->position);
                float directionLength = Vector2Length(direction);
                if (directionLength > 0.0f) {
                    // Normalize the aim vector, then scale it to the bullet's speed.
                    bullet->velocity = Vector2Scale(direction, bullet->speed / directionLength);
                } else {
                    // Avoid an invalid direction if the cursor is exactly at the spawn point.
                    bullet->velocity = (Vector2){ 0.0f, 0.0f };
                }
                attack->isAttacking = false; // The shot's direction has now been captured.
            }

            // Advance the bullet along its captured direction.
            bullet->position.x += bullet->velocity.x * dt;
            bullet->position.y += bullet->velocity.y * dt;

            // Stop the bullet once its distance from the launch point reaches its configured range.
            Vector2 traveled = Vector2Subtract(bullet->position, bullet->origin);
            float maxDistance = Vector2Length(bullet->maxDistance);
            Rectangle hitbox = { bullet->position.x, bullet->position.y, (float)bullet->width, (float)bullet->height };
            if (Vector2Length(traveled) >= maxDistance ||
                checkTileCollision(hitbox, map, mapHeight, mapWidth, tileWidth, tileHeight, solidTiles, solidTileCount)) {
                bullet->isActive = false;
            }
        } else if (!bullet->isActive) {
            return; // Nothing to update while the bullet is inactive.
        }

    } else if (attack->attackIndex != 0) {
        // 1. Find the world-space center of the ellipse on the player
        float centerX = owner->position.x + attack->offset.x; // offset from the top-left of the sprite to the center of the ellipse
        float centerY = owner->position.y + attack->offset.y;

        // 2. Get the angle from the ellipse center toward the aim target
        float dx = worldAimTarget.x - centerX; // d stands for delta, which is the difference between the aim target and the ellipse center
        float dy = worldAimTarget.y - centerY;
        float angle = atan2f(dy, dx);

        // 3. Place the attack circle onto the ellipse perimeter at that angle
        attack->circleCenter.x = centerX + cosf(angle) * attack->radiusH;
        attack->circleCenter.y = centerY + sinf(angle) * attack->radiusV;
    }
}

void renderAttackEllipse(const Sprite *owner, const AttackEllipse *attack, Bullet *bullet) {
    if (attack->showDebug) { // shows the ring the attack circle is orbiting around, which is the ellipse
        // int centerX = (int)roundf(owner->position.x + attack->offset.x);
        // int centerY = (int)roundf(owner->position.y + attack->offset.y);
        DrawEllipseLines((int)roundf(owner->position.x + attack->offset.x), (int)roundf(owner->position.y + attack->offset.y), attack->radiusH, attack->radiusV, GREEN);
    }
    /* Old logic for determinging circleX and circleY | removed because it's determining and assigning inside a render function
    int circleX = (int)roundf(attack->circleCenter.x);// coordinates for the attack circle that orbits the ellipse, which is where the hitbox will be drawn
    int circleY = (int)roundf(attack->circleCenter.y);
    */
    if (attack->attackIndex > 0 && attack->attackIndex < 3) { // ensures the attack index is within bounds of the weapon array
        DrawCircleLines((int)roundf(attack->circleCenter.x), (int)roundf(attack->circleCenter.y), attack->circleRadius, RED);

    } else if (attack->attackIndex == 3){ // gun/pistol

        DrawCircleLines((int)roundf(attack->circleCenter.x), (int)roundf(attack->circleCenter.y), attack->circleRadius, RED);
        // draws the bullet on screen when the bullet is active
        if (bullet->isActive){
            DrawRectangle((int)roundf(bullet->position.x), (int)roundf(bullet->position.y), bullet->width, bullet->height, BLACK);
        }
    }
}

void attackSprite(AttackEllipse *attack, Sprite *sprite, Weapon weapon[], Bullet *bullet) { // allows the player to attack and take health away from a sprite/npc

    if (attack->attackIndex == 3){
        if (bullet->isActive && sprite->health > 0 &&
            CheckCollisionRecs(
                (Rectangle){ bullet->position.x, bullet->position.y, bullet->width, bullet->height },
                (Rectangle){ sprite->position.x, sprite->position.y, sprite->width, sprite->height }
            )) {
            sprite->health -= weapon[attack->attackIndex].damageAmount;
            if (sprite->health < 0) sprite->health = 0;
            sprite->isEnemy = true; // turns an npc into an enemy if attacked
            bullet->isActive = false;
        }
    } else if (attack->attackIndex != 0){
        if (CheckCollisionRecs((Rectangle){ attack->circleCenter.x - attack->circleRadius, 
        attack->circleCenter.y - attack->circleRadius, attack->circleRadius * 2, attack->circleRadius * 2 },
        (Rectangle){ sprite->position.x, sprite->position.y, sprite->width, sprite->height })) {
        
            if (attack->isAttacking && attack->attackIndex != 0 && sprite->health > 0) {
                sprite->health -= weapon[attack->attackIndex].damageAmount;
                // playerAttack->isAttacking = false; // Reset attack state after hitting
                sprite->isEnemy = true; // turns an npc into an enemy if attacked
                if (sprite->health < 0) sprite->health = 0;
            }
        }
    } else {
        return;
    }
}

void renderSpriteHealth(AttackEllipse *attack, Sprite *sprite, int offsetX, int offsetY, int healthBarWidth, int healthBarHeight ) {
    if (sprite->health <= 0) return; // does not show health bar if sprite's health is 0

    float spriteHealthPercentage = (float)sprite->health / (float)sprite->healthMax; // divides health by max health to get percentage of health taken
    float spriteHealthBarWidth = spriteHealthPercentage * healthBarWidth; // takes the percentage of health gone to proportionally apply it to the healthbar

    // if player attack circle collides with the sprite, the health bar of the npc will appear over top of it
    if (CheckCollisionRecs((Rectangle){ attack->circleCenter.x - attack->circleRadius, 
        attack->circleCenter.y - attack->circleRadius, attack->circleRadius * 2, attack->circleRadius * 2 },
        (Rectangle){ sprite->position.x, sprite->position.y, sprite->width, sprite->height })) {

            // background for health bar \/
            DrawRectangle(sprite->position.x + offsetX, sprite->position.y + offsetY, healthBarWidth, healthBarHeight, DARKGRAY);
            // health bar itself \/
            DrawRectangle(sprite->position.x + offsetX, sprite->position.y + offsetY, (int)roundf(spriteHealthBarWidth), healthBarHeight, GREEN);
        }
}

// returns player's speed
float playerSpeed(Sprite *player){
    float dt = GetFrameTime();

    if (player->stamina <= 0){ // if stamina is less than or equal to zero, start recharging stamina
        player->isSpeedCharging = true;
    } /* else if (player->stamina >= 30) { // if stamina is
        player->isSpeedCharging = false;
    } */

    if (IsKeyDown(KEY_LEFT_SHIFT) && !player->isSpeedCharging){
        player->stamina -= 5 * dt;
        return player->sprintSpeed;
    } else if (!IsKeyDown(KEY_LEFT_SHIFT) && !player->isSpeedCharging){
        
        if (player->stamina < player->maxStamina) {
            player->stamina += player->speedRecharge * dt;
            if (player->stamina > player->maxStamina) {
                player->stamina = player->maxStamina;
            }

        }
        return player->defaultSpeed;

    } else if (player->isSpeedCharging){

        player->stamina += player->speedRecharge * dt;

        if (player->stamina >= player->maxStamina){
            player->stamina = player->maxStamina;
            player->isSpeedCharging = false;
        }
        return player->defaultSpeed;

    } else {
        return player->defaultSpeed;
    }
}

void renderPlayerStats(Sprite *player, int x, int y, int barWidth, int barHeight, Orientation orientation){
    // float spriteHealthPercentage = (float)player->health / (float)player->healthMax; // divides health by max health to get percentage of health taken
    // float spriteHealthBarWidth = spriteHealthPercentage * healthBarWidth; // takes the percentage of health gone to proportionally apply it to the healthbar
    
    // background for health bar \/
    DrawRectangle(x, y, barWidth, barHeight, DARKGRAY);
    // health bar itself \/
    DrawRectangle(x, y, (int)roundf(((float)player->health / (float)player->healthMax) * barWidth), barHeight, GREEN);

    switch(orientation){
        case HORIZONTAL:
            // background for health bar \/
            DrawRectangle(x + barWidth, y, barWidth, barHeight, DARKGRAY);
            // health bar itself \/
            if (player->isSpeedCharging == false) {
                DrawRectangle(x + barWidth, y, (int)roundf(((float)player->stamina / (float)player->maxStamina) * barWidth), barHeight, BLUE);
            } else if (player->isSpeedCharging == true) {
                DrawRectangle(x + barWidth, y, (int)roundf(((float)player->stamina / (float)player->maxStamina) * barWidth), barHeight, YELLOW);
            }
            break;
        case VERTICAL:
            // background for health bar \/
            DrawRectangle(x, y + barHeight, barWidth, barHeight, DARKGRAY);
            // health bar itself \/
            if (player->isSpeedCharging == false) {
                DrawRectangle(x, y + barHeight, (int)roundf(((float)player->stamina / (float)player->maxStamina) * barWidth), barHeight, BLUE);
            } else if (player->isSpeedCharging == true) {
                DrawRectangle(x, y + barHeight, (int)roundf(((float)player->stamina / (float)player->maxStamina) * barWidth), barHeight, YELLOW);
            }
            break;
        default:
            break;
    }
}

void enemyAttackSprite(AttackType attackType, Sprite *enemySprite, Sprite *playerSprite, 
                       AttackEllipse *attack, Bullet *bullet, float stopDistance, float stopDistanceOffset,
                       float rechargeSpeed1, float rechargeSpeed2, float rechargeSpeed3,
                       int *map, int mapHeight, int mapWidth, float tileWidth, float tileHeight,
                       const int *solidTiles, int solidTileCount){
    if (!enemySprite->isEnemy) return;
    float dt = GetFrameTime();

    switch (attackType){
        case PROJECTILE:
            if (enemySprite->health > 0) {
                    // Measure the direction and distance between the sprites' centers.
                    float deltaX = (playerSprite->position.x + playerSprite->width / 2.0f) -
                                (enemySprite->position.x + enemySprite->width / 2.0f);
                    float deltaY = (playerSprite->position.y + playerSprite->height / 2.0f) -
                                (enemySprite->position.y + enemySprite->height / 2.0f);
                    float distance = sqrtf(deltaX * deltaX + deltaY * deltaY);

                    // Stop within 40 pixels; otherwise move one step along each needed axis.
                    if (distance <= stopDistance) {
                        enemySprite->dirX = 0;
                        enemySprite->dirY = 0;
                    } else {
                        // Ignore subpixel alignment corrections to keep the facing animation stable.
                        enemySprite->dirX = fabsf(deltaX) > 1.0f ? (deltaX > 0.0f) - (deltaX < 0.0f) : 0;
                        enemySprite->dirY = fabsf(deltaY) > 1.0f ? (deltaY > 0.0f) - (deltaY < 0.0f) : 0;
                        // Ternary operator: (condition) ? value_if_true : value_if_false;
                    }

                    if (distance <= stopDistance + stopDistanceOffset && !attack->isCharging){
                        attack->animTimer = 0.0f;
                        attack->isAttacking = true;
                        bullet->position = (Vector2){
                            enemySprite->position.x + (enemySprite->width - bullet->width) / 2.0f,
                            enemySprite->position.y + (enemySprite->height - bullet->height) / 2.0f
                        };
                        bullet->origin = bullet->position;
                        bullet->isActive = true;
                        attack->isCharging = true;
                    }
                    if (attack->isCharging){
                        attack->animTimer += rechargeSpeed1 * dt;
                        if (attack->animTimer >= attack->rechargeAmount){
                            attack->animTimer = 0;
                            attack->isCharging = false;
                        }
                    }
            } else {
                attack->isCharging = false;
            }

            if (bullet->isActive) {
                if (attack->isAttacking) {
                    Vector2 bulletCenter = {
                        bullet->position.x + bullet->width / 2.0f,
                        bullet->position.y + bullet->height / 2.0f
                    };
                    Vector2 playerCenter = {
                        playerSprite->position.x + playerSprite->width / 2.0f,
                        playerSprite->position.y + playerSprite->height / 2.0f
                    };
                    Vector2 direction = Vector2Subtract(playerCenter, bulletCenter);
                    float directionLength = Vector2Length(direction);

                    if (directionLength > 0.0f) {
                        bullet->velocity = Vector2Scale(direction, bullet->speed / directionLength);
                    } else {
                        bullet->velocity = (Vector2){ 0.0f, 0.0f };
                    }
                    attack->isAttacking = false;
                }

                bullet->position.x += bullet->velocity.x * dt;
                bullet->position.y += bullet->velocity.y * dt;

                Rectangle bulletHitbox = {
                    bullet->position.x,
                    bullet->position.y,
                    (float)bullet->width,
                    (float)bullet->height
                };
                Rectangle playerHitbox = {
                    playerSprite->position.x,
                    playerSprite->position.y,
                    (float)playerSprite->width,
                    (float)playerSprite->height
                };
                Vector2 traveled = Vector2Subtract(bullet->position, bullet->origin);
                float maxDistance = Vector2Length(bullet->maxDistance);

                if (Vector2Length(traveled) >= maxDistance || checkTileCollision(bulletHitbox, map, mapHeight, 
                                                                                 mapWidth, tileWidth, tileHeight, solidTiles, solidTileCount)) {
                    bullet->isActive = false;
                } else if (CheckCollisionRecs(bulletHitbox, playerHitbox)) {
                    bullet->isActive = false;
                    playerSprite->health -= bullet->damageAmount;
                    if (playerSprite->health < 0) playerSprite->health = 0;
                }
            }
            break;
        case MID_RANGE:
            break;
        case CLOSE_RANGE:
            break;
        default:
            break;
        }
}

void enemyAttackSpriteRender(Bullet *bullet){
    if (bullet->isActive){
        DrawRectangle(
            (int)roundf(bullet->position.x),
            (int)roundf(bullet->position.y),
            bullet->width,
            bullet->height,
            BLACK
        );
    }
}

bool updateTextBox(TextBox *tb, Sprite *owner) {
    if (!tb->isActive){
        pause = false;
        return false;
    } 
    pause = true;

    float scrollOffsetY;
    if (IsKeyDown(KEY_LEFT_SHIFT)){
        scrollOffsetY = 3.0f;
    } else {
        scrollOffsetY = 1.0f;
    }

    tb->scrollWheel = GetMouseWheelMoveV();
    if (IsKeyPressed(KEY_SPACE)) {
        tb->isActive = false; // Deactivate the text box after finishing
        return true; // Finished on this exact frame
    } else if (IsKeyPressed(KEY_W)){
        tb->scrollWheel.y += scrollOffsetY;
    } else if (IsKeyPressed(KEY_S)){
        tb->scrollWheel.y -= scrollOffsetY;
    }
    return false;
}

void renderTextBox(TextBox *tb, Sprite *owner, const char *text, Font font, Vector2 mouse, Color textColor, Color outlineColor, Color backgroundColor) {
    if (!tb->isActive || text == NULL) return;

    Clay_SetLayoutDimensions((Clay_Dimensions){ 256, 144 });
    Clay_SetPointerState((Clay_Vector2){ mouse.x, mouse.y }, IsMouseButtonDown(MOUSE_BUTTON_LEFT));
    Clay_UpdateScrollContainers(true, (Clay_Vector2){ tb->scrollWheel.x, tb->scrollWheel.y }, GetFrameTime());

    Clay_BeginLayout();

    CLAY(CLAY_ID("DialogueOuterScreen"), { // This is the outermost container that covers the entire screen and allows for scrolling of the dialogue box
        .layout = {
            .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_GROW(0) },
            .padding = { 4, 4, 4, 4 },
            .childAlignment = { .y = CLAY_ALIGN_Y_BOTTOM }
        }
    }) {
        CLAY(CLAY_ID("DialogueBoxParent"), {
            .layout = {
                .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_FIXED(tb->boxHeight) },
                .layoutDirection = CLAY_TOP_TO_BOTTOM
            },
            .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a }
        }){
            CLAY(CLAY_ID("NameBox"), { // This is the actual dialogue box that contains the text and has a border
                    .layout = {
                        .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_FIXED(15) },
                        .padding = { 6, 6, 4, 4 },
                        .layoutDirection = CLAY_TOP_TO_BOTTOM,
                        .childAlignment = {
                        .x = CLAY_ALIGN_X_CENTER,
                        .y = CLAY_ALIGN_Y_CENTER
                        }
                    },
                    .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
                    .border = {
                        .color = { outlineColor.r, outlineColor.g, outlineColor.b, outlineColor.a },
                        .width = { 1, 1, 1, 0 } // first number is left, second is top, third is right, fourth is bottom
                    },
                    .clip = { .vertical = true, .childOffset = Clay_GetScrollOffset() }
                    }) { // This is the inner container that holds the text and allows for scrolling if the text exceeds the box size
                        Clay_String textToDisplay = {
                            .length = (int32_t)strlen(TextFormat("%s", owner->name)), // Calculate the length of the text string
                            .chars = TextFormat("%s", owner->name) // Pointer to the text string
                        };
                        CLAY_TEXT( // This is the text element that displays the actual dialogue text
                            textToDisplay,
                            CLAY_TEXT_CONFIG({
                                .fontId = 0,
                                .fontSize = tb->fontSize,
                                .letterSpacing = 1,
                                .lineHeight = 0,
                                .textColor = { textColor.r, textColor.g, textColor.b, textColor.a }
                            })
                        );
                    }
                    CLAY(CLAY_ID("DialogueBox"), { // This is the actual dialogue box that contains the text and has a border
                        .layout = {
                            .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_GROW(0) },
                            .padding = { 6, 6, 4, 4 },
                            .layoutDirection = CLAY_TOP_TO_BOTTOM
                        },
                        .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
                        .border = {
                            .color = { outlineColor.r, outlineColor.g, outlineColor.b, outlineColor.a },
                            .width = { 1, 1, 1, 1 }
                        },
                        .clip = { .vertical = true, .childOffset = Clay_GetScrollOffset() }
                    }) { // This is the inner container that holds the text and allows for scrolling if the text exceeds the box size
                        Clay_String textToDisplay = {
                            .length = (int32_t)strlen(text), // Calculate the length of the text string
                            .chars = text // Pointer to the text string
                        };
                        CLAY_TEXT( // This is the text element that displays the actual dialogue text
                            textToDisplay,
                            CLAY_TEXT_CONFIG({
                                .fontId = 0,
                                .fontSize = tb->fontSize,
                                .letterSpacing = 1,
                                .lineHeight = 0,
                                .textColor = { textColor.r, textColor.g, textColor.b, textColor.a }
                            })
                        );
                    }
        }
    }

    Clay_RenderCommandArray renderCommands = Clay_EndLayout(GetFrameTime());
    Clay_Raylib_Render(renderCommands, &font);
}

bool updateInputBox(InputBox *ib) {
    if (!ib->isActive || ib->textCount <= 0){
        pause = false;
        return false;
    } 

    pause = true;

    float scrollOffsetY;
    if (IsKeyDown(KEY_LEFT_SHIFT)){
        scrollOffsetY = 3.0f;
    } else {
        scrollOffsetY = 1.0f;
    }
    
    ib->scrollWheel = GetMouseWheelMoveV();
    if (IsKeyPressed(KEY_A)) {
        
        ib->i--;
        if (ib->i < 0) ib->i = ib->textCount - 1;
        ib->scrollWheel.x = 0.0f;
        ib->scrollWheel.y = 0.0f;
    } else if (IsKeyPressed(KEY_D)) {
        
        ib->i++;
        ib->scrollWheel.x = 0.0f;
        ib->scrollWheel.y = 0.0f;
        if (ib->i >= ib->textCount) ib->i = 0;
    } else if (IsKeyPressed(KEY_W)) {

        ib->scrollWheel.y += scrollOffsetY;
    } else if (IsKeyPressed(KEY_S)) {
        
        ib->scrollWheel.y -= scrollOffsetY;
    } else if (IsKeyPressed(KEY_SPACE)) {
        
        ib->isActive = false;
        return true; // Input box selection made on this exact frame
    }
    return false;
}

void renderInputBox(InputBox *ib, const char *text[], Font font, Vector2 mouse, Color textColor, Color outlineColor, Color backgroundColor) {
    if (!ib->isActive || ib->i < 0 || ib->i >= ib->textCount || text == NULL) return;

    Clay_SetLayoutDimensions((Clay_Dimensions){ 256, 144 });
    Clay_SetPointerState((Clay_Vector2){ mouse.x, mouse.y }, IsMouseButtonDown(MOUSE_BUTTON_LEFT));
    Clay_UpdateScrollContainers(true, (Clay_Vector2){ ib->scrollWheel.x, ib->scrollWheel.y }, GetFrameTime());

    Clay_BeginLayout();

    CLAY(CLAY_ID("DialogueOuterScreen"), { // This is the outermost container that covers the entire screen and allows for scrolling of the dialogue box
        .layout = {
            .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_GROW(0) },
            .padding = { 4, 4, 4, 4 },
            .childAlignment = { .y = CLAY_ALIGN_Y_BOTTOM }
        }
    }) {
        // Shared parent sets the 48px height and outer border for both sections
        CLAY(CLAY_ID("DialogueBoxParent"), {
            .layout = {
                .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_FIXED(ib->boxHeight) },
                .layoutDirection = CLAY_LEFT_TO_RIGHT
            },
            .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
            .border = {
                .color = { outlineColor.r, outlineColor.g, outlineColor.b, outlineColor.a },
                .width = { 1, 1, 1, 1 }
            }
        }){
            CLAY(CLAY_ID("DialogueTextScroll"), { // This is the actual dialogue box that contains the text and has a border
                .layout = {
                    .sizing = { CLAY_SIZING_GROW(0), CLAY_SIZING_GROW(0) },
                    .padding = { 6, 6, 4, 4 },
                    .layoutDirection = CLAY_LEFT_TO_RIGHT
                },
                .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
                .border = {
                    .color = { outlineColor.r, outlineColor.g, outlineColor.b, outlineColor.a },
                    .width = { 1, 1, 1, 1 }
                },
                .clip = { .vertical = true, .childOffset = Clay_GetScrollOffset() }
                }) { // This is the inner container that holds the text and allows for scrolling if the text exceeds the box size
                    Clay_String textToDisplay = {
                        .length = (int32_t)strlen(text[ib->i]), // Calculate the length of the text string
                        .chars = text[ib->i] // Pointer to the text string
                    };
                    CLAY_TEXT( // This is the text element that displays the actual dialogue text
                        textToDisplay,
                        CLAY_TEXT_CONFIG({
                            .fontId = 0,
                            .fontSize = ib->fontSize,
                            .letterSpacing = 1,
                            .lineHeight = 0,
                            .textColor = { textColor.r, textColor.g, textColor.b, textColor.a }
                        })
                    );
                }
                CLAY(CLAY_ID("SidePanelParent"), {
                    .layout = {
                        .sizing = { CLAY_SIZING_FIXED(60), CLAY_SIZING_FIXED(ib->boxHeight) },
                        .layoutDirection = CLAY_TOP_TO_BOTTOM
                    },
                    .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
                    .border = {
                        .color = { outlineColor.r, outlineColor.g, outlineColor.b, outlineColor.a },
                        .width = { 0, 1, 1, 1 } // first number is left, second is top, third is right, fourth is bottom
                    }
                    }) {
                    CLAY(CLAY_ID("DialogueSidePanel#ofAnswers"), {
                    .layout = {
                        .sizing = { CLAY_SIZING_FIXED(60), CLAY_SIZING_GROW(0) },
                        .childAlignment = {
                            .x = CLAY_ALIGN_X_CENTER,
                            .y = CLAY_ALIGN_Y_BOTTOM
                        }
                    },
                    .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
                    }) {
                    Clay_String textToDisplay = {
                        .length = (int32_t)strlen(TextFormat("%d / %d", ib->i + 1, ib->textCount)), // Calculate the length of the text string
                        .chars = TextFormat("%d / %d", ib->i + 1, ib->textCount) // Pointer to the text string
                    };
                    CLAY_TEXT( // This is the text element that displays the actual dialogue text
                        textToDisplay,
                        CLAY_TEXT_CONFIG({
                            .fontId = 0,
                            .fontSize = ib->fontSize,
                            .letterSpacing = 1,
                            .lineHeight = 0,
                            .textColor = { textColor.r, textColor.g, textColor.b, textColor.a }
                        })
                    );
                    }
                    CLAY(CLAY_ID("DialogueSidePanel#ofAnswers"), {
                    .layout = {
                        .sizing = { CLAY_SIZING_FIXED(60), CLAY_SIZING_GROW(0) },
                        .childAlignment = {
                            .x = CLAY_ALIGN_X_CENTER,
                            .y = CLAY_ALIGN_Y_CENTER
                        }
                    },
                    .backgroundColor = { backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a },
                    }) {
                    Clay_String textToDisplay = {
                        .length = (int32_t)strlen(TextFormat("< >")), // Calculate the length of the text string
                        .chars = TextFormat("< >") // Pointer to the text string
                    };
                    CLAY_TEXT( // This is the text element that displays the actual dialogue text
                        textToDisplay,
                        CLAY_TEXT_CONFIG({
                            .fontId = 0,
                            .fontSize = ib->fontSize,
                            .letterSpacing = 1,
                            .lineHeight = 0,
                            .textColor = { textColor.r, textColor.g, textColor.b, textColor.a }
                        })
                    );
                    }
            }
        }
    }

    Clay_RenderCommandArray renderCommands = Clay_EndLayout(GetFrameTime());
    Clay_Raylib_Render(renderCommands, &font);
}

// Load dialogue nodes and choices from a JSON file into a graph.
// Returns false if the file cannot be read, parsed, or has no "nodes" array.
bool loadDialogueJSON(DialogueGraph *dg, const char *filePath) {
    char *fileData = LoadFileText(filePath);
    if (fileData == NULL) return false;

    // Parse the file contents, then release the file buffer; cJSON owns its parsed data.
    cJSON *root = cJSON_Parse(fileData);
    UnloadFileText(fileData);
    if (root == NULL) return false;

    // The graph format requires a top-level array named "nodes".
    cJSON *nodesArr = cJSON_GetObjectItem(root, "nodes");
    if (!cJSON_IsArray(nodesArr)) {
        cJSON_Delete(root);
        return false;
    }

    // Allocate zero-initialized nodes and begin the conversation at the first one.
    int count = cJSON_GetArraySize(nodesArr);
    dg->nodes = calloc(count, sizeof(DialogueNode));
    dg->nodeCount = count;
    dg->currentNode = 0;

    // Copy each node's data out of the JSON tree. Missing optional fields get defaults.
    for (int i = 0; i < count; i++) {
        cJSON *n = cJSON_GetArrayItem(nodesArr, i);
        DialogueNode *dst = &dg->nodes[i];

        cJSON *id = cJSON_GetObjectItem(n, "id");
        cJSON *text = cJSON_GetObjectItem(n, "text");
        cJSON *next = cJSON_GetObjectItem(n, "next");
        cJSON *openNext = cJSON_GetObjectItem(n, "openNext");
        cJSON *action = cJSON_GetObjectItem(n, "action");

        dst->id = cJSON_IsNumber(id) ? id->valueint : i;
        dst->text = cJSON_IsString(text) ? strdup(text->valuestring) : NULL;
        dst->next = cJSON_IsNumber(next) ? next->valueint : -1;
        dst->openNext = cJSON_IsTrue(openNext);
        dst->action = cJSON_IsString(action) ? strdup(action->valuestring) : NULL;

        // Copy any choices attached to this node, including their destination and action.
        cJSON *choicesArr = cJSON_GetObjectItem(n, "choices");
        if (cJSON_IsArray(choicesArr)) {
            int cCount = cJSON_GetArraySize(choicesArr);
            dst->choiceCount = cCount;
            if (cCount > 0) {
                dst->choices = calloc(cCount, sizeof(DialogueChoice));
                for (int j = 0; j < cCount; j++) {
                    cJSON *c = cJSON_GetArrayItem(choicesArr, j);
                    cJSON *label = cJSON_GetObjectItem(c, "label");
                    cJSON *cNext = cJSON_GetObjectItem(c, "next");
                    cJSON *cOpen = cJSON_GetObjectItem(c, "openNext");
                    cJSON *cAction = cJSON_GetObjectItem(c, "action");

                    dst->choices[j].label = cJSON_IsString(label) ? strdup(label->valuestring) : NULL;
                    dst->choices[j].next = cJSON_IsNumber(cNext) ? cNext->valueint : -1;
                    dst->choices[j].openNext = cJSON_IsTrue(cOpen);
                    dst->choices[j].action = cJSON_IsString(cAction) ? strdup(cAction->valuestring) : NULL;
                }
            }
        }
    }

    cJSON_Delete(root);
    return true;
}

// Free all memory allocated for a loaded dialogue graph and clear its node storage.
void unloadDialogueJSON(DialogueGraph *dg) {
    for (int i = 0; i < dg->nodeCount; i++) {
        free(dg->nodes[i].text);
        free(dg->nodes[i].action);
        for (int j = 0; j < dg->nodes[i].choiceCount; j++) {
            free(dg->nodes[i].choices[j].label);
            free(dg->nodes[i].choices[j].action);
        }
        free(dg->nodes[i].choices);
    }
    free(dg->nodes);
    dg->nodes = NULL;
    dg->nodeCount = 0;
}

// Execute the action names currently supported by the dialogue system.
void runDialogueAction(const char *action, Sprite *player, Sprite *npc) {
    // Healing adds one health point but never exceeds the player's maximum health.
    if (strcmp(action, "heal_player") == 0) {
        if (player->health < player->healthMax) player->health += 1;
    }
}

// Advance dialogue and process player input while the player is near a living NPC.
void updateDialogue(DialogueGraph *dg, TextBox *tb, InputBox *ib, Sprite *player, Sprite *npc) {
    // Keep the HUD state correct even when this update returns early.
    disableAttackHud = tb->isActive || ib->isActive;

    // Dialogue is unavailable if the NPC is dead or the graph has no nodes.
    if (npc->health <= 0 || dg->nodeCount <= 0) return;

    // Require the player and NPC hitboxes to overlap before accepting dialogue input.
    Rectangle pRect = { player->position.x, player->position.y, player->width, player->height };
    Rectangle nRect = { npc->position.x, npc->position.y, npc->width - 4, npc->height - 4 };
    if (!CheckCollisionRecs(pRect, nRect)) return;

    DialogueNode *node = &dg->nodes[dg->currentNode];

    // When choices are visible, confirm the selected choice and follow its destination.
    if (ib->isActive) {
        if (updateInputBox(ib)) {
            DialogueChoice *picked = &node->choices[ib->i];
            if (picked->action != NULL) runDialogueAction(picked->action, player, npc);

            if (picked->next >= 0) {
                dg->currentNode = picked->next;
                // openNext controls whether the destination node appears immediately.
                if (picked->openNext) {
                    tb->isActive = (dg->nodes[dg->currentNode].text != NULL);
                    ib->isActive = !tb->isActive;
                    if (ib->isActive) {
                        ib->i = 0;
                        ib->textCount = dg->nodes[dg->currentNode].choiceCount;
                    }
                } else {
                    tb->isActive = false;
                    ib->isActive = false;
                }
            } else {
                // A choice without a valid destination ends the current dialogue.
                tb->isActive = false;
                ib->isActive = false;
            }
        }
    } else if (tb->isActive) {
        // Once the current text finishes, show its choices, continue to its next node,
        // or close the text box if the node has no continuation.
        if (updateTextBox(tb, npc)) {
            if (node->choiceCount > 0) {
                ib->isActive = true;
                ib->i = 0;
                ib->textCount = node->choiceCount;
            } else if (node->next >= 0) {
                dg->currentNode = node->next;
                tb->isActive = node->openNext && (dg->nodes[dg->currentNode].text != NULL);
            } else {
                tb->isActive = false;
            }
        }
    } else if (IsKeyPressed(KEY_E)) {
        // Pressing E starts the current node and runs its optional action.
        if (node->action != NULL) runDialogueAction(node->action, player, npc);
        if (node->text != NULL) {
            tb->isActive = true;
        } else if (node->choiceCount > 0) {
            ib->isActive = true;
            ib->i = 0;
            ib->textCount = node->choiceCount;
        }
    }

    // Dialogue may have opened or closed during this update.
    disableAttackHud = tb->isActive || ib->isActive;
}

// Draw the current node's text and, when active, its selectable choice labels.
void renderDialogue(const DialogueGraph *dg, TextBox *tb, InputBox *ib, Sprite *npc, Font font, Vector2 mouse, Color textColor, Color choiceColor, Color outlineColor, Color backgroundColor) {
    if (dg->nodeCount <= 0) return;
    DialogueNode *node = &dg->nodes[dg->currentNode];

    // Render text only while its text box is active and the node has text.
    if (tb->isActive && node->text != NULL) {
        renderTextBox(tb, npc, node->text, font, mouse, textColor, outlineColor, backgroundColor);
    }

    if (ib->isActive && node->choiceCount > 0) {
        // Build the label list expected by renderInputBox, capped at its 16-entry buffer.
        const char *labels[16];
        int maxChoices = node->choiceCount < 16 ? node->choiceCount : 16;
        for (int i = 0; i < maxChoices; i++) {
            labels[i] = node->choices[i].label;
        }
        renderInputBox(ib, labels, font, mouse, choiceColor, outlineColor, backgroundColor);
    }
}

void updateCamera(Camera2D *camera, Sprite *target, int screenWidth, int screenHeight, int mapWidth, int mapHeight, float tileWidth, float tileHeight) {
    // Center the camera on the middle of the sprite
    float targetX = target->position.x + (target->width * 0.5f);
    float targetY = target->position.y + (target->height * 0.5f);

    float halfScreenW = screenWidth * 0.5f;
    float halfScreenH = screenHeight * 0.5f;

    float mapPixelW = mapWidth * tileWidth;
    float mapPixelH = mapHeight * tileHeight;

    // Clamp camera X so it doesn't show black space past the left/right edges of the map
    if (mapPixelW <= screenWidth) {
        targetX = mapPixelW * 0.5f;
    } else {
        if (targetX < halfScreenW) targetX = halfScreenW;
        if (targetX > mapPixelW - halfScreenW) targetX = mapPixelW - halfScreenW;
    }

    // Clamp camera Y so it doesn't show black space past the top/bottom edges of the map
    if (mapPixelH <= screenHeight) {
        targetY = mapPixelH * 0.5f;
    } else {
        if (targetY < halfScreenH) targetY = halfScreenH;
        if (targetY > mapPixelH - halfScreenH) targetY = mapPixelH - halfScreenH;
    }

    // Round to whole pixels to prevent tile seams and sprite shimmer
    camera->target = (Vector2){ roundf(targetX), roundf(targetY) };
    camera->offset = (Vector2){ halfScreenW, halfScreenH };
    camera->rotation = 0.0f;
    camera->zoom = 1.0f;
}

bool checkTileCollision(Rectangle hitbox, int *map, int mapHeight, int mapWidth, float tileWidth, float tileHeight, const int *solidTiles, int solidTileCount) {
    if (map == NULL || solidTiles == NULL || solidTileCount <= 0) return false;

    // Convert hitbox edges into tile grid coordinates (subtract small epsilon on right/bottom edges)
    int leftTile   = (int)floorf(hitbox.x / tileWidth); // Left edge of hitbox determined by dividing hitbox.x by tileWidth and flooring the result to get the tile index because the hitbox may not be perfectly aligned with the tile grid
    int rightTile  = (int)floorf((hitbox.x + hitbox.width - 0.01f) / tileWidth); // Right edge of hitbox determined by dividing hitbox.x + hitbox.width by tileWidth and flooring the result to get the tile index because the hitbox may not be perfectly aligned with the tile grid
    int topTile    = (int)floorf(hitbox.y / tileHeight); // Top edge of hitbox determined by dividing hitbox.y by tileHeight and flooring the result to get the tile index because the hitbox may not be perfectly aligned with the tile grid
    int bottomTile = (int)floorf((hitbox.y + hitbox.height - 0.01f) / tileHeight); // Bottom edge of hitbox determined by dividing hitbox.y + hitbox.height by tileHeight and flooring the result to get the tile index because the hitbox may not be perfectly aligned with the tile grid

    // Treat out-of-bounds map edges as solid
    if (leftTile < 0 || rightTile >= mapWidth || topTile < 0 || bottomTile >= mapHeight) {
        return true;
    }

    // Check every tile overlapped by the hitbox
    for (int y = topTile; y <= bottomTile; y++) {
        for (int x = leftTile; x <= rightTile; x++) {
            int tileID = map[(y * mapWidth) + x];

            for (int i = 0; i < solidTileCount; i++) {
                if (tileID == solidTiles[i]) {
                    return true;
                }
            }
        }
    }

    return false;
}

Rectangle getSpriteHitbox(Sprite *sprite) {
    // Feet hitbox (10x6 at the bottom center of the 16x16 sprite)
    return (Rectangle){
        sprite->position.x + sprite->hitboxOffset.x,
        sprite->position.y + sprite->hitboxOffset.y,
        sprite->hitboxSize.x,
        sprite->hitboxSize.y
    };
}

bool checkSpriteCollision(Rectangle hitbox, const Sprite *self, Sprite *sprites[], int spriteCount) {
    if (sprites == NULL || spriteCount <= 0) return false;

    for (int i = 0; i < spriteCount; i++) {
        Sprite *other = sprites[i];
        // Skip null entries and skip checking collision against itself
        if (other == NULL || other == self || other->health <= 0) continue;

        Rectangle otherHitbox = getSpriteHitbox(other);
        if (CheckCollisionRecs(hitbox, otherHitbox)) {
            return true;
        }
    }

    return false;
}

void moveSprite(Sprite *sprite, int *map, int mapHeight, int mapWidth, float tileWidth, float tileHeight, const int *solidTiles, int solidTileCount, Sprite *sprites[], int spriteCount) {
    if (sprite->health <= 0) return;
    
    float dt = GetFrameTime();

    if (sprite->dirX != 0 || sprite->dirY != 0) {
        // Normalize diagonal movement so diagonal speed matches cardinal speed
        float len = sqrtf((float)(sprite->dirX * sprite->dirX + sprite->dirY * sprite->dirY));
        float velX = (sprite->dirX / len) * sprite->speed * dt;
        float velY = (sprite->dirY / len) * sprite->speed * dt;

        // 1. Move and check X axis against both solid tiles and other sprites
        float nextX = sprite->position.x + velX;
        Rectangle hitboxX = { nextX + sprite->hitboxOffset.x, sprite->position.y + sprite->hitboxOffset.y, sprite->hitboxSize.x, sprite->hitboxSize.y };
        if (!checkTileCollision(hitboxX, map, mapHeight, mapWidth, tileWidth, tileHeight, solidTiles, solidTileCount) &&
            !checkSpriteCollision(hitboxX, sprite, sprites, spriteCount)) {
            sprite->position.x = nextX;
        }

        // 2. Move and check Y axis against both solid tiles and other sprites
        float nextY = sprite->position.y + velY;
        Rectangle hitboxY = { sprite->position.x + sprite->hitboxOffset.x, nextY + sprite->hitboxOffset.y, sprite->hitboxSize.x, sprite->hitboxSize.y };
        if (!checkTileCollision(hitboxY, map, mapHeight, mapWidth, tileWidth, tileHeight, solidTiles, solidTileCount) &&
            !checkSpriteCollision(hitboxY, sprite, sprites, spriteCount)) {
            sprite->position.y = nextY;
        }

        // Check vertical first so diagonal movement displays Up (1) or Down (0)
        if (sprite->dirY > 0)      sprite->spriteIndex.x = 0.0f; // Down
        else if (sprite->dirY < 0) sprite->spriteIndex.x = 1.0f; // Up
        else if (sprite->dirX < 0) sprite->spriteIndex.x = 2.0f; // Left
        else if (sprite->dirX > 0) sprite->spriteIndex.x = 3.0f; // Right

        // Note: if you want per-sprite animation timers later, add `float animTimer` to Sprite
        static float animTimer = 0.0f;
        animTimer += dt;
        if (animTimer >= sprite->animTimerMax) {
            animTimer = 0.0f;
            sprite->moveFrameCurrent += 1;
            if (sprite->moveFrameCurrent >= sprite->moveFrameCount) sprite->moveFrameCurrent = 1;
        }
        sprite->spriteIndex.y = (float)sprite->moveFrameCurrent;
    } else {
        // Idle standing frame (row 0) while keeping last faced direction
        sprite->spriteIndex.y = 0.0f;
    }
}

void movePlayer(Sprite *player, int *map, int mapHeight, int mapWidth, float tileWidth, float tileHeight, const int *solidTiles, int solidTileCount, Sprite *sprites[], int spriteCount) {
    player->dirX = 0;
    player->dirY = 0;
    
    if (IsKeyDown(KEY_A)) player->dirX -= 1;
    if (IsKeyDown(KEY_D)) player->dirX += 1;
    if (IsKeyDown(KEY_W)) player->dirY -= 1;
    if (IsKeyDown(KEY_S)) player->dirY += 1;

    moveSprite(player, map, mapHeight, mapWidth, tileWidth, tileHeight, solidTiles, solidTileCount, sprites, spriteCount);
}