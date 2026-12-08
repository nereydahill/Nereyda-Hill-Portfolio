#ifndef BATTLE_H
#define BATTLE_H

#include <stdint.h>

                                                       
typedef enum {
    BATTLE_STATE_IDLE,
    BATTLE_STATE_PLAYER_TURN,
    BATTLE_STATE_ENEMY_TURN,
    BATTLE_STATE_END
} BattleState_t;

typedef enum {
    DUNGEON_GRASS,
    DUNGEON_FIRE,
    DUNGEON_ICE
} DungeonType;

                                                      
// ENEMY STRUCT                                                        
typedef struct {
    const uint16_t *sprite;  // pointer to enemy sprite
    uint16_t HP;
    uint16_t MaxHP;
    uint16_t Attack;
    uint16_t XPReward;
} Enemy_t;
                                                        
// GLOBALS                                                        
extern uint8_t InBattle;
extern BattleState_t BattleState;
extern Enemy_t CurrentEnemy;
extern DungeonType CurrentDungeon;
                                                         
// FUNCTIONS                                                        
void Battle_Start(Enemy_t enemy);
void Battle_Update(void);     

void ShowGameOverScreen(void);
void ResetGame(void);

void ShowVictoryDialogue(void);
void LoadNextDungeon(void);

void Test_NextDungeon(void);

#endif
