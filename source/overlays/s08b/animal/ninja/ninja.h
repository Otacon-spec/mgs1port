#ifndef S08B_NINJA_PRIVATE_H
#define S08B_NINJA_PRIVATE_H

#include "common.h"
#include "anime/animconv/anime.h"
#include "bullet/blast.h"
#include "equip/equip.h"
#include "linkvar.h"
#include "takabe/cinema.h"
#include "takabe/windcrcl.h"
#include "chara/snake/sna_init.h"
#include "enemy/katana.h"
#include "game/game.h"
#include "game/jimctrl.h"
#include "libdg/libdg.h"
#include "libgcl/libgcl.h"
#include "libgv/libgv.h"
#include "menu/menuman.h"
#include "mts/mts.h" // for fprintf
#include "okajima/blood.h"
#include "okajima/bullet.h"
#include "okajima/plasma.h"
#include "okajima/spark.h"

#include <stdio.h>

struct _Work;
typedef void (*NinjaFunc)(struct _Work *);

typedef struct _NinjaClone
{
    int     field_0;
    SVECTOR field_4[32];
} NinjaClone;

typedef struct _Work
{
    GV_ACT         actor;       /* 0x000 */
    CONTROL        control;     /* 0x020 */
    OBJECT         body;        /* 0x09C */
    MOTION_CONTROL m_ctrl;      /* 0x180 */
    MOTION_SEGMENT m_segs1[17]; /* 0x1D0 */
    MOTION_SEGMENT m_segs2[17]; /* 0x434 */
    SVECTOR        rots[16];    /* 0x698 */
    SVECTOR        adjust[16];  /* 0x718 */
    MATRIX         light[2];    /* 0x798 */
    int            field_7D8;   /* 0x7D8 */
    OBJECT         weapon;      /* 0x7DC */
    int            field_8C0;   /* 0x8C0 */
    TARGET        *target;      /* 0x8C4 */

    TARGET    punch;      /* 0x8C8 */
    HOMING   *field_910;   /* 0x910 */
    int        field_914; /* 0x914 */
    SVECTOR    field_918;   /* 0x918 */
    NinjaClone clones[11];  /* 0x920 */
    char       pad_1960[0x1960 - 0x920 - 11 * sizeof(NinjaClone)];
    short      field_1960;  /* 0x1960 */
    short      field_1962;  /* 0x1962 */
    short      field_1964;  /* 0x1964 */
    short      field_1966;  /* 0x1966 */
    SVECTOR   field_1968;  /* 0x1968 */
    int       field_1970;  /* 0x1970 */
    int       field_1974;  // 0x1974
    int       field_1978;  // 0x1978
    int       field_197C;  // 0x197C
    SVECTOR   field_1980;  // 0x1980
    int       field_1988;  // 0x1988
    SVECTOR   field_198C;  // 0x198C
    NinjaFunc field_1994;  /* 0x1994 */
    int       field_1998;  /* 0x1998 */
    int       field_199C;  /* 0x199C */
    int       field_19A0;  /* 0x19A0 */
    int       field_19A4;  /* 0x19A4 */
    int       field_19A8;  /* 0x19A8 */
    int       field_19AC;  /* 0x19AC */
    int       field_19B0;  /* 0x19B0 */
    int       field_19B4;  /* 0x19B4 */
    int       field_19B8;  /* 0x19B8 */
    void     *field_19BC;  /* 0x19BC */
    int       field_19C0;  /* 0x19C0 */
    int       field_19C4;  /* 0x19C4 */
    int       field_19C8;  /* 0x19C8 */
    int       field_19CC;  /* 0x19CC */
    int       field_19D0;  /* 0x19D0 */
    int       field_19D4;  /* 0x19D4 */
    int       field_19D8;  /* 0x19D8 */
    int       field_19DC;  /* 0x19DC */
    int       field_19E0;  /* 0x19E0 */
    int       field_19E4;  /* 0x19E4 */
    int       field_19E8; /* 0x19E8 */
    int       field_19EC; /* 0x19EC: camera state */
    int       field_19F0;  /* 0x19F0 */
    int       field_19F4;  /* 0x19F4 */
    int       field_19F8;  /* 0x19F8 */
    int       field_19FC;  /* 0x19FC */
    int       field_1A00;  /* 0x1A00 */
    int       field_1A04;  /* 0x1A04 */
    int       field_1A08;  /* 0x1A08 */
    int       field_1A0C;  /* 0x1A0C */
    int       field_1A10; /* 0x1A10 */
    int       field_1A14;  /* 0x1A14 */
    int       field_1A18;  /* 0x1A18 */
    int       field_1A1C;  /* 0x1A1C */
    void     *field_1A20;  /* 0x1A20 */
    void     *field_1A24;  /* 0x1A24 */
    int       field_1A28;     // 0x1A28
    int       field_1A2C;     // 0x1A2C
    char      pad_1A30[0x4]; /* 0x1A28 */
    int       field_1A34;     /* 0x1A34 */
    int       field_1A38;     /* 0x1A38 */
    int       field_1A3C;     /* 0x1A3C */
    NinjaFunc field_1A40[8];  /* 0x1A40 */
    SVECTOR   field_1A60[4]; /* 0x1A60: projected shadow corners */
    DG_PRIM  *field_1A80;  /* 0x1A80 */
    SVECTOR    field_1A84;  /* 0x1A84 */
    int       field_1A8C;  /* 0x1A8C */
    int       field_1A90;  /* 0x1A90 */
    int       field_1A94;  /* 0x1A94 */
    int       field_1A98[0x23]; /* 0x1A98 */
    short     field_1B24;  /* 0x1B24 */
    short     field_1B26;  /* 0x1B26 */
    short     field_1B28;  /* 0x1B28 */
    char      pad_1B2A[0x1B2C - 0x1B28 - sizeof(short)];
    unsigned char field_1B2C; /* 0x1B2C */
    unsigned char field_1B2D; /* 0x1B2D */
    unsigned char field_1B2E; /* 0x1B2E */
    unsigned char field_1B2F; /* 0x1B2F */
    unsigned char field_1B30; /* 0x1B30 */
    unsigned char field_1B31; /* 0x1B31 */
    char      pad_1B34[0x1B34 - 0x1B31 - sizeof(unsigned char)];
} Work;

/* forward declarations for helpers called by the migrated functions */
extern int   s08b_bunsin2_800C9120(Work *work);
extern void  s08b_bunsin2_800C9C74(Work *work, int time);
extern void  s08b_bunsin2_800C9B38(Work *work, int arg);
extern int   s08b_bunsin2_800C9588(Work *work, int mode);
extern int   s08b_bunsin2_800C9978(OBJECT *body);
extern void  s08b_bunsin2_800CD2E8(Work *work);
extern void  s08b_bunsin2_800CDE74(Work *work);
extern void  s08b_bunsin2_800CE0A4();
extern void  s08b_bunsin2_800CE180(Work *work);
extern void  s08b_bunsin2_800CE2E8(Work *work);
extern int   s08b_bunsin2_800CE584(Work *work);
extern void  s08b_bunsin2_800CD544(Work *work, int index);
extern int   s08b_bunsin2_800CD914(Work *work, int index);
extern void  s08b_bunsin2_800CE800(Work *work, int arg);
extern int   s08b_bunsin2_800CE8A0(Work *work);
extern void  s08b_bunsin2_800CEB40(Work *work);
extern int   s08b_bunsin2_800CEA34(Work *work, int address);
extern int   s08b_bunsin2_800CF150(Work *work);
extern int   s08b_bunsin2_800CF354(Work *work);
extern void  s08b_bunsin2_800CF660(Work *work);
extern int   s08b_bunsin2_800CFB98(Work *work);
extern int   s08b_bunsin2_800D0078(Work *work);
extern int   s08b_bunsin2_800D0550(Work *work);
extern void  s08b_bunsin2_800D0B4C(Work *work);
extern void  s08b_bunsin2_800D1F9C(Work *work);
extern void  s08b_bunsin2_800D2BFC(Work *work);
extern void  s08b_bunsin2_800D3B00(Work *work);
extern void  s08b_bunsin2_800D401C(Work *work);
extern void  s08b_bunsin2_800D452C(Work *work);
extern void  s08b_bunsin2_800D4FBC(DG_OBJ *obj, int arg);
extern void  s08b_bunsin2_800D53E8(int a0, int a1);
extern void  s08b_bunsin2_800D5434(void);
extern void *s08b_p_sphere_800D9834(void *a, void *b);
extern void  s08b_plasma_l_800D9A90(Work *work, SVECTOR *a, SVECTOR *b);
extern int   okajima_CHAF_LIFE;
extern unsigned short GM_ItemTypes[];
extern unsigned short GM_WeaponTypes[];
extern int     s08b_dword_800C3440;
extern int     s08b_dword_800C3444;
extern int     s08b_dword_800C3448;
extern int     s08b_dword_800C344C;
extern int     s08b_dword_800C3450;
extern SVECTOR s08b_dword_800C34F8[];
extern int     s08b_dword_800C3588;

extern GM_CameraSystemWork GM_Camera;

extern int     s08b_dword_800C3380;
extern int     s08b_dword_800C33A0;
extern int     s08b_dword_800C33B0;
extern int     s08b_dword_800C34D0;
extern int     s08b_dword_800C33D4;
extern int     s08b_dword_800C33C4;
extern int     s08b_dword_800C33C0;
extern short   s08b_dword_800C33B8[4];
extern int     s08b_dword_800C33D8;
extern int     s08b_dword_800C33E0;
extern short   s08b_dword_800C33E4[2];
extern int     s08b_dword_800C338C;
extern int     s08b_dword_800C3390;
extern int     s08b_dword_800C3398;
extern SVECTOR s08b_dword_800C3408;
extern SVECTOR s08b_dword_800C3410;
extern void   *s08b_dword_800C3418[];
extern int     s08b_dword_800C343C;
extern int     s08b_dword_800C3438;
extern SVECTOR s08b_dword_800C3430;
extern int     s08b_dword_800C3454;
extern SVECTOR s08b_dword_800C33F0;
extern SVECTOR s08b_dword_800C33F8;
extern SVECTOR s08b_dword_800C3400;
extern SVECTOR s08b_dword_800C3458;
extern SVECTOR s08b_dword_800C3460[];
extern SVECTOR s08b_dword_800C3490[];
extern SVECTOR s08b_dword_800C34B0[];
extern SVECTOR s08b_dword_800C3568[];
extern short   s08b_dword_800C3510[];
extern SVECTOR s08b_dword_800C358C;
extern int     s08b_dword_800C3594;
extern int     s08b_dword_800C3610;
extern int     s08b_dword_800C3614;
extern int     s08b_dword_800C3618;

extern int   s08b_dword_800E4318;
extern char *s08b_dword_800E431C;
extern int   s08b_dword_800E4320;
extern int   s08b_dword_800E4324;
extern int   s08b_dword_800E4334[];
extern int   s08b_dword_800E4338;
extern int   s08b_dword_800E433C;
extern int   s08b_dword_800E4340;

extern const char s08b_aErrerrerrsoundbuffover_800E3764[];
extern const char s08b_aNinjac_800E37F8[];
extern const char s08b_aKorekorekor_800E39A8[];
extern const char s08b_aNjafist_800E3740[];
extern const char s08b_aNjab_800E374C[];
extern const char s08b_aKatana_800E3754[];
extern void *NewBunsin2(OBJECT *root_obj, int arg1, int *arg2);
extern const char s08b_dword_800E393C[];

int  s08b_bunsin2_800CD95C(Work *work, void *func);
void s08c_800C4194(MATRIX *pos);
void s08b_bunsin2_800CDB10(Work *work);
void s08b_bunsin2_800D4ED0(Work *work);
extern int   s08b_ninja_800C83CC(Work *work, int name, int where);
extern int   s08b_ninja_800C8624(Work *work);
extern void  s08b_ninja_800C8848(Work *work);
extern int   s08b_ninja_800C8A40(Work *work);
extern void *NewTenmetu(MATRIX *world, int *force);

void s08b_ninja_800C79D4(int a0);


void s08b_bunsin2_800CDB54(int vox_code);
void s08b_bunsin2_800CDBAC(Work *work);
void s08b_bunsin2_800CDDD8(Work *work);
void s08b_bunsin2_800CDF68(Work *work);
void s08b_bunsin2_800CDFA0(Work *work);
void s08b_bunsin2_800CDFF8(Work *work);
void s08b_bunsin2_800CE024(Work *work);
void s08b_bunsin2_800CE064(Work *work);
void s08b_bunsin2_800CE21C(Work *work);
void s08b_bunsin2_800CE398(Work *work);
void s08b_bunsin2_800CE9BC(Work *work);
int s08b_bunsin2_800CEE18(Work *work);
int s08b_bunsin2_800CEE68(Work *work);
int s08b_bunsin2_800CEEB8(Work *work, int arg1);
int s08b_bunsin2_800CEF34(int a, int b);
void s08b_bunsin2_800CEFF4(Work *work);
int s08b_bunsin2_800CF254(Work *work);

#endif
