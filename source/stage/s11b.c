#define DECLARE_NEWCHARA_PROTOS
#include "charalst.h"

#include <sys/types.h>
#include <libgte.h>
void *NewBlastLine(int,int,int,SVECTOR *,SVECTOR *);
void *NewCrashSmoke(SVECTOR *,SVECTOR *,int,int,int,int,unsigned char,unsigned char,unsigned char);
void *NewStage11BDemo(int,int);
void *NewInverseLight(SVECTOR *);
void NewAnime_8005E258(MATRIX *);
CHARA _StageCharacterEntries[] = {
    CHARA_SNEBREATH,
    CHARA_CAT_IN,
    CHARA_ASIOTOKUN,
    CHARA_DYNWALL,
    CHARA_TEXTURE,
    CHARA_SNOW,
    CHARA_CINEMA,
    CHARA_FADEIO,
    CHARA_1787_HIND,
    CHARA_SPHERE,
    CHARA_WALL,
    {0xd53c,(NEWCHARA *)NewStage11BDemo},
    DEMO_FADEIN,
    DEMO_FADEOUT,
    {0x000c,(NEWCHARA *)NewAnime_8005E258},
    DEMO_BREATH,
    DEMO_SHADOW,
    DEMO_WINDCIRCLE,
    DEMO_BLUR,
    {0x0030,(NEWCHARA *)NewBlastLine},
    DEMO_SMOKELINE,
    DEMO_ENVIRONMENTLIGHT,
    DEMO_ENVIRONMENTLIGHT2,
    {0x0039,(NEWCHARA *)NewCrashSmoke},
    {0x003b,(NEWCHARA *)NewInverseLight},
    DEMO_SPACK,
    DEMO_SPACK2,
    DEMO_GHOST,

    CHARA_END
};
