// Main APP Code File.
// IF you see "DEBUG" comment you can ignor it (Its just for DEBUGing)
#include "main.hpp"

int main()
{
    if(GameData::neb_amount < 0){GameData::neb_amount= 0;}
    if(GameData::neb_amount > AppData::var_window_height/100){GameData::neb_amount= AppData::var_window_height/100;}
    
    AppData::var_returnValue= -1;

    InitWindow(AppData::var_window_width,AppData::var_window_height,AppData::var_programName);
    InitAudioDevice(); // IF We Want to use Audio
    
    GameData::F_ShitLoader(); // Well Its work rn

    GameData::arr_SavedData[0] = GameData::var_rectangle_posY;
    GameData::arr_SavedData[1] = GameData::var_rectangle_posY - GameData::txt_SHEET_SCARFY.height-GameData::txt_SHEET_SCARFY.height/2;
    GameData::arr_SavedData[3] = GameData::vec2_FarBuilding[1].x;
    GameData::arr_SavedData[4] = GameData::vec2_ForeGround[1].x;

    std::cout << "Program is Running! \n"; // DEBUG: Program is Open
    //PlaySound(GameData::sfx_Win); //DEBUG: Audio is Working

    F_Randomizer(10);

    while (!WindowShouldClose()) // WindowShouldClose() == false
    {
        if(AppData::var_returnValue == -1){AppData::var_returnValue = 0;}

        if(AppData::var_FBF==true){SetTargetFPS(1);}
        else {SetTargetFPS(AppData::var_targetFPS);}

        F_DrawPipeLine();
    }
    std::cout << "Program Closed. RETRUN: " 
    << AppData::var_returnValue << " " 
    << (AppData::var_returnValue==1 ? "PLAYER LOOSE" : "") 
    << (AppData::var_returnValue==2 ? "PLAYER WIN" : "") 
    <<"\n";

    GameData::F_ShitUnloader();

    CloseAudioDevice(); // IF We Want to not use Audio Anymore
    CloseWindow();

    // AppData::var_returnValue States
    // var_returnValue == -1    | Program crash before loading something :c
    // var_returnValue == 0     | Program Launch and Close by User
    // var_returnValue == 1     | Program Ended Succesfully by LOOSE
    // var_returnValue == 2     | Program Ended Succesfully by WIN
    return AppData::var_returnValue;
}