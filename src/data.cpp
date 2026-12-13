//All Variable Declaration here
#include "data.hpp"

namespace AppData
{
    char var_programName[]{"Dapper Dasher"};
    const int 
    var_window_width{800},
    var_window_height{600};
    int 
    var_returnValue{0}, 
    var_targetFPS{60};

    float delta_time{0},time_timer{0};

    bool var_FBF{false}; //REMEMEBR ON START SHULD BE "false"!!!
}

namespace GameData
{
    int arr_SavedData[]{0,0,0,0,0};
    bool 
    b_player_on_ground{true},
    b_isPlayerHitMaxJump{true};

    // Rectangle Data:
    int 
    var_rectangle_posX{AppData::var_window_width/2 - static_cast<int>(rec_playerSprite.width)},
    var_rectangle_posY{AppData::var_window_height - static_cast<int>(rec_playerSprite.height)},
    var_player_doubleJump{0}, // IF 0 False | IF 1 Fasle | If 2 True
    var_rectangle_velocity{5},
    // GravityData
    var_gravityForce{0};
    float var_gravityAdder{0.1};

    //Nebula Spawn System
    int neb_amount{3}; // min value 1 | max value == AppData::var_window_height/100 | 4 will be max to kill the player 
    int neb_spawnSeed{3}; // min value 1 | max 2 | if no case default 1 look

    //HitBoxes (X,Y)
    Vector2
    var_nebulaHITBOX_vecA[AppData::var_window_height/100]{},
    var_nebulaHITBOX_vecB[AppData::var_window_height/100]{},
    var_nebulaHITBOX_vecC[AppData::var_window_height/100]{},
    var_nebulaHITBOX_vecD[AppData::var_window_height/100]{},

    var_playerHITBOX_vecA{0,0},
    var_playerHITBOX_vecB{0,0},
    var_playerHITBOX_vecC{0,0},
    var_playerHITBOX_vecD{0,0};

    //Other (Position,Sprites,textures,Sounds,etc.)
    Vector2 vec2_playerPosition{0,0}; // DrawTextureRec Position 
    Rectangle rec_playerSprite{0,0,128,128}; // DrawTextureRec Source 

    Vector2 vec2_nebulaPosition[AppData::var_window_height/100]{};
    Rectangle rec_nebulaSprite;

    Vector2 
    vec2_FarBuilding[2]{{0,0},{840,0}},
    vec2_ForeGround[2]{{0,50},{1056,50}};

    Sound 
    sfx_Jump,
    sfx_Dead,
    sfx_Win;

    Texture2D 
    txt_SHEET_SCARFY,
    txt_BG_FOREGROUND,
    txt_BG_FARBUILDING,
    txt_BG_BACKBUILDING,
    txt_SHEET_NEBULA;

    void F_ShitLoader()
    {
        //OLD_FIX: Raylib's Load doesn't like my VooDoo "data.cpp" that much so I need to load this mfs here
        //NEW_FIX: Maybe not...
        GameData::sfx_Jump=LoadSound(SFX_JUMP); // Loading Sound
        GameData::sfx_Dead=LoadSound(SFX_DEAD); // Loading Sound
        GameData::sfx_Win=LoadSound(SFX_WIN); // Loading Sound
        GameData::txt_SHEET_SCARFY={LoadTexture(SPR_SHEET_SCARFY)}, // Loading Textures
        GameData::txt_BG_FOREGROUND={LoadTexture(SPR_BG_FOREGROUND)}, // Loading Textures
        GameData::txt_BG_FARBUILDING={LoadTexture(SPR_BG_FARBUILDING)}, // Loading Textures
        GameData::txt_BG_BACKBUILDING={LoadTexture(SPR_BG_BACKBUILDING)}, // Loading Textures
        GameData::txt_SHEET_NEBULA={LoadTexture(SPR_SHEET_NEBULA)}; // Loading Textures
        rec_nebulaSprite = {0,0,static_cast<float>(txt_SHEET_NEBULA.width/8),static_cast<float>(txt_SHEET_NEBULA.height/8)}; //Must be here :P
    }
    void F_ShitUnloader()
    {
        UnloadSound(GameData::sfx_Jump); // Unloading Sound
        UnloadSound(GameData::sfx_Dead); // Unloading Sound
        UnloadSound(GameData::sfx_Win); // Unloading Sound
        UnloadTexture(GameData::txt_SHEET_SCARFY); // Unloading Textures
        UnloadTexture(GameData::txt_BG_FOREGROUND); // Unloading Textures
        UnloadTexture(GameData::txt_BG_FARBUILDING); // Unloading Textures
        UnloadTexture(GameData::txt_BG_BACKBUILDING); // Unloading Textures
        UnloadTexture(GameData::txt_SHEET_NEBULA); // Unloading Textures
    }
}