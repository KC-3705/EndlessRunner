//NOTE: Remember Kids If something not work... just say: "Its not a bug Its a feature" ~ Todd Haward
#include "main.hpp"

using namespace GameData;

void F_DrawPipeLine()
{
    BeginDrawing();
    ClearBackground(WHITE); // fix: flickering problems
    if(GetFPS()%AppData::var_targetFPS > 0){DrawText("LOADING",AppData::var_window_width/3.5,AppData::var_window_height/3,64,ORANGE);}
    if(AppData::var_returnValue >= 1)
    {
        F_DrawBG();
        DrawText("Press [Esc] to Quit",AppData::var_window_width/3.5,AppData::var_window_height/2,32,ORANGE);
        if(AppData::var_returnValue == 1) 
        {
            DrawText("YOU LOOSE!!!",AppData::var_window_width/4,AppData::var_window_height/3,66,BLACK); //Back
            DrawText("YOU LOOSE!!!",AppData::var_window_width/4,AppData::var_window_height/3,64,RED); //Front
        }
        if(AppData::var_returnValue == 2) 
        {
            DrawText("YOU WIN!",AppData::var_window_width/4,AppData::var_window_height/3,66,BLACK);
            DrawText("YOU WIN!",AppData::var_window_width/4,AppData::var_window_height/3,64,GREEN);
        }
    }
    else
    {
        AppData::delta_time = GetFrameTime();
        AppData::time_timer += AppData::delta_time;

        /////////////////////////////////////////Chainging Animations//////////////////////////////////////////
        //PLAYER
        if(rec_playerSprite.x >= txt_SHEET_SCARFY.width || rec_playerSprite.x < 0) //Reset Player Sprite
            rec_playerSprite.x=0;
        if(AppData::time_timer > 0.2 && b_player_on_ground) //Change sprite for Player
            rec_playerSprite.x += rec_playerSprite.width;

        if(!b_player_on_ground) //Change sprite for Player if Jump
        {
            if(rec_playerSprite.x < 384)
                rec_playerSprite.x = 0;
            else
                rec_playerSprite.x = 512;
        }
            
        //NEBULA
        if(rec_nebulaSprite.x >= txt_SHEET_NEBULA.width || rec_nebulaSprite.x < 0) //Reset Nebula Sprite
            rec_nebulaSprite.x=0;
        if(AppData::time_timer > 0.2) //Change sprite for nebula
            rec_nebulaSprite.x += rec_nebulaSprite.width;
        
        //BG Looping
        for(uint a{}; a <= 1;a++)
        {
            //std::cout << "FarBuilding Looping: [0]:" << vec2_FarBuilding[0].x << " [1]:" << vec2_FarBuilding[1].x << std::endl; //DEBUG
            if(vec2_FarBuilding[a].x < -840) {vec2_FarBuilding[a].x = arr_SavedData[3];}
            else {vec2_FarBuilding[a].x--;}

            //std::cout << "ForeGround Looping: [0]:" << vec2_ForeGround[0].x << " [1]:" << vec2_ForeGround[1].x << std::endl; //DEBUG
            if(vec2_ForeGround[a].x < -1050) {vec2_ForeGround[a].x = arr_SavedData[4];}
            else {vec2_ForeGround[a].x--;}
        }   
        /////////////////////////////////////////////////RENDER LAYER////////////////////////////////////////////////////
        
        F_DrawBG();
        
        //About DrawTextureRec
        /*
            Its better version of DrawTexture Function.
            It Contains:
            texture - Full Sprite What we going to use 
            source - Part of "texture" (4 arguemnts X,Y,Width,Height)
                    X&Y are Sprite Position
                    Width&Height are How big Sprite Sheet is (If our sprite doesnt have Colums of sprites Height can be The same us File | But Width must be devide by numbers of sprites)
            position - Where This Sprite Shuld Be
            color - post proces color of sprite (if WHITE og colors of sprite)
        */
        for(uint a{};a <= neb_amount-1; a++)
        {
            DrawTextureRec(txt_SHEET_NEBULA,rec_nebulaSprite,vec2_nebulaPosition[a],WHITE); //NEBULA SPRITE
        }
        
        DrawTextureRec(txt_SHEET_SCARFY,rec_playerSprite,vec2_playerPosition,RED); //PLAYER SPRITE
        F_GameplayPipeLine();

        if(AppData::time_timer > 0.2){AppData::time_timer = 0;}
    }

    EndDrawing();
}

int F_GameplayPipeLine()
{
    //////////////////////////////////////NEBULA///////////////////////////////////////////
    for(uint a{};a <= neb_amount-1; a++)
    {
        switch(neb_spawnSeed)
        {
            case 1: //HI-WALL
            {
                F_Randomizer(neb_spawnSeed);
                if(a <= 2)
                {
                    if(vec2_nebulaPosition[a].y == 0 || vec2_nebulaPosition[a].x < -rec_nebulaSprite.width)
                    {
                        vec2_nebulaPosition[a].x = AppData::var_window_width + rec_nebulaSprite.width;
                        vec2_nebulaPosition[a].y = AppData::var_window_height - rec_nebulaSprite.height*(a+1);
                    }
                }
                F_Randomizer(neb_spawnSeed);
                break;
            }
            case 2: //Long-Fence 
            {
                F_Randomizer(neb_spawnSeed);
                if(a <= 2)
                {
                    if(vec2_nebulaPosition[a].y == 0 || vec2_nebulaPosition[a].x < -rec_nebulaSprite.width)
                    {
                    vec2_nebulaPosition[a].x = AppData::var_window_width + rec_nebulaSprite.width+(a*rec_nebulaSprite.width);
                    vec2_nebulaPosition[a].y = AppData::var_window_height - rec_nebulaSprite.height;
                    }
                }
                break;
            }
            case 3: //Down-NO 2 MID-Up
            {
                F_Randomizer(neb_spawnSeed);
                if(a < 2)
                {
                    //SET Starting Poss (from (0,0) to this)
                    if(vec2_nebulaPosition[a].y == 0 || vec2_nebulaPosition[a].x < -rec_nebulaSprite.width)
                    {
                        vec2_nebulaPosition[a].x = AppData::var_window_width + rec_nebulaSprite.width;
                        vec2_nebulaPosition[a].y = AppData::var_window_height - rec_nebulaSprite.height*(a+1);
                    } 
                }
                break;
            }
            case 4: 
            {
                F_Randomizer(neb_spawnSeed);
                if(vec2_nebulaPosition[a].y == 0 || vec2_nebulaPosition[a].x < -rec_nebulaSprite.width)
                {
                    vec2_nebulaPosition[a].x = AppData::var_window_width + rec_nebulaSprite.width+(a*90);
                    vec2_nebulaPosition[a].y = AppData::var_window_height - rec_nebulaSprite.height - (a*65);
                } 
                break;
            }
            default:
            {
                F_Randomizer(10); //ReRoll
                break;              
            }
        }
        //Nebula's Velocity/Speed
        vec2_nebulaPosition[a].x -= 128.0*AppData::delta_time;
    }
    //////////////////////////////////////////////////////////////////////////////////////

    //////////////////////////////////////PLAYER//////////////////////////////////////////
    F_InputSystem(); //All input magic here :3
    if (!b_isPlayerHitMaxJump && var_player_doubleJump > 0)
    {
        var_rectangle_posY -= var_rectangle_velocity;
        if(var_player_doubleJump == 2)
            b_isPlayerHitMaxJump={var_rectangle_posY < arr_SavedData[2]};
        else
            b_isPlayerHitMaxJump={var_rectangle_posY < arr_SavedData[1]};
    }

    //Gravitation for Player 
    var_rectangle_posY += var_gravityForce;
    if(!b_player_on_ground){var_gravityForce = 1;}
    if(b_isPlayerHitMaxJump)
    {
        var_gravityAdder += 0.05;
        if(var_gravityForce > 1){var_gravityForce == 1;}
        else{var_gravityForce += static_cast<int>(var_gravityAdder);}
        
        if(var_rectangle_posY > arr_SavedData[0])
        {
            var_rectangle_posY = arr_SavedData[0]; 
            b_player_on_ground = true; 
            b_isPlayerHitMaxJump=false; 
            var_player_doubleJump = 0;
            var_gravityAdder = 0.1;
            var_gravityForce = 0;
        }
    }
    vec2_playerPosition={static_cast<float>(var_rectangle_posX),static_cast<float>(var_rectangle_posY)}; //NOTE: OLD AF Variables for X&Y
    //////////////////////////////////////////////////////////////////////////////////////

    ////////////////////////////////////////////HITBOX//////////////////////////////////////////
    //NOTE: I HOPE I WILL NEVER WRITE HITBOXES AGAIN !!!!!!
    /*Vector Hitbox
        A------C
        |      |
        |      |
        B------D 
    */

    /*Player&Vector Hitbox Coleration
        A------C 274    A------C 800 (PLA:C > NEB:A && PLA:A > NEB:A or )
        |      |        |      |
        | PLA  |        |  NEB |
        B------D        B------D
    */

    var_playerHITBOX_vecA = {vec2_playerPosition.x+60 ,0};
    var_playerHITBOX_vecC = {vec2_playerPosition.x+90 ,0};
    var_playerHITBOX_vecD = {0, vec2_playerPosition.y+rec_playerSprite.height-85};
    var_playerHITBOX_vecB = {0, vec2_playerPosition.y+rec_playerSprite.height-85};

    for(uint a{};a <= neb_amount-1; a++)
    {
        var_nebulaHITBOX_vecA[a] = {vec2_nebulaPosition[a].x,vec2_nebulaPosition[a].y}; //Left Up
        var_nebulaHITBOX_vecC[a] = {vec2_nebulaPosition[a].x+100,vec2_nebulaPosition[a].y}; //Right Up
        var_nebulaHITBOX_vecB[a] = {vec2_nebulaPosition[a].x,vec2_nebulaPosition[a].y+rec_nebulaSprite.height}; //Left Down
        var_nebulaHITBOX_vecD[a] = {vec2_nebulaPosition[a].x+100,vec2_nebulaPosition[a].y+rec_nebulaSprite.height}; //Right Down
        if
        ((var_playerHITBOX_vecC.x <= var_nebulaHITBOX_vecC[a].x && var_playerHITBOX_vecC.x >= var_nebulaHITBOX_vecA[a].x
            && var_playerHITBOX_vecB.y >= var_nebulaHITBOX_vecA[a].y && var_playerHITBOX_vecD.y >= var_nebulaHITBOX_vecC[a].y
            && var_playerHITBOX_vecB.y <= var_nebulaHITBOX_vecB[a].y && var_playerHITBOX_vecD.y <= var_nebulaHITBOX_vecD[a].y) 
            || (var_playerHITBOX_vecC.x >= var_nebulaHITBOX_vecC[a].x && var_playerHITBOX_vecA.x <= var_nebulaHITBOX_vecC[a].x
                && var_playerHITBOX_vecB.y >= var_nebulaHITBOX_vecA[a].y && var_playerHITBOX_vecD.y >= var_nebulaHITBOX_vecC[a].y
                && var_playerHITBOX_vecB.y <= var_nebulaHITBOX_vecB[a].y && var_playerHITBOX_vecD.y <= var_nebulaHITBOX_vecD[a].y)
        )
        {printf("DIED\n");PlaySound(sfx_Dead);AppData::var_returnValue=1; std::cout << "DIE BY NEBULA a=" << a << ": \n";} //DEBUG
        
        //DEBUG: Checks Horror 
        /*
        std::cout << "a=" << a << ": \n"
        std::cout << var_playerHITBOX_vecC.x << " <= " << var_nebulaHITBOX_vecC[a].x << " is " << (var_playerHITBOX_vecC.x <= var_nebulaHITBOX_vecC[a].x) << "\n";
        std::cout << var_playerHITBOX_vecC.x << " >= " << var_nebulaHITBOX_vecA[a].x  << " is " << (var_playerHITBOX_vecC.x >= var_nebulaHITBOX_vecA[a].x) << "\n";
        std::cout << var_playerHITBOX_vecB.y << " >= " << var_nebulaHITBOX_vecA[a].y << " is " << (var_playerHITBOX_vecB.y >= var_nebulaHITBOX_vecA[a].y) << "\n";
        std::cout << var_playerHITBOX_vecD.y << " >= " << var_nebulaHITBOX_vecC[a].y << " is " << (var_playerHITBOX_vecD.y >= var_nebulaHITBOX_vecC[a].y) << "\n";
        std::cout << var_playerHITBOX_vecC.x << " >= " << var_nebulaHITBOX_vecC[a].x << " is " << (var_playerHITBOX_vecC.x >= var_nebulaHITBOX_vecC[a].x) << "\n";
        std::cout << var_playerHITBOX_vecA.x << " <= " << var_nebulaHITBOX_vecC[a].x  << " is " << (var_playerHITBOX_vecA.x <= var_nebulaHITBOX_vecC[a].x) << "\n";
        std::cout << var_playerHITBOX_vecB.y << " >= " << var_nebulaHITBOX_vecA[a].y << " is " << (var_playerHITBOX_vecB.y >= var_nebulaHITBOX_vecA[a].y) << "\n";
        std::cout << var_playerHITBOX_vecD.y << " >= " << var_nebulaHITBOX_vecC[a].y << " is " << (var_playerHITBOX_vecD.y >= var_nebulaHITBOX_vecC[a].y) << "\n";
        //*/
    }
    ////////////////////////////////////////////////////////////////////////////////////////////
    return 1;
}

void F_InputSystem()
{
    //WARNING: To Turn OFF SPAM [P]
    if(IsKeyPressed(KEY_P)) 
    {
        if(!AppData::var_FBF) {std::cout << "FRAME BY FRAME: TRUN ON\n"; AppData::var_FBF = true;}
        else{std::cout << "FRAME BY FRAME: TRUN OFF\n"; AppData::var_FBF = false;}
    }

    //DEBUG: Player Sprite Manipulation
    if(IsKeyPressed(KEY_D)){rec_playerSprite.x += rec_playerSprite.width;}
    if(IsKeyPressed(KEY_A)){rec_playerSprite.x -= rec_playerSprite.width;}

    //DEBUG: Nebula Seed manipulation
    if(IsKeyPressed(KEY_W)){neb_spawnSeed++;std::cout << "NEBULA SEED: " << neb_spawnSeed << "\n";}
    if(IsKeyPressed(KEY_S)){neb_spawnSeed--;std::cout << "NEBULA SEED: " << neb_spawnSeed << "\n";}
    
    //PLAYER: JUMP
    if(IsKeyPressed(KEY_SPACE)&&var_player_doubleJump <2) 
    {
        //F_Randomizer(0);
        PlaySound(sfx_Jump);b_player_on_ground = false; 
        b_isPlayerHitMaxJump=false; 
        var_player_doubleJump++; 
        GameData::arr_SavedData[2] = GameData::var_rectangle_posY - GameData::txt_SHEET_SCARFY.height-GameData::txt_SHEET_SCARFY.height/2;    
    }
}

void F_DrawBG()
{
    //About DrawTextureEx
    /*
        Its better version of DrawTextureRec
            It Contains:
            texture - Full Sprite What we going to use 
            position - Where This Sprite Shuld Be
            rotation - to rotate our Texture
            scale - How big it is.
            color - post proces color of sprite (if WHITE og colors of sprite)
    */
    for(uint a{}; a <= 1; a++)
    {
        DrawTextureEx(txt_BG_FARBUILDING,vec2_FarBuilding[a],0,3.3,WHITE);
        DrawTextureEx(txt_BG_BACKBUILDING,vec2_FarBuilding[a],0,3.3,WHITE);
    }
    for (uint a{}; a <= 1; a++) //HACKHACK: Somehow 2nd Sprite layer it self before txt_BG_FARBUILDING & txt_BG_BACKBUILDING
    {
        DrawTextureEx(txt_BG_FOREGROUND,vec2_ForeGround[a],0,3,WHITE);
    }
}

void F_Randomizer(int spawnSeed)
{
    if((vec2_nebulaPosition[neb_amount-1].x < -rec_nebulaSprite.width) || (spawnSeed == 10))
    {
        std::cout << "SpawnSeed: " << spawnSeed << "\n";

        std::mt19937 gen(std::random_device{}());
        std::uniform_int_distribution<int> dist(2, AppData::var_window_height/100);
        neb_amount = static_cast<int>(dist(gen)); 
        std::uniform_int_distribution<int> dist2(1, 4);
        neb_spawnSeed = static_cast<int>(dist2(gen));

        std::cout << "neb_amount: " << neb_amount << "\n";
        std::cout << "neb_spawnSeed: " << neb_spawnSeed << "\n";
    }
}