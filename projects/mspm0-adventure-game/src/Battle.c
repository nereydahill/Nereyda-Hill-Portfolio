#include "Battle.h"
#include "../inc/ST7735.h"
#include "../inc/Clock.h"

#include "StatusBar.h"
#include "Player.h"
#include "GrassDungeon.h"
#include "FireDungeon.h"
#include "IceDungeon.h"
#include "Switch.h"
#include "Menu.h"

extern uint8_t SelectPressed;

// GLOBALS
uint8_t InBattle = 0;
BattleState_t BattleState = BATTLE_STATE_IDLE;
Enemy_t CurrentEnemy;
DungeonType CurrentDungeon = DUNGEON_GRASS;


void Battle_Start(Enemy_t enemy){
    InBattle = 1;
    BattleState = BATTLE_STATE_PLAYER_TURN;
    CurrentEnemy = enemy;

    if(CurrentEnemy.sprite){
        ST7735_DrawBitmap(40, 100, CurrentEnemy.sprite, 32, 32);
    }

    StatusBar_Draw();
}

// UPDATE BATTLE 
void Battle_Update(void){

    //PLAYER TURN
    if(BattleState == BATTLE_STATE_PLAYER_TURN){

        if(SelectPressed){
            SelectPressed = 0;

            CurrentEnemy.HP -= 10;  // basic attack

            if(CurrentEnemy.HP <= 0){
                BattleState = BATTLE_STATE_END;
            } else {
                BattleState = BATTLE_STATE_ENEMY_TURN;
            }
        }
    }

    // ENEMY TURN 
    else if(BattleState == BATTLE_STATE_ENEMY_TURN){

        PlayerHP -= CurrentEnemy.Attack;
        StatusBar_Draw();

        if(PlayerHP <= 0){
            BattleState = BATTLE_STATE_END;
        } else {
            BattleState = BATTLE_STATE_PLAYER_TURN;
        }
    }

    //BATTLE END
    else if(BattleState == BATTLE_STATE_END){

        // IF PLAYER LOSES 
        if(PlayerHP <= 0){
            InBattle = 0;
            ShowGameOverScreen();
            ResetGame();
            return;
        }

        // IF PLAYER WINS 
        if(CurrentEnemy.HP <= 0){
            InBattle = 0;

            PlayerXP += CurrentEnemy.XPReward;
            if(PlayerXP > PlayerMaxXP) PlayerXP = PlayerMaxXP;

            StatusBar_Draw();

            ShowVictoryDialogue();
            LoadNextDungeon();
            return;
        }
    }
}
// GAME OVER
void ShowGameOverScreen(void){
    ST7735_FillScreen(ST7735_BLACK);
    ST7735_SetCursor(4, 7);
    ST7735_OutString("GAME OVER");
    Clock_Delay1ms(2000);
}

// RESET TO FIRST DUNGEON
void ResetGame(void){
    PlayerHP = PlayerMaxHP;
    PlayerXP = 0;

    CurrentDungeon = DUNGEON_GRASS;
    DrawGrassDungeon();

    PlayerX = 40;
    PlayerY = 80;

    StatusBar_Draw();
}

// VICTORY MESSAGE
void ShowVictoryDialogue(void){
    ST7735_FillScreen(ST7735_BLACK);
    ST7735_SetCursor(2, 6);
    ST7735_OutString("DUNGEON COMPLETE!");
    Clock_Delay1ms(1500);
}

// MOVE TO NEXT DUNGEON
void LoadNextDungeon(void){

    if(CurrentDungeon == DUNGEON_GRASS){
        CurrentDungeon = DUNGEON_FIRE;
        DrawFireDungeon();
        PlayerSprites_LoadForDungeon(DUNGEON_FIRE);
        PlaceTepig();
    }
    else if(CurrentDungeon == DUNGEON_FIRE){
        CurrentDungeon = DUNGEON_ICE;
        DrawIceDungeon();
        PlayerSprites_LoadForDungeon(DUNGEON_ICE);
        PlaceBeartic();
        PlaceCubchoos();
    }
    else {
        ST7735_FillScreen(ST7735_BLACK);
        ST7735_SetCursor(3, 6);
        if(LangIndex == 0)
        ST7735_OutString((char*)END_English);
        else
        ST7735_OutString((char*)END_Spanish);
        Clock_Delay1ms(2000);
        ST7735_FillScreen(ST7735_BLACK);
        CurrentGameState = STATE_MENU;
        CurrentDungeon = DUNGEON_GRASS;
        DisableEdgeTrigInterrupts();
    }
    
     // Reset player position each time
    PlayerX = 48;
    PlayerY = 80;

    // Restore HP so status bar looks right
    PlayerHP = PlayerMaxHP;
    EdgeTriggered_Init();

}

// void Test_NextDungeon(void){

//     // Advance dungeon
//     if(CurrentDungeon == DUNGEON_GRASS){
//         CurrentDungeon = DUNGEON_FIRE; 
//          PlayerSprites_LoadForDungeon(DUNGEON_FIRE);
//         DrawFireDungeon();
      
//     }
//     else if(CurrentDungeon == DUNGEON_FIRE){
//         CurrentDungeon = DUNGEON_ICE; 
//         DrawIceDungeon();
//         PlayerSprites_LoadForDungeon(DUNGEON_ICE);
//     }
//     else{
//         CurrentDungeon = DUNGEON_GRASS; // wrap around
//         DrawGrassDungeon(); 
//         PlayerSprites_LoadForDungeon(DUNGEON_GRASS);
//     }

//     // Reset player position each time
//     PlayerX = 40;
//     PlayerY = 80;

//     // Restore HP so status bar looks right
//     PlayerHP = PlayerMaxHP;

//     // Redraw HUD
//     StatusBar_Draw();

//     // Draw Player
//     DrawPlayer();
//     EdgeTriggered_Init();

// }
