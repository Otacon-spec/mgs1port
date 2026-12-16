#define DECLARE_NEWCHARA_PROTOS
#include "charalst.h"
#include <sys/types.h>
#include <libgte.h>

void *NewBlastLine(int, int, int, SVECTOR *, SVECTOR *);
void *NewPutHZD(int, int, int, char **);
void *NewInverseLight(SVECTOR *);

CHARA _StageCharacterEntries[] = {
    CHARA_CAT_IN,
    CHARA_SNEBREATH,
    CHARA_ASIOTOKUN,
    CHARA_SPHERE,
    CHARA_TEXTURE,
    CHARA_SNOW,
    CHARA_CINEMA,
    CHARA_FADEIO,
    CHARA_1787_HIND,
    CHARA_S11_OBJS,
    CHARA_WALL,
    CHARA_DYNWALL,
    CHARA_LIFEUP,
    {0x91aa, (NEWCHARA *)NewPutHZD},
    DEMO_FADEIN,
    DEMO_FADEOUT,
    DEMO_SHADOW,
    DEMO_BLUR,
    DEMO_MONOTONE,
    {0x0030, (NEWCHARA *)NewBlastLine},
    DEMO_SMOKELINE,
    DEMO_ENVIRONMENTLIGHT,
    DEMO_ENVIRONMENTLIGHT2,
    {0x003b, (NEWCHARA *)NewInverseLight},
    DEMO_INVERSLIGHT2,

    CHARA_END
};
