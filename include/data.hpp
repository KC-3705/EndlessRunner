#include "raylib.h"
#include "string.h"

//NOTE: UNCOMMENT IF...
//Debug
/*
//Audio
#define SFX_JUMP {"../audio/sfx/jump_short.wav"}
#define SFX_DEAD {"../audio/sfx/explosion_large.wav"}
#define SFX_WIN {"../audio/sfx/brass_positive_long.wav"}

//TXT
#define SPR_SHEET_SCARFY {"../textures/scarfy.png"}
#define SPR_BG_FOREGROUND {"../textures/foreground.png"}
#define SPR_BG_FARBUILDING {"../textures/far-buildings.png"}
#define SPR_BG_BACKBUILDING {"../textures/back-buildings.png"}
#define SPR_SHEET_NEBULA {"../textures/12_nebula_spritesheet.png"}
//*/

//Relase 
//*
//Audio
#define SFX_JUMP {"audio/sfx/jump_short.wav"}
#define SFX_DEAD {"audio/sfx/explosion_large.wav"}
#define SFX_WIN {"audio/sfx/brass_positive_long.wav"}

//TXT
#define SPR_SHEET_SCARFY {"textures/scarfy.png"}
#define SPR_BG_FOREGROUND {"textures/foreground.png"}
#define SPR_BG_FARBUILDING {"textures/far-buildings.png"}
#define SPR_BG_BACKBUILDING {"textures/back-buildings.png"}
#define SPR_SHEET_NEBULA {"textures/12_nebula_spritesheet.png"}
//*/
namespace AppData
{
    extern char var_programName[];
    extern const int 
    var_window_width,
    var_window_height;
    extern int 
    var_returnValue,
    var_targetFPS;

    extern float 
    delta_time,
    time_timer;

    extern bool var_FBF;
}

namespace GameData
{
    extern int arr_SavedData[]; /* 
                                    NOTE:
                                    Index 0: var_rectangle_posY Value
                                    Index 1: Max small var_rectangle_posY Value
                                    Index 2: Index 1 - Value
                                    Index 3: Free
                                */
    extern bool 
    b_player_on_ground,
    b_isPlayerHitMaxJump;
    // Rectangle Data:
    extern int 
    var_rectangle_posX,
    var_rectangle_posY,
    var_player_doubleJump,
    var_rectangle_velocity,
    // GravityData
    var_gravityForce;
    extern float var_gravityAdder;

    extern int neb_amount;
    extern int neb_spawnSeed;
    extern Vector2
    var_nebulaHITBOX_vecA[],
    var_nebulaHITBOX_vecB[],
    var_nebulaHITBOX_vecC[],
    var_nebulaHITBOX_vecD[],

    var_playerHITBOX_vecA,
    var_playerHITBOX_vecB,
    var_playerHITBOX_vecC,
    var_playerHITBOX_vecD;

    extern Vector2 vec2_playerPosition;
    extern Rectangle rec_playerSprite;

    extern Vector2 vec2_nebulaPosition[];
    extern Rectangle rec_nebulaSprite;

    extern Vector2 
    vec2_FarBuilding[],
    vec2_ForeGround[];

    // Declaring Variable/Space for Sound
    extern Sound 
    sfx_Jump,
    sfx_Dead,
    sfx_Win;  
    // Declaring Variable/Space for Textures
    extern Texture2D 
    txt_SHEET_SCARFY,
    txt_BG_FOREGROUND,
    txt_BG_FARBUILDING,
    txt_BG_BACKBUILDING,
    txt_SHEET_NEBULA;

    void F_ShitLoader(),F_ShitUnloader();
}

