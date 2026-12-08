#ifndef MENU_H
#define MENU_H
#include <stdint.h>

typedef enum {
    STATE_MENU,
    STATE_GAME,
    STATE_SETTINGS
} GameState_t;

GameState_t GameState;
extern GameState_t CurrentGameState;
extern GameState_t PrevGameState;

extern uint8_t MenuIndex;
extern uint8_t LangIndex;  
extern uint8_t CursorIndex;

extern const char Title_English[];
extern const char Title_Spanish[];

extern const char Start_English[];
extern const char Start_Spanish[];

extern const char Settings_English[];
extern const char Settings_Spanish[];

extern const char Spa_English[];
extern const char Spa_Spanish[];

extern const char Language_English[];
extern const char Language_Spanish[];

extern const char Eng_English[];
extern const char Eng_Spanish[];

extern const char END_English[];
extern const char END_Spanish[];

void Draw_InitScreen(void);
void DrawSettingsMenu(void);
void DrawMainMenu(void);

#endif