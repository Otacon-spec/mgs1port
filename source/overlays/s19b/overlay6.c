#include "common.h"
#include "game/game.h"

typedef struct _JEEP_SYSTEM
{
    char     pad1[0x4];
    CONTROL *control;
    char     pad2[0x10];
    SVECTOR  pos;
    char     pad3[0x44];
    OBJECT  *meryl_body;
    OBJECT  *body;
    char     pad4[0x14];
    MATRIX   world;
    char     pad5[0x90];
} JEEP_SYSTEM;

int SECTION(".bss") s19b_dword_800DE648;
int SECTION(".bss") s19b_dword_800DE64C;
int SECTION(".bss") s19b_dword_800DE650;
int SECTION(".bss") s19b_dword_800DE654;

JEEP_SYSTEM SECTION(".bss") Takabe_JeepSystem;
SVECTOR SECTION(".bss") s19b_dword_800DE788;
SVECTOR SECTION(".bss") s19b_dword_800DE790;
char SECTION(".bss") s19b_bss_800DE798[0x2C];

int SECTION(".bss") s19b_dword_800DE7C4;
