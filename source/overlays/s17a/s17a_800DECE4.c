#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "common.h"
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "game/game.h"

typedef struct
{
    /* 0x00 */ char   pad_00[6];
    /* 0x06 */ short  field_06;
} MGRexSub;

typedef struct
{
    /* 0x0000 */ char      pad_0000[0x20];
    /* 0x0020 */ SVECTOR   field_0020;
    /* 0x0028 */ u_short   pad_0028;
    /* 0x002A */ u_short   field_002A;
    /* 0x002C */ char      pad_002C[0x42];
    /* 0x006E */ u_short   field_006E;
    /* 0x0070 */ char      pad_0070[0x3A];
    /* 0x00AA */ short     field_00AA;
    /* 0x00AC */ char      pad_00AC[4];
    /* 0x00B0 */ MGRexSub *field_00B0;
    /* 0x00B4 */ char      pad_00B4[2];
    /* 0x00B6 */ short     field_00B6;
    /* 0x00B8 */ char      pad_00B8[0x644];
    /* 0x06FC */ int       field_06FC;
    /* 0x0700 */ char      pad_0700[0x4AE];
    /* 0x0BAE */ u_short   field_0BAE;
    /* 0x0BB0 */ char      pad_0BB0[0xDA0];
    /* 0x1950 */ int       field_1950;
    /* 0x1954 */ int       field_1954;
    /* 0x1958 */ int       field_1958;
    /* 0x195C */ int       field_195C;
    /* 0x1960 */ int       field_1960;
} MGRexWork;

extern void s17a_800DEBEC(MGRexWork *work, int action, int arg);
extern void s17a_800DEC6C(MGRexWork *work);
extern void s17a_800DECA8(MGRexWork *work);

extern void GM_SeSetMode(SVECTOR *pos, int se, int mode);

int s17a_800DECE4(MGRexWork *work)
{
    int arg = 2;

    if (work->field_00AA != 0 && work->field_00AA != 0x2F && work->field_00AA != 0x31)
    {
        if (work->field_00AA == 0xD)
        {
            if (work->field_00B0->field_06 != 0x18 && work->field_00B6 == 0)
            {
                return 0;
            }
        }
        else if (work->field_00AA == 0xE)
        {
            if (work->field_00B0->field_06 != 0x17 && work->field_00B6 == 0)
            {
                return 0;
            }
        }
        else if (work->field_00B6 == 0)
        {
            return 0;
        }
    }

    switch (work->field_1950)
    {
    case 0:
        s17a_800DEBEC(work, 0, arg);
        if (work->field_1954 != 0)
        {
            work->field_1950 = work->field_1954;
            work->field_195C = 0;
            work->field_1960 = 0;
        }
        else
        {
            work->field_195C = 1;
            work->field_1960 = 1;
        }
        break;

    case 1:
        if (work->field_1954 != 1)
        {
            if (work->field_00AA == 1 || work->field_00AA == 2)
            {
                s17a_800DEBEC(work, 5, arg);
                work->field_195C = 0;
                work->field_1960 = 0;
                work->field_1950 = work->field_1954;
            }
            else
            {
                s17a_800DEBEC(work, 4, arg);
                work->field_195C = 0;
                work->field_1960 = 0;
                work->field_1950 = work->field_1954;
            }
        }
        else if (work->field_195C != 1)
        {
            s17a_800DEBEC(work, 1, arg);
            work->field_195C = 1;
            work->field_1960 = 1;
        }
        else
        {
            if (work->field_00AA == 1 || work->field_00AA == 2)
            {
                s17a_800DEBEC(work, 3, arg);
            }
            else
            {
                s17a_800DEBEC(work, 2, arg);
            }
        }
        break;

    case 2:
        if (work->field_1954 != 2)
        {
            if (work->field_00AA == 0xF || work->field_00AA == 0x11)
            {
                s17a_800DEBEC(work, 0x12, arg);
                work->field_195C = 0;
                work->field_1960 = 0;
                work->field_1950 = work->field_1954;
            }
            else
            {
                s17a_800DEBEC(work, 0x13, arg);
                work->field_195C = 0;
                work->field_1960 = 0;
                work->field_1950 = work->field_1954;
            }
        }
        else if (work->field_195C != 1)
        {
            s17a_800DEBEC(work, 0xF, arg);
            work->field_195C = 1;
            work->field_1960 = 1;
        }
        else
        {
            if (work->field_00AA == 0xF || work->field_00AA == 0x11)
            {
                s17a_800DEBEC(work, 0x10, 0);
            }
            else
            {
                s17a_800DEBEC(work, 0x11, 0);
            }
        }
        break;

    case 3:
        if (work->field_195C != 1)
        {
            s17a_800DEBEC(work, work->field_1958, arg);
            GM_SeSetMode(&work->field_0020, 0xBC, 1);
            work->field_195C = 1;
            work->field_1960 = 0;
        }
        else
        {
            work->field_002A += work->field_0BAE;
            work->field_006E += work->field_0BAE;
            if ((short)work->field_002A < -0x800)
            {
                work->field_002A += 0x1000;
            }
            if ((short)work->field_002A >= 0x801)
            {
                work->field_002A -= 0x1000;
            }
            if ((short)work->field_006E < -0x800)
            {
                work->field_006E += 0x1000;
            }
            if ((short)work->field_006E >= 0x801)
            {
                work->field_006E -= 0x1000;
            }
            s17a_800DEBEC(work, 0, 0);
            work->field_1954 = 0;
            work->field_1950 = 0;
            work->field_195C = 0;
        }
        break;

    case 4:
        if (work->field_1954 != 4)
        {
            s17a_800DEBEC(work, 9, arg);
            GM_SeSetMode(&work->field_0020, 0xBF, 1);
            work->field_195C = 0;
            work->field_1960 = 0;
            work->field_1950 = work->field_1954;
        }
        else if (work->field_195C != 1)
        {
            s17a_800DEBEC(work, 6, arg);
            GM_SeSetMode(&work->field_0020, 0xBD, 1);
            work->field_195C = 1;
        }
        else
        {
            s17a_800DEBEC(work, 8, arg);
            work->field_1960 = 1;
        }
        break;

    case 5:
        if (work->field_1954 != 5)
        {
            s17a_800DEBEC(work, 0xC, arg);
            work->field_195C = 0;
            work->field_1960 = 0;
            work->field_1950 = work->field_1954;
        }
        else if (work->field_195C != 1)
        {
            s17a_800DEBEC(work, 0xA, arg);
            work->field_195C = 1;
        }
        else
        {
            s17a_800DEBEC(work, 0xB, arg);
            work->field_1960 = 1;
        }
        break;

    case 6:
        if (work->field_1954 != 6)
        {
            s17a_800DEBEC(work, 0, arg);
            work->field_195C = 0;
            work->field_1960 = 0;
            work->field_1950 = work->field_1954;
        }
        else if (work->field_195C != 1)
        {
            s17a_800DEBEC(work, 0, arg);
            work->field_195C = 1;
        }
        else
        {
            s17a_800DEBEC(work, 0, arg);
            work->field_1960 = 1;
        }
        break;

    case 7:
        if (work->field_1954 != 7)
        {
            s17a_800DECA8(work);
            work->field_195C = 0;
            work->field_1960 = 0;
            work->field_1950 = work->field_1954;
        }
        else if (work->field_195C != 1)
        {
            s17a_800DEBEC(work, 0xD, arg);
            work->field_195C = 1;
        }
        else
        {
            s17a_800DEC6C(work);
            work->field_1960 = 1;
        }
        break;

    case 8:
        if (work->field_1954 != 8)
        {
            s17a_800DECA8(work);
            work->field_195C = 0;
            work->field_1960 = 0;
            work->field_1950 = work->field_1954;
        }
        else if (work->field_195C != 1)
        {
            s17a_800DEBEC(work, 0xE, arg);
            work->field_195C = 1;
        }
        else
        {
            s17a_800DEC6C(work);
            work->field_1960 = 1;
        }
        break;

    case 9:
        if (work->field_195C != 1)
        {
            s17a_800DEBEC(work, 0x2C, arg);
            work->field_195C = 1;
            work->field_1960 = 0;
            work->field_1954 = 0;
        }
        else
        {
            s17a_800DEBEC(work, 0, arg);
            work->field_195C = 0;
            work->field_1960 = 0;
            work->field_1950 = work->field_1954;
        }
        break;

    case 10:
        if (work->field_1954 != 0xA)
        {
            if (work->field_00AA == 0x20 || work->field_00AA == 0x21)
            {
                s17a_800DEBEC(work, 0x24, arg);
                work->field_195C = 0;
                work->field_1960 = 0;
                work->field_1950 = work->field_1954;
            }
            else
            {
                s17a_800DEBEC(work, 0x23, arg);
                work->field_195C = 0;
                work->field_1960 = 0;
                work->field_1950 = work->field_1954;
            }
        }
        else
        {
            GM_SeSetMode(&work->field_0020, 0xB4, 1);
            if (work->field_195C != 1)
            {
                s17a_800DEBEC(work, 0x20, arg);
                work->field_195C = 1;
                work->field_1960 = 1;
            }
            else
            {
                if (work->field_00AA == 0x20 || work->field_00AA == 0x21)
                {
                    s17a_800DEBEC(work, 0x22, arg);
                }
                else
                {
                    s17a_800DEBEC(work, 0x21, arg);
                }
            }
        }
        break;

    case 11:
        if (work->field_1954 != 0xB)
        {
            if (work->field_00AA == 0x25 || work->field_00AA == 0x27)
            {
                s17a_800DEBEC(work, 0x28, arg);
                work->field_195C = 0;
                work->field_1960 = 0;
                work->field_1950 = work->field_1954;
            }
            else
            {
                s17a_800DEBEC(work, 0x29, arg);
                work->field_195C = 0;
                work->field_1960 = 0;
                work->field_1950 = work->field_1954;
            }
        }
        else
        {
            GM_SeSetMode(&work->field_0020, 0xB4, 1);
            if (work->field_195C != 1)
            {
                s17a_800DEBEC(work, 0x25, arg);
                work->field_195C = 1;
                work->field_1960 = 1;
            }
            else
            {
                if (work->field_00AA == 0x25 || work->field_00AA == 0x27)
                {
                    s17a_800DEBEC(work, 0x26, 0);
                }
                else
                {
                    s17a_800DEBEC(work, 0x27, 0);
                }
            }
        }
        break;

    case 12:
        if (work->field_1954 != 0xC)
        {
            s17a_800DEBEC(work, 0x30, arg);
            GM_SeSetMode(&work->field_0020, 0xBF, 1);
            work->field_195C = 0;
            work->field_1960 = 0;
            work->field_1950 = work->field_1954;
        }
        else
        {
            if (work->field_195C != 1)
            {
                work->field_195C = 1;
            }
            s17a_800DEBEC(work, 0x2F, 0);
            work->field_1960 = 1;
        }
        break;

    case 13:
        if (work->field_1954 != 0xD)
        {
            s17a_800DEBEC(work, 0, arg);
            GM_SeSetMode(&work->field_0020, 0xBF, 1);
            work->field_195C = 0;
            work->field_1960 = 0;
            work->field_1950 = work->field_1954;
        }
        else
        {
            if (work->field_195C != 1)
            {
                work->field_195C = 1;
            }
            s17a_800DEBEC(work, 0x31, 0);
            work->field_1960 = 1;
        }
        break;
    }

    return 0;
}
