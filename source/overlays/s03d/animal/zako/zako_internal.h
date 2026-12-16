#ifndef __MGS_S03D_ZAKO_INTERNAL_H__
#define __MGS_S03D_ZAKO_INTERNAL_H__

#include "zako.h"

#include <stdio.h>
#include "bullet/tenage.h"
#include "common.h"
#include "linkvar.h"
#include "game/game.h"
#include "game/item.h"
#include "libdg/libdg.h"
#include "libgcl/libgcl.h"
#include "enemy/asiato.h"
#include "enemy/glight.h"
#include "okajima/blood.h"
#include "chara/snake/shadow.h"

extern GM_CameraSystemWork GM_Camera;
extern CONTROL *GM_WhereList[96];
extern int fprintf(int fd, const char *format, ...);

extern int s03d_dword_800C39B0;
extern int s03d_dword_800C39A8;
extern int s03d_dword_800C39B8;
extern int s03d_dword_800C39C0;
extern int s03d_dword_800C39C8;
extern int s03d_dword_800C3A90[];
extern int s03d_dword_800C3AA0;
extern int s03d_dword_800C3AA8;
extern int s03d_dword_800C3AB0;
extern int s03d_dword_800C3A64;
extern int s03d_dword_800C3A6C;
extern int s03d_dword_800C3A84;
extern int s03d_dword_800C3A88;
extern int s03d_dword_800C3A74;
extern int s03d_dword_800C3A7C;
extern short s03d_word_800C39F0[2];
extern int s03d_dword_800C39F4;
extern short s03d_word_800C3A00[2];
extern int s03d_dword_800C3A04;
extern int s03d_dword_800C3A08;
extern int s03d_dword_800C3A0C;
extern int s03d_dword_800C3A44;
extern int s03d_dword_800C3A4C;
extern int s03d_dword_800C3A54;
extern int s03d_dword_800C39E0;
extern int s03d_dword_800C39E4;
extern int s03d_dword_800C39FC;
extern short s03d_word_800C3A38[2];
extern short s03d_word_800C3A3C[2];
extern short s03d_word_800C39E8[2];
extern short s03d_word_800C39EC[2];
extern int s03d_dword_800DC310;
extern volatile int s03d_dword_800DC32C;
extern SVECTOR s03d_dword_800C3B88;
extern int s03d_dword_800C3A5C;
extern short s03d_word_800C3A10[20];
extern int   s03d_dword_800DC2F4;
extern const SVECTOR s03d_dword_800DB548;
extern const SVECTOR s03d_dword_800DB550;
extern const SVECTOR s03d_dword_800DB558;
extern const char s03d_dword_800DB500[];
extern const char s03d_dword_800DB524[];
extern const char s03d_dword_800DB5B0[];
extern const char s03d_dword_800DB3C4[];
extern const char s03d_dword_800DB3D0[];
extern const char s03d_dword_800DB3D8[];
extern const char s03d_dword_800DB3E0[];
extern const char s03d_dword_800DB3F8[];
extern const char s03d_dword_800DB420[];
extern const char s03d_dword_800DB448[];
extern const char s03d_dword_800DB46C[];

extern int s03d_dword_800DC2F8;

extern void *AN_Unknown_800CA1EC(MATRIX *mat, int mark);
extern void AN_Breath(MATRIX *matrix);
extern void AN_BulletSmoke(MATRIX *matrix, int arg1);
extern void *AN_FamasFlash(MATRIX *matrix);
extern void AN_Sleep(SVECTOR *pos);
extern void *NewBulletEx(int flag, MATRIX *world, int side, int color, int type, int size, int damage, int length, int speed);
extern void *NewLSight(SVECTOR *from, SVECTOR *to, int color);

typedef struct
{
    char            pad_0[0x20];
    CONTROL         control;
    char            pad_9C[0x994 - 0x20 - sizeof(CONTROL)];
    int             field_994;
    char            pad_998[0xAC8 - 0x998];
    short           field_AC8;
    short           field_ACA;
    short           field_ACC;
    short           field_ACE;
    int             field_AD0;
    int             field_AD4;
    int             field_AD8;
    int             field_ADC;
    int             field_AE0;
    char            pad_AE4[0xAE6 - 0xAE4];
    short           field_AE6;
    short           field_AE8;
    char            pad_AEA[0xAF6 - 0xAEA];
    short           field_AF6;
    char            pad_AF8[0xB00 - 0xAF8];
    int             field_B00;
    int             field_B04;
    signed char     field_B08;
    char            pad_B09[0xB0B - 0xB09];
    signed char     field_B0B;
    unsigned char   field_B0C[0xB10 - 0xB0C];
    signed char     field_B10[0xB14 - 0xB10];
    short           field_B14;
    short           field_B16;
    char            pad_B18[0xB20 - 0xB18];
    unsigned short  field_B20;
    unsigned short  field_B22;
    unsigned short  field_B24;
    short           field_B26;
    int             field_B28;
    char            pad_B2C[0xB40 - 0xB2C];
    SVECTOR         field_B40;
    SVECTOR         field_B48;
    int             field_B50;
    int             field_B54;
    int             field_B58;
    int             field_B5C;
    int             field_B60;
    int             field_B64;
    SVECTOR         field_B68;
    int             field_B70;
    int             field_B74;
    char            pad_B78[0xB80 - 0xB78];
    SVECTOR         field_B80;
    char            pad_B88[0xB90 - 0xB88];
    int             field_B90;
    unsigned short  field_B94;
    char            pad_B96[0xBA0 - 0xB96];
    short           field_BA0;
} ZakoCdbWork;

typedef struct
{
    short facedir;
    short angle;
    short length;
    short field_B92;
} ZakoVision;

void AN_Fog(SVECTOR *svec);
int ZakoCom_800D4038(void);
int ZakoCom_800D3FF4(ZakoActor *actor);

void s03d_800D01C4(struct _Work *work, int arg);
void s03d_800D0324(struct _Work *work, int arg);
void s03d_800CF68C(struct _Work *work, int arg);
void s03d_800CE12C(struct _Work *work, int arg);
void s03d_800CE318(struct _Work *work, int arg);
void s03d_800CF844(struct _Work *work, int arg);
void s03d_800CF90C(struct _Work *work, int arg);
void s03d_800CF4D4(struct _Work *work, int arg);
void s03d_800CF548(struct _Work *work, int arg);
void s03d_800CFA04(struct _Work *work, int arg);
void s03d_800CFB04(struct _Work *work, int arg);
void s03d_800CFFF0(struct _Work *work, int arg);
void s03d_800CEE3C(struct _Work *work, int arg);
void s03d_800CF194(struct _Work *work, int arg);
void Zako_800D0BEC(Work *work, int type);
void Zako_800D0B18(Work *work, int index, int count);
void Zako_800D0B88(Work *work);
int  Zako_800D0F38(Work *work, int value);
int  s03d_800CDE1C(Work *work);
void s03d_800CE720(struct _Work *work, int arg);
int  Zako_800D0EF0(Work *work, int index);
void s03d_800CDB5C(ZakoCdbWork *work);
int  s03d_800CC4EC(Work *work, int arg);
void s03d_800CC984(Work *work);
int  s03d_800CD61C(Work *work);
int  s03d_800CD75C(Work *work);
int  s03d_800CD984(Work *work);
void s03d_800D041C(Work *work);
void s03d_800D14AC(Work *work);
void s03d_800D13F8(Work *work);
void s03d_800D3B5C(Work *work);
void s03d_800D153C(Work *work);
void ZakoCom_800D4050(int idx);
typedef void (*S03D_ZAKO_ACTION)(Work *, int);

static inline void s03d_SetZakoMode2(Work *work, S03D_ZAKO_ACTION action)
{
    if (work->field_8EC == 0)
    {
        work->field_8EC = (int)action;
        work->field_8F4 = 0;
    }
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
    GM_ConfigMotionAdjust(&work->body, NULL);
}

static inline void s03d_SetZakoMode(Work *work, S03D_ZAKO_ACTION action)
{
    work->field_8E8 = action;
    work->field_8F0 = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
    GM_ConfigMotionAdjust(&work->body, NULL);
}


#endif
