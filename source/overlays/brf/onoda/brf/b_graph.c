#include "game/game.h"
#include <stdio.h>

typedef struct _Work
{
    GV_ACT  actor;           /* 0x000 */
    DG_PRIM *field_20;       /* 0x020 */
    DG_PRIM *field_24;       /* 0x024 */
    DG_PRIM *field_28;       /* 0x028 */
    DG_PRIM *field_2C;       /* 0x02C */
    DG_PRIM *field_30;       /* 0x030 */
    POLY_FT4 field_34[15];        /* 0x034 */
    POLY_FT4 field_28C[840];      /* 0x28C */
    POLY_FT4 field_85CC[200];          /* 0x85CC */
    POLY_FT4 *field_A50C;              /* 0xA50C */
    POLY_F4 field_A510[5];             /* 0xA510 */
    int     field_A588;                /* 0xA588 */
    char    pad_A58C[0xA590 - 0xA58C]; /* 0xA58C */
    unsigned char field_A590[5];       /* 0xA590 */
    unsigned char field_A595[2];       /* 0xA595 */
    unsigned char field_A597[0xA8DF - 0xA597]; /* 0xA597 */
    unsigned char field_A8DF[200];             /* 0xA8DF */
    unsigned char field_A9A7[0xA9B6 - 0xA9A7]; /* 0xA9A7 */
    unsigned char field_A9B6[0xAD00 - 0xA9B6]; /* 0xA9B6 */
    GV_PAD *pad;      /* 0xAD00 */
    int     field_AD04;      /* 0xAD04 */
    void   *field_AD08;      /* 0xAD08 */
    int    *field_AD0C;      /* 0xAD0C */
    int     field_AD10;      /* 0xAD10 */
    int     field_AD14;      /* 0xAD14 */
    int    *field_AD18;      /* 0xAD18 */
    void  **field_AD1C;      /* 0xAD1C */
    int     field_AD20;      /* 0xAD20 */
    int     field_AD24;      /* 0xAD24 */
    int     field_AD28;      /* 0xAD28 */
    int     field_AD2C;      /* 0xAD2C */
    int     field_AD30;      /* 0xAD30 */
    int     field_AD34;      /* 0xAD34 */
    int     field_AD38;      /* 0xAD38 */
    int     field_AD3C;      /* 0xAD3C */
    int     field_AD40;      /* 0xAD40 */
    int     field_AD44;      /* 0xAD44 */
    int     field_AD48;      /* 0xAD48 */
    char    pad_AD4C[0x4];   /* 0xAD4C */
    int     field_AD50;      /* 0xAD50 */
    int     field_AD54;      /* 0xAD54 */
    int     field_AD58;      /* 0xAD58 */
    int     field_AD5C;      /* 0xAD5C */
    int     field_AD60;      /* 0xAD60 */
    char    pad_AD64[0x8];   /* 0xAD64 */
    int     field_AD6C;      /* 0xAD6C */
    int     field_AD70;      /* 0xAD70 */
    int     field_AD74;      /* 0xAD74 */
    int     field_AD78;      /* 0xAD78 */
    int     field_AD7C;      /* 0xAD7C */
    int     field_AD80;      /* 0xAD80 */
    int     field_AD84;      /* 0xAD84 */
    int     field_AD88;      /* 0xAD88 */
    int     field_AD8C;      /* 0xAD8C */
    int     field_AD90;      /* 0xAD90 */
    int     field_AD94;      /* 0xAD94 */
    int     field_AD98;      /* 0xAD98 */
    int     field_AD9C;      /* 0xAD9C */
    int     field_ADA0;      /* 0xADA0 */
    int     field_ADA4;      /* 0xADA4 */
    int     field_ADA8;      /* 0xADA8 */
    int     field_ADAC;      /* 0xADAC */
    int     field_ADB0;      /* 0xADB0 */
    char    pad_ADB4[0x4];   /* 0xADB4 */
    int     field_ADB8;      /* 0xADB8 */
    int     field_ADBC;      /* 0xADBC */
    int     field_ADC0;      /* 0xADC0 */
    char    field_ADC4;      /* 0xADC4 */
    char    pad_ADC5[0x3];   /* 0xADC5 */
} Work;

typedef struct
{
    short field_0;
    short field_2;
} BrfKeyframe;

/* Fixed RAM buffer (outside any linked section) that holds a copy of the
 * graph polygons during the fade transition. */
#define BRF_FADE_POLY_BUFFER ((POLY_FT4 *)0x8018E800)

DG_TEX *brf_800CABF4();
extern char brf_dword_800E1BF0[];
extern const char brf_dword_800E1D64[];

DG_TEX *brf_800CABF4(work, id)
Work *work;
int id;
{
    int i;
    int found = 0;
    for (i = 0; i < work->field_AD10; i++)
    {
        if (work->field_AD0C[i] == id)
        {
            return (DG_TEX *)((char *)work->field_AD08 + i * 12);
        }
    }
    if (!found)
    {
        printf(brf_dword_800E1BF0, id);
    }
    return 0;
}
void brf_800CAC7C(Work *work, int id)
{
    int i;
    int found = 0;
    DG_Image *result = 0;
    for (i = 0; i < work->field_AD14; i++)
    {
        if (work->field_AD18[i] == id)
        {
            result = work->field_AD1C[i];
            found = 1;
        }
    }
    if (found)
    {
        LoadImage(&result[0].dim, (u_long *)result[0].data);
        LoadImage(&result[1].dim, (u_long *)result[1].data);
    }
    else
    {
        printf(brf_dword_800E1BF0, id);
    }
}
extern const char brf_dword_800E1C14[];
int jimctrl_helper_80037F68();
extern int brf_dword_800C5094;

void brf_800CAD24(Work *work, POLY_FT4 *dest, int a2, int a3, int a4)
{
    DG_TEX *g;
    int u, uw, v, vh;

    work->field_AD48 = a2;
    g = brf_800CABF4(work, ((unsigned short *)((int *)&brf_dword_800C5094)[a4])[a3]);
    u = g->off_x;
    uw = u + g->w + 1;
    v = g->off_y;
    vh = v + g->h + 1;

    dest->u0 = u;
    dest->v0 = v;
    dest->u1 = uw;
    dest->v1 = v;
    dest->u2 = u;
    dest->v2 = vh;
    dest->u3 = uw;
    dest->v3 = vh;
    dest->tpage = g->tpage;
    dest->clut = g->clut;
}

void brf_800CADD4(Work *work, void *a1, int a2)
{
    int v0 = jimctrl_helper_80037F68(GV_StrCode(brf_dword_800E1C14));
    int s0 = v0 & 0xFF;

    work->field_AD60 = v0;
    if (work->field_AD44 != s0)
    {
        brf_800CAD24(work, a1, 0, s0, a2);
    }
    else if (work->field_AD48 != 0)
    {
        brf_800CAD24(work, a1, 1, s0, a2);
    }
    work->field_AD44 = s0;
}
extern const char brf_dword_800E1C20[];
extern const char brf_dword_800E1C30[];
extern const char brf_dword_800E1C40[];
extern const char brf_dword_800E1C50[];

void brf_800CAE84(Work *work, int a, int b)
{
    POLY_FT4 *base = work->field_28C;
    POLY_FT4 *p;
    DG_TEX *tex;
    int n;
    unsigned int c;
    int t2;
    unsigned short u;
    int w;
    int pb;
    int t1;
    int v;
    int h;
    n = work->field_AD38;
    if (n < 32)
    {
        n = n * 4;
        c = 128 - n;
        base[a].r0 = c;
        base[a].g0 = c;
        base[a].b0 = c;
        base[b].r0 = n;
        base[b].g0 = n;
        base[b].b0 = n;
        work->field_AD38++;
    }
    else if (n == 32)
    {
        switch (work->field_AD74)
        {
            case 1:
                tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C20));
                p = (POLY_FT4 *) (a * sizeof(POLY_FT4) + ((int) base));
                u = tex->off_x;
                w = tex->w;
                v = tex->off_y;
                h = tex->h;
                w = w + u;
                w++;
                p->v0 = v;
                p->v1 = v;
                v = v + h;
                v++;
                p->u0 = u;
                p->u1 = w;
                p->u2 = u;
                p->v2 = v;
                p->u3 = w;
                p->v3 = v;
                p->tpage = tex->tpage;
                p->clut = tex->clut;
                break;

            case 2:
                tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C30));
                u = tex->off_x;
                w = tex->w;
                v = tex->off_y;
                h = tex->h;
                w = w + u;
                w++;
                ((POLY_FT4 *) (a * sizeof(POLY_FT4) + ((int) base)))->v0 = v;
                ((POLY_FT4 *) (a * sizeof(POLY_FT4) + ((int) base)))->v1 = v;
                v = v + h;
                v++;
                ((POLY_FT4 *) (a * sizeof(POLY_FT4) + ((int) base)))->u0 = u;
                pb = (int) base;
                ((POLY_FT4 *) (a * sizeof(POLY_FT4) + ((int) base)))->u1 = w;
                ((POLY_FT4 *) (a * sizeof(POLY_FT4) + ((int) base)))->u2 = u;
                ((POLY_FT4 *) (a * sizeof(POLY_FT4) + ((int) base)))->v2 = v;
                ((POLY_FT4 *) (a * sizeof(POLY_FT4) + ((int) base)))->u3 = w;
                ((POLY_FT4 *) (a * sizeof(POLY_FT4) + pb))->v3 = v;
                ((POLY_FT4 *) (a * sizeof(POLY_FT4) + ((int) base)))->tpage = tex->tpage;
                ((POLY_FT4 *) (a * sizeof(POLY_FT4) + ((int) base)))->clut = tex->clut;
                break;

        }

        if (tex->tpage)
        {
            n = 128;
            base[a].r0 = 0;
            base[a].g0 = 0;
            base[a].b0 = 0;
            base[b].r0 = n;
            base[b].g0 = n;
            base[b].b0 = n;
            work->field_AD38++;
        }
        else
        {
            n = 128;
            base[a].r0 = 0;
            base[a].g0 = 0;
            base[a].b0 = 0;
            base[b].r0 = n;
            base[b].g0 = n;
            base[b].b0 = n;
            work->field_AD38++;
        }
    }
    else if (n < 64)
    {
        n = (n - 32) * 4;
        t1 = n;
        c = t1;
        c = 128 - c;
        base[a].r0 = n;
        base[a].g0 = n;
        base[a].b0 = n;
        base[b].r0 = c;
        base[b].g0 = c;
        base[b].b0 = c;
        work->field_AD38++;
    }
    else if (n == 64)
    {
        switch (work->field_AD74)
        {
            case 1:
                tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C40));
                u = tex->off_x;
                w = tex->w;
                v = tex->off_y;
                h = tex->h;
                w = w + u;
                w++;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->v0 = v;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->v1 = v;
                v = v + h;
                v++;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->u0 = u;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->u1 = w;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->u2 = u;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->v2 = v;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->u3 = w;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->v3 = v;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->tpage = tex->tpage;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->clut = tex->clut;
                work->field_AD74 = 2;
                break;

            case 2:
                tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C50));
                u = tex->off_x;
                w = tex->w;
                v = tex->off_y;
                h = tex->h;
                w = w + u;
                w++;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->v0 = v;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->v1 = v;
                v = v + h;
                v++;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->u0 = u;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->u1 = w;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->u2 = u;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->v2 = v;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->u3 = w;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->v3 = v;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->tpage = tex->tpage;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->clut = tex->clut;
                work->field_AD74 = 1;
                break;

        }

        n = 128;
        work->field_AD38 = 0;
        base[a].r0 = n;
        base[a].g0 = n;
        t2 = n;
        base[a].b0 = t2;
        base[b].r0 = 0;
        base[b].g0 = 0;
        base[b].b0 = 0;
    }
}
void brf_800CB23C(Work *work, int a, int b)
{
    POLY_FT4 *base = work->field_28C;
    POLY_FT4 *p;
    DG_TEX *tex;
    int n;
    unsigned int c;
    int t2;
    unsigned short u;
    int w;
    int pb;
    int t1;
    int v;
    int h;
    n = work->field_AD38;
    if (n < 32)
    {
        n = n * 4;
        c = 128 - n;
        base[a].r0 = c;
        base[a].g0 = c;
        base[a].b0 = c;
        base[b].r0 = n;
        base[b].g0 = n;
        base[b].b0 = n;
        work->field_AD38++;
    }
    else if (n == 32)
    {
        switch (work->field_AD74)
        {
            case 1:
                tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C20));
                p = (POLY_FT4 *) (a * sizeof(POLY_FT4) + ((int) base));
                u = tex->off_x;
                w = tex->w;
                v = tex->off_y;
                h = tex->h;
                w = w + u;
                w++;
                p->v0 = v;
                p->v1 = v;
                v = v + h;
                v++;
                p->u0 = u;
                p->u1 = w;
                p->u2 = u;
                p->v2 = v;
                p->u3 = w;
                p->v3 = v;
                p->tpage = tex->tpage;
                p->clut = tex->clut;
                break;

            case 2:
                tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C30));
                u = tex->off_x;
                w = tex->w;
                v = tex->off_y;
                h = tex->h;
                w = w + u;
                w++;
                ((POLY_FT4 *) (a * sizeof(POLY_FT4) + ((int) base)))->v0 = v;
                ((POLY_FT4 *) (a * sizeof(POLY_FT4) + ((int) base)))->v1 = v;
                v = v + h;
                v++;
                ((POLY_FT4 *) (a * sizeof(POLY_FT4) + ((int) base)))->u0 = u;
                pb = (int) base;
                ((POLY_FT4 *) (a * sizeof(POLY_FT4) + ((int) base)))->u1 = w;
                ((POLY_FT4 *) (a * sizeof(POLY_FT4) + ((int) base)))->u2 = u;
                ((POLY_FT4 *) (a * sizeof(POLY_FT4) + ((int) base)))->v2 = v;
                ((POLY_FT4 *) (a * sizeof(POLY_FT4) + ((int) base)))->u3 = w;
                ((POLY_FT4 *) (a * sizeof(POLY_FT4) + pb))->v3 = v;
                ((POLY_FT4 *) (a * sizeof(POLY_FT4) + ((int) base)))->tpage = tex->tpage;
                ((POLY_FT4 *) (a * sizeof(POLY_FT4) + ((int) base)))->clut = tex->clut;
                break;

        }

        if (tex->tpage)
        {
            n = 128;
            base[a].r0 = 0;
            base[a].g0 = 0;
            base[a].b0 = 0;
            base[b].r0 = n;
            base[b].g0 = n;
            base[b].b0 = n;
            work->field_AD38++;
        }
        else
        {
            n = 128;
            base[a].r0 = 0;
            base[a].g0 = 0;
            base[a].b0 = 0;
            base[b].r0 = n;
            base[b].g0 = n;
            base[b].b0 = n;
            work->field_AD38++;
        }
    }
    else if (n < 64)
    {
        n = (n - 32) * 4;
        t1 = n;
        c = t1;
        c = 128 - c;
        base[a].r0 = n;
        base[a].g0 = n;
        base[a].b0 = n;
        base[b].r0 = c;
        base[b].g0 = c;
        base[b].b0 = c;
        work->field_AD38++;
    }
    else if (n == 64)
    {
        switch (work->field_AD74)
        {
            case 1:
                tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C40));
                u = tex->off_x;
                w = tex->w;
                v = tex->off_y;
                h = tex->h;
                w = w + u;
                w++;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->v0 = v;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->v1 = v;
                v = v + h;
                v++;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->u0 = u;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->u1 = w;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->u2 = u;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->v2 = v;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->u3 = w;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->v3 = v;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->tpage = tex->tpage;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->clut = tex->clut;
                work->field_AD74 = 2;
                break;

            case 2:
                tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C50));
                u = tex->off_x;
                w = tex->w;
                v = tex->off_y;
                h = tex->h;
                w = w + u;
                w++;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->v0 = v;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->v1 = v;
                v = v + h;
                v++;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->u0 = u;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->u1 = w;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->u2 = u;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->v2 = v;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->u3 = w;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->v3 = v;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->tpage = tex->tpage;
                ((POLY_FT4 *) (b * sizeof(POLY_FT4) + ((int) base)))->clut = tex->clut;
                work->field_AD74 = 1;
                break;

        }

        n = 128;
        work->field_AD38 = 0;
        base[a].r0 = n;
        base[a].g0 = n;
        t2 = n;
        base[a].b0 = t2;
        base[b].r0 = 0;
        base[b].g0 = 0;
        base[b].b0 = 0;
    }
}
extern const char brf_dword_800E1C60[];
extern const char brf_dword_800E1C70[];
extern const char brf_dword_800E1C80[];

void brf_800CB5F4(Work *work, int a, int b)
{
    POLY_FT4 *base = work->field_28C;
    DG_TEX *tex;
    int n, c;

    n = work->field_AD38;
    if (n < 32)
    {
        n *= 4;
        c = 128 - n;
        base[a].r0 = c;
        base[a].g0 = c;
        base[a].b0 = c;
        base[b].r0 = n;
        base[b].g0 = n;
        base[b].b0 = n;
        work->field_AD38++;
    }
    else if (n == 32)
    {
        switch (work->field_AD74)
        {
        case 1:
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C60));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[a].v0 = v;
            base[a].v1 = v;
            v = v + h;
            v++;
            base[a].u0 = u;
            base[a].u1 = w;
            base[a].u2 = u;
            base[a].v2 = v;
            base[a].u3 = w;
            base[a].v3 = v;
            base[a].tpage = tex->tpage;
            base[a].clut = tex->clut;
            break;
        }
        case 2:
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C70));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[a].v0 = v;
            base[a].v1 = v;
            v = v + h;
            v++;
            base[a].u0 = u;
            base[a].u1 = w;
            base[a].u2 = u;
            base[a].v2 = v;
            base[a].u3 = w;
            base[a].v3 = v;
            base[a].tpage = tex->tpage;
            base[a].clut = tex->clut;
            break;
        }
        case 3:
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C80));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[a].v0 = v;
            base[a].v1 = v;
            v = v + h;
            v++;
            base[a].u0 = u;
            base[a].u1 = w;
            base[a].u2 = u;
            base[a].v2 = v;
            base[a].u3 = w;
            base[a].v3 = v;
            base[a].tpage = tex->tpage;
            base[a].clut = tex->clut;
            break;
        }
        }
        n = 128;
        base[a].r0 = 0;
        base[a].g0 = 0;
        base[a].b0 = 0;
        base[b].r0 = n;
        base[b].g0 = n;
        base[b].b0 = n;
        work->field_AD38++;
    }
    else if (n < 64)
    {
        n = (n - 32) * 4;
        c = 128 - n;
        base[a].r0 = n;
        base[a].g0 = n;
        base[a].b0 = n;
        base[b].r0 = c;
        base[b].g0 = c;
        base[b].b0 = c;
        work->field_AD38++;
    }
    else if (n == 64)
    {
        switch (work->field_AD74)
        {
        case 1:
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C80));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[b].v0 = v;
            base[b].v1 = v;
            v = v + h;
            v++;
            base[b].u0 = u;
            base[b].u1 = w;
            base[b].u2 = u;
            base[b].v2 = v;
            base[b].u3 = w;
            base[b].v3 = v;
            base[b].tpage = tex->tpage;
            base[b].clut = tex->clut;
            work->field_AD74 = 2;
            break;
        }
        case 2:
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C60));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[b].v0 = v;
            base[b].v1 = v;
            v = v + h;
            v++;
            base[b].u0 = u;
            base[b].u1 = w;
            base[b].u2 = u;
            base[b].v2 = v;
            base[b].u3 = w;
            base[b].v3 = v;
            base[b].tpage = tex->tpage;
            base[b].clut = tex->clut;
            work->field_AD74 = 3;
            break;
        }
        case 3:
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C70));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[b].v0 = v;
            base[b].v1 = v;
            v = v + h;
            v++;
            base[b].u0 = u;
            base[b].u1 = w;
            base[b].u2 = u;
            base[b].v2 = v;
            base[b].u3 = w;
            base[b].v3 = v;
            base[b].tpage = tex->tpage;
            base[b].clut = tex->clut;
            work->field_AD74 = 3;
            break;
        }
        }
        n = 128;
        work->field_AD38 = 0;
        base[a].r0 = n;
        base[a].g0 = n;
        base[a].b0 = n;
        base[b].r0 = 0;
        base[b].g0 = 0;
        base[b].b0 = 0;
    }
}
void brf_800CB5F4(Work *work, int a, int b);
extern int brf_dword_800C50DC;

void brf_800CBA84(Work *work, POLY_FT4 *dest, int idx)
{
    DG_TEX *g = brf_800CABF4(work, ((unsigned short *)((int *)&brf_dword_800C50DC)[idx])[(work->field_AD40 - 1) / 2]);
    int u = g->off_x;
    int uw = u + g->w + 1;
    int v = g->off_y;
    int vh = v + g->h + 1;

    dest->u0 = u;
    dest->v0 = v;
    dest->u1 = uw;
    dest->v1 = v;
    dest->u2 = u;
    dest->v2 = vh;
    dest->u3 = uw;
    dest->v3 = vh;
    dest->tpage = g->tpage;
    dest->clut = g->clut;

    work->field_AD40++;
    if (work->field_AD40 >= 7)
    {
        work->field_AD40 = 0;
    }
}
extern const char brf_dword_800E1C90[];

void brf_800CBB68(Work *work, void *a1, int a2)
{
    if (work->field_AD60 >> 8)
    {
        if (work->field_AD40)
        {
            printf((char *)brf_dword_800E1C90);
        }
        else
        {
            work->field_AD40 = 1;
        }
    }
    if (work->field_AD40)
    {
        brf_800CBA84(work, a1, a2);
    }
}
extern int brf_dword_800C50E8;
extern int brf_dword_800C50F4;

void brf_800CBC04(Work *work, POLY_FT4 *dest, int idx)
{
    unsigned short *tbl = (unsigned short *)&brf_dword_800C50E8;
    DG_TEX *g = brf_800CABF4(work, tbl[idx / 3]);
    int u = g->off_x;
    int uw = u + g->w + 1;
    int v = g->off_y;
    int vh = v + g->h + 1;

    dest->u0 = u;
    dest->v0 = v;
    dest->u1 = uw;
    dest->v1 = v;
    dest->u2 = u;
    dest->v2 = vh;
    dest->u3 = uw;
    dest->v3 = vh;
    dest->tpage = g->tpage;
    dest->clut = g->clut;
}
void brf_800CBCB0(Work *work, POLY_FT4 *dest, int idx)
{
    unsigned short *tbl = (unsigned short *)&brf_dword_800C50F4;
    DG_TEX *g = brf_800CABF4(work, tbl[idx / 3]);
    int u = g->off_x;
    int uw = u + g->w + 1;
    int v = g->off_y;
    int vh = v + g->h + 1;

    dest->u0 = u;
    dest->v0 = v;
    dest->u1 = uw;
    dest->v1 = v;
    dest->u2 = u;
    dest->v2 = vh;
    dest->u3 = uw;
    dest->v3 = vh;
    dest->tpage = g->tpage;
    dest->clut = g->clut;
}

void brf_800CBD5C(Work *work, void *a1)
{
    if (work->field_AD34 % 3 == 2)
    {
        brf_800CBC04(work, a1, work->field_AD34);
    }
    work->field_AD34++;
}
void brf_800CBDC8(Work *work, void *a1)
{
    if (work->field_AD34 % 3 == 2)
    {
        brf_800CBCB0(work, a1, work->field_AD34);
    }
    work->field_AD34++;
}
extern const char brf_dword_800E1CA0[];
extern const char brf_dword_800E1CB0[];
void brf_800CBE34(Work *work, POLY_FT4 *dest)
{
    DG_TEX *tex;
    int u, uw, v, vh;

    switch (work->field_AD30 % 128)
    {
    case 0:
    case 6:
    case 12:
    case 18:
    case 24:
        tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1CA0));
        break;
    case 3:
    case 9:
    case 15:
    case 21:
        tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1CB0));
        break;
    default:
        goto advance;
    }
    u = tex->off_x;
    uw = u + tex->w + 1;
    v = tex->off_y;
    vh = v + tex->h + 1;
    dest->u0 = u;
    dest->v0 = v;
    dest->u1 = uw;
    dest->v1 = v;
    dest->u2 = u;
    dest->v2 = vh;
    dest->u3 = uw;
    dest->v3 = vh;
    dest->tpage = tex->tpage;
    dest->clut = tex->clut;
advance:
    work->field_AD30++;
}

const char brf_dword_800E1D28[12] = "b_eye_open";
const char brf_dword_800E1D34[12] = "b_eye_half";
const char brf_dword_800E1D40[12] = "b_eye_close";
const char brf_dword_800E1D4C[12] = "b_eye_down";
const char brf_dword_800E1D58[4] = "abc";
const char brf_dword_800E1D5C[8] = "0123";
const char brf_dword_800E1D64[8] = "0123s";

extern const char brf_dword_800E1D28[];
extern const char brf_dword_800E1D34[];
extern const char brf_dword_800E1D40[];
extern const char brf_dword_800E1D4C[];

void brf_800CBF48(Work *work, POLY_FT4 *p)
{
    DG_TEX *tex;
    short   u;
    int     w;
    u_long  tw;
    int     v;
    int     h;

    switch (work->field_AD30)
    {
    case 0:
        tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1D28));
        break;
    case 4:
        tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1D34));
        break;
    case 7:
        tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1D40));
        break;
    case 10:
        tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1D4C));
        break;
    default:
        goto inc;
    }

    u = tex->off_x;
    tw = tex->w;
    w = tw;
    v = tex->off_y;
    h = tex->h;
    w = u + w;
    w++;
    p->v0 = v;
    p->v1 = v;
    v = v + h;
    v++;
    p->u0 = u;
    p->u1 = w;
    p->u2 = u;
    p->v2 = v;
    p->u3 = w;
    p->v3 = v;
    p->tpage = tex->tpage;
    p->clut = tex->clut;
inc:
    work->field_AD30++;
}
extern const char brf_dword_800E1D58[];

void brf_800CC070(Work *work, int idx)
{
    POLY_FT4 *p = &work->field_34[2];
    DG_TEX *tex = DG_GetTexture(GV_StrCode(brf_dword_800E1D58));
    int w1 = tex->w + 1;
    int ul = tex->off_x + w1 * idx / 3;
    int ur = tex->off_x + w1 * (idx + 1) / 3;
    int vt = tex->off_y;
    int h1 = tex->h + 1;
    int vb = tex->off_y + h1;

    p->u0 = ul;
    p->v0 = vt;
    p->u1 = ur;
    p->v1 = vt;
    p->u2 = ul;
    p->v2 = vb;
    p->u3 = ur;
    p->v3 = vb;
    p->tpage = tex->tpage;
    p->clut = tex->clut;
}
void brf_800CC150(Work *work)
{
    int i;

    work->field_A595[0] = 0;
    work->field_A9A7[0] = 0;

    for (i = 1; i < 15; i++)
    {
        work->field_A9A7[i] = 2;
    }
}
void brf_800CC070();
extern short brf_dword_800C3508[];

void brf_800CC190(Work *work)
{
    int i;

    work->field_AD5C = 0;
    work->field_AD2C = 0;
    work->field_AD44 = 0;
    work->field_AD48 = 0;
    work->field_ADB8 = 0;
    work->field_ADBC = 0;

    for (i = 1; i < 15; i++)
    {
        work->field_A9A7[i] = 2;
    }

    brf_800CC070(work, 0);
    GM_SeSet2(0, 0x3F, 0xC1);

    {
        short *tbl = (short *)&brf_dword_800C3508;
        for (i = 0; i < tbl[work->field_A588]; i++)
        {
            work->field_A597[i] = 0;
        }
    }

    work->field_ADC0 = GV_RandU(8) + 8;
}

void brf_800CC28C(Work *work)
{
    int i;

    work->field_AD5C = 0;
    work->field_AD40 = 0;
    work->field_AD44 = 0;
    work->field_AD48 = 0;
    work->field_ADB8 = 0;
    work->field_ADBC = 0;

    for (i = 1; i < 15; i++)
    {
        work->field_A9A7[i] = 2;
    }

    brf_800CC070(work, 1);
    GM_SeSet2(0, 0x3F, 0xC1);

    {
        short *tbl = (short *)&brf_dword_800C3508;
        for (i = 0; i < tbl[work->field_A588]; i++)
        {
            work->field_A597[i] = 0;
        }
    }

    work->field_ADC0 = GV_RandU(8) + 8;
}

void brf_800CC388(Work *work)
{
    int i;

    work->field_AD5C = 0;
    work->field_AD44 = 0;
    work->field_AD48 = 0;
    work->field_ADB8 = 0;
    work->field_ADBC = 0;

    for (i = 1; i < 15; i++)
    {
        work->field_A9A7[i] = 2;
    }

    brf_800CC070(work, 2);
    GM_SeSet2(0, 0x3F, 0xC1);

    {
        short *tbl = (short *)&brf_dword_800C3508;
        for (i = 0; i < tbl[work->field_A588]; i++)
        {
            work->field_A597[i] = 0;
        }
    }

    work->field_ADC0 = GV_RandU(8) + 8;
}

void brf_800CC480(Work *work)
{
    int i;

    work->field_AD5C = 0;
    work->field_ADB8 = 0;
    work->field_ADBC = 0;

    for (i = 1; i < 15; i++)
    {
        work->field_A9A7[i] = 0;
    }

    GM_SeSet2(0, 0x3F, 0xC1);

    {
        short *tbl = (short *)&brf_dword_800C3508;
        for (i = 0; i < tbl[work->field_A588]; i++)
        {
            work->field_A597[i] = 0;
        }
    }

    work->field_ADC0 = GV_RandU(8) + 8;
}

void brf_800CC560(Work *work)
{
    int i;

    work->field_AD5C = 0;

    for (i = 0; i < ((short *)&brf_dword_800C3508)[work->field_A588]; i++)
    {
        work->field_A597[i] = 0;
    }
}
int brf_800CC5CC(int a)
{
    if (a < 0 || a > 9)
    {
        a = 0;
    }

    return a;
}
extern const char brf_dword_800E1D5C[];

void brf_800CC5E4(Work *work, POLY_FT4 *poly, POLY_FT4 *other)
{
    POLY_FT4 *base = work->field_34;
    DG_TEX *tex;
    int x, y, width;
    int xmin, xmax, ymin, ymax;
    int x0, x1, y0, y1, w0, w1;

    tex = DG_GetTexture(GV_StrCode(brf_dword_800E1D5C));
    xmax = poly->x1;
    ymax = poly->y2;
    xmin = poly->x0;
    ymin = poly->y0;
    if (xmax < other->x1) xmax = other->x1;
    if (ymax < other->y2) ymax = other->y2;
    if (other->x0 < xmin) xmin = other->x0;
    if (other->y0 < ymin) ymin = other->y0;
    x = (xmax + xmin + 300) / 10;
    y = (ymax + ymin + 250) / 10;
    width = (xmax - xmin) / 10;
    x0 = x / 10;
    x1 = x % 10;
    y0 = y / 10;
    y1 = y % 10;
    w0 = width / 10;
    w1 = width % 10;
    x0 = brf_800CC5CC(x0);
    x1 = brf_800CC5CC(x1);
    y0 = brf_800CC5CC(y0);
    y1 = brf_800CC5CC(y1);
    w0 = brf_800CC5CC(w0);
    w1 = brf_800CC5CC(w1);

    {
        int u, v, w, h, left, right;
        w = tex->w + 1;
        h = tex->h + 1;
        u = tex->off_x;
        v = tex->off_y;
        left = u + w * x0 / 10;
        right = u + w * (x0 + 1) / 10;
        base[5].u0 = left;
        base[5].v0 = v;
        base[5].u1 = right;
        base[5].v1 = v;
        base[5].u2 = left;
        base[5].v2 = v + h;
        base[5].u3 = right;
        base[5].v3 = v + h;
        base[5].tpage = tex->tpage;
        base[5].clut = tex->clut;
    }

    {
        int u, v, w, h, left, right;
        w = tex->w + 1;
        h = tex->h + 1;
        u = tex->off_x;
        v = tex->off_y;
        left = u + w * x1 / 10;
        right = u + w * (x1 + 1) / 10;
        base[6].u0 = left;
        base[6].v0 = v;
        base[6].u1 = right;
        base[6].v1 = v;
        base[6].u2 = left;
        base[6].v2 = v + h;
        base[6].u3 = right;
        base[6].v3 = v + h;
        base[6].tpage = tex->tpage;
        base[6].clut = tex->clut;
    }

    {
        int u, v, w, h, left, right;
        w = tex->w + 1;
        h = tex->h + 1;
        u = tex->off_x;
        v = tex->off_y;
        left = u + w * y0 / 10;
        right = u + w * (y0 + 1) / 10;
        base[9].u0 = left;
        base[9].v0 = v;
        base[9].u1 = right;
        base[9].v1 = v;
        base[9].u2 = left;
        base[9].v2 = v + h;
        base[9].u3 = right;
        base[9].v3 = v + h;
        base[9].tpage = tex->tpage;
        base[9].clut = tex->clut;
    }

    {
        int u, v, w, h, left, right;
        w = tex->w + 1;
        h = tex->h + 1;
        u = tex->off_x;
        v = tex->off_y;
        left = u + w * y1 / 10;
        right = u + w * (y1 + 1) / 10;
        base[10].u0 = left;
        base[10].v0 = v;
        base[10].u1 = right;
        base[10].v1 = v;
        base[10].u2 = left;
        base[10].v2 = v + h;
        base[10].u3 = right;
        base[10].v3 = v + h;
        base[10].tpage = tex->tpage;
        base[10].clut = tex->clut;
    }

    {
        int u, v, w, left, right;
        unsigned int h;
        w = tex->w + 1;
        u = tex->off_x;
        v = tex->off_y;
        h = tex->h + 1;
        left = u + w * w0 / 10;
        right = u + w * (w0 + 1) / 10;
        base[13].u0 = left;
        base[13].v0 = v;
        base[13].u1 = right;
        base[13].v1 = v;
        base[13].u2 = left;
        base[13].v2 = v + h;
        base[13].u3 = right;
        base[13].v3 = v + h;
        base[13].tpage = tex->tpage;
        base[13].clut = tex->clut;
    }

    {
        int u, v, w, h, left, right;
        w = tex->w + 1;
        h = tex->h + 1;
        u = tex->off_x;
        v = tex->off_y;
        left = u + w * w1 / 10;
        right = u + w * (w1 + 1) / 10;
        base[14].u0 = left;
        base[14].v0 = v;
        base[14].u1 = right;
        base[14].v1 = v;
        base[14].u2 = left;
        base[14].v2 = v + h;
        base[14].u3 = right;
        base[14].v3 = v + h;
        base[14].tpage = tex->tpage;
        base[14].clut = tex->clut;
    }
}
void brf_800CCBD4(Work *work, POLY_FT4 *poly)
{
    POLY_FT4 *base = work->field_34;
    DG_TEX *tex;
    int x, y, width;
    int x0, x1, y0, y1, w0, w1;

    tex = DG_GetTexture(GV_StrCode(brf_dword_800E1D5C));
    x = (poly->x1 + poly->x0 + 300) / 10;
    y = (poly->y2 + poly->y0 + 250) / 10;
    width = (poly->x1 - poly->x0) / 10;
    x0 = x / 10;
    x1 = x % 10;
    y0 = y / 10;
    y1 = y % 10;
    w0 = width / 10;
    w1 = width % 10;
    x0 = brf_800CC5CC(x0);
    x1 = brf_800CC5CC(x1);
    y0 = brf_800CC5CC(y0);
    y1 = brf_800CC5CC(y1);
    w0 = brf_800CC5CC(w0);
    w1 = brf_800CC5CC(w1);

    {
        int u, v, w, h, left, right;
        w = tex->w + 1;
        h = tex->h + 1;
        u = tex->off_x;
        v = tex->off_y;
        left = u + w * x0 / 10;
        right = u + w * (x0 + 1) / 10;
        base[5].u0 = left;
        base[5].v0 = v;
        base[5].u1 = right;
        base[5].v1 = v;
        base[5].u2 = left;
        base[5].v2 = v + h;
        base[5].u3 = right;
        base[5].v3 = v + h;
        base[5].tpage = tex->tpage;
        base[5].clut = tex->clut;
    }

    {
        int u, v, w, h, left, right;
        w = tex->w + 1;
        h = tex->h + 1;
        u = tex->off_x;
        v = tex->off_y;
        left = u + w * x1 / 10;
        right = u + w * (x1 + 1) / 10;
        base[6].u0 = left;
        base[6].v0 = v;
        base[6].u1 = right;
        base[6].v1 = v;
        base[6].u2 = left;
        base[6].v2 = v + h;
        base[6].u3 = right;
        base[6].v3 = v + h;
        base[6].tpage = tex->tpage;
        base[6].clut = tex->clut;
    }

    {
        int u, v, w, h, left, right;
        w = tex->w + 1;
        h = tex->h + 1;
        u = tex->off_x;
        v = tex->off_y;
        left = u + w * y0 / 10;
        right = u + w * (y0 + 1) / 10;
        base[9].u0 = left;
        base[9].v0 = v;
        base[9].u1 = right;
        base[9].v1 = v;
        base[9].u2 = left;
        base[9].v2 = v + h;
        base[9].u3 = right;
        base[9].v3 = v + h;
        base[9].tpage = tex->tpage;
        base[9].clut = tex->clut;
    }

    {
        int u, v, w, h, left, right;
        w = tex->w + 1;
        h = tex->h + 1;
        u = tex->off_x;
        v = tex->off_y;
        left = u + w * y1 / 10;
        right = u + w * (y1 + 1) / 10;
        base[10].u0 = left;
        base[10].v0 = v;
        base[10].u1 = right;
        base[10].v1 = v;
        base[10].u2 = left;
        base[10].v2 = v + h;
        base[10].u3 = right;
        base[10].v3 = v + h;
        base[10].tpage = tex->tpage;
        base[10].clut = tex->clut;
    }

    {
        int u, v, w, left, right;
        unsigned int h;
        w = tex->w + 1;
        u = tex->off_x;
        v = tex->off_y;
        h = tex->h + 1;
        left = u + w * w0 / 10;
        right = u + w * (w0 + 1) / 10;
        base[13].u0 = left;
        base[13].v0 = v;
        base[13].u1 = right;
        base[13].v1 = v;
        base[13].u2 = left;
        base[13].v2 = v + h;
        base[13].u3 = right;
        base[13].v3 = v + h;
        base[13].tpage = tex->tpage;
        base[13].clut = tex->clut;
    }

    {
        int u, v, w, h, left, right;
        w = tex->w + 1;
        h = tex->h + 1;
        u = tex->off_x;
        v = tex->off_y;
        left = u + w * w1 / 10;
        right = u + w * (w1 + 1) / 10;
        base[14].u0 = left;
        base[14].v0 = v;
        base[14].u1 = right;
        base[14].v1 = v;
        base[14].u2 = left;
        base[14].v2 = v + h;
        base[14].u3 = right;
        base[14].v3 = v + h;
        base[14].tpage = tex->tpage;
        base[14].clut = tex->clut;
    }
}
void brf_800CD164(Work *work)
{
    int x0, x1, y0, y1;
    int r, g, b;
    int i;
    int dx, dy;
    int count;
    int tick = work->field_ADB8;

    switch (work->field_ADBC)
    {
    case 0:
        if (tick < 5)
        {
            work->field_A50C = BRF_FADE_POLY_BUFFER;
            for (i = 0; i < brf_dword_800C3508[work->field_A588]; i++)
            {
                work->field_A50C[i] = work->field_28C[i];
                x0 = work->field_A50C[i].x0;
                x1 = work->field_A50C[i].x3;
                y0 = work->field_A50C[i].y0;
                y1 = work->field_A50C[i].y3;
                r = work->field_A50C[i].r0;
                g = work->field_A50C[i].g0;
                b = work->field_A50C[i].b0;
                if (tick < 3)
                {
                    x0 = x0 * (22 - tick) / 20;
                    x1 = x1 * (22 - tick) / 20;
                    y0 += work->field_ADC0 * tick;
                    y1 += work->field_ADC0 * tick;
                }
                r = r * (tick + 4) / 8;
                g = g * (tick + 4) / 8;
                b = b * (tick + 4) / 8;
                setXY4(&work->field_A50C[i], x0, y0, x1, y0, x0, y1, x1, y1);
                setRGB0(&work->field_A50C[i], r, g, b);
            }
        }
        if (tick < 7)
        {
            if (tick < 5)
            {
                for (i = 0; i < 200; i++)
                {
                    x0 = GV_RandU(256) - 128;
                    x1 = x0 + GV_RandU(16);
                    y0 = GV_RandU(256) - 128;
                    y1 = y0 + 1;
                    r = GV_RandU(16) + 8;
                    setXY4(&work->field_85CC[i], x0, y0, x1, y0, x0, y1, x1, y1);
                    setRGB0(&work->field_85CC[i], r, r, r);
                    work->field_A8DF[i] = 3;
                }
            }
            else
            {
                count = (7 - tick) * 200 / 3;
                for (i = 0; i < count; i++)
                {
                    x0 = GV_RandU(256) - 128;
                    x1 = x0 + GV_RandU(16);
                    y0 = GV_RandU(256) - 128;
                    y1 = y0 + 1;
                    r = GV_RandU(16) + 8;
                    setXY4(&work->field_85CC[i], x0, y0, x1, y0, x0, y1, x1, y1);
                    setRGB0(&work->field_85CC[i], r, r, r);
                    work->field_A8DF[i] = 3;
                }
            }
        }
        break;
    case 1:
        if (tick <= 0)
        {
            dx = 0;
            dy = 0;
            while (dx == 0) dx = GV_RandU(4) - 2;
            while (dy == 0) dy = GV_RandU(4) - 2;
            for (i = 0; i < brf_dword_800C3508[work->field_A588]; i++)
            {
                work->field_A50C[i] = work->field_28C[i];
                x0 = work->field_A50C[i].x0;
                x1 = work->field_A50C[i].x3;
                y0 = work->field_A50C[i].y0;
                y1 = work->field_A50C[i].y3;
                x0 += dx;
                x1 += dx;
                y0 += dy;
                y1 += dy;
                setXY4(&work->field_A50C[i], x0, y0, x1, y0, x0, y1, x1, y1);
            }
        }
        break;
    }
    work->field_ADB8++;
}
int brf_800CD734(ch)
int ch;
{
    int orig;

    orig = ch;
    ch -= '0';
    ch = (unsigned char)ch;
    ch = (unsigned int)ch < 10;
    if (ch)
    {
        ch = (unsigned char)orig;
        ch -= '0';
    }
    else
    {
        int c;

        c = (unsigned char)orig;
        if (c == ':')
        {
            ch = 10;
        }
        else if (c == '.')
        {
            ch = 11;
        }
        else if (c == ',')
        {
            ch = 12;
        }
        else if (c == '(')
        {
            ch = 13;
        }
        else if (c == ')')
        {
            ch = 14;
        }
        else if (c == '\'')
        {
            ch = 15;
        }
        else if (c == '-')
        {
            ch = 16;
        }
        else
        {
            ch = 26;
            if (c != ' ')
            {
                ch = c - 'A';
            }
        }
    }
    return ch;
}
DG_TEX *brf_800CD7DC(work, ch)
Work *work;
int   ch;
{
    int orig;

    orig = ch;
    ch -= '0';
    if ((unsigned char)ch < 11 || (unsigned char)orig == '.' || (unsigned char)orig == ',' ||
        (unsigned char)orig == '(' || (unsigned char)orig == ')' || (unsigned char)orig == '\'' ||
        (unsigned char)orig == '-')
    {
        return brf_800CABF4(work, GV_StrCode(brf_dword_800E1D64));
    }
    else
    {
        return brf_800CABF4(work, GV_StrCode(brf_dword_800E1D58));
    }
}
void brf_800CD870(Work *work, int idx)
{
    POLY_FT4 *base = work->field_28C;

    base[idx].y0 -= 12;
    base[idx].y1 -= 12;
    base[idx].y2 -= 12;
    base[idx].y3 -= 12;
}
void brf_800CD8B8(Work *work, int a1, int a2, int a3)
{
    POLY_FT4 *base = work->field_28C;
    int v = work->field_AD30;

    if (a1 >= v)
    {
        int q = v * 128 / a1;
        int c = 128 - q;

        setRGB0(&base[a2], c, c, c);
        setRGB0(&base[a3], q, q, q);
    }

    work->field_AD30++;
}
void brf_800CD958(Work *work, int a1, int a2, int a3)
{
    int n = work->field_AD30;
    if (n < 0x11)
    {
        POLY_FT4 *base = work->field_28C;
        int c3 = n * 8;
        int c1 = base[a1].r0 * (0x10 - n) / 16;
        int c2 = base[a2].r0 * (0x10 - n) / 16;
        setRGB0(&base[a1], c1, c1, c1);
        setRGB0(&base[a2], c2, c2, c2);
        setRGB0(&base[a3], c3, c3, c3);
    }
}
void brf_800CDA10(Work *work, int a1, int a2)
{
    POLY_FT4 *base = work->field_28C;
    int v = work->field_AD30;

    if (v < 17)
    {
        int c1 = base[a1].r0 * (16 - v) / 16;
        int c2 = base[a2].r0 * (16 - v) / 16;

        setRGB0(&base[a1], c1, c1, c1);
        setRGB0(&base[a2], c2, c2, c2);
    }
}
void brf_800CDAA8(Work *work, int idx)
{
    int v = work->field_AD30;
    POLY_FT4 *base = work->field_28C;

    if (v < 0x11)
    {
        v <<= 3;
        setRGB0(&base[idx], v, v, v);
    }
}
typedef struct
{
    int   prim;
    short x0, y0, x1, y1;
} BrfRectDef;

void brf_800CDAEC(base, n, tbl, x, y, m, d)
POLY_FT4   *base;
int         n;
BrfRectDef *tbl;
int         x, y, m, d;
{
    int i;

    for (i = 0; i < n; i++)
    {
        int xl, yt, xr, yb;
        POLY_FT4 *p;

        xl = tbl[i].x0;
        xl = (xl + x) * m / d;
        yt = tbl[i].y0;
        yt = (yt + y) * m / d;
        xr = tbl[i].x1;
        xr = (xr + x) * m / d;
        yb = tbl[i].y1;
        yb = (yb + y) * m / d;
        p = (POLY_FT4 *)(tbl[i].prim * sizeof(POLY_FT4) + (int)base);

        xl -= x;
        p->x0 = xl;
        p->x2 = xl;
        yt -= y;
        p->y0 = yt;
        p->y1 = yt;
        xr -= x;
        p->x1 = xr;
        p->x3 = xr;
        yb -= y;
        p->y2 = yb;
        p->y3 = yb;
    }
}
void brf_800CDC8C(Work *work, POLY_FT4 *poly)
{
    int n = work->field_AD2C;
    int mul = n * 2 + 5;
    int dx = n * 2 + 3;
    int rx0 = poly->x0 * mul / dx;
    int rx1 = poly->x1 * mul / dx;
    int my = 3 - n;
    int dy = my + 1;
    int ry0 = poly->y0 * my / dy;
    int ry2 = poly->y2 * my / dy;

    poly->x0 = rx0;
    poly->x2 = rx0;
    poly->x1 = rx1;
    poly->x3 = rx1;
    poly->y0 = ry0;
    poly->y1 = ry0;
    poly->y2 = ry2;
    poly->y3 = ry2;
}
void brf_800CDDD4(Work *work, int code, int idx)
{
    POLY_FT4 *base;
    int       v, cur;

    base = work->field_28C;
    v = jimctrl_helper_80037F68(code);
    cur = v & 0xFF;
    work->field_AD6C = v;
    if (work->field_AD70 != cur)
    {
        work->field_AD48 = 1;
        switch (cur)
        {
        case 0:
            break;
        case 1:
            base[idx].y0 += 2;
            base[idx].y1 += 2;
            base[idx].y2 += 2;
            base[idx].y3 += 2;
            break;
        case 2:
            base[idx].y0 -= 2;
            base[idx].y1 -= 2;
            base[idx].y2 -= 2;
            base[idx].y3 -= 2;
            break;
        }
    }
    else if (work->field_AD48)
    {
        work->field_AD48 = 0;
        switch (cur)
        {
        case 0:
            break;
        case 1:
            base[idx].y0 += 2;
            base[idx].y1 += 2;
            base[idx].y2 += 2;
            base[idx].y3 += 2;
            break;
        case 2:
            base[idx].y0 -= 2;
            base[idx].y1 -= 2;
            base[idx].y2 -= 2;
            base[idx].y3 -= 2;
            break;
        }
    }
    work->field_AD70 = cur;
}
void brf_800CDF34(Work *work)
{
    switch (work->field_ADA4)
    {
    case 1:
    case 4:
        work->field_ADA4 = 2;
        brf_800CC28C(work);
        break;

    case 2:
    case 5:
        work->field_ADA4 = 3;
        brf_800CC388(work);
        break;

    case 3:
    case 6:
        work->field_ADA4 = 1;
        brf_800CC190(work);
        break;

    default:
        return;
    }

    GM_SeSet2(0, 0x3F, 0xB0);
}
extern BrfRectDef brf_dword_800C357C[];
extern BrfRectDef brf_dword_800C3594[];
extern BrfRectDef brf_dword_800C35AC[];
extern BrfRectDef brf_dword_800C35C4[];
extern BrfRectDef brf_dword_800C35DC[];

void brf_800CDFE4(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    int x, scale, y, denominator;

    switch (work->field_ADA4)
    {
    case 1:
    case 4:
        denominator = 200;
        x = work->field_AD78;
        y = work->field_AD7C;
        scale = work->field_AD80;
        brf_800CDAEC(base, 2, brf_dword_800C357C, x, y, scale, denominator);
        brf_800CDAEC(base, 2, brf_dword_800C3594, x * 12 / 10, y, scale, denominator);
        brf_800CDAEC(base, 2, brf_dword_800C35AC, x * 14 / 10, y, scale, denominator);
        if (work->field_ADB0 & 3) GM_SeSet2(0, 0x30, 0x24);
        break;
    case 2:
    case 5:
        denominator = 200;
        x = work->field_AD84;
        y = work->field_AD88;
        scale = work->field_AD8C;
        brf_800CDAEC(base, 2, brf_dword_800C35C4, x, y, scale, denominator);
        if (work->field_ADB0 & 3) GM_SeSet2(0, 0x30, 0x24);
        break;
    case 3:
    case 6:
        denominator = 200;
        x = work->field_AD90;
        y = work->field_AD94;
        scale = work->field_AD98;
        brf_800CDAEC(base, 2, brf_dword_800C35DC, x, y, scale, denominator);
        if (work->field_ADB0 & 3) GM_SeSet2(0, 0x30, 0x24);
        break;
    default:
        return;
    }
}
extern int brf_dword_800C35F4, brf_dword_800C360C, brf_dword_800C3690;
void brf_800CDAEC();

void brf_800CE1C4(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    int x = work->field_AD78;
    int y = work->field_AD7C;
    int m = work->field_AD80;

    brf_800CDAEC(base, 2, &brf_dword_800C35F4, x, y, m, 0xc8);
    brf_800CDAEC(base, 0xb, &brf_dword_800C360C, x * 12 / 10, y, m, 0xc8);
    brf_800CDAEC(base, 2, &brf_dword_800C3690, x * 15 / 10, y, m, 0xc8);
    if (work->field_ADB0 & 3)
    {
        GM_SeSet2(0, 0x30, 0x24);
    }
}
extern int brf_dword_800C36A8, brf_dword_800C36C0, brf_dword_800C372C;

void brf_800CE2F8(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    int x = work->field_AD78;
    int y = work->field_AD7C;
    int m = work->field_AD80;

    brf_800CDAEC(base, 2, &brf_dword_800C36A8, x, y, m, 0xc8);
    brf_800CDAEC(base, 9, &brf_dword_800C36C0, x * 12 / 10, y, m, 0xc8);
    brf_800CDAEC(base, 2, &brf_dword_800C372C, x * 15 / 10, y, m, 0xc8);
    if (work->field_ADB0 && (work->field_ADB0 & 3))
    {
        GM_SeSet2(0, 0x30, 0x24);
    }
}
void brf_800CE430(work)
Work *work;
{
    unsigned short status = work->pad->status;

    if (work->field_ADA0 == 1 || work->field_ADA0 == 2)
    {
        switch (work->field_AD9C)
        {
        case 0:
            if (status & 0x2000) work->field_ADA0++;
            else { work->field_ADA0--; work->field_ADB8 = 0; work->field_ADBC = 1; }
            break;
        case 1:
            if (status & 0x8000) work->field_ADA0++;
            else { work->field_ADA0--; work->field_ADB8 = 0; work->field_ADBC = 1; }
            break;
        case 2:
            if (status & 0x1000) work->field_ADA0++;
            else { work->field_ADA0--; work->field_ADB8 = 0; work->field_ADBC = 1; }
            break;
        case 3:
            if (status & 0x4000) work->field_ADA0++;
            else { work->field_ADA0--; work->field_ADB8 = 0; work->field_ADBC = 1; }
            break;
        }
    }
    else if (work->field_ADA0 == 3)
    {
        switch (work->field_AD9C)
        {
        case 0:
            if (!(status & 0x2000)) { work->field_ADA0 = 2; work->field_ADB8 = 0; work->field_ADBC = 1; }
            break;
        case 1:
            if (!(status & 0x8000)) { work->field_ADA0 = 2; work->field_ADB8 = 0; work->field_ADBC = 1; }
            break;
        case 2:
            if (!(status & 0x1000)) { work->field_ADA0--; work->field_ADB8 = 0; work->field_ADBC = 1; }
            break;
        case 3:
            if (!(status & 0x4000)) { work->field_ADA0--; work->field_ADB8 = 0; work->field_ADBC = 1; }
            break;
        }
    }

    if (work->field_ADAC == 1 || work->field_ADAC == 2)
    {
        switch (work->field_ADA8)
        {
        case 4:
            if (status & 0x10) { work->field_ADAC++; work->field_ADB0++; return; }
            work->field_ADAC--; work->field_ADB0 = 0; work->field_ADB8 = 0; work->field_ADBC = 1;
            break;
        case 5:
            if (status & 0x80) { work->field_ADAC++; work->field_ADB0++; return; }
            work->field_ADAC--; work->field_ADB0 = 0; work->field_ADB8 = 0; work->field_ADBC = 1;
            break;
        }
    }
    else if (work->field_ADAC == 3)
    {
        switch (work->field_ADA8)
        {
        case 4:
            if (status & 0x10) return;
            work->field_ADAC = 2; work->field_ADB0 = 0; work->field_ADB8 = 0; work->field_ADBC = 1;
            break;
        case 5:
            if (status & 0x80) return;
            work->field_ADAC = 2; work->field_ADB0 = 0; work->field_ADB8 = 0; work->field_ADBC = 1;
            break;
        }
    }
}
void brf_800CE648(work, idx, mode, delta)
Work *work;
int idx;
int mode;
int delta;
{
    if (work->field_28C[idx].x0 < -127)
    {
        switch (mode)
        {
        case 1:
            work->field_AD78 += delta;
            break;
        case 2:
            work->field_AD84 += delta;
            break;
        case 3:
            work->field_AD90 += delta;
            break;
        }
    }
}

void brf_800CE6F0(work, idx, mode, delta)
Work *work;
int idx;
int mode;
int delta;
{
    if (work->field_28C[idx].x1 >= 0x80)
    {
        switch (mode)
        {
        case 1:
            work->field_AD78 -= delta;
            break;
        case 2:
            work->field_AD84 -= delta;
            break;
        case 3:
            work->field_AD90 -= delta;
            break;
        }
    }
}

void brf_800CE798(work, a1, a2, a3)
Work *work;
int a1;
int a2;
int a3;
{
    POLY_FT4 *base = work->field_28C;
    if (base[a1 + 1].y2 < 0x59)
    {
        return;
    }
    switch (a2)
    {
    case 1:
        work->field_AD7C -= a3;
        break;
    case 2:
        work->field_AD88 -= a3;
        break;
    case 3:
        work->field_AD94 -= a3;
        break;
    }
}

void brf_800CE840(work, idx, mode, delta)
Work *work;
int idx;
int mode;
int delta;
{
    if (work->field_28C[idx].y0 < -104)
    {
        switch (mode)
        {
        case 1:
            work->field_AD7C += delta;
            break;
        case 2:
            work->field_AD88 += delta;
            break;
        case 3:
            work->field_AD94 += delta;
            break;
        }
    }
}
void brf_800CE8E8(work, mode, delta)
Work *work;
int   mode;
int   delta;
{

    switch (mode)
    {
    case 1:
        if (work->field_AD80 < 0x187)
        {
            work->field_AD80 += delta;
        }
        else if (work->field_ADB0 != 0)
        {
            work->field_ADB0 = 0;
        }
        break;
    case 2:
        if (work->field_AD8C < 0x187)
        {
            work->field_AD8C += delta;
        }
        else if (work->field_ADB0 != 0)
        {
            work->field_ADB0 = 0;
        }
        break;
    case 3:
        if (work->field_AD98 < 0x187)
        {
            work->field_AD98 += delta;
        }
        else if (work->field_ADB0 != 0)
        {
            work->field_ADB0 = 0;
        }
        break;
    }
}
void brf_800CE9A0(work, mode, delta)
Work *work;
int   mode;
int   delta;
{

    switch (mode)
    {
    case 1:
        if (work->field_AD80 >= 0xCA)
        {
            work->field_AD80 -= delta;
        }
        else if (work->field_ADB0 != 0)
        {
            work->field_ADB0 = 0;
        }
        break;
    case 2:
        if (work->field_AD8C >= 0xCA)
        {
            work->field_AD8C -= delta;
        }
        else if (work->field_ADB0 != 0)
        {
            work->field_ADB0 = 0;
        }
        break;
    case 3:
        if (work->field_AD98 >= 0xCA)
        {
            work->field_AD98 -= delta;
        }
        else if (work->field_ADB0 != 0)
        {
            work->field_ADB0 = 0;
        }
        break;
    }
}

void brf_800CE798();

void brf_800CEA58(Work *work, int a1, int a2, int a3)
{
    switch (work->field_AD9C)
    {
    case 1:
        brf_800CE648(work);
        break;
    case 0:
        brf_800CE6F0(work);
        break;
    case 2:
        brf_800CE840(work);
        break;
    case 3:
#ifdef MGS_PC_PORT
        brf_800CE798(work, 0, 0, 0);
#else
        brf_800CE798(work);
#endif
        break;
    }
}
void brf_800CE8E8();
void brf_800CE2F8(Work *work);
void brf_800CE9A0();

void brf_800CEAF4(work)
Work *work;
{
    switch (work->field_ADA8)
    {
    case 4:
#ifdef MGS_PC_PORT
        brf_800CE8E8(work, 0, 0);
#else
        brf_800CE8E8(work);
#endif
        break;
    case 5:
#ifdef MGS_PC_PORT
        brf_800CE9A0(work, 0, 0);
#else
        brf_800CE9A0(work);
#endif
        break;
    }
}
void brf_800CE430();

void brf_800CEB4C(Work *work, int a1, int a2)
{
#ifdef MGS_PC_PORT
    brf_800CE430(work);
#else
    brf_800CE430(work, a2);
#endif

    switch (work->field_ADAC)
    {
    case 0:
        break;
    case 1:
        brf_800CEAF4(work, a2, 1);
        break;
    case 2:
        brf_800CEAF4(work, a2, 2);
        break;
    default:
        brf_800CEAF4(work, a2, 3);
        break;
    }

    switch (work->field_ADA0)
    {
    case 0:
        break;
    case 1:
        brf_800CEA58(work, a1, a2, 1);
        break;
    case 2:
        brf_800CEA58(work, a1, a2, 2);
        break;
    default:
        brf_800CEA58(work, a1, a2, 3);
        break;
    }
}

void brf_800CEC68(Work *work)
{
    switch (work->field_ADA4)
    {
    case 1:
    case 4:
        brf_800CEB4C(work, 0, 1);
        break;
    case 2:
    case 5:
        brf_800CEB4C(work, 6, 2);
        break;
    case 3:
    case 6:
        brf_800CEB4C(work, 8, 3);
        break;
    }
}
const char brf_dword_800E1DB4[16] = "a_up_close_u";
const char brf_dword_800E1DC4[16] = "b_face_close_u";
const char brf_dword_800E1DD4[16] = "b_face_close_d";
const char brf_dword_800E1DE4[12] = "c_face_d";
const char brf_dword_800E1DF0[20] = "c_face_open_u";

extern const char brf_dword_800E1CA0[];
extern const char brf_dword_800E1DB4[];
extern const char brf_dword_800E1DC4[];
extern const char brf_dword_800E1DD4[];
extern const char brf_dword_800E1DE4[];
extern const char brf_dword_800E1DF0[];
void brf_800CC5E4(Work *, POLY_FT4 *, POLY_FT4 *);
void brf_800CDFE4(Work *);

void brf_800CECE4(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    unsigned short press = work->pad->press;
    DG_TEX *tex;

    if (press & 0x2000)
    {
        work->field_AD9C = 0;
        work->field_ADA0 = 1;
    }
    else if (press & 0x8000)
    {
        work->field_AD9C = 1;
        work->field_ADA0 = 1;
    }
    else if (press & 0x1000)
    {
        work->field_AD9C = 2;
        work->field_ADA0 = 1;
    }
    else if (press & 0x4000)
    {
        work->field_AD9C = 3;
        work->field_ADA0 = 1;
    }
    if (press & 0x10)
    {
        work->field_ADA8 = 4;
        work->field_ADAC = 1;
    }
    else if (press & 0x80)
    {
        work->field_ADA8 = 5;
        work->field_ADAC = 1;
    }
    if (press & 0x20) brf_800CDF34(work);
    if (work->field_ADA0 != 0 || work->field_ADAC != 0) brf_800CEC68(work);
    brf_800CDFE4(work);
    switch (work->field_ADA4)
    {
    case 1:
        work->field_A597[0] = 12;
        work->field_A597[1] = 12;
        work->field_A597[2] = 8;
        work->field_A597[3] = 8;
        work->field_A597[4] = 10;
        work->field_A597[5] = 10;
        work->field_A597[6] = 0;
        work->field_A597[7] = 0;
        work->field_A597[8] = 0;
        work->field_A597[9] = 0;
        work->field_ADA4 = 4;
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1DB4));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[4].v0 = v;
            base[4].v1 = v;
            v = v + h;
            v++;
            base[4].u0 = u;
            base[4].u1 = w;
            base[4].u2 = u;
            base[4].v2 = v;
            base[4].u3 = w;
            base[4].v3 = v;
            base[4].tpage = tex->tpage;
            base[4].clut = tex->clut;
        }
        brf_800CC5E4(work, &base[0], &base[1]);
        brf_800CADD4(work, &base[4], 4);
        break;
    case 2:
        work->field_A597[0] = 0;
        work->field_A597[1] = 0;
        work->field_A597[2] = 0;
        work->field_A597[3] = 0;
        work->field_A597[4] = 0;
        work->field_A597[5] = 0;
        work->field_A597[6] = 10;
        work->field_A597[7] = 10;
        work->field_A597[8] = 0;
        work->field_A597[9] = 0;
        work->field_ADA4 = 5;
        brf_800CAC7C(work, GV_StrCode(brf_dword_800E1DC4));
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1CA0));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[6].v0 = v;
            base[6].v1 = v;
            v = v + h;
            v++;
            base[6].u0 = u;
            base[6].u1 = w;
            base[6].u2 = u;
            base[6].v2 = v;
            base[6].u3 = w;
            base[6].v3 = v;
            base[6].tpage = tex->tpage;
            base[6].clut = tex->clut;
        }
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1DD4));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[7].v0 = v;
            base[7].v1 = v;
            v = v + h;
            v++;
            base[7].u0 = u;
            base[7].u1 = w;
            base[7].u2 = u;
            base[7].v2 = v;
            base[7].u3 = w;
            base[7].v3 = v;
            base[7].tpage = tex->tpage;
            base[7].clut = tex->clut;
        }
        brf_800CC5E4(work, &base[6], &base[7]);
        brf_800CADD4(work, &base[7], 5);
        brf_800CBB68(work, &base[6], 0);
        break;
    case 3:
        work->field_A597[0] = 0;
        work->field_A597[1] = 0;
        work->field_A597[2] = 0;
        work->field_A597[3] = 0;
        work->field_A597[4] = 0;
        work->field_A597[5] = 0;
        work->field_A597[6] = 0;
        work->field_A597[7] = 0;
        work->field_A597[8] = 10;
        work->field_A597[9] = 10;
        work->field_ADA4 = 6;
        brf_800CAC7C(work, GV_StrCode(brf_dword_800E1DE4));
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1DF0));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[8].v0 = v;
            base[8].v1 = v;
            v = v + h;
            v++;
            base[8].u0 = u;
            base[8].u1 = w;
            base[8].u2 = u;
            base[8].v2 = v;
            base[8].u3 = w;
            base[8].v3 = v;
            base[8].tpage = tex->tpage;
            base[8].clut = tex->clut;
        }
        {
            unsigned short u;
            int v, w, h;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1DE4));
            u = tex->off_x;
            v = tex->off_y;
            h = tex->h;
            w = u + tex->w;
            w++;
            base[9].v0 = v;
            base[9].v1 = v;
            v = v + h;
            v++;
            base[9].u0 = u;
            base[9].u1 = w;
            base[9].u2 = u;
            base[9].v2 = v;
            base[9].u3 = w;
            base[9].v3 = v;
            base[9].tpage = tex->tpage;
            base[9].clut = tex->clut;
        }
        brf_800CC5E4(work, &base[8], &base[9]);
        brf_800CADD4(work, &base[8], 8);
        break;
    case 4:
        brf_800CC5E4(work, &base[0], &base[1]);
        brf_800CADD4(work, &base[4], 4);
        break;
    case 5:
        brf_800CC5E4(work, &base[6], &base[7]);
        brf_800CADD4(work, &base[7], 5);
        brf_800CBB68(work, &base[6], 0);
        break;
    case 6:
        brf_800CC5E4(work, &base[8], &base[9]);
        brf_800CADD4(work, &base[8], 8);
        break;
    }
}
void brf_800CE1C4(Work *work);

void brf_800CF22C(Work *work, int a1)
{
    unsigned short press = work->pad->press;

    if (press & 0x2000)
    {
        work->field_AD9C = 0;
        work->field_ADA0 = 1;
    }
    else if (press & 0x8000)
    {
        work->field_AD9C = 1;
        work->field_ADA0 = 1;
    }
    else if (press & 0x1000)
    {
        work->field_AD9C = 2;
        work->field_ADA0 = 1;
    }
    else if (press & 0x4000)
    {
        work->field_AD9C = 3;
        work->field_ADA0 = 1;
    }

    if (press & 0x10)
    {
        work->field_ADA8 = 4;
        work->field_ADAC = 1;
    }
    else if (press & 0x80)
    {
        work->field_ADA8 = 5;
        work->field_ADAC = 1;
    }

    if (work->field_ADA0 != 0 || work->field_ADAC != 0)
    {
        brf_800CEB4C(work, 0, 1);
    }

    if (a1 == 2)
    {
        brf_800CE1C4(work);
    }
    else if (a1 == 3)
    {
        brf_800CE2F8(work);
    }
}

void brf_800CF354(Work *work, int a1)
{
    if (work->pad->press != 0)
    {
        work->field_ADA4 = 1;
        brf_800CF22C(work, a1);
    }
}
void brf_800CC190(Work *work);
void brf_800CC388(Work *work);
void brf_800CECE4(Work *work);

void brf_800CF394(Work *work, int a1)
{
    unsigned short press = work->pad->press;

    if (a1)
    {
        if (press & 0x20)
        {
            work->field_ADA4 = 1;
            brf_800CC190(work);
            GM_SeSet2(0, 0x3F, 0xB0);
        }
        else if (press & 0xFFFF)
        {
            work->field_ADA4 = 3;
            brf_800CECE4(work);
        }
    }
    else
    {
        if (press & 0x20)
        {
            work->field_ADA4 = 3;
            brf_800CC388(work);
            GM_SeSet2(0, 0x3F, 0xB0);
        }
        else if (press & 0xFFFF)
        {
            work->field_ADA4 = 2;
            brf_800CECE4(work);
        }
    }
}
void brf_800CC28C(Work *work);

void brf_800CF430(Work *work)
{
    unsigned short press = work->pad->press;

    if (press & 0x20)
    {
        work->field_ADA4 = 2;
        brf_800CC28C(work);
        GM_SeSet2(0, 0x3F, 0xB0);
    }
    else if (press & 0xFFFF)
    {
        work->field_ADA4 = 1;
        brf_800CECE4(work);
    }
}
void brf_800CDAEC();

void brf_800CF4A0(Work *work, int a, int b, int c, int d, int e, int f)
{
    brf_800CDAEC(work->field_28C, e, f, a, b, d, c);
}
void brf_800CF4E0(Work *work, int flag, int lim, int x, int y, int spd, int n, short *tbl)
{
    POLY_FT4    *base;
    int          tmp;
    int          cnt;
    int          m;

    tmp = flag;
    base = work->field_28C;
    if (tmp)
    {
        tmp = x;
        if (work->field_AD38 < lim)
        {
            cnt = n;
            m = work->field_AD38 + spd;
            brf_800CDAEC(base, cnt, tbl, tmp, y, m, spd);
        }
        else if (work->field_AD38 == lim)
        {
            work->field_ADB8 = 0;
            work->field_ADBC = 1;
        }
    }
    else
    {
        m = work->field_AD38 + spd;
        brf_800CDAEC(base, n, tbl, x, y, m, spd);
    }
    work->field_AD38++;
}
const char brf_dword_800E1E1C[8] = "stop";
const char brf_dword_800E1E24[8] = "eject";
const char brf_dword_800E1E2C[12] = "b_eye_angry";
const char brf_dword_800E1E38[12] = "b_face_left";
const char brf_dword_800E1E44[12] = "a_up_left";
const char brf_dword_800E1E50[8] = "a_back";
const char brf_dword_800E1E58[12] = "a_up_close";
const char brf_dword_800E1E64[12] = "a_up_half";
const char brf_dword_800E1E70[12] = "a_up_open";

extern const char brf_dword_800E1E1C[], brf_dword_800E1E24[], brf_dword_800E1E2C[], brf_dword_800E1E38[], brf_dword_800E1E44[], brf_dword_800E1E50[], brf_dword_800E1E58[], brf_dword_800E1E64[], brf_dword_800E1E70[];
extern int brf_dword_800C3744, brf_dword_800C3768, brf_dword_800C3798;

void brf_800CF5A8(Work *work)
{
    POLY_FT4 *poly;
    DG_TEX *tex;
    int i;
    int c;
    int t;
    int r, g, b;
    POLY_F4 *fade;

    if (work->field_AD5C)
    {
        work->field_AD5C = 0;
        work->field_AD2C = 0;
        GM_SetSound(0x1FFFF0B, 0);
        GM_SeSet2(0, 63, 192);
        work->field_ADB8 = 0;
        work->field_ADBC = 0;
        work->field_ADC4 = 1;
    }
    poly = work->field_28C;
    if (work->field_AD2C < 3)
    {
        for (i = 0; i < brf_dword_800C3508[work->field_A588]; i++)
        {
            if (work->field_A597[i])
            {
                brf_800CDC8C(work, poly);
            }
            poly++;
        }
    }
    else if (work->field_AD2C == 3)
    {
        poly = work->field_34;
        work->field_A590[4] = 14;
            {
            short u; int w, v, h; unsigned long tw;
            tex = DG_GetTexture(GV_StrCode(brf_dword_800E1E1C));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            poly[0].v0 = v;
            poly[0].v1 = v;
            v = v + h;
            v++;
            poly[0].u0 = u;
            poly[0].u1 = w;
            poly[0].u2 = u;
            poly[0].v2 = v;
            poly[0].u3 = w;
            poly[0].v3 = v;
            poly[0].tpage = tex->tpage;
            poly[0].clut = tex->clut;
            }
        work->field_A9A7[0] = 2;
        for (i = 1; i < 15; i++)
        {
            work->field_A9A7[i] = 0;
        }
        for (i = 0; i < brf_dword_800C3508[work->field_A588]; i++)
        {
            work->field_A597[i] = 0;
        }
    }
    else if (work->field_AD2C < 33)
    {
    }
    else if (work->field_AD2C == 33)
    {
        poly = work->field_34;
            {
            short u; int w, v, h; unsigned long tw;
            tex = DG_GetTexture(GV_StrCode(brf_dword_800E1E24));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            poly[0].v0 = v;
            poly[0].v1 = v;
            v = v + h;
            v++;
            poly[0].u0 = u;
            poly[0].u1 = w;
            poly[0].u2 = u;
            poly[0].v2 = v;
            poly[0].u3 = w;
            poly[0].v3 = v;
            poly[0].tpage = tex->tpage;
            poly[0].clut = tex->clut;
            }
    }
    else if (work->field_AD2C < 64)
    {
    }
    else if (work->field_AD2C < 96)
    {
        c = 128 - (work->field_AD2C - 63) * 4;
        poly = work->field_34;
        setRGB0(poly, c, c, c);
        fade = work->field_A510;
        fade += 4;
        t = work->field_AD2C - 63;
        r = 59 - t * 59 / 32;
        g = 46 - t * 46 / 32;
        b = 52 - t * 52 / 32;
        setRGB0(fade, r, g, b);
        poly = (POLY_FT4 *)work->field_24->packs[GV_Clock];
        c = 64 - (work->field_AD2C - 63) * 2;
        poly++;
        setRGB0(poly, c, c, c);
    }
    work->field_AD2C++;
    if (work->field_AD2C < 34)
    {
        work->field_ADB8 = 0;
    }
}

void brf_800CF984(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    DG_TEX *tex;

    switch (work->field_AD20)
    {
    case 1:
        if (work->field_AD5C)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC388(work);
            work->field_A597[0] = 10;
            work->field_A597[1] = 8;
        }
        brf_800CCBD4(work, &base[0]);
        brf_800CADD4(work, &base[1], 10);
        break;
    case 2:
        if (work->field_AD5C)
        {
            brf_800CC28C(work);
            work->field_A597[2] = 10;
            work->field_A597[3] = 8;
            work->field_A597[4] = 8;
        }
        brf_800CCBD4(work, &base[2]);
        brf_800CADD4(work, &base[4], 7);
        brf_800CBB68(work, &base[3], 2);
        break;
    case 3:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1E2C));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[3].v0 = v;
            base[3].v1 = v;
            v = v + h;
            v++;
            base[3].u0 = u;
            base[3].u1 = w;
            base[3].u2 = u;
            base[3].v2 = v;
            base[3].u3 = w;
            base[3].v3 = v;
            base[3].tpage = tex->tpage;
            base[3].clut = tex->clut;
            }
            work->field_A597[2] = 10;
            work->field_A597[3] = 8;
            work->field_A597[4] = 8;
        }
        brf_800CCBD4(work, &base[2]);
        brf_800CADD4(work, &base[4], 7);
        break;
    case 4:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1D28));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[3].v0 = v;
            base[3].v1 = v;
            v = v + h;
            v++;
            base[3].u0 = u;
            base[3].u1 = w;
            base[3].u2 = u;
            base[3].v2 = v;
            base[3].u3 = w;
            base[3].v3 = v;
            base[3].tpage = tex->tpage;
            base[3].clut = tex->clut;
            }
            work->field_A597[2] = 10;
            work->field_A597[3] = 8;
            work->field_A597[4] = 8;
        }
        brf_800CCBD4(work, &base[2]);
        brf_800CADD4(work, &base[4], 7);
        brf_800CBB68(work, &base[3], 2);
        break;
    case 5:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E1E38));
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1E38));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[7].v0 = v;
            base[7].v1 = v;
            v = v + h;
            v++;
            base[7].u0 = u;
            base[7].u1 = w;
            base[7].u2 = u;
            base[7].v2 = v;
            base[7].u3 = w;
            base[7].v3 = v;
            base[7].tpage = tex->tpage;
            base[7].clut = tex->clut;
            }
            work->field_AD30 = 0;
            work->field_A597[2] = 10;
            work->field_A597[5] = 10;
        }
        brf_800CCBD4(work, &base[2]);
        brf_800CD8B8(work, 4, 2, 5);
        break;
    case 6:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E1E44));
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1E44));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[8].v0 = v;
            base[8].v1 = v;
            v = v + h;
            v++;
            base[8].u0 = u;
            base[8].u1 = w;
            base[8].u2 = u;
            base[8].v2 = v;
            base[8].u3 = w;
            base[8].v3 = v;
            base[8].tpage = tex->tpage;
            base[8].clut = tex->clut;
            }
            work->field_AD30 = 0;
            work->field_A597[5] = 10;
            work->field_A597[6] = 10;
        }
        brf_800CCBD4(work, &base[5]);
        brf_800CD8B8(work, 8, 5, 6);
        break;
    case 7:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E1E50));
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1E50));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[10].v0 = v;
            base[10].v1 = v;
            v = v + h;
            v++;
            base[10].u0 = u;
            base[10].u1 = w;
            base[10].u2 = u;
            base[10].v2 = v;
            base[10].u3 = w;
            base[10].v3 = v;
            base[10].tpage = tex->tpage;
            base[10].clut = tex->clut;
            }
            work->field_AD30 = 0;
            work->field_A597[6] = 10;
            work->field_A597[7] = 10;
        }
        brf_800CCBD4(work, &base[6]);
        brf_800CD8B8(work, 4, 6, 7);
        break;
    case 8:
        if (work->field_AD5C)
        {
            brf_800CC190(work);
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E1E58));
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1E58));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[9].v0 = v;
            base[9].v1 = v;
            v = v + h;
            v++;
            base[9].u0 = u;
            base[9].u1 = w;
            base[9].u2 = u;
            base[9].v2 = v;
            base[9].u3 = w;
            base[9].v3 = v;
            base[9].tpage = tex->tpage;
            base[9].clut = tex->clut;
            }
            brf_800CF4A0(work, 0, 95, 100, 200, 3, (int)&brf_dword_800C3744);
            work->field_A597[8] = 10;
            work->field_A597[10] = 12;
        }
        brf_800CCBD4(work, &base[8]);
        break;
    case 9:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E1E64));
            work->field_A597[8] = 10;
            work->field_A597[9] = 10;
            work->field_A597[10] = 12;
        }
        brf_800CCBD4(work, &base[8]);
        brf_800CD8B8(work, 16, 8, 9);
        break;
    case 10:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E1E70));
            work->field_A597[9] = 10;
            work->field_A597[10] = 12;
        }
        brf_800CCBD4(work, &base[9]);
        brf_800CADD4(work, &base[9], 0);
        break;
    case -1:
    case 11:
        brf_800CF5A8(work);
        break;
    case 0:
        break;
    }
}

void brf_800D00C4(Work *work)
{
    POLY_FT4 *base = work->field_28C;

    switch (work->field_AD20)
    {
    case 1:
        if (work->field_AD5C)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC190(work);
            brf_800CF4A0(work, 0, 90, 450, 1100, 4, (int)&brf_dword_800C3768);
            work->field_AD38 = 0;
            work->field_AD30 = 0;
            work->field_A597[0] = 10;
            work->field_A597[1] = 12;
            work->field_A597[2] = 8;
            work->field_A597[3] = 8;
        }
        brf_800CF4E0(work, 0, 0, 0, 90, 450, 1, (short *)&brf_dword_800C3798);
        brf_800CCBD4(work, &work->field_28C[1]);
        brf_800CADD4(work, base, 0);
        brf_800CADD4(work, &work->field_28C[4], 0);
        break;
    case -1:
    case 2:
        brf_800CF5A8(work);
        break;
    case 0:
        break;
    }
}

const char brf_dword_800E1EB0[16] = "a_smoke_haku";
const char brf_dword_800E1EC0[12] = "a_smoke_up";
const char brf_dword_800E1ECC[16] = "a_smoke_half";
const char brf_dword_800E1EDC[20] = "a_smoke_down_close";
const char brf_dword_800E1EF0[12] = "a_smoke_suu";

extern const char brf_dword_800E1EB0[], brf_dword_800E1EC0[], brf_dword_800E1ECC[], brf_dword_800E1EDC[], brf_dword_800E1EF0[];

void brf_800D0234(Work *work)
{
    if (work->field_AD34 < 240)
    {
        brf_800CE6F0(work, 0, 1, 1);
    }
    else if (work->field_AD34 == 240)
    {
        work->field_ADB8 = 0;
        work->field_ADBC = 1;
    }
    else if (work->field_AD34 < 700)
    {
    }
    else if (work->field_AD34 < 840)
    {
        brf_800CE648(work, 0, 1, 1);
    }
    else if (work->field_AD34 == 840)
    {
        work->field_ADB8 = 0;
        work->field_ADBC = 1;
    }
    brf_800CE1C4(work);
    work->field_AD34++;
}

void brf_800D02F4(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    DG_TEX *tex;

    switch (work->field_AD20)
    {
    case 1:
        if (work->field_AD5C)
        {
            brf_800CC150(work);
            brf_800CC190(work);
            GM_StreamPlayStart();
            work->field_AD34 = 0;
            work->field_AD38 = 0;
            work->field_ADA4 = 0;
            work->field_AD9C = 0;
            work->field_ADA0 = 0;
            work->field_ADA8 = 0;
            work->field_ADAC = 0;
            work->field_AD74 = 1;
            work->field_AD78 = 120;
            work->field_AD7C = 100;
            work->field_AD80 = 350;
            brf_800CE1C4(work);
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[4] = 9;
            work->field_A597[5] = 9;
            work->field_A597[10] = 11;
            work->field_A597[11] = 8;
            work->field_A597[12] = 8;
        }
        brf_800CAE84(work, 4, 5);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 2:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[3] = 10;
            work->field_A597[4] = 9;
            work->field_A597[5] = 9;
            work->field_A597[10] = 11;
            work->field_A597[11] = 8;
            work->field_A597[12] = 8;
        }
        brf_800CD8B8(work, 16, 2, 3);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 3:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD38 = 0;
            work->field_AD74 = 1;
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[3] = 10;
            work->field_A597[4] = 9;
            work->field_A597[5] = 9;
            work->field_A597[10] = 11;
            work->field_A597[11] = 8;
            work->field_A597[12] = 8;
        }
        brf_800CAE84(work, 4, 5);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 4:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1EB0));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[2].v0 = v;
            base[2].v1 = v;
            v = v + h;
            v++;
            base[2].u0 = u;
            base[2].u1 = w;
            base[2].u2 = u;
            base[2].v2 = v;
            base[2].u3 = w;
            base[2].v3 = v;
            base[2].tpage = tex->tpage;
            base[2].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[3] = 10;
            work->field_A597[4] = 9;
            work->field_A597[5] = 9;
            work->field_A597[6] = 9;
            work->field_A597[10] = 11;
            work->field_A597[11] = 8;
            work->field_A597[12] = 8;
        }
        brf_800CD8B8(work, 16, 3, 2);
        brf_800CD958(work, 4, 5, 6);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 5:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD38 = 0;
            work->field_AD74 = 1;
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[6] = 9;
            work->field_A597[7] = 9;
            work->field_A597[10] = 11;
            work->field_A597[11] = 8;
            work->field_A597[12] = 8;
        }
        brf_800CB5F4(work, 6, 7);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 6:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1EC0));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[3].v0 = v;
            base[3].v1 = v;
            v = v + h;
            v++;
            base[3].u0 = u;
            base[3].u1 = w;
            base[3].u2 = u;
            base[3].v2 = v;
            base[3].u3 = w;
            base[3].v3 = v;
            base[3].tpage = tex->tpage;
            base[3].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[3] = 10;
            work->field_A597[4] = 9;
            work->field_A597[6] = 9;
            work->field_A597[7] = 9;
            work->field_A597[10] = 11;
            work->field_A597[11] = 8;
            work->field_A597[12] = 8;
        }
        brf_800CD8B8(work, 16, 2, 3);
        brf_800CD958(work, 6, 7, 4);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 7:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD38 = 0;
            work->field_AD74 = 1;
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[3] = 10;
            work->field_A597[4] = 9;
            work->field_A597[5] = 9;
            work->field_A597[10] = 11;
            work->field_A597[11] = 8;
            work->field_A597[12] = 8;
        }
        brf_800CAE84(work, 4, 5);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 8:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1ECC));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[2].v0 = v;
            base[2].v1 = v;
            v = v + h;
            v++;
            base[2].u0 = u;
            base[2].u1 = w;
            base[2].u2 = u;
            base[2].v2 = v;
            base[2].u3 = w;
            base[2].v3 = v;
            base[2].tpage = tex->tpage;
            base[2].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[3] = 10;
            work->field_A597[4] = 9;
            work->field_A597[5] = 9;
            work->field_A597[10] = 11;
            work->field_A597[11] = 8;
            work->field_A597[12] = 8;
        }
        brf_800CD8B8(work, 16, 3, 2);
        brf_800CDA10(work, 4, 5);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 9:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1EDC));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[3].v0 = v;
            base[3].v1 = v;
            v = v + h;
            v++;
            base[3].u0 = u;
            base[3].u1 = w;
            base[3].u2 = u;
            base[3].v2 = v;
            base[3].u3 = w;
            base[3].v3 = v;
            base[3].tpage = tex->tpage;
            base[3].clut = tex->clut;
            }
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C30));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[13].v0 = v;
            base[13].v1 = v;
            v = v + h;
            v++;
            base[13].u0 = u;
            base[13].u1 = w;
            base[13].u2 = u;
            base[13].v2 = v;
            base[13].u3 = w;
            base[13].v3 = v;
            base[13].tpage = tex->tpage;
            base[13].clut = tex->clut;
            }
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C50));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[14].v0 = v;
            base[14].v1 = v;
            v = v + h;
            v++;
            base[14].u0 = u;
            base[14].u1 = w;
            base[14].u2 = u;
            base[14].v2 = v;
            base[14].u3 = w;
            base[14].v3 = v;
            base[14].tpage = tex->tpage;
            base[14].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[3] = 10;
            work->field_A597[10] = 11;
            work->field_A597[11] = 8;
            work->field_A597[12] = 8;
            work->field_A597[13] = 9;
        }
        brf_800CD8B8(work, 16, 2, 3);
        brf_800CDAA8(work, 13);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 10:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD38 = 0;
            work->field_AD74 = 1;
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[3] = 10;
            work->field_A597[10] = 11;
            work->field_A597[11] = 8;
            work->field_A597[12] = 8;
            work->field_A597[13] = 9;
            work->field_A597[14] = 9;
        }
        brf_800CB23C(work, 13, 14);
        brf_800CADD4(work, &base[3], 1);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 11:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1ECC));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[2].v0 = v;
            base[2].v1 = v;
            v = v + h;
            v++;
            base[2].u0 = u;
            base[2].u1 = w;
            base[2].u2 = u;
            base[2].v2 = v;
            base[2].u3 = w;
            base[2].v3 = v;
            base[2].tpage = tex->tpage;
            base[2].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[3] = 10;
            work->field_A597[10] = 11;
            work->field_A597[11] = 8;
            work->field_A597[12] = 8;
            work->field_A597[13] = 9;
            work->field_A597[14] = 9;
        }
        brf_800CD8B8(work, 16, 3, 2);
        brf_800CDA10(work, 13, 14);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 12:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1EB0));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[3].v0 = v;
            base[3].v1 = v;
            v = v + h;
            v++;
            base[3].u0 = u;
            base[3].u1 = w;
            base[3].u2 = u;
            base[3].v2 = v;
            base[3].u3 = w;
            base[3].v3 = v;
            base[3].tpage = tex->tpage;
            base[3].clut = tex->clut;
            }
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C30));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[4].v0 = v;
            base[4].v1 = v;
            v = v + h;
            v++;
            base[4].u0 = u;
            base[4].u1 = w;
            base[4].u2 = u;
            base[4].v2 = v;
            base[4].u3 = w;
            base[4].v3 = v;
            base[4].tpage = tex->tpage;
            base[4].clut = tex->clut;
            }
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C50));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[5].v0 = v;
            base[5].v1 = v;
            v = v + h;
            v++;
            base[5].u0 = u;
            base[5].u1 = w;
            base[5].u2 = u;
            base[5].v2 = v;
            base[5].u3 = w;
            base[5].v3 = v;
            base[5].tpage = tex->tpage;
            base[5].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[3] = 10;
            work->field_A597[4] = 9;
            work->field_A597[10] = 11;
            work->field_A597[11] = 8;
            work->field_A597[12] = 8;
        }
        brf_800CD8B8(work, 16, 2, 3);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 13:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1EC0));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[2].v0 = v;
            base[2].v1 = v;
            v = v + h;
            v++;
            base[2].u0 = u;
            base[2].u1 = w;
            base[2].u2 = u;
            base[2].v2 = v;
            base[2].u3 = w;
            base[2].v3 = v;
            base[2].tpage = tex->tpage;
            base[2].clut = tex->clut;
            }
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C30));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[4].v0 = v;
            base[4].v1 = v;
            v = v + h;
            v++;
            base[4].u0 = u;
            base[4].u1 = w;
            base[4].u2 = u;
            base[4].v2 = v;
            base[4].u3 = w;
            base[4].v3 = v;
            base[4].tpage = tex->tpage;
            base[4].clut = tex->clut;
            }
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C50));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[5].v0 = v;
            base[5].v1 = v;
            v = v + h;
            v++;
            base[5].u0 = u;
            base[5].u1 = w;
            base[5].u2 = u;
            base[5].v2 = v;
            base[5].u3 = w;
            base[5].v3 = v;
            base[5].tpage = tex->tpage;
            base[5].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[3] = 10;
            work->field_A597[4] = 9;
            work->field_A597[10] = 11;
            work->field_A597[11] = 8;
            work->field_A597[12] = 8;
        }
        brf_800CD8B8(work, 16, 3, 2);
        brf_800CDAA8(work, 4);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 14:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD38 = 0;
            work->field_AD74 = 1;
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[4] = 9;
            work->field_A597[5] = 9;
            work->field_A597[10] = 11;
            work->field_A597[11] = 8;
            work->field_A597[12] = 8;
        }
        brf_800CAE84(work, 4, 5);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 15:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1EF0));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[3].v0 = v;
            base[3].v1 = v;
            v = v + h;
            v++;
            base[3].u0 = u;
            base[3].u1 = w;
            base[3].u2 = u;
            base[3].v2 = v;
            base[3].u3 = w;
            base[3].v3 = v;
            base[3].tpage = tex->tpage;
            base[3].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[3] = 10;
            work->field_A597[4] = 9;
            work->field_A597[5] = 9;
            work->field_A597[10] = 11;
            work->field_A597[11] = 8;
            work->field_A597[12] = 8;
        }
        brf_800CD8B8(work, 16, 2, 3);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 16:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD38 = 0;
            work->field_AD74 = 1;
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[3] = 10;
            work->field_A597[4] = 9;
            work->field_A597[5] = 9;
            work->field_A597[10] = 11;
            work->field_A597[11] = 8;
            work->field_A597[12] = 8;
        }
        brf_800CAE84(work, 4, 5);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 17:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1EB0));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[2].v0 = v;
            base[2].v1 = v;
            v = v + h;
            v++;
            base[2].u0 = u;
            base[2].u1 = w;
            base[2].u2 = u;
            base[2].v2 = v;
            base[2].u3 = w;
            base[2].v3 = v;
            base[2].tpage = tex->tpage;
            base[2].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[3] = 10;
            work->field_A597[4] = 9;
            work->field_A597[5] = 9;
            work->field_A597[6] = 9;
            work->field_A597[10] = 11;
            work->field_A597[11] = 8;
            work->field_A597[12] = 8;
        }
        brf_800CD8B8(work, 16, 3, 2);
        brf_800CD958(work, 4, 5, 6);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 18:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD38 = 0;
            work->field_AD74 = 1;
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C80));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[6].v0 = v;
            base[6].v1 = v;
            v = v + h;
            v++;
            base[6].u0 = u;
            base[6].u1 = w;
            base[6].u2 = u;
            base[6].v2 = v;
            base[6].u3 = w;
            base[6].v3 = v;
            base[6].tpage = tex->tpage;
            base[6].clut = tex->clut;
            }
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C70));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[7].v0 = v;
            base[7].v1 = v;
            v = v + h;
            v++;
            base[7].u0 = u;
            base[7].u1 = w;
            base[7].u2 = u;
            base[7].v2 = v;
            base[7].u3 = w;
            base[7].v3 = v;
            base[7].tpage = tex->tpage;
            base[7].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[6] = 9;
            work->field_A597[7] = 9;
            work->field_A597[10] = 11;
            work->field_A597[11] = 8;
            work->field_A597[12] = 8;
        }
        brf_800CB5F4(work, 6, 7);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 19:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1ECC));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[3].v0 = v;
            base[3].v1 = v;
            v = v + h;
            v++;
            base[3].u0 = u;
            base[3].u1 = w;
            base[3].u2 = u;
            base[3].v2 = v;
            base[3].u3 = w;
            base[3].v3 = v;
            base[3].tpage = tex->tpage;
            base[3].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[3] = 10;
            work->field_A597[4] = 9;
            work->field_A597[5] = 9;
            work->field_A597[10] = 11;
            work->field_A597[11] = 8;
            work->field_A597[12] = 8;
        }
        brf_800CD8B8(work, 16, 2, 3);
        brf_800CDA10(work, 4, 5);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 20:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1EDC));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[2].v0 = v;
            base[2].v1 = v;
            v = v + h;
            v++;
            base[2].u0 = u;
            base[2].u1 = w;
            base[2].u2 = u;
            base[2].v2 = v;
            base[2].u3 = w;
            base[2].v3 = v;
            base[2].tpage = tex->tpage;
            base[2].clut = tex->clut;
            }
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C30));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[13].v0 = v;
            base[13].v1 = v;
            v = v + h;
            v++;
            base[13].u0 = u;
            base[13].u1 = w;
            base[13].u2 = u;
            base[13].v2 = v;
            base[13].u3 = w;
            base[13].v3 = v;
            base[13].tpage = tex->tpage;
            base[13].clut = tex->clut;
            }
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1C50));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[14].v0 = v;
            base[14].v1 = v;
            v = v + h;
            v++;
            base[14].u0 = u;
            base[14].u1 = w;
            base[14].u2 = u;
            base[14].v2 = v;
            base[14].u3 = w;
            base[14].v3 = v;
            base[14].tpage = tex->tpage;
            base[14].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[3] = 10;
            work->field_A597[10] = 11;
            work->field_A597[11] = 8;
            work->field_A597[12] = 8;
            work->field_A597[13] = 9;
        }
        brf_800CD8B8(work, 16, 3, 2);
        brf_800CDAA8(work, 13);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case 21:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD38 = 0;
            work->field_AD74 = 1;
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[10] = 11;
            work->field_A597[11] = 8;
            work->field_A597[12] = 8;
            work->field_A597[13] = 9;
            work->field_A597[14] = 9;
        }
        brf_800CB23C(work, 13, 14);
        brf_800CADD4(work, &base[2], 1);
        brf_800CC5E4(work, base, &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 2);
            brf_800D0234(work);
        }
        else
        {
            brf_800CF22C(work, 2);
        }
        break;
    case -1:
    case 22:
        brf_800CF5A8(work);
        break;
    case 0:
        break;
    }
}

void brf_800D1764(Work *work)
{
    if (work->field_AD34 < 0xBE)
    {
        brf_800CE8E8(work, 1, 1);
    }
    else if (work->field_AD34 == 0xBE)
    {
        work->field_ADB8 = 0;
        work->field_ADBC = 1;
    }
    brf_800CE2F8(work);
    work->field_AD34++;
}
void brf_800D17E8(Work *work, int idx1, int idx2)
{
    POLY_FT4 *base = work->field_28C;
    int v = work->field_AD3C << 2;

    setRGB0(&base[idx1], v, v, v);
    setRGB0(&base[idx2], v, v, v);
}
void brf_800D1838(Work *work)
{
    int n = work->field_AD3C - 0x20;
    int i;

    for (i = 0; i < n; i++)
    {
        work->field_A597[i + 0xF] = 2;
        if (work->field_A9B6[i + 0xF] != 0)
        {
            GM_SeSet2(0, 0x30, 0xB6);
        }
    }
}
void brf_800D18D8(Work *work, int a1, int a2, int a3)
{
    int diff = work->field_AD3C - a1;
    int i;

    for (i = 0; i < 0x334; i++)
    {
        work->field_A597[i + 0xF] = 0;
    }

    for (i = 0; i < 0x11; i++)
    {
        work->field_A597[i + 0xF] = 2;
    }

    for (i = a2; i < a3; i++)
    {
        work->field_A597[i] = 2;
    }

    for (i = 0; i < diff; i++)
    {
        work->field_A597[i + a3] = 2;
        if (work->field_A9B6[i + a3] != 0)
        {
            GM_SeSet2(0, 0x30, 0xB6);
        }
    }
}
void brf_800D1A04(Work *work, int a1, int a2)
{
    int i;

    for (i = 0; i < 0x335; i++)
    {
        work->field_A597[i + 0xF] = 0;
    }

    for (i = 0; i < 0x11; i++)
    {
        work->field_A597[i + 0xF] = 2;
    }

    for (i = a1; i < a2; i++)
    {
        work->field_A597[i] = 2;
        brf_800CD870(work, i);
    }
}
void brf_800D1AD8(Work *work)
{
    int v = work->field_AD3C;
    int i;

    if (v < 0x3E9)
    {
        return;
    }

    if (v < 0x409)
    {
        POLY_FT4 *base = work->field_28C;
        int c = 0x80 - ((v - 0x3E8) << 2);

        for (i = 0; i < 0x335; i++)
        {
            work->field_A597[i + 0xF] = 0;
        }

        for (i = 0xD; i < 0x20; i++)
        {
            work->field_A597[i] = 2;
            setRGB0(&base[i], c, c, c);
        }

        for (i = 0x2E6; i < 0x344; i++)
        {
            work->field_A597[i] = 2;
            setRGB0(&base[i], c, c, c);
        }
    }
    else
    {
        for (i = 0; i < 0x335; i++)
        {
            work->field_A597[i + 0xF] = 0;
        }
    }
}
void brf_800D1BDC(Work *work)
{
    int frame = work->field_AD3C;
    int i;

    if (frame < 33)
    {
        if (frame == 1)
        {
            GM_SeSet2(0, 63, 188);
        }
        brf_800D17E8(work, 13, 14);
    }
    else if (frame < 50)
    {
        brf_800D1838(work);
    }
    else if (frame < 53)
    {
        for (i = 0; i < 17; i++)
        {
            work->field_A597[i + 15] = 2;
        }
    }
    else if (frame < 77)
    {
        brf_800D18D8(work, 54, 32, 32);
    }
    else if (frame == 79)
    {
        brf_800D1A04(work, 32, 56);
    }
    else if (frame < 91)
    {
        brf_800D18D8(work, 79, 32, 56);
    }
    else if (frame == 93)
    {
        brf_800D1A04(work, 32, 67);
    }
    else if (frame < 101)
    {
        brf_800D18D8(work, 93, 32, 67);
    }
    else if (frame == 103)
    {
        brf_800D1A04(work, 32, 74);
    }
    else if (frame < 126)
    {
        brf_800D18D8(work, 103, 32, 74);
    }
    else if (frame == 128)
    {
        brf_800D1A04(work, 32, 96);
    }
    else if (frame < 143)
    {
        brf_800D18D8(work, 128, 32, 96);
    }
    else if (frame == 145)
    {
        brf_800D1A04(work, 32, 110);
    }
    else if (frame == 148)
    {
        brf_800D1A04(work, 56, 110);
    }
    else if (frame < 156)
    {
        brf_800D18D8(work, 148, 56, 110);
    }
    else if (frame == 158)
    {
        brf_800D1A04(work, 67, 117);
    }
    else if (frame < 181)
    {
        brf_800D18D8(work, 158, 67, 117);
    }
    else if (frame == 183)
    {
        brf_800D1A04(work, 74, 139);
    }
    else if (frame < 208)
    {
        brf_800D18D8(work, 183, 74, 139);
    }
    else if (frame == 210)
    {
        brf_800D1A04(work, 96, 163);
    }
    else if (frame < 237)
    {
        brf_800D18D8(work, 210, 96, 163);
    }
    else if (frame == 239)
    {
        brf_800D1A04(work, 110, 189);
    }
    else if (frame < 264)
    {
        brf_800D18D8(work, 239, 110, 189);
    }
    else if (frame == 266)
    {
        brf_800D1A04(work, 110, 213);
    }
    else if (frame < 290)
    {
        brf_800D18D8(work, 266, 110, 213);
    }
    else if (frame == 292)
    {
        brf_800D1A04(work, 117, 236);
    }
    else if (frame < 319)
    {
        brf_800D18D8(work, 292, 117, 236);
    }
    else if (frame == 321)
    {
        brf_800D1A04(work, 139, 262);
    }
    else if (frame < 348)
    {
        brf_800D18D8(work, 321, 139, 262);
    }
    else if (frame == 350)
    {
        brf_800D1A04(work, 163, 288);
    }
    else if (frame < 378)
    {
        brf_800D18D8(work, 350, 163, 288);
    }
    else if (frame == 380)
    {
        brf_800D1A04(work, 189, 315);
    }
    else if (frame < 398)
    {
        brf_800D18D8(work, 380, 189, 315);
    }
    else if (frame == 400)
    {
        brf_800D1A04(work, 213, 332);
    }
    else if (frame < 423)
    {
        brf_800D18D8(work, 400, 213, 332);
    }
    else if (frame == 425)
    {
        brf_800D1A04(work, 236, 354);
    }
    else if (frame < 443)
    {
        brf_800D18D8(work, 425, 236, 354);
    }
    else if (frame == 445)
    {
        brf_800D1A04(work, 262, 371);
    }
    else if (frame < 471)
    {
        brf_800D18D8(work, 445, 262, 371);
    }
    else if (frame == 473)
    {
        brf_800D1A04(work, 288, 396);
    }
    else if (frame < 501)
    {
        brf_800D18D8(work, 473, 288, 396);
    }
    else if (frame == 503)
    {
        brf_800D1A04(work, 315, 423);
    }
    else if (frame < 530)
    {
        brf_800D18D8(work, 503, 315, 423);
    }
    else if (frame == 532)
    {
        brf_800D1A04(work, 332, 449);
    }
    else if (frame < 552)
    {
        brf_800D18D8(work, 532, 332, 449);
    }
    else if (frame == 554)
    {
        brf_800D1A04(work, 354, 468);
    }
    else if (frame < 582)
    {
        brf_800D18D8(work, 554, 354, 468);
    }
    else if (frame == 584)
    {
        brf_800D1A04(work, 371, 495);
    }
    else if (frame < 599)
    {
        brf_800D18D8(work, 584, 371, 495);
    }
    else if (frame == 601)
    {
        brf_800D1A04(work, 396, 509);
    }
    else if (frame < 625)
    {
        brf_800D18D8(work, 601, 396, 509);
    }
    else if (frame == 627)
    {
        brf_800D1A04(work, 423, 532);
    }
    else if (frame < 655)
    {
        brf_800D18D8(work, 627, 423, 532);
    }
    else if (frame == 657)
    {
        brf_800D1A04(work, 449, 560);
    }
    else if (frame < 672)
    {
        brf_800D18D8(work, 657, 449, 559);
    }
    else if (frame == 674)
    {
        brf_800D1A04(work, 468, 573);
    }
    else if (frame < 700)
    {
        brf_800D18D8(work, 674, 468, 573);
    }
    else if (frame == 702)
    {
        brf_800D1A04(work, 495, 598);
    }
    else if (frame < 730)
    {
        brf_800D18D8(work, 702, 495, 598);
    }
    else if (frame == 732)
    {
        brf_800D1A04(work, 509, 625);
    }
    else if (frame < 751)
    {
        brf_800D18D8(work, 732, 509, 625);
    }
    else if (frame == 753)
    {
        brf_800D1A04(work, 532, 643);
    }
    else if (frame < 771)
    {
        brf_800D18D8(work, 753, 532, 643);
    }
    else if (frame == 773)
    {
        brf_800D1A04(work, 559, 660);
    }
    else if (frame < 790)
    {
        brf_800D18D8(work, 773, 559, 660);
    }
    else if (frame == 792)
    {
        brf_800D1A04(work, 573, 676);
    }
    else if (frame < 819)
    {
        brf_800D18D8(work, 792, 573, 676);
    }
    else if (frame == 821)
    {
        brf_800D1A04(work, 598, 702);
    }
    else if (frame < 842)
    {
        brf_800D18D8(work, 821, 598, 702);
    }
    else if (frame == 844)
    {
        brf_800D1A04(work, 625, 722);
    }
    else if (frame < 864)
    {
        brf_800D18D8(work, 844, 625, 722);
    }
    else if (frame == 866)
    {
        brf_800D1A04(work, 643, 741);
    }
    else if (frame < 890)
    {
        brf_800D18D8(work, 866, 643, 741);
    }
    else if (frame == 892)
    {
        brf_800D1A04(work, 660, 764);
    }
    else if (frame < 913)
    {
        brf_800D18D8(work, 892, 660, 764);
    }
    else if (frame == 915)
    {
        brf_800D1A04(work, 676, 784);
    }
    else if (frame < 940)
    {
        brf_800D18D8(work, 915, 676, 784);
    }
    else if (frame == 942)
    {
        brf_800D1A04(work, 702, 808);
    }
    else if (frame < 970)
    {
        brf_800D18D8(work, 942, 702, 808);
    }
    else if (frame == 972)
    {
        brf_800D1A04(work, 722, 835);
    }
    else
    {
        brf_800D1AD8(work);
    }
    work->field_AD3C++;
}

void brf_800D26E4(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    DG_TEX *tex;

    switch (work->field_AD20)
    {
    case 1:
        if (work->field_AD5C)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC190(work);
            work->field_AD38 = 0;
            work->field_AD34 = 0;
            work->field_ADA4 = 0;
            work->field_AD9C = 0;
            work->field_ADA0 = 0;
            work->field_AD78 = -80;
            work->field_AD7C = 100;
            work->field_AD80 = 200;
            brf_800CE2F8(work);
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[6] = 9;
            work->field_A597[7] = 9;
            work->field_A597[10] = 8;
            work->field_A597[11] = 8;
            work->field_A597[12] = 11;
        }
        brf_800CADD4(work, &base[2], 1);
        brf_800CB23C(work, 6, 7);
        brf_800CC5E4(work, &base[0], &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 3);
            brf_800D1764(work);
        }
        else
        {
            brf_800CF22C(work, 3);
        }
        break;
    case 2:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[3] = 10;
            work->field_A597[6] = 9;
            work->field_A597[7] = 9;
            work->field_A597[10] = 8;
            work->field_A597[11] = 8;
            work->field_A597[12] = 11;
        }
        brf_800CD8B8(work, 16, 2, 3);
        brf_800CDA10(work, 6, 7);
        brf_800CC5E4(work, &base[0], &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 3);
            brf_800D1764(work);
        }
        else
        {
            brf_800CF22C(work, 3);
        }
        break;
    case 3:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1EB0));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[2].v0 = v;
            base[2].v1 = v;
            v = v + h;
            v++;
            base[2].u0 = u;
            base[2].u1 = w;
            base[2].u2 = u;
            base[2].v2 = v;
            base[2].u3 = w;
            base[2].v3 = v;
            base[2].tpage = tex->tpage;
            base[2].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[3] = 10;
            work->field_A597[10] = 8;
            work->field_A597[11] = 8;
            work->field_A597[12] = 11;
        }
        brf_800CD8B8(work, 16, 3, 2);
        brf_800CC5E4(work, &base[0], &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 3);
            brf_800D1764(work);
        }
        else
        {
            brf_800CF22C(work, 3);
        }
        break;
    case 4:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1EC0));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[3].v0 = v;
            base[3].v1 = v;
            v = v + h;
            v++;
            base[3].u0 = u;
            base[3].u1 = w;
            base[3].u2 = u;
            base[3].v2 = v;
            base[3].u3 = w;
            base[3].v3 = v;
            base[3].tpage = tex->tpage;
            base[3].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[3] = 10;
            work->field_A597[4] = 9;
            work->field_A597[10] = 8;
            work->field_A597[11] = 8;
            work->field_A597[12] = 11;
        }
        brf_800CD8B8(work, 16, 2, 3);
        brf_800CDAA8(work, 4);
        brf_800CC5E4(work, &base[0], &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 3);
            brf_800D1764(work);
        }
        else
        {
            brf_800CF22C(work, 3);
        }
        break;
    case 5:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD3C = 0;
            work->field_AD38 = 0;
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[3] = 10;
            work->field_A597[4] = 9;
            work->field_A597[5] = 9;
            work->field_A597[10] = 8;
            work->field_A597[11] = 8;
            work->field_A597[12] = 11;
            work->field_A597[13] = 8;
            work->field_A597[14] = 8;
        }
        brf_800CAE84(work, 4, 5);
        brf_800D1BDC(work);
        brf_800CC5E4(work, &base[0], &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 3);
            brf_800D1764(work);
        }
        else
        {
            brf_800CF22C(work, 3);
        }
        break;
    case 6:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1EF0));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[2].v0 = v;
            base[2].v1 = v;
            v = v + h;
            v++;
            base[2].u0 = u;
            base[2].u1 = w;
            base[2].u2 = u;
            base[2].v2 = v;
            base[2].u3 = w;
            base[2].v3 = v;
            base[2].tpage = tex->tpage;
            base[2].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[3] = 10;
            work->field_A597[4] = 9;
            work->field_A597[5] = 9;
            work->field_A597[10] = 8;
            work->field_A597[11] = 8;
            work->field_A597[12] = 11;
            work->field_A597[13] = 8;
            work->field_A597[14] = 8;
        }
        brf_800CD8B8(work, 16, 3, 2);
        brf_800CAE84(work, 4, 5);
        brf_800D1BDC(work);
        brf_800CC5E4(work, &base[0], &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 3);
            brf_800D1764(work);
        }
        else
        {
            brf_800CF22C(work, 3);
        }
        break;
    case 7:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[4] = 9;
            work->field_A597[5] = 9;
            work->field_A597[10] = 8;
            work->field_A597[11] = 8;
            work->field_A597[12] = 11;
            work->field_A597[13] = 8;
            work->field_A597[14] = 8;
        }
        brf_800CAE84(work, 4, 5);
        brf_800D1BDC(work);
        brf_800CC5E4(work, &base[0], &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 3);
            brf_800D1764(work);
        }
        else
        {
            brf_800CF22C(work, 3);
        }
        break;
    case 8:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1EB0));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[3].v0 = v;
            base[3].v1 = v;
            v = v + h;
            v++;
            base[3].u0 = u;
            base[3].u1 = w;
            base[3].u2 = u;
            base[3].v2 = v;
            base[3].u3 = w;
            base[3].v3 = v;
            base[3].tpage = tex->tpage;
            base[3].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 10;
            work->field_A597[3] = 10;
            work->field_A597[4] = 9;
            work->field_A597[5] = 9;
            work->field_A597[8] = 9;
            work->field_A597[10] = 8;
            work->field_A597[11] = 8;
            work->field_A597[12] = 11;
            work->field_A597[13] = 8;
            work->field_A597[14] = 8;
        }
        brf_800CD8B8(work, 16, 2, 3);
        brf_800CD958(work, 4, 5, 8);
        brf_800D1BDC(work);
        brf_800CC5E4(work, &base[0], &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 3);
            brf_800D1764(work);
        }
        else
        {
            brf_800CF22C(work, 3);
        }
        break;
    case 9:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD38 = 0;
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[3] = 10;
            work->field_A597[8] = 9;
            work->field_A597[9] = 9;
            work->field_A597[10] = 8;
            work->field_A597[11] = 8;
            work->field_A597[12] = 11;
            work->field_A597[13] = 8;
            work->field_A597[14] = 8;
        }
        brf_800CB5F4(work, 8, 9);
        brf_800D1BDC(work);
        brf_800CC5E4(work, &base[0], &base[1]);
        if (!work->field_ADA4)
        {
            brf_800CF354(work, 3);
            brf_800D1764(work);
        }
        else
        {
            brf_800CF22C(work, 3);
        }
        break;
    case -1:
    case 15:
        brf_800CF5A8(work);
        break;
    case 0:
        break;
    }
}

void brf_800D2E70(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    int x = 0x7F - work->field_AD34 * 3;

    base[3].y0 = -0x96;
    base[3].y1 = -0x96;
    base[3].y2 = 0x69;
    base[3].y3 = 0x69;
    base[3].x0 = x;
    base[3].x1 = x + 0xFE;
    base[3].x2 = x;
    base[3].x3 = x + 0xFE;
    work->field_AD34++;
}
extern const char brf_dword_800E1FA0[];

void brf_800D2ED0(Work *work)
{
    POLY_FT4 *poly;
    DG_TEX *tex;
    short u;
    int w;
    u_long tw;
    int v;
    int h;
    int frame;

    poly = work->field_28C;
    frame = work->field_AD38;

    if (frame < 3)
    {
        poly[3].x0 -= 3;
        poly[3].x1 -= 3;
        poly[3].x2 -= 3;
        poly[3].x3 -= 3;
    }
    else if (frame < 6)
    {
        poly[3].x0 -= 2;
        poly[3].x1 -= 2;
        poly[3].x2 -= 2;
        poly[3].x3 -= 2;
    }
    else if (frame < 9)
    {
        poly[3].x0 -= 1;
        poly[3].x1 -= 1;
        poly[3].x2 -= 1;
        poly[3].x3 -= 1;
    }
    else if (frame >= 12)
    {
        poly[3].x0 += 3;
        poly[3].x1 += 3;
        poly[3].x2 += 3;
        poly[3].x3 += 3;
    }

    frame = work->field_AD38;
    if (frame == 0x12)
    {
        tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1FA0));
    }
    else if (frame == 0x18)
    {
        tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1D28));
    }
    else
    {
        goto increment;
    }

    u = tex->off_x;
    tw = tex->w;
    w = tw;
    v = tex->off_y;
    h = tex->h;
    w = u + w;
    w++;
    poly[1].v0 = v;
    poly[1].v1 = v;
    v = v + h;
    v++;
    poly[1].u0 = u;
    poly[1].u1 = w;
    poly[1].u2 = u;
    poly[1].v2 = v;
    poly[1].u3 = w;
    poly[1].v3 = v;
    poly[1].tpage = tex->tpage;
    poly[1].clut = tex->clut;

increment:
    work->field_AD38++;
}
const char brf_dword_800E1FA0[16] = "b_eye_r_tyoi";
const char brf_dword_800E1FB0[16] = "b_eye_l_tyou";
const char brf_dword_800E1FC0[16] = "b_eye_l_tyoi";
const char brf_dword_800E1FD0[12] = "\xa5\xad\xa5\xe3\xa5\xf3\xa5\xd9\xa5\xeb"; /* "キャンベル" (Campbell) */
const char brf_dword_800E1FDC[16] = "b_eye_r_tyou";

extern const char brf_dword_800E1FB0[];
extern const char brf_dword_800E1FC0[];
extern const char brf_dword_800E1D28[];
extern const char brf_dword_800E1FA0[];
extern const char brf_dword_800E1FD0[];
extern const char brf_dword_800E1FDC[];
extern const char brf_dword_800E1E2C[];

void brf_800D30A0(Work *work)
{
    switch (work->field_AD28)
    {
    case 64: GM_SeSet2(31, 48, 180); break;
    case 96: GM_SeSet2(31, 63, 181); break;
    case 128: GM_SeSet2(25, 63, 180); break;
    case 160: GM_SeSet2(16, 63, 181); break;
    case 180: GM_SeSet2(10, 63, 180); break;
    case 280: GM_SeSet2(10, 63, 181); break;
    case 320: GM_SeSet2(250, 63, 180); break;
    case 600: GM_SeSet2(250, 63, 191); break;
    case 632: GM_SeSet2(10, 63, 180); break;
    case 664: GM_SeSet2(20, 63, 181); break;
    case 696: GM_SeSet2(30, 63, 180); break;
    case 728: GM_SeSet2(31, 48, 181); break;
    }
}

void brf_800D3220(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    DG_TEX *tex;

    switch (work->field_AD20)
    {
    case 1:
        if (work->field_AD5C)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC28C(work);
            {
            short u; int w,v,h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1FB0));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[1].v0 = v;
            base[1].v1 = v;
            v = v + h;
            v++;
            base[1].u0 = u;
            base[1].u1 = w;
            base[1].u2 = u;
            base[1].v2 = v;
            base[1].u3 = w;
            base[1].v3 = v;
            base[1].tpage = tex->tpage;
            base[1].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 10;
            work->field_A597[2] = 10;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CCBD4(work, &base[0]);
        brf_800D30A0(work);
        break;
    case 2:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            {
            short u; int w,v,h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1FC0));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[1].v0 = v;
            base[1].v1 = v;
            v = v + h;
            v++;
            base[1].u0 = u;
            base[1].u1 = w;
            base[1].u2 = u;
            base[1].v2 = v;
            base[1].u3 = w;
            base[1].v3 = v;
            base[1].tpage = tex->tpage;
            base[1].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 10;
            work->field_A597[2] = 10;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CCBD4(work, &base[0]);
        brf_800D30A0(work);
        break;
    case 3:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            {
            short u; int w,v,h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1D28));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[1].v0 = v;
            base[1].v1 = v;
            v = v + h;
            v++;
            base[1].u0 = u;
            base[1].u1 = w;
            base[1].u2 = u;
            base[1].v2 = v;
            base[1].u3 = w;
            base[1].v3 = v;
            base[1].tpage = tex->tpage;
            base[1].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 10;
            work->field_A597[2] = 10;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 2);
        brf_800CCBD4(work, &base[0]);
        brf_800D30A0(work);
        break;
    case 4:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            {
            short u; int w,v,h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1FA0));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[1].v0 = v;
            base[1].v1 = v;
            v = v + h;
            v++;
            base[1].u0 = u;
            base[1].u1 = w;
            base[1].u2 = u;
            base[1].v2 = v;
            base[1].u3 = w;
            base[1].v3 = v;
            base[1].tpage = tex->tpage;
            base[1].clut = tex->clut;
            }
            setRGB0(&base[3], 128, 192, 192);
            work->field_AD34 = 0;
            work->field_A597[0] = 12;
            work->field_A597[1] = 10;
            work->field_A597[2] = 10;
            work->field_A597[3] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800D2E70(work);
        brf_800CCBD4(work, &base[0]);
        brf_800D30A0(work);
        break;
    case 5:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[0] = 12;
            work->field_A597[1] = 10;
            work->field_A597[2] = 10;
            work->field_A597[3] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CDDD4(work, GV_StrCode(brf_dword_800E1FD0), 3);
        brf_800CCBD4(work, &base[0]);
        brf_800D30A0(work);
        break;
    case 6:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            {
            short u; int w,v,h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1FDC));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[1].v0 = v;
            base[1].v1 = v;
            v = v + h;
            v++;
            base[1].u0 = u;
            base[1].u1 = w;
            base[1].u2 = u;
            base[1].v2 = v;
            base[1].u3 = w;
            base[1].v3 = v;
            base[1].tpage = tex->tpage;
            base[1].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 10;
            work->field_A597[2] = 10;
            work->field_A597[3] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800D2E70(work);
        brf_800CCBD4(work, &base[0]);
        brf_800D30A0(work);
        break;
    case 7:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD38 = 0;
            work->field_A597[0] = 12;
            work->field_A597[1] = 10;
            work->field_A597[2] = 10;
            work->field_A597[3] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CDDD4(work, GV_StrCode(brf_dword_800E1FD0), 3);
        brf_800CCBD4(work, &base[0]);
        brf_800D30A0(work);
        break;
    case 8:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD38 = 0;
            work->field_A597[0] = 12;
            work->field_A597[1] = 10;
            work->field_A597[2] = 10;
            work->field_A597[3] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800D2ED0(work);
        brf_800CCBD4(work, &base[0]);
        brf_800D30A0(work);
        break;
    case 9:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[0] = 12;
            work->field_A597[1] = 10;
            work->field_A597[2] = 10;
            work->field_A597[3] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 2);
        brf_800CCBD4(work, &base[0]);
        brf_800D30A0(work);
        break;
    case 10:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            {
            short u; int w,v,h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1E2C));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[1].v0 = v;
            base[1].v1 = v;
            v = v + h;
            v++;
            base[1].u0 = u;
            base[1].u1 = w;
            base[1].u2 = u;
            base[1].v2 = v;
            base[1].u3 = w;
            base[1].v3 = v;
            base[1].tpage = tex->tpage;
            base[1].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 10;
            work->field_A597[2] = 10;
            work->field_A597[3] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CCBD4(work, &base[0]);
        break;
    case 11:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            {
            short u; int w,v,h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1D28));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[1].v0 = v;
            base[1].v1 = v;
            v = v + h;
            v++;
            base[1].u0 = u;
            base[1].u1 = w;
            base[1].u2 = u;
            base[1].v2 = v;
            base[1].u3 = w;
            base[1].v3 = v;
            base[1].tpage = tex->tpage;
            base[1].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 10;
            work->field_A597[2] = 10;
            work->field_A597[3] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 2);
        brf_800CCBD4(work, &base[0]);
        break;
    case -1:
    case 12:
        brf_800CF5A8(work);
        break;
    }
}

void brf_800D39F0(Work *work, POLY_FT4 *a1, POLY_FT4 *a2)
{
    int v = work->field_AD30 << 2;

    setRGB0(a1, v, v, v);
    setRGB0(a2, v, v, v);
    work->field_AD30++;
}
void brf_800D3A30(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    int c = 0x80 - (work->field_AD30 << 2);
    int i;

    setRGB0(&base[4], c, c, c);
    setRGB0(&base[5], c, c, c);
    for (i = 6; i < 22; i++)
    {
        work->field_A597[i] = 2;
        setRGB0(&base[i], c, c, c);
    }
    for (i = 180; i < 291; i++)
    {
        work->field_A597[i] = 2;
        setRGB0(&base[i], c, c, c);
    }
    work->field_AD30++;
}
void brf_800D3AF0(Work *work)
{
    int n = work->field_AD3C;
    int i;

    for (i = 0; i < n; i++)
    {
        work->field_A597[i + 6] = 2;
        if (work->field_A9B6[i + 6] != 0)
        {
            GM_SeSet2(0, 0x30, 0xB6);
        }
    }
}
void brf_800D3B8C(Work *work, int a1, int a2, int a3)
{
    int diff = work->field_AD3C - a1;
    int i;

    for (i = 0; i < 0x11D; i++)
    {
        work->field_A597[i + 6] = 0;
    }

    for (i = 0; i < 0x10; i++)
    {
        work->field_A597[i + 6] = 2;
    }

    for (i = a2; i < a3; i++)
    {
        work->field_A597[i] = 2;
    }

    for (i = 0; i < diff; i++)
    {
        work->field_A597[i + a3] = 2;
        if (work->field_A9B6[i + a3] != 0)
        {
            GM_SeSet2(0, 0x30, 0xB6);
        }
    }
}
void brf_800D3CB8(Work *work, int a1, int a2)
{
    int i;

    for (i = 0; i < 0x11D; i++)
    {
        work->field_A597[i + 6] = 0;
    }

    for (i = 0; i < 0x10; i++)
    {
        work->field_A597[i + 6] = 2;
    }

    for (i = a1; i < a2; i++)
    {
        work->field_A597[i] = 2;
        brf_800CD870(work, i);
    }
}
extern int brf_dword_800C37A4;
void brf_800CC5E4(Work *, POLY_FT4 *, POLY_FT4 *);

void brf_800D3D8C(Work *work)
{
    int n = work->field_AD3C;
    int i;

    if (n < 17)
    {
        brf_800D3AF0(work);
    }
    else if (n < 20)
    {
        for (i = 0; i < 16; i++)
        {
            work->field_A597[i + 6] = 2;
        }
    }
    else if (n < 43)
    {
        brf_800D3B8C(work, 19, 22, 22);
    }
    else if (n == 45)
    {
        brf_800D3CB8(work, 22, 45);
    }
    else if (n < 57)
    {
        brf_800D3B8C(work, 45, 22, 45);
    }
    else if (n == 59)
    {
        brf_800D3CB8(work, 22, 56);
    }
    else if (n < 67)
    {
        brf_800D3B8C(work, 59, 22, 56);
    }
    else if (n == 69)
    {
        brf_800D3CB8(work, 22, 63);
    }
    else if (n < 86)
    {
        brf_800D3B8C(work, 69, 22, 63);
    }
    else if (n == 88)
    {
        brf_800D3CB8(work, 22, 79);
    }
    else if (n < 103)
    {
        brf_800D3B8C(work, 88, 22, 79);
    }
    else if (n == 105)
    {
        brf_800D3CB8(work, 22, 93);
    }
    else if (n == 108)
    {
        brf_800D3CB8(work, 45, 93);
    }
    else if (n < 133)
    {
        brf_800D3B8C(work, 108, 45, 93);
    }
    else if (n == 135)
    {
        brf_800D3CB8(work, 56, 117);
    }
    else if (n < 153)
    {
        brf_800D3B8C(work, 135, 56, 117);
    }
    else if (n == 155)
    {
        brf_800D3CB8(work, 63, 134);
    }
    else if (n == 158)
    {
        brf_800D3CB8(work, 79, 134);
    }
    else if (n < 181)
    {
        brf_800D3B8C(work, 158, 79, 134);
    }
    else if (n == 183)
    {
        brf_800D3CB8(work, 93, 156);
    }
    else if (n < 208)
    {
        brf_800D3B8C(work, 183, 93, 156);
    }
    else if (n == 210)
    {
        brf_800D3CB8(work, 93, 180);
    }
    else if (n < 232)
    {
        brf_800D3B8C(work, 210, 93, 180);
    }
    else if (n == 234)
    {
        brf_800D3CB8(work, 117, 201);
    }
    else if (n < 251)
    {
        brf_800D3B8C(work, 234, 117, 201);
    }
    else if (n == 253)
    {
        brf_800D3CB8(work, 134, 217);
    }
    else if (n < 280)
    {
        brf_800D3B8C(work, 253, 134, 217);
    }
    else if (n == 282)
    {
        brf_800D3CB8(work, 134, 243);
    }
    else if (n < 305)
    {
        brf_800D3B8C(work, 282, 134, 243);
    }
    else if (n == 307)
    {
        brf_800D3CB8(work, 156, 265);
    }
    else if (n < 334)
    {
        brf_800D3B8C(work, 307, 156, 265);
    }
    else if (n == 336)
    {
        brf_800D3CB8(work, 180, 291);
    }
    work->field_AD3C++;
}

void brf_800D41A4(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    int i;

    switch (work->field_AD20)
    {
    case 1:
        if (work->field_AD5C)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC28C(work);
            work->field_A597[0] = 10;
            work->field_A597[1] = 10;
        }
        brf_800CADD4(work, &base[1], 5);
        brf_800CBB68(work, &base[0], 0);
        brf_800CC5E4(work, &base[0], &base[1]);
        break;
    case 2:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[0] = 10;
            work->field_A597[1] = 10;
            work->field_A597[4] = 8;
            work->field_A597[5] = 9;
            GM_SeSet2(0, 63, 188);
        }
        brf_800CADD4(work, &base[1], 5);
        brf_800CBB68(work, &base[0], 0);
        brf_800D39F0(work, &base[4], &base[5]);
        brf_800CC5E4(work, &base[0], &base[1]);
        break;
    case 3:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD34 = 0;
            work->field_AD3C = 0;
            work->field_A597[0] = 10;
            work->field_A597[1] = 10;
            work->field_A597[4] = 8;
            work->field_A597[5] = 9;
        }
        brf_800CADD4(work, &base[1], 5);
        brf_800CBB68(work, &base[0], 0);
        brf_800D3D8C(work);
        brf_800CC5E4(work, &base[0], &base[1]);
        break;
    case 4:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_AD38 = 0;
            work->field_A597[0] = 10;
            work->field_A597[1] = 10;
            work->field_A597[4] = 8;
            work->field_A597[5] = 9;
            for (i = 6; i < 22; i++)
            {
                work->field_A597[i] = 7;
            }
        }
        brf_800CADD4(work, &base[1], 5);
        brf_800CBB68(work, &base[0], 0);
        brf_800D3A30(work);
        brf_800CF4E0(work, 1, 320, -30, -30, 500, 4, (short *)&brf_dword_800C37A4);
        brf_800CC5E4(work, &base[0], &base[1]);
        break;
    case 5:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[0] = 10;
            work->field_A597[1] = 10;
        }
        brf_800CADD4(work, &base[1], 5);
        brf_800CBB68(work, &base[0], 0);
        brf_800CF4E0(work, 1, 320, -30, -30, 500, 4, (short *)&brf_dword_800C37A4);
        brf_800CC5E4(work, &base[0], &base[1]);
        break;
    case 6:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[0] = 10;
            work->field_A597[1] = 10;
            work->field_A597[2] = 10;
            work->field_A597[3] = 10;
        }
        brf_800CADD4(work, &base[1], 5);
        brf_800CBB68(work, &base[0], 0);
        brf_800CF4E0(work, 1, 320, -30, -30, 500, 4, (short *)&brf_dword_800C37A4);
        brf_800CD8B8(work, 16, 0, 2);
        brf_800CD8B8(work, 16, 1, 3);
        brf_800CC5E4(work, &base[0], &base[1]);
        break;
    case -1:
    case 7:
        brf_800CF5A8(work);
        break;
    }
}
extern int brf_dword_800C37D4;

void brf_800D45C4(Work *work)
{
    if (work->field_AD38 < 0x1f4)
    {
        int mul = 0x2ee - work->field_AD38;
        brf_800CDAEC(work->field_28C, 6, &brf_dword_800C37D4, 0, 0x5a, mul, 0xfa);
    }
    else if (work->field_AD38 == 0x1f4)
    {
        work->field_ADB8 = 0;
        work->field_ADBC = 1;
    }
    work->field_AD38++;
}
const char brf_dword_800E2048[4] = "";

/* C89 reconstruction from brf_800D4664.mips.s and its canonical jump table.
 * Calls are left as real game function symbols; no register constraints.
 */
void brf_800D4664(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    switch (work->field_AD20)
    {
    case 1:
        if (work->field_AD5C)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC388(work);
            work->field_A597[5] = 10;
            work->field_A597[6] = 10;
        }
        brf_800CADD4(work, &base[5], 8);
        brf_800CC5E4(work, &base[5], &base[6]);
        break;
    case 2:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[5] = 10;
            work->field_A597[6] = 10;
            work->field_A597[7] = 10;
        }
        brf_800CD8B8(work, 16, 5, 7);
        brf_800CC5E4(work, &base[5], &base[6]);
        break;
    case 3:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[6] = 10;
            work->field_A597[7] = 10;
        }
        brf_800CADD4(work, &base[7], 9);
        brf_800CC5E4(work, &base[6], &base[7]);
        break;
    case 4:
        if (work->field_AD5C)
        {
            brf_800CC190(work);
            work->field_AD38 = 0;
            work->field_A597[0] = 8;
            work->field_A597[1] = 8;
            work->field_A597[2] = 12;
            work->field_A597[3] = 10;
            work->field_A597[4] = 10;
            work->field_A597[8] = 12;
        }
        brf_800CADD4(work, &base[3], 2);
        brf_800D45C4(work);
        brf_800CC5E4(work, &base[2], &base[8]);
        break;
    case -1:
    case 5:
        brf_800CF5A8(work);
        break;
    }
}
void brf_800D486C(Work *work, POLY_FT4 *a1, POLY_FT4 *a2)
{
    int v = work->field_AD30 << 2;

    setRGB0(a1, v, v, v);
    setRGB0(a2, v, v, v);
    work->field_AD30++;
}
void brf_800D48AC(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    int c = 0x80 - (work->field_AD30 << 2);
    int i;

    setRGB0(&base[2], c, c, c);
    setRGB0(&base[3], c, c, c);
    setRGB0(&base[7], c, c, c);
    setRGB0(&base[8], c, c, c);
    for (i = 9; i < 38; i++)
    {
        setRGB0(&base[i], c, c, c);
    }
    work->field_AD30++;
}
void brf_800D493C(Work *work)
{
    work->field_A597[work->field_AD34 + 9] = 2;
    if (work->field_A9B6[work->field_AD34 + 9] != 0)
    {
        GM_SeSet2(0, 0x30, 0xB6);
    }
    work->field_AD34++;
}
const char brf_dword_800E2068[4] = "";

extern int brf_dword_800C381C, brf_dword_800C3870, brf_dword_800C3888, brf_dword_800C38A0;

void brf_800D49B8(Work *work)
{
    work->field_A597[work->field_AD34 + 26] = 2;
    if (work->field_A9B6[work->field_AD34 + 26])
    {
        GM_SeSet2(0, 48, 182);
    }
    work->field_AD34++;
}

void brf_800D4A34(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    int i;

    switch (work->field_AD20)
    {
    case 1:
        if (work->field_AD5C)
        {
            brf_800CC150(work);
            brf_800CC190(work);
            GM_StreamPlayStart();
            work->field_AD38 = 0;
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[5] = 7;
            work->field_A597[6] = 7;
            work->field_A597[38] = 14;
            work->field_A597[39] = 14;
        }
        brf_800CF4E0(work, 0, 0, 0, 95, 380, 7, (short *)&brf_dword_800C381C);
        brf_800CADD4(work, &base[0], 4);
        brf_800CC5E4(work, &base[38], &base[39]);
        break;
    case 2:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[5] = 7;
            work->field_A597[6] = 7;
            work->field_A597[38] = 14;
            work->field_A597[39] = 14;
        }
        brf_800CF4E0(work, 0, 0, 0, 95, 380, 7, (short *)&brf_dword_800C381C);
        brf_800CADD4(work, &base[0], 4);
        brf_800CC5E4(work, &base[38], &base[39]);
        break;
    case 3:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[3] = 8;
            work->field_A597[5] = 7;
            work->field_A597[6] = 7;
            work->field_A597[8] = 10;
            work->field_A597[38] = 14;
            work->field_A597[39] = 14;
            GM_SeSet2(0, 63, 188);
        }
        brf_800CF4E0(work, 0, 0, 0, 95, 380, 7, (short *)&brf_dword_800C381C);
        brf_800D486C(work, &base[3], &base[8]);
        brf_800CADD4(work, &base[0], 4);
        brf_800CC5E4(work, &base[38], &base[39]);
        break;
    case 4:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_AD34 = 0;
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 8;
            work->field_A597[3] = 8;
            work->field_A597[5] = 7;
            work->field_A597[6] = 7;
            work->field_A597[7] = 10;
            work->field_A597[8] = 10;
            work->field_A597[38] = 14;
            work->field_A597[39] = 14;
            GM_SeSet2(0, 63, 188);
        }
        brf_800CF4E0(work, 0, 0, 0, 95, 380, 7, (short *)&brf_dword_800C381C);
        brf_800D486C(work, &base[2], &base[7]);
        brf_800D493C(work);
        brf_800CADD4(work, &base[0], 4);
        brf_800CC5E4(work, &base[38], &base[39]);
        break;
    case 5:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 8;
            work->field_A597[3] = 8;
            work->field_A597[5] = 7;
            work->field_A597[6] = 7;
            work->field_A597[7] = 10;
            work->field_A597[8] = 10;
            for (i = 9; i < 26; i++)
            {
                work->field_A597[i] = 2;
            }
            work->field_A597[38] = 14;
            work->field_A597[39] = 14;
        }
        brf_800CF4E0(work, 0, 0, 0, 95, 380, 7, (short *)&brf_dword_800C381C);
        brf_800D486C(work, &base[2], &base[7]);
        brf_800CADD4(work, &base[0], 4);
        brf_800CC5E4(work, &base[38], &base[39]);
        break;
    case 6:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD34 = 0;
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 8;
            work->field_A597[3] = 8;
            work->field_A597[5] = 7;
            work->field_A597[6] = 7;
            work->field_A597[7] = 10;
            work->field_A597[8] = 10;
            for (i = 9; i < 26; i++)
            {
                work->field_A597[i] = 2;
            }
            work->field_A597[38] = 14;
            work->field_A597[39] = 14;
        }
        brf_800CF4E0(work, 0, 0, 0, 95, 380, 7, (short *)&brf_dword_800C381C);
        brf_800D49B8(work);
        brf_800CADD4(work, &base[0], 4);
        brf_800CC5E4(work, &base[38], &base[39]);
        break;
    case 7:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD34 = 0;
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 8;
            work->field_A597[3] = 8;
            work->field_A597[5] = 7;
            work->field_A597[6] = 7;
            work->field_A597[7] = 10;
            work->field_A597[8] = 10;
            for (i = 9; i < 38; i++)
            {
                work->field_A597[i] = 2;
            }
            work->field_A597[38] = 14;
            work->field_A597[39] = 14;
        }
        brf_800CF4E0(work, 0, 0, 0, 95, 380, 7, (short *)&brf_dword_800C381C);
        brf_800CADD4(work, &base[0], 4);
        brf_800CC5E4(work, &base[38], &base[39]);
        break;
    case 8:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 8;
            work->field_A597[3] = 8;
            work->field_A597[5] = 7;
            work->field_A597[6] = 7;
            work->field_A597[7] = 10;
            work->field_A597[8] = 10;
            for (i = 9; i < 38; i++)
            {
                work->field_A597[i] = 2;
            }
            work->field_A597[38] = 14;
            work->field_A597[39] = 14;
        }
        brf_800CF4E0(work, 0, 0, 0, 95, 380, 7, (short *)&brf_dword_800C381C);
        brf_800D48AC(work);
        brf_800CADD4(work, &base[0], 4);
        brf_800CC5E4(work, &base[38], &base[39]);
        break;
    case 9:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[5] = 7;
            work->field_A597[6] = 7;
            work->field_A597[38] = 14;
            work->field_A597[39] = 14;
        }
        brf_800CF4E0(work, 0, 0, 0, 95, 380, 7, (short *)&brf_dword_800C381C);
        brf_800CADD4(work, &base[0], 4);
        brf_800CC5E4(work, &base[38], &base[39]);
        break;
    case 10:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[0] = 10;
            work->field_A597[1] = 10;
            work->field_A597[4] = 10;
            work->field_A597[5] = 7;
            work->field_A597[6] = 7;
            work->field_A597[38] = 14;
            work->field_A597[39] = 14;
        }
        brf_800CF4E0(work, 0, 0, 0, 95, 380, 7, (short *)&brf_dword_800C381C);
        brf_800CD8B8(work, 16, 0, 4);
        brf_800CC5E4(work, &base[38], &base[39]);
        break;
    case 11:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[1] = 10;
            work->field_A597[4] = 10;
            work->field_A597[5] = 7;
            work->field_A597[6] = 7;
            work->field_A597[38] = 14;
            work->field_A597[39] = 14;
        }
        brf_800CF4E0(work, 0, 0, 0, 95, 380, 7, (short *)&brf_dword_800C381C);
        brf_800CC5E4(work, &base[38], &base[39]);
        break;
    case -1:
    case 12:
        brf_800CF5A8(work);
        break;
    case 0:
        break;
    }
}

void brf_800D52F0(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    DG_TEX *tex;

    switch (work->field_AD20)
    {
    case 1:
        if (work->field_AD5C)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC388(work);
            work->field_ADA4 = 0;
            work->field_AD9C = 0;
            work->field_ADA0 = 0;
            work->field_AD78 = 0;
            work->field_AD7C = 30;
            work->field_AD80 = 240;
            work->field_AD84 = 0;
            work->field_AD88 = 30;
            work->field_AD8C = 240;
            work->field_AD90 = 0;
            work->field_AD94 = 30;
            work->field_AD98 = 240;
            brf_800CF4A0(work, work->field_AD84, work->field_AD88, 200, work->field_AD8C, 2, (int)&brf_dword_800C3870);
            brf_800CF4A0(work, work->field_AD90, work->field_AD94, 200, work->field_AD98, 2, (int)&brf_dword_800C3888);
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E1DE4));
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1DF0));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[8].v0 = v;
            base[8].v1 = v;
            v = v + h;
            v++;
            base[8].u0 = u;
            base[8].u1 = w;
            base[8].u2 = u;
            base[8].v2 = v;
            base[8].u3 = w;
            base[8].v3 = v;
            base[8].tpage = tex->tpage;
            base[8].clut = tex->clut;
            }
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1DE4));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[9].v0 = v;
            base[9].v1 = v;
            v = v + h;
            v++;
            base[9].u0 = u;
            base[9].u1 = w;
            base[9].u2 = u;
            base[9].v2 = v;
            base[9].u3 = w;
            base[9].v3 = v;
            base[9].tpage = tex->tpage;
            base[9].clut = tex->clut;
            }
            work->field_A597[8] = 10;
            work->field_A597[9] = 10;
        }
        if (!work->field_ADA4)
        {
            brf_800CF394(work, 1);
            brf_800CADD4(work, &base[8], 8);
            brf_800CC5E4(work, &base[8], &base[9]);
        }
        else
        {
            brf_800CECE4(work);
        }
        break;
    case 2:
        if (work->field_AD5C)
        {
            if (!work->field_ADA4)
            {
            brf_800CC28C(work);
            work->field_AD84 = 0;
            work->field_AD88 = 30;
            work->field_AD8C = 280;
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E1DC4));
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1CA0));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[6].v0 = v;
            base[6].v1 = v;
            v = v + h;
            v++;
            base[6].u0 = u;
            base[6].u1 = w;
            base[6].u2 = u;
            base[6].v2 = v;
            base[6].u3 = w;
            base[6].v3 = v;
            base[6].tpage = tex->tpage;
            base[6].clut = tex->clut;
            }
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1DD4));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[7].v0 = v;
            base[7].v1 = v;
            v = v + h;
            v++;
            base[7].u0 = u;
            base[7].u1 = w;
            base[7].u2 = u;
            base[7].v2 = v;
            base[7].u3 = w;
            base[7].v3 = v;
            base[7].tpage = tex->tpage;
            base[7].clut = tex->clut;
            }
            brf_800CF4A0(work, work->field_AD84, work->field_AD88, 200, work->field_AD8C, 2, (int)&brf_dword_800C3870);
            brf_800CF4A0(work, work->field_AD90, work->field_AD94, 200, work->field_AD98, 2, (int)&brf_dword_800C3888);
            work->field_A597[6] = 10;
            work->field_A597[7] = 10;
            }
        }
        if (!work->field_ADA4)
        {
            brf_800CF394(work, 0);
            brf_800CADD4(work, &base[7], 5);
            brf_800CBB68(work, &base[6], 0);
            brf_800CC5E4(work, &base[6], &base[7]);
        }
        else
        {
            brf_800CECE4(work);
        }
        break;
    case -1:
    case 3:
        brf_800CF5A8(work);
        break;
    case 0:
        break;
    }
}

const char brf_dword_800E20B8[4] = "";

void brf_800D5780(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    DG_TEX *tex;

    switch (work->field_AD20)
    {
    case 1:
        if (work->field_AD5C)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC28C(work);
            work->field_A597[0] = 10;
            work->field_A597[1] = 8;
            work->field_A597[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 2);
        brf_800CCBD4(work, &base[0]);
        break;
    case 2:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1E2C));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[1].v0 = v;
            base[1].v1 = v;
            v = v + h;
            v++;
            base[1].u0 = u;
            base[1].u1 = w;
            base[1].u2 = u;
            base[1].v2 = v;
            base[1].u3 = w;
            base[1].v3 = v;
            base[1].tpage = tex->tpage;
            base[1].clut = tex->clut;
            }
            work->field_A597[0] = 10;
            work->field_A597[1] = 8;
            work->field_A597[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CCBD4(work, &base[0]);
        break;
    case 3:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1D28));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[1].v0 = v;
            base[1].v1 = v;
            v = v + h;
            v++;
            base[1].u0 = u;
            base[1].u1 = w;
            base[1].u2 = u;
            base[1].v2 = v;
            base[1].u3 = w;
            base[1].v3 = v;
            base[1].tpage = tex->tpage;
            base[1].clut = tex->clut;
            }
            work->field_A597[0] = 10;
            work->field_A597[1] = 8;
            work->field_A597[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 2);
        brf_800CCBD4(work, &base[0]);
        break;
    case 4:
        if (work->field_AD5C)
        {
            brf_800CC190(work);
            brf_800CF4A0(work, 0, 80, 100, 160, 6, (int)&brf_dword_800C38A0);
            work->field_A597[3] = 10;
            work->field_A597[5] = 10;
            work->field_A597[6] = 8;
            work->field_A597[7] = 8;
            work->field_A597[8] = 12;
        }
        brf_800CADD4(work, &base[3], 4);
        brf_800CCBD4(work, &base[8]);
        break;
    case 5:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[3] = 10;
            work->field_A597[4] = 10;
            work->field_A597[5] = 10;
            work->field_A597[6] = 8;
            work->field_A597[7] = 8;
            work->field_A597[8] = 12;
        }
        brf_800CD8B8(work, 16, 3, 4);
        brf_800CCBD4(work, &base[8]);
        break;
    case 6:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[3] = 10;
            work->field_A597[4] = 10;
            work->field_A597[5] = 10;
            work->field_A597[6] = 8;
            work->field_A597[7] = 8;
            work->field_A597[8] = 12;
        }
        brf_800CD8B8(work, 16, 4, 3);
        brf_800CCBD4(work, &base[8]);
        break;
    case 7:
        if (work->field_AD5C)
        {
            brf_800CC28C(work);
            work->field_A597[0] = 10;
            work->field_A597[1] = 8;
            work->field_A597[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 1);
        brf_800CCBD4(work, &base[0]);
        break;
    case 8:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD34 = 0;
            work->field_A597[0] = 10;
            work->field_A597[1] = 8;
            work->field_A597[2] = 8;
        }
        brf_800CBDC8(work, &base[1]);
        brf_800CCBD4(work, &base[0]);
        break;
    case 9:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[0] = 10;
            work->field_A597[1] = 8;
            work->field_A597[2] = 8;
        }
        brf_800CBB68(work, &base[1], 2);
        brf_800CCBD4(work, &base[0]);
        break;
    case 10:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD34 = 0;
            work->field_A597[0] = 10;
            work->field_A597[1] = 8;
            work->field_A597[2] = 8;
        }
        brf_800CBD5C(work, &base[1]);
        brf_800CCBD4(work, &base[0]);
        break;
    case 11:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD34 = 0;
            work->field_A597[0] = 10;
            work->field_A597[1] = 8;
            work->field_A597[2] = 8;
        }
        brf_800CBB68(work, &base[1], 1);
        brf_800CCBD4(work, &base[0]);
        break;
    case -1:
    case 12:
        brf_800CF5A8(work);
        break;
    case 0:
        break;
    }
}


void brf_800D5CC4(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    int v = work->field_AD30;

    if (v < 0x11)
    {
        int c;
        v <<= 3;
        c = 0x80 - v;
        setRGB0(&base[0], c, c, c);
        setRGB0(&base[1], c, c, c);
        setRGB0(&base[2], c, c, c);
        setRGB0(&base[3], v, v, v);
    }
    work->field_AD30++;
}
void brf_800D5D30(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    int v = work->field_AD30;

    if (v < 0x11)
    {
        int c;
        v <<= 3;
        c = 0x80 - v;
        setRGB0(&base[3], c, c, c);
        setRGB0(&base[4], v, v, v);
        setRGB0(&base[5], v, v, v);
        setRGB0(&base[6], v, v, v);
    }
    work->field_AD30++;
}
void brf_800D5D9C(Work *work, POLY_FT4 *a1, POLY_FT4 *a2)
{
    int v = work->field_AD30 << 2;

    setRGB0(a1, v, v, v);
    setRGB0(a2, v, v, v);
    work->field_AD30++;
}
void brf_800D5DDC(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    int c = 0x80 - (work->field_AD30 << 2);
    int i;

    setRGB0(&base[10], c, c, c);
    setRGB0(&base[11], c, c, c);
    for (i = 12; i < 20; i++)
    {
        setRGB0(&base[i], c, c, c);
    }
    work->field_AD30++;
}
const char brf_dword_800E20F4[16] = "b_mar_eye_open";
const char brf_dword_800E2104[16] = "c_face_half_u";
const char brf_dword_800E2114[16] = "c_face_close_u";

extern const char brf_dword_800E20F4[], brf_dword_800E2104[], brf_dword_800E2114[];
extern int brf_dword_800C38E8, brf_dword_800C390C;

void brf_800D5E54(Work *work)
{
    work->field_A597[work->field_AD34 + 12] = 2;
    if (work->field_A9B6[work->field_AD34 + 12])
    {
        GM_SeSet2(0, 48, 182);
    }
    work->field_AD34++;
}

void brf_800D5ED0(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    DG_TEX *tex;
    int i;

    switch (work->field_AD20)
    {
    case 1:
        if (work->field_AD5C)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC28C(work);
            work->field_A597[0] = 10;
            work->field_A597[1] = 8;
            work->field_A597[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 1);
        brf_800CCBD4(work, &base[0]);
        break;
    case 2:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[0] = 10;
            work->field_A597[1] = 8;
            work->field_A597[2] = 8;
            work->field_A597[3] = 8;
        }
        brf_800D5CC4(work);
        brf_800CCBD4(work, &base[0]);
        break;
    case 3:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[3] = 10;
            work->field_A597[4] = 10;
            work->field_A597[5] = 8;
            work->field_A597[6] = 8;
        }
        brf_800D5D30(work);
        brf_800CCBD4(work, &base[3]);
        break;
    case 4:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[4] = 10;
            work->field_A597[5] = 8;
            work->field_A597[6] = 8;
        }
        brf_800CADD4(work, &base[6], 6);
        brf_800CCBD4(work, &base[4]);
        break;
    case 5:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E20F4));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[5].v0 = v;
            base[5].v1 = v;
            v = v + h;
            v++;
            base[5].u0 = u;
            base[5].u1 = w;
            base[5].u2 = u;
            base[5].v2 = v;
            base[5].u3 = w;
            base[5].v3 = v;
            base[5].tpage = tex->tpage;
            base[5].clut = tex->clut;
            }
            work->field_A597[4] = 10;
            work->field_A597[5] = 8;
            work->field_A597[6] = 8;
        }
        brf_800CADD4(work, &base[6], 6);
        brf_800CCBD4(work, &base[4]);
        break;
    case 6:
        if (work->field_AD5C)
        {
            brf_800CC388(work);
            work->field_AD38 = 0;
            work->field_A597[7] = 12;
            work->field_A597[9] = 12;
            work->field_A597[10] = 8;
            work->field_A597[11] = 10;
            GM_SeSet2(0, 63, 188);
        }
        brf_800D5D9C(work, &base[10], &base[11]);
        brf_800CADD4(work, &base[7], 9);
        brf_800CF4E0(work, 1, 600, 0, 85, 400, 3, (short *)&brf_dword_800C38E8);
        brf_800CC5E4(work, &base[7], &base[9]);
        break;
    case 7:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E2104));
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E2114));
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E2114));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[8].v0 = v;
            base[8].v1 = v;
            v = v + h;
            v++;
            base[8].u0 = u;
            base[8].u1 = w;
            base[8].u2 = u;
            base[8].v2 = v;
            base[8].u3 = w;
            base[8].v3 = v;
            base[8].tpage = tex->tpage;
            base[8].clut = tex->clut;
            }
            work->field_AD34 = 0;
            work->field_A597[7] = 12;
            work->field_A597[9] = 12;
            work->field_A597[10] = 8;
            work->field_A597[11] = 10;
        }
        brf_800D5E54(work);
        brf_800CADD4(work, &base[7], 9);
        brf_800CF4E0(work, 1, 600, 0, 85, 400, 3, (short *)&brf_dword_800C38E8);
        brf_800CC5E4(work, &base[7], &base[9]);
        break;
    case 8:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E1DF0));
            work->field_A597[7] = 12;
            work->field_A597[9] = 12;
            work->field_A597[10] = 8;
            work->field_A597[11] = 10;
            for (i = 12; i < 20; i++)
            {
                work->field_A597[i] = 2;
            }
        }
        brf_800CADD4(work, &base[7], 9);
        brf_800CF4E0(work, 1, 600, 0, 85, 400, 3, (short *)&brf_dword_800C38E8);
        brf_800CC5E4(work, &base[7], &base[9]);
        break;
    case 9:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[7] = 12;
            work->field_A597[8] = 12;
            work->field_A597[9] = 12;
            work->field_A597[10] = 8;
            work->field_A597[11] = 10;
            for (i = 12; i < 20; i++)
            {
                work->field_A597[i] = 2;
            }
        }
        brf_800CD8B8(work, 16, 7, 8);
        brf_800CF4E0(work, 1, 600, 0, 85, 400, 3, (short *)&brf_dword_800C38E8);
        brf_800CC5E4(work, &base[7], &base[9]);
        break;
    case 10:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[8] = 12;
            work->field_A597[9] = 12;
            work->field_A597[10] = 8;
            work->field_A597[11] = 10;
            for (i = 12; i < 20; i++)
            {
                work->field_A597[i] = 2;
            }
        }
        brf_800CADD4(work, &base[8], 8);
        brf_800CF4E0(work, 1, 600, 0, 85, 400, 3, (short *)&brf_dword_800C38E8);
        brf_800CC5E4(work, &base[8], &base[9]);
        break;
    case 11:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[8] = 12;
            work->field_A597[9] = 12;
            work->field_A597[10] = 8;
            work->field_A597[11] = 10;
            for (i = 12; i < 20; i++)
            {
                work->field_A597[i] = 2;
            }
        }
        brf_800CADD4(work, &base[8], 8);
        brf_800D5DDC(work);
        brf_800CF4E0(work, 1, 600, 0, 85, 400, 3, (short *)&brf_dword_800C38E8);
        brf_800CC5E4(work, &base[8], &base[9]);
        break;
    case 12:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[8] = 12;
            work->field_A597[9] = 12;
        }
        brf_800CADD4(work, &base[8], 8);
        brf_800CF4E0(work, 1, 600, 0, 85, 400, 3, (short *)&brf_dword_800C38E8);
        brf_800CC5E4(work, &base[8], &base[9]);
        break;
    case 13:
        if (work->field_AD5C)
        {
            brf_800CC28C(work);
            setRGB0(&base[0], 128, 128, 128);
            setRGB0(&base[1], 128, 128, 128);
            setRGB0(&base[2], 128, 128, 128);
            work->field_A597[0] = 10;
            work->field_A597[1] = 8;
            work->field_A597[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 1);
        brf_800CCBD4(work, &base[0]);
        break;
    case 14:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD34 = 0;
            work->field_A597[0] = 10;
            work->field_A597[1] = 8;
            work->field_A597[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBDC8(work, &base[1]);
        brf_800CCBD4(work, &base[0]);
        break;
    case 15:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[0] = 10;
            work->field_A597[1] = 8;
            work->field_A597[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 2);
        brf_800CCBD4(work, &base[0]);
        break;
    case 16:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[0] = 10;
            work->field_A597[1] = 8;
            work->field_A597[2] = 8;
        }
        brf_800CBF48(work, &base[1]);
        brf_800CADD4(work, &base[2], 7);
        brf_800CCBD4(work, &base[0]);
        break;
    case -1:
    case 17:
        brf_800CF5A8(work);
        break;
    case 0:
        break;
    }
}

void brf_800D674C(Work *work)
{
    POLY_FT4 *base = work->field_28C;

    switch (work->field_AD20)
    {
    case 1:
        if (work->field_AD5C)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC190(work);
            work->field_ADA4 = 0;
            work->field_AD9C = 0;
            work->field_ADA0 = 0;
            work->field_AD78 = 0;
            work->field_AD7C = 30;
            work->field_AD80 = 240;
            work->field_AD84 = 0;
            work->field_AD88 = 30;
            work->field_AD8C = 240;
            work->field_AD90 = 0;
            work->field_AD94 = 30;
            work->field_AD98 = 240;
            brf_800CF4A0(work, 0, 30, 200, 240, 6, (int)&brf_dword_800C390C);
            work->field_A597[0] = 12;
            work->field_A597[1] = 12;
            work->field_A597[2] = 8;
            work->field_A597[3] = 8;
            work->field_A597[4] = 10;
            work->field_A597[5] = 10;
        }
        if (!work->field_ADA4)
        {
            brf_800CF430(work);
            brf_800CADD4(work, &work->field_28C[4], 4);
            brf_800CC5E4(work, base, &work->field_28C[1]);
        }
        else
        {
            brf_800CECE4(work);
        }
        break;
    case -1:
    case 2:
        brf_800CF5A8(work);
        break;
    case 0:
        break;
    }
}

void brf_800D68D0(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    int v = work->field_AD30;

    if (v < 0x11)
    {
        int c;
        v <<= 3;
        c = 0x80 - v;
        setRGB0(&base[0], c, c, c);
        setRGB0(&base[1], c, c, c);
        setRGB0(&base[2], c, c, c);
        setRGB0(&base[3], v, v, v);
    }
    work->field_AD30++;
}
const char brf_dword_800E2170[4] = "";

extern const char brf_dword_800E1D28[];
void brf_800CC5E4(Work *, POLY_FT4 *, POLY_FT4 *);
void brf_800CCBD4(Work *, POLY_FT4 *);

void brf_800D693C(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    int v = work->field_AD30;

    if (v < 17)
    {
        int c;
        v <<= 3;
        c = 128 - v;
        setRGB0(&base[3], c, c, c);
        setRGB0(&base[4], v, v, v);
        setRGB0(&base[5], v, v, v);
        setRGB0(&base[6], v, v, v);
    }
    work->field_AD30++;
}

void brf_800D69A8(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    DG_TEX *tex;

    switch (work->field_AD20)
    {
    case 1:
        if (work->field_AD5C)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC28C(work);
            work->field_A597[0] = 10;
            work->field_A597[1] = 8;
            work->field_A597[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 2);
        brf_800CCBD4(work, &base[0]);
        break;
    case 2:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[0] = 10;
            work->field_AD34 = 0;
            work->field_A597[1] = 8;
            work->field_A597[2] = 8;
        }
        brf_800CBD5C(work, &base[1]);
        brf_800CCBD4(work, &base[0]);
        break;
    case 3:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[0] = 10;
            work->field_A597[1] = 8;
            work->field_A597[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 1);
        brf_800CCBD4(work, &base[0]);
        break;
    case 5:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[3] = 10;
            work->field_A597[4] = 10;
            work->field_AD30 = 0;
            work->field_A597[5] = 8;
            work->field_A597[6] = 8;
        }
        brf_800D693C(work);
        brf_800CCBD4(work, &base[4]);
        break;
    case 7:
        if (work->field_AD5C)
        {
            brf_800CC388(work);
            work->field_A597[8] = 10;
            work->field_A597[9] = 10;
        }
        brf_800CC5E4(work, &base[7], &base[8]);
        break;
    case 8:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[7] = 10;
            work->field_A597[8] = 10;
            work->field_A597[9] = 10;
        }
        brf_800CD8B8(work, 16, 9, 7);
        brf_800CC5E4(work, &base[7], &base[8]);
        break;
    case 10:
        if (work->field_AD5C)
        {
            brf_800CC28C(work);
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1D28));
            {
                unsigned short u;
                int v, w, h;
                u = tex->off_x;
                v = tex->off_y;
                h = tex->h;
                w = u + tex->w;
                w++;
                base[1].v0 = v;
                base[1].v1 = v;
                v = v + h;
                v++;
                base[1].u0 = u;
                base[1].u1 = w;
                base[1].u2 = u;
                base[1].v2 = v;
                base[1].u3 = w;
                base[1].v3 = v;
                base[1].tpage = tex->tpage;
                base[1].clut = tex->clut;
            }
            setRGB0(&base[0], 128, 128, 128);
            setRGB0(&base[1], 128, 128, 128);
            setRGB0(&base[2], 128, 128, 128);
            work->field_A597[0] = 10;
            work->field_A597[1] = 8;
            work->field_A597[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 2);
        brf_800CCBD4(work, &base[0]);
        break;
    case 11:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[0] = 10;
            work->field_AD34 = 0;
            work->field_A597[1] = 8;
            work->field_A597[2] = 8;
        }
        brf_800CBD5C(work, &base[1]);
        brf_800CCBD4(work, &base[0]);
        break;
    case 12:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[0] = 10;
            work->field_A597[1] = 8;
            work->field_A597[2] = 8;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 1);
        brf_800CCBD4(work, &base[0]);
        break;
    case 4:
    case 13:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[0] = 10;
            work->field_AD30 = 0;
            work->field_A597[1] = 8;
            work->field_A597[2] = 8;
            work->field_A597[3] = 8;
        }
        brf_800D68D0(work);
        brf_800CCBD4(work, &base[0]);
        break;
    case 14:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[3] = 10;
            work->field_A597[4] = 10;
            work->field_AD30 = 0;
            work->field_A597[5] = 8;
            work->field_A597[6] = 8;
        }
        brf_800D693C(work);
        brf_800CCBD4(work, &base[4]);
        break;
    case 6:
    case 15:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[4] = 10;
            work->field_A597[5] = 8;
            work->field_A597[6] = 8;
        }
        brf_800CADD4(work, &base[6], 6);
        brf_800CCBD4(work, &base[4]);
        break;
    case 16:
        if (work->field_AD5C)
        {
            brf_800CC388(work);
            setRGB0(&base[9], 128, 128, 128);
            work->field_A597[8] = 10;
            work->field_A597[9] = 10;
        }
        brf_800CC5E4(work, &base[8], &base[9]);
        break;
    case 17:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[7] = 10;
            work->field_A597[8] = 10;
            work->field_A597[9] = 10;
        }
        brf_800CD8B8(work, 16, 9, 7);
        brf_800CC5E4(work, &base[8], &base[9]);
        break;
    case 9:
    case 18:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[7] = 10;
            work->field_A597[8] = 10;
        }
        brf_800CADD4(work, &base[7], 8);
        brf_800CC5E4(work, &base[7], &base[8]);
        break;
    case -1:
    case 19:
        brf_800CF5A8(work);
        break;
    }
}
const char brf_dword_800E21C8[12] = "a_back_u";
const char brf_dword_800E21D4[8] = "a_naomi";
const char brf_dword_800E21DC[8] = "\xa5\xca\xa5\xaa\xa5\xdf"; /* "ナオミ" (Naomi) */

extern const char brf_dword_800E21C8[];
extern const char brf_dword_800E21D4[];
extern const char brf_dword_800E21DC[];
extern int brf_dword_800C3954;
extern int brf_dword_800C3978;
void brf_800CC5E4(Work *, POLY_FT4 *, POLY_FT4 *);

void brf_800D6F98(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    int v = work->field_AD34;
    int x0, x1;

    if (v <= 200)
    {
        x1 = v * 3 - 650;
        x0 = v * 3 - 904;
    }
    else
    {
        x1 = -50;
        x0 = -304;
    }
    base[8].y0 = -150;
    base[8].y1 = -150;
    base[8].y2 = 105;
    base[8].y3 = 105;
    base[8].x0 = x0;
    base[8].x1 = x1;
    base[8].x2 = x0;
    base[8].x3 = x1;
    switch (work->field_AD34)
    {
    case 136: GM_SeSet2(224, 48, 177); break;
    case 168: GM_SeSet2(224, 63, 178); break;
    case 200: GM_SeSet2(235, 63, 177); break;
    }
    work->field_AD34++;
}

void brf_800D70A4(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    DG_TEX *tex;

    switch (work->field_AD20)
    {
    case 1:
        if (work->field_AD5C)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC388(work);
            brf_800CF4A0(work, 50, 90, 300, 450, 3, (int)&brf_dword_800C3954);
            work->field_A597[1] = 10;
            work->field_A597[2] = 10;
        }
        brf_800CADD4(work, &base[2], 9);
        brf_800CC5E4(work, &base[1], &base[2]);
        break;
    case 2:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[0] = 10;
            work->field_A597[1] = 10;
            work->field_A597[2] = 10;
        }
        brf_800CD8B8(work, 16, 2, 0);
        brf_800CC5E4(work, &base[1], &base[2]);
        break;
    case 3:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E21C8));
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E21C8));
            {
                unsigned short u;
                int v, w, h;
                u = tex->off_x;
                v = tex->off_y;
                h = tex->h;
                w = u + tex->w;
                w++;
                base[6].v0 = v;
                base[6].v1 = v;
                v = v + h;
                v++;
                base[6].u0 = u;
                base[6].u1 = w;
                base[6].u2 = u;
                base[6].v2 = v;
                base[6].u3 = w;
                base[6].v3 = v;
                base[6].tpage = tex->tpage;
                base[6].clut = tex->clut;
            }
            work->field_A597[0] = 10;
            work->field_A597[1] = 10;
        }
        brf_800CADD4(work, &base[0], 8);
        brf_800CC5E4(work, &base[0], &base[1]);
        break;
    case 4:
        if (work->field_AD5C)
        {
            brf_800CC190(work);
            brf_800CF4A0(work, 40, 90, 300, 750, 5, (int)&brf_dword_800C3978);
            work->field_AD34 = 0;
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E21D4));
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E21D4));
            {
                unsigned short u;
                int v, w, h;
                u = tex->off_x;
                v = tex->off_y;
                h = tex->h;
                w = u + tex->w;
                w++;
                base[8].v0 = v;
                base[8].v1 = v;
                v = v + h;
                v++;
                base[8].u0 = u;
                base[8].u1 = w;
                base[8].u2 = u;
                base[8].v2 = v;
                base[8].u3 = w;
                base[8].v3 = v;
                base[8].tpage = tex->tpage;
                base[8].clut = tex->clut;
            }
            base[8].r0 = 128;
            base[8].g0 = 192;
            base[8].b0 = 192;
            work->field_A597[3] = 10;
            work->field_A597[4] = 10;
            work->field_A597[6] = 12;
            work->field_A597[7] = 12;
            work->field_A597[8] = 8;
        }
        brf_800CADD4(work, &base[3], 4);
        brf_800CC5E4(work, &base[6], &base[7]);
        brf_800D6F98(work);
        break;
    case 5:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[3] = 10;
            work->field_A597[4] = 10;
            work->field_A597[5] = 10;
            work->field_A597[6] = 12;
            work->field_A597[7] = 12;
            work->field_AD30 = 0;
            work->field_A597[8] = 8;
        }
        brf_800CD8B8(work, 16, 3, 5);
        brf_800CC5E4(work, &base[6], &base[7]);
        break;
    case 6:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[4] = 10;
            work->field_A597[5] = 10;
            work->field_A597[6] = 12;
            work->field_A597[7] = 12;
            work->field_A597[8] = 8;
        }
        brf_800CADD4(work, &base[5], 3);
        brf_800CC5E4(work, &base[6], &base[7]);
        brf_800CDDD4(work, GV_StrCode(brf_dword_800E21DC), 8);
        break;
    case 7:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[3] = 10;
            work->field_A597[4] = 10;
            work->field_A597[5] = 10;
            work->field_A597[6] = 12;
            work->field_A597[7] = 12;
            work->field_AD30 = 0;
            work->field_A597[8] = 8;
        }
        brf_800CD8B8(work, 16, 5, 3);
        brf_800CC5E4(work, &base[6], &base[7]);
        break;
    case 8:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[3] = 10;
            work->field_A597[4] = 10;
            work->field_A597[6] = 12;
            work->field_A597[7] = 12;
            work->field_A597[8] = 8;
        }
        brf_800CADD4(work, &base[3], 4);
        brf_800CC5E4(work, &base[6], &base[7]);
        break;
    case -1:
    case 9:
        brf_800CF5A8(work);
        break;
    }
}
const char brf_dword_800E2210[4] = "";

extern int brf_dword_800C39B4;
void brf_800CC5E4(Work *, POLY_FT4 *, POLY_FT4 *);

void brf_800D75F0(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    int first_tick, tick, delta, top, right, bottom, i, left, color;

    /* Each stage observes the counter again after earlier sound calls. */
    first_tick = work->field_AD30;
    if (first_tick == 710)
    {
        work->field_A597[3] = 9;
        work->field_A597[4] = 10;
        GM_SeSet2(0, 63, 187);
    }
    else if (first_tick < 744)
    {
        int kx0, ky0, kx1, ky1;
        delta = first_tick - 710;
        kx0 = -72;
        left = kx0 * delta / 33 + (-40);
        ky0 = -19;
        top = ky0 * delta / 33 + (-80);
        kx1 = 22;
        right = kx1 * delta / 33 + (-40);
        ky1 = 150;
        bottom = ky1 * delta / 33 + (-80);
        base[3].x0 = left;
        base[3].y0 = top;
        base[3].x1 = right;
        base[3].y1 = top;
        base[3].x2 = left;
        base[3].y2 = bottom;
        base[3].x3 = right;
        base[3].y3 = bottom;
        base[4].x0 = left;
        base[4].y0 = top;
        base[4].x1 = right;
        base[4].y1 = top;
        base[4].x2 = left;
        base[4].y2 = bottom;
        base[4].x3 = right;
        base[4].y3 = bottom;
    }
    else if (first_tick < 756)
    {
        work->field_A597[first_tick - 731] = 8;
        if (work->field_A9B6[first_tick - 731]) GM_SeSet2(0, 48, 182);
    }
    else if (first_tick < 793)
    {
    }
    else if (first_tick < 826)
    {
        color = (first_tick - 793) << 2;
        color = 128 - color;
        setRGB0(&base[3], color, color, color);
        setRGB0(&base[4], color, color, color);
        for (i = 0; i < 12; i++) setRGB0(&base[i + 13], color, color, color);
    }
    tick = work->field_AD30;
    if (tick == 830)
    {
        work->field_A597[5] = 9;
        work->field_A597[6] = 10;
        for (i = 0; i < 12; i++) work->field_A597[i + 13] = 0;
        GM_SeSet2(0, 63, 187);
    }
    else if (tick < 864)
    {
        int kx0, ky0, kx1, ky1;
        delta = tick - 830;
        kx0 = -106;
        left = kx0 * delta / 33 + (70);
        ky0 = -49;
        top = ky0 * delta / 33 + (-50);
        kx1 = -12;
        right = kx1 * delta / 33 + (70);
        ky1 = 120;
        bottom = ky1 * delta / 33 + (-50);
        base[5].x0 = left;
        base[5].y0 = top;
        base[5].x1 = right;
        base[5].y1 = top;
        base[5].x2 = left;
        base[5].y2 = bottom;
        base[5].x3 = right;
        base[5].y3 = bottom;
        base[6].x0 = left;
        base[6].y0 = top;
        base[6].x1 = right;
        base[6].y1 = top;
        base[6].x2 = left;
        base[6].y2 = bottom;
        base[6].x3 = right;
        base[6].y3 = bottom;
    }
    else if (tick < 875)
    {
        work->field_A597[tick - 839] = 8;
        if (work->field_A9B6[tick - 839]) GM_SeSet2(0, 48, 182);
    }
    else if (tick < 913)
    {
    }
    else if (tick < 946)
    {
        color = (tick - 913) << 2;
        color = 128 - color;
        setRGB0(&base[5], color, color, color);
        setRGB0(&base[6], color, color, color);
        for (i = 0; i < 11; i++) setRGB0(&base[i + 25], color, color, color);
    }
    tick = work->field_AD30;
    if (tick == 950)
    {
        work->field_A597[7] = 9;
        work->field_A597[8] = 10;
        for (i = 0; i < 11; i++) work->field_A597[i + 25] = 0;
        GM_SeSet2(0, 63, 187);
    }
    else if (tick < 984)
    {
        int kx0, ky0, kx1, ky1;
        delta = tick - 950;
        kx0 = -64;
        left = kx0 * delta / 33 + (90);
        ky0 = -49;
        top = ky0 * delta / 33 + (-50);
        kx1 = 30;
        right = kx1 * delta / 33 + (90);
        ky1 = 120;
        bottom = ky1 * delta / 33 + (-50);
        base[7].x0 = left;
        base[7].y0 = top;
        base[7].x1 = right;
        base[7].y1 = top;
        base[7].x2 = left;
        base[7].y2 = bottom;
        base[7].x3 = right;
        base[7].y3 = bottom;
        base[8].x0 = left;
        base[8].y0 = top;
        base[8].x1 = right;
        base[8].y1 = top;
        base[8].x2 = left;
        base[8].y2 = bottom;
        base[8].x3 = right;
        base[8].y3 = bottom;
    }
    else if (tick < 996)
    {
        work->field_A597[tick - 948] = 8;
        if (work->field_A9B6[tick - 948]) GM_SeSet2(0, 48, 182);
    }
    else if (tick < 1033)
    {
    }
    else if (tick < 1066)
    {
        color = (tick - 1033) << 2;
        color = 128 - color;
        setRGB0(&base[7], color, color, color);
        setRGB0(&base[8], color, color, color);
        for (i = 0; i < 12; i++) setRGB0(&base[i + 36], color, color, color);
    }
    tick = work->field_AD30;
    if (tick == 1070)
    {
        work->field_A597[9] = 9;
        work->field_A597[10] = 10;
        for (i = 0; i < 12; i++) work->field_A597[i + 36] = 0;
        GM_SeSet2(0, 63, 187);
    }
    else if (tick < 1104)
    {
        int kx0, ky0, kx1, ky1;
        delta = tick - 1070;
        kx0 = -40;
        left = kx0 * delta / 33 + (20);
        ky0 = -9;
        top = ky0 * delta / 33 + (-90);
        kx1 = 54;
        right = kx1 * delta / 33 + (20);
        ky1 = 160;
        bottom = ky1 * delta / 33 + (-90);
        base[9].x0 = left;
        base[9].y0 = top;
        base[9].x1 = right;
        base[9].y1 = top;
        base[9].x2 = left;
        base[9].y2 = bottom;
        base[9].x3 = right;
        base[9].y3 = bottom;
        base[10].x0 = left;
        base[10].y0 = top;
        base[10].x1 = right;
        base[10].y1 = top;
        base[10].x2 = left;
        base[10].y2 = bottom;
        base[10].x3 = right;
        base[10].y3 = bottom;
    }
    else if (tick < 1116)
    {
        work->field_A597[tick - 1056] = 8;
        if (work->field_A9B6[tick - 1056]) GM_SeSet2(0, 48, 182);
    }
    else if (tick < 1153)
    {
    }
    else if (tick < 1186)
    {
        color = (tick - 1153) << 2;
        color = 128 - color;
        setRGB0(&base[9], color, color, color);
        setRGB0(&base[10], color, color, color);
        for (i = 0; i < 12; i++) setRGB0(&base[i + 48], color, color, color);
    }
    tick = work->field_AD30;
    if (tick == 1190)
    {
        work->field_A597[11] = 9;
        work->field_A597[12] = 10;
        for (i = 0; i < 12; i++) work->field_A597[i + 48] = 0;
        GM_SeSet2(0, 63, 187);
    }
    else if (tick < 1224)
    {
        int kx0, ky0, kx1, ky1;
        delta = tick - 1190;
        kx0 = -22;
        left = kx0 * delta / 33 + (-90);
        ky0 = -49;
        top = ky0 * delta / 33 + (-50);
        kx1 = 72;
        right = kx1 * delta / 33 + (-90);
        ky1 = 120;
        bottom = ky1 * delta / 33 + (-50);
        base[11].x0 = left;
        base[11].y0 = top;
        base[11].x1 = right;
        base[11].y1 = top;
        base[11].x2 = left;
        base[11].y2 = bottom;
        base[11].x3 = right;
        base[11].y3 = bottom;
        base[12].x0 = left;
        base[12].y0 = top;
        base[12].x1 = right;
        base[12].y1 = top;
        base[12].x2 = left;
        base[12].y2 = bottom;
        base[12].x3 = right;
        base[12].y3 = bottom;
    }
    else if (tick < 1238)
    {
        work->field_A597[tick - 1164] = 8;
        if (work->field_A9B6[tick - 1164]) GM_SeSet2(0, 48, 182);
    }
    else if (tick < 1343)
    {
    }
    else if (tick < 1376)
    {
        color = (tick - 1343) << 2;
        color = 128 - color;
        setRGB0(&base[11], color, color, color);
        setRGB0(&base[12], color, color, color);
        for (i = 0; i < 14; i++) setRGB0(&base[i + 60], color, color, color);
    }
    else
    {
        for (i = 0; i < 14; i++) work->field_A597[i + 60] = 0;
    }
    work->field_AD30++;
}

void brf_800D8060(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    switch (work->field_AD20)
    {
    case 1:
        if (work->field_AD5C)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC28C(work);
            brf_800CF4A0(work, 0, 0, 250, 400, 2, (int)&brf_dword_800C39B4);
            work->field_A597[0] = 10;
            work->field_A597[1] = 10;
        }
        brf_800CADD4(work, &base[1], 5);
        brf_800CBB68(work, &base[0], 0);
        brf_800CC5E4(work, &base[0], &base[1]);
        break;
    case 2:
        if (work->field_AD5C)
        {
            brf_800CC480(work);
            work->field_AD30 = 575;
            work->field_AD38 = 0;
            work->field_A597[2] = 12;
        }
        brf_800D75F0(work);
        break;
    case 3:
        if (work->field_AD5C)
        {
            brf_800CC28C(work);
            work->field_A597[0] = 10;
            work->field_A597[1] = 10;
        }
        brf_800CADD4(work, &base[1], 5);
        brf_800CBB68(work, &base[0], 0);
        brf_800CC5E4(work, &base[0], &base[1]);
        break;
    case 4:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[0] = 10;
            work->field_A597[1] = 10;
        }
        brf_800CADD4(work, &base[1], 5);
        brf_800CBE34(work, &base[0]);
        brf_800CC5E4(work, &base[0], &base[1]);
        break;
    case -1:
    case 5:
        brf_800CF5A8(work);
        break;
    }
}
void brf_800D8274(Work *work)
{
    int v = work->field_AD3C;
    POLY_FT4 *base = work->field_28C;

    if (v < 0x258)
    {
        if ((v & 3) == 0)
        {
            base[4].x0--;
            base[4].x1--;
            base[4].x2--;
            base[4].x3--;
        }
        if (work->field_AD3C % 3 == 0)
        {
            base[5].x0--;
            base[5].x1--;
            base[5].x2--;
            base[5].x3--;
        }
    }
    else if (v == 0x258)
    {
        work->field_ADB8 = 0;
        work->field_ADBC = 1;
    }
    else if (v < 0x320)
    {
    }
    else if (v < 0x578)
    {
        if ((v & 3) == 0)
        {
            base[4].x0++;
            base[4].x1++;
            base[4].x2++;
            base[4].x3++;
        }
        if (work->field_AD3C % 3 == 0)
        {
            base[5].x0++;
            base[5].x1++;
            base[5].x2++;
            base[5].x3++;
        }
    }
    else if (v == 0x578)
    {
        work->field_ADB8 = 0;
        work->field_ADBC = 1;
    }
    else if (v == 0x640)
    {
        work->field_AD3C = 0;
    }

    work->field_AD3C++;
}
void brf_800D8420(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    int v = work->field_AD38;

    if (v < 0x21)
    {
        int c = v << 2;
        setRGB0(&base[8], c, c, c);
        setRGB0(&base[9], c, c, c);
        setRGB0(&base[10], c, c, c);
        setRGB0(&base[11], c, c, c);
        setRGB0(&base[12], c, c, c);
        setRGB0(&base[13], c, c, c);
    }
    work->field_AD38++;
}
void brf_800D849C(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    int v = work->field_AD38;

    if (v < 0x21)
    {
        int c = 0x80 - (v << 2);
        int i;
        for (i = 8; i < 14; i++)
        {
            setRGB0(&base[i], c, c, c);
        }
        for (i = 16; i < 28; i++)
        {
            setRGB0(&base[i], c, c, c);
            work->field_A597[i] = 2;
        }
    }
    work->field_AD38++;
}
void brf_800D853C(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    int v = work->field_AD30;

    if (v < 0x11)
    {
        int c;
        v <<= 3;
        c = 0x80 - v;
        setRGB0(&base[0], c, c, c);
        setRGB0(&base[1], c, c, c);
        setRGB0(&base[2], c, c, c);
        setRGB0(&base[3], v, v, v);
    }
    work->field_AD30++;
}
void brf_800D85A8(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    int v = work->field_AD30;

    if (v < 0x11)
    {
        int v8 = v << 3;
        int c = 0x80 - v8;
        setRGB0(&base[0], v8, v8, v8);
        setRGB0(&base[1], v8, v8, v8);
        setRGB0(&base[2], v8, v8, v8);
        setRGB0(&base[3], c, c, c);
    }
    work->field_AD30++;
}
void brf_800D8614(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    int v = work->field_AD30;

    if (v < 0xD)
    {
        int q = (v << 7) / 12;
        int c = 0x80 - q;
        setRGB0(&base[14], c, c, c);
        setRGB0(&base[15], c, c, c);
        setRGB0(&base[7], q, q, q);
    }
    work->field_AD30++;
}
void brf_800D8690(Work *work)
{
    int n = work->field_AD38;
    int i;

    for (i = 0; i < n; i++)
    {
        work->field_A597[i + 0x10] = 2;
        if (work->field_A9B6[i + 0x10] != 0)
        {
            GM_SeSet2(0, 0x30, 0xB6);
        }
    }
}
void brf_800D872C(Work *work, int a1, int a2, int a3)
{
    int diff = work->field_AD38 - a1;
    int i;

    for (i = 0; i < 0x29C; i++)
    {
        work->field_A597[i + 0x10] = 0;
    }

    for (i = 0; i < 0xC; i++)
    {
        work->field_A597[i + 0x10] = 2;
    }

    for (i = a2; i < a3; i++)
    {
        work->field_A597[i] = 2;
    }

    for (i = 0; i < diff; i++)
    {
        work->field_A597[i + a3] = 2;
        if (work->field_A9B6[i + a3] != 0)
        {
            GM_SeSet2(0, 0x30, 0xB6);
        }
    }
}
void brf_800D8858(Work *work, int a1, int a2)
{
    int i;

    for (i = 0; i < 0x29C; i++)
    {
        work->field_A597[i + 0x10] = 0;
    }

    for (i = 0; i < 0xC; i++)
    {
        work->field_A597[i + 0x10] = 2;
    }

    for (i = a1; i < a2; i++)
    {
        work->field_A597[i] = 2;
        brf_800CD870(work, i);
    }
}
void brf_800D892C(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    int i;

    for (i = 0; i < 0x29C; i++)
    {
        work->field_A597[i + 0x10] = 0;
    }

    for (i = 0; i < 0xC; i++)
    {
        work->field_A597[i + 0x10] = 2;
    }

    if (work->field_AD38 < 0x385)
    {
        for (i = 0x250; i < 0x2AC; i++)
        {
            work->field_A597[i] = 2;
        }
    }
    else if (work->field_AD38 < 0x3A5)
    {
        int c = 0x80 - ((work->field_AD38 - 0x384) << 2);

        for (i = 0x250; i < 0x2AC; i++)
        {
            setRGB0(&base[i], c, c, c);
            work->field_A597[i] = 2;
        }
    }
}
const char brf_dword_800E2230[12] = "c_photo_4";
const char brf_dword_800E223C[12] = "c_photo_5";
const char brf_dword_800E2248[12] = "c_photo_6";
const char brf_dword_800E2254[16] = "b_face_wo";

extern const char brf_dword_800E2230[], brf_dword_800E223C[], brf_dword_800E2248[], brf_dword_800E2254[];
extern int brf_dword_800C39CC;

void brf_800D8A24(Work *work)
{
    int frame = work->field_AD38;
    int i;

    if (frame < 13)
    {
        brf_800D8690(work);
    }
    else if (frame < 16)
    {
        for (i = 0; i < 12; i++)
        {
            work->field_A597[i + 16] = 2;
        }
    }
    else if (frame < 39)
    {
        brf_800D872C(work, 15, 28, 28);
    }
    else if (frame == 41)
    {
        brf_800D8858(work, 28, 51);
    }
    else if (frame < 55)
    {
        brf_800D872C(work, 41, 28, 51);
    }
    else if (frame == 57)
    {
        brf_800D8858(work, 28, 64);
    }
    else if (frame < 67)
    {
        brf_800D872C(work, 57, 28, 64);
    }
    else if (frame == 69)
    {
        brf_800D8858(work, 28, 73);
    }
    else if (frame < 78)
    {
        brf_800D872C(work, 69, 28, 73);
    }
    else if (frame == 80)
    {
        brf_800D8858(work, 28, 81);
    }
    else if (frame < 106)
    {
        brf_800D872C(work, 80, 28, 81);
    }
    else if (frame == 108)
    {
        brf_800D8858(work, 28, 106);
    }
    else if (frame < 123)
    {
        brf_800D872C(work, 108, 28, 106);
    }
    else if (frame == 125)
    {
        brf_800D8858(work, 51, 120);
    }
    else if (frame == 128)
    {
        brf_800D8858(work, 64, 120);
    }
    else if (frame < 136)
    {
        brf_800D872C(work, 128, 64, 120);
    }
    else if (frame == 138)
    {
        brf_800D8858(work, 73, 127);
    }
    else if (frame < 160)
    {
        brf_800D872C(work, 138, 73, 127);
    }
    else if (frame == 162)
    {
        brf_800D8858(work, 81, 148);
    }
    else if (frame < 185)
    {
        brf_800D872C(work, 162, 81, 148);
    }
    else if (frame == 187)
    {
        brf_800D8858(work, 106, 170);
    }
    else if (frame < 205)
    {
        brf_800D872C(work, 187, 106, 170);
    }
    else if (frame == 207)
    {
        brf_800D8858(work, 120, 187);
    }
    else if (frame < 227)
    {
        brf_800D872C(work, 207, 120, 187);
    }
    else if (frame == 229)
    {
        brf_800D8858(work, 120, 206);
    }
    else if (frame < 251)
    {
        brf_800D872C(work, 229, 120, 206);
    }
    else if (frame == 253)
    {
        brf_800D8858(work, 127, 227);
    }
    else if (frame < 280)
    {
        brf_800D872C(work, 253, 127, 227);
    }
    else if (frame == 282)
    {
        brf_800D8858(work, 148, 253);
    }
    else if (frame < 309)
    {
        brf_800D872C(work, 282, 148, 253);
    }
    else if (frame == 311)
    {
        brf_800D8858(work, 170, 279);
    }
    else if (frame < 337)
    {
        brf_800D872C(work, 311, 170, 279);
    }
    else if (frame == 339)
    {
        brf_800D8858(work, 187, 304);
    }
    else if (frame < 359)
    {
        brf_800D872C(work, 339, 187, 304);
    }
    else if (frame == 361)
    {
        brf_800D8858(work, 206, 323);
    }
    else if (frame < 386)
    {
        brf_800D872C(work, 361, 206, 323);
    }
    else if (frame == 388)
    {
        brf_800D8858(work, 227, 347);
    }
    else if (frame < 414)
    {
        brf_800D872C(work, 388, 227, 347);
    }
    else if (frame == 416)
    {
        brf_800D8858(work, 253, 372);
    }
    else if (frame < 444)
    {
        brf_800D872C(work, 416, 253, 372);
    }
    else if (frame == 446)
    {
        brf_800D8858(work, 279, 399);
    }
    else if (frame < 462)
    {
        brf_800D872C(work, 446, 279, 399);
    }
    else if (frame == 464)
    {
        brf_800D8858(work, 304, 414);
    }
    else if (frame < 488)
    {
        brf_800D872C(work, 464, 304, 414);
    }
    else if (frame == 490)
    {
        brf_800D8858(work, 323, 437);
    }
    else if (frame < 511)
    {
        brf_800D872C(work, 490, 323, 437);
    }
    else if (frame == 513)
    {
        brf_800D8858(work, 347, 457);
    }
    else if (frame < 534)
    {
        brf_800D872C(work, 513, 347, 457);
    }
    else if (frame == 536)
    {
        brf_800D8858(work, 372, 477);
    }
    else if (frame < 551)
    {
        brf_800D872C(work, 536, 372, 477);
    }
    else if (frame == 553)
    {
        brf_800D8858(work, 399, 491);
    }
    else if (frame < 579)
    {
        brf_800D872C(work, 553, 399, 491);
    }
    else if (frame == 581)
    {
        brf_800D8858(work, 414, 516);
    }
    else if (frame < 602)
    {
        brf_800D872C(work, 581, 414, 516);
    }
    else if (frame == 604)
    {
        brf_800D8858(work, 437, 536);
    }
    else if (frame < 628)
    {
        brf_800D872C(work, 604, 437, 536);
    }
    else if (frame == 630)
    {
        brf_800D8858(work, 457, 559);
    }
    else if (frame < 647)
    {
        brf_800D872C(work, 630, 457, 559);
    }
    else if (frame == 649)
    {
        brf_800D8858(work, 477, 575);
    }
    else if (frame == 652)
    {
        brf_800D8858(work, 491, 575);
    }
    else if (frame < 670)
    {
        brf_800D872C(work, 652, 491, 575);
    }
    else if (frame == 672)
    {
        brf_800D8858(work, 516, 592);
    }
    else if (frame < 694)
    {
        brf_800D872C(work, 672, 516, 592);
    }
    else if (frame == 696)
    {
        brf_800D8858(work, 536, 613);
    }
    else if (frame < 722)
    {
        brf_800D872C(work, 696, 536, 613);
    }
    else if (frame == 724)
    {
        brf_800D8858(work, 559, 638);
    }
    else if (frame < 744)
    {
        brf_800D872C(work, 724, 559, 638);
    }
    else if (frame == 746)
    {
        brf_800D8858(work, 575, 657);
    }
    else if (frame < 765)
    {
        brf_800D872C(work, 746, 575, 657);
    }
    else if (frame == 767)
    {
        brf_800D8858(work, 575, 675);
    }
    else if (frame < 777)
    {
        brf_800D872C(work, 767, 575, 675);
    }
    else if (frame == 779)
    {
        brf_800D8858(work, 592, 684);
    }
    else
    {
        brf_800D892C(work);
    }
    work->field_AD38++;
}

void brf_800D93F4(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    DG_TEX *tex;

    switch (work->field_AD20)
    {
    case 1:
        if (work->field_AD5C)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC28C(work);
            work->field_A597[0] = 12;
            work->field_A597[1] = 10;
            work->field_A597[2] = 10;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 2);
        brf_800CCBD4(work, &base[0]);
        break;
    case 2:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1E2C));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[1].v0 = v;
            base[1].v1 = v;
            v = v + h;
            v++;
            base[1].u0 = u;
            base[1].u1 = w;
            base[1].u2 = u;
            base[1].v2 = v;
            base[1].u3 = w;
            base[1].v3 = v;
            base[1].tpage = tex->tpage;
            base[1].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 10;
            work->field_A597[2] = 10;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 2);
        brf_800CCBD4(work, &base[0]);
        break;
    case 3:
        if (work->field_AD5C)
        {
            brf_800CC190(work);
            brf_800CF4A0(work, 90, 90, 450, 1100, 2, (int)&brf_dword_800C39CC);
            work->field_AD3C = 0;
            work->field_AD38 = 0;
            work->field_A597[4] = 12;
            work->field_A597[5] = 10;
            work->field_A597[8] = 9;
            work->field_A597[9] = 9;
            work->field_A597[10] = 8;
            work->field_A597[11] = 8;
            work->field_A597[12] = 9;
            work->field_A597[13] = 9;
            GM_SeSet2(0, 63, 188);
        }
        brf_800CADD4(work, &base[5], 4);
        brf_800D8274(work);
        brf_800D8420(work);
        brf_800CCBD4(work, &base[4]);
        break;
    case 4:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD38 = 0;
            work->field_A597[4] = 12;
            work->field_A597[5] = 10;
            work->field_A597[8] = 9;
            work->field_A597[9] = 9;
            work->field_A597[10] = 8;
            work->field_A597[11] = 8;
            work->field_A597[12] = 9;
            work->field_A597[13] = 9;
        }
        brf_800CADD4(work, &base[5], 4);
        brf_800D8274(work);
        brf_800D8A24(work);
        brf_800CCBD4(work, &base[4]);
        break;
    case 5:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD38 = 0;
            work->field_A597[4] = 12;
            work->field_A597[5] = 10;
            work->field_A597[8] = 9;
            work->field_A597[9] = 9;
            work->field_A597[10] = 8;
            work->field_A597[11] = 8;
            work->field_A597[12] = 9;
            work->field_A597[13] = 9;
        }
        brf_800CADD4(work, &base[5], 4);
        brf_800D8274(work);
        brf_800D849C(work);
        brf_800CCBD4(work, &base[4]);
        break;
    case 6:
        if (work->field_AD5C)
        {
            brf_800CC388(work);
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E2104));
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E1DF0));
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1DF0));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[14].v0 = v;
            base[14].v1 = v;
            v = v + h;
            v++;
            base[14].u0 = u;
            base[14].u1 = w;
            base[14].u2 = u;
            base[14].v2 = v;
            base[14].u3 = w;
            base[14].v3 = v;
            base[14].tpage = tex->tpage;
            base[14].clut = tex->clut;
            }
            work->field_A597[14] = 10;
            work->field_A597[15] = 10;
        }
        brf_800CADD4(work, &base[14], 8);
        brf_800CC5E4(work, &base[14], &base[15]);
        break;
    case 7:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[7] = 10;
            work->field_A597[14] = 10;
            work->field_A597[15] = 10;
        }
        brf_800D8614(work);
        brf_800CCBD4(work, &base[7]);
        break;
    case 8:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[6] = 10;
            work->field_A597[7] = 10;
        }
        brf_800CD8B8(work, 10, 7, 6);
        brf_800CCBD4(work, &base[6]);
        break;
    case 9:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E2230));
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E2230));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[7].v0 = v;
            base[7].v1 = v;
            v = v + h;
            v++;
            base[7].u0 = u;
            base[7].u1 = w;
            base[7].u2 = u;
            base[7].v2 = v;
            base[7].u3 = w;
            base[7].v3 = v;
            base[7].tpage = tex->tpage;
            base[7].clut = tex->clut;
            }
            GM_SeSet2(0, 48, 179);
            work->field_A597[6] = 10;
            work->field_A597[7] = 10;
        }
        brf_800CD8B8(work, 16, 6, 7);
        brf_800CCBD4(work, &base[6]);
        break;
    case 10:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E223C));
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E223C));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[6].v0 = v;
            base[6].v1 = v;
            v = v + h;
            v++;
            base[6].u0 = u;
            base[6].u1 = w;
            base[6].u2 = u;
            base[6].v2 = v;
            base[6].u3 = w;
            base[6].v3 = v;
            base[6].tpage = tex->tpage;
            base[6].clut = tex->clut;
            }
            work->field_A597[6] = 10;
            work->field_A597[7] = 10;
        }
        brf_800CD8B8(work, 10, 7, 6);
        brf_800CCBD4(work, &base[6]);
        break;
    case 11:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E2248));
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E2248));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[7].v0 = v;
            base[7].v1 = v;
            v = v + h;
            v++;
            base[7].u0 = u;
            base[7].u1 = w;
            base[7].u2 = u;
            base[7].v2 = v;
            base[7].u3 = w;
            base[7].v3 = v;
            base[7].tpage = tex->tpage;
            base[7].clut = tex->clut;
            }
            work->field_A597[6] = 10;
            work->field_A597[7] = 10;
        }
        brf_800CD8B8(work, 12, 6, 7);
        brf_800CCBD4(work, &base[6]);
        break;
    case 12:
        if (work->field_AD5C)
        {
            brf_800CC28C(work);
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1D4C));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[1].v0 = v;
            base[1].v1 = v;
            v = v + h;
            v++;
            base[1].u0 = u;
            base[1].u1 = w;
            base[1].u2 = u;
            base[1].v2 = v;
            base[1].u3 = w;
            base[1].v3 = v;
            base[1].tpage = tex->tpage;
            base[1].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 10;
            work->field_A597[2] = 10;
        }
        brf_800CCBD4(work, &base[0]);
        break;
    case 13:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E2254));
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E2254));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[3].v0 = v;
            base[3].v1 = v;
            v = v + h;
            v++;
            base[3].u0 = u;
            base[3].u1 = w;
            base[3].u2 = u;
            base[3].v2 = v;
            base[3].u3 = w;
            base[3].v3 = v;
            base[3].tpage = tex->tpage;
            base[3].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 10;
            work->field_A597[2] = 10;
            work->field_A597[3] = 9;
        }
        brf_800D853C(work);
        brf_800CCBD4(work, &base[0]);
        break;
    case 14:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[3] = 9;
        }
        brf_800CCBD4(work, &base[3]);
        break;
    case 15:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1D4C));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[1].v0 = v;
            base[1].v1 = v;
            v = v + h;
            v++;
            base[1].u0 = u;
            base[1].u1 = w;
            base[1].u2 = u;
            base[1].v2 = v;
            base[1].u3 = w;
            base[1].v3 = v;
            base[1].tpage = tex->tpage;
            base[1].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 10;
            work->field_A597[2] = 10;
            work->field_A597[3] = 9;
        }
        brf_800D85A8(work);
        brf_800CCBD4(work, &base[0]);
        break;
    case 16:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[0] = 12;
            work->field_A597[1] = 10;
            work->field_A597[2] = 10;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CCBD4(work, &base[0]);
        break;
    case 17:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1E2C));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[1].v0 = v;
            base[1].v1 = v;
            v = v + h;
            v++;
            base[1].u0 = u;
            base[1].u1 = w;
            base[1].u2 = u;
            base[1].v2 = v;
            base[1].u3 = w;
            base[1].v3 = v;
            base[1].tpage = tex->tpage;
            base[1].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 10;
            work->field_A597[2] = 10;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CCBD4(work, &base[0]);
        break;
    case 18:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD34 = 0;
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1D28));
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[1].v0 = v;
            base[1].v1 = v;
            v = v + h;
            v++;
            base[1].u0 = u;
            base[1].u1 = w;
            base[1].u2 = u;
            base[1].v2 = v;
            base[1].u3 = w;
            base[1].v3 = v;
            base[1].tpage = tex->tpage;
            base[1].clut = tex->clut;
            }
            work->field_A597[0] = 12;
            work->field_A597[1] = 10;
            work->field_A597[2] = 10;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBD5C(work, &base[1]);
        brf_800CCBD4(work, &base[0]);
        break;
    case 19:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[0] = 12;
            work->field_A597[1] = 10;
            work->field_A597[2] = 10;
        }
        brf_800CADD4(work, &base[2], 7);
        brf_800CBB68(work, &base[1], 1);
        brf_800CCBD4(work, &base[0]);
        break;
    case -1:
    case 20:
        brf_800CF5A8(work);
        break;
    case 0:
        break;
    }
}

int brf_800DA04C(Work *work, int a1, int a2, int a3, int a4)
{
    POLY_FT4    *base;
    int          bright;
    int          dark;

    base = work->field_28C;

    switch (work->field_AD24)
    {
    case 0:
        bright = work->field_AD2C * 4;
        dark = 0x80 - bright;
        setRGB0(&base[a2], dark, dark, dark);
        setRGB0(&base[a4], dark, dark, dark);
        setRGB0(&base[a1], bright, bright, bright);
        setRGB0(&base[a3], bright, bright, bright);
        if (work->field_AD2C == 0x20)
        {
            work->field_AD24 = 1;
            work->field_AD2C = 0;
        }
        break;
    case 1:
        if (work->field_AD2C & 1)
        {
            setRGB0(&base[a2], 0, 0, 0);
            setRGB0(&base[a4], 0, 0, 0);
            setRGB0(&base[a1], 0x80, 0x80, 0x80);
            setRGB0(&base[a3], 0x80, 0x80, 0x80);
        }
        else
        {
            setRGB0(&base[a2], 0, 0, 0);
            setRGB0(&base[a4], 0, 0, 0);
            setRGB0(&base[a1], 0x78, 0x78, 0x78);
            setRGB0(&base[a3], 0x78, 0x78, 0x78);
        }
        if (work->field_AD2C == 0x30)
        {
            work->field_AD24 = 2;
            work->field_AD2C = 0;
        }
        break;
    case 2:
        bright = work->field_AD2C * 4;
        dark = 0x80 - bright;
        setRGB0(&base[a2], bright, bright, bright);
        setRGB0(&base[a4], bright, bright, bright);
        setRGB0(&base[a1], dark, dark, dark);
        setRGB0(&base[a3], dark, dark, dark);
        if (work->field_AD2C == 0x20)
        {
            work->field_AD24 = 3;
            work->field_AD2C = 0;
        }
        break;
    case 3:
        if (work->field_AD2C & 1)
        {
            setRGB0(&base[a2], 0x80, 0x80, 0x80);
            setRGB0(&base[a4], 0x80, 0x80, 0x80);
        }
        else
        {
            setRGB0(&base[a2], 0x78, 0x78, 0x78);
            setRGB0(&base[a4], 0x78, 0x78, 0x78);
        }
        setRGB0(&base[a1], 0, 0, 0);
        setRGB0(&base[a3], 0, 0, 0);
        if (work->field_AD2C == 0x30)
        {
            work->field_AD24 = 0;
            work->field_AD2C = 0;
        }
        break;
    }

    return ++work->field_AD2C;
}
void brf_800DA3A8(Work *work, POLY_FT4 *poly)
{
    int xl, xr, yt, yb;
    if (work->field_AD34 < 0x21)
    {
        int t = -(work->field_AD34 * 12);
        xl = t + 0x7f;
        yt = -0x11c;
        xr = t + 0x27b;
        yb = 0x64;
    }
    else if (work->field_AD34 < 0x31)
    {
        xl = -0x101;
        yt = -0x11c;
        xr = 0xfb;
        yb = 0x64;
    }
    else
    {
        int t = -((work->field_AD34 - 0x10) * 12);
        xl = t + 0x7f;
        yt = -0x11c;
        xr = t + 0x27b;
        yb = 0x64;
    }
    poly->x1 = xr;
    poly->x3 = xr;
    poly->x0 = xl;
    poly->y0 = yt;
    poly->y1 = yt;
    poly->x2 = xl;
    poly->y2 = yb;
    poly->y3 = yb;
    switch (work->field_AD34)
    {
    case 0x10:
        GM_SeSet2(0x19, 0x3f, 0xb4);
        break;
    case 0x20:
        GM_SeSet2(0, 0x3f, 0xb5);
        break;
    case 0x30:
        break;
    case 0x40:
        GM_SeSet2(0, 0x3f, 0xb4);
        break;
    case 0x50:
        GM_SeSet2(0xe6, 0x3f, 0xb5);
        break;
    }
    work->field_AD34++;
}
void brf_800DA4E8(Work *work, POLY_FT4 *poly)
{
    int xl, xr, yt, yb;

    if (work->field_AD34 < 0x30)
    {
        int t = -(work->field_AD34 * 12);
        xl = t + 0x7f;
        yt = -0x11c;
        xr = t + 0x27b;
        yb = 0x64;
    }
    else if (work->field_AD34 < 0x3d)
    {
        int i;
        xl = -0x1b5;
        for (i = 0; i < work->field_AD34 - 0x30; i++)
        {
            int t = xl - 12;
            xl = t + i;
        }
        yt = -0x11c;
        xr = xl + 0x1fc;
        yb = 0x64;
    }
    else
    {
        xl = -0x203;
        yt = -0x11c;
        xr = -0x7;
        yb = 0x64;
    }
    poly->x1 = xr;
    poly->x3 = xr;
    poly->x0 = xl;
    poly->y0 = yt;
    poly->y1 = yt;
    poly->x2 = xl;
    poly->y2 = yb;
    poly->y3 = yb;
    switch (work->field_AD34)
    {
    case 0xc:
        GM_SeSet2(0x19, 0x3f, 0xb1);
        break;
    case 0x18:
        GM_SeSet2(0, 0x3f, 0xb2);
        break;
    case 0x24:
        GM_SeSet2(0xeb, 0x3f, 0xb1);
        break;
    }
    work->field_AD34++;
}
void brf_800DA638(Work *work, POLY_FT4 *poly)
{
    if (work->field_AD34 % 4 == 0)
    {
        poly->y0 += 12;
        poly->y1 += 12;
    }
    else if (work->field_AD34 % 4 == 1)
    {
        poly->y0 -= 12;
        poly->y1 -= 12;
    }
    else if (work->field_AD34 % 4 == 2)
    {
        poly->y0 -= 12;
        poly->y1 -= 12;
    }
    else if (work->field_AD34 % 4 == 3)
    {
        poly->y0 += 12;
        poly->y1 += 12;
    }
    work->field_AD34++;
}
void brf_800DA6E4(int a, POLY_FT4 *poly)
{
    poly->y0 += 12;
    poly->y1 += 12;
}
extern BrfKeyframe brf_dword_800C5100[];
extern BrfKeyframe brf_dword_800C51C0[];
extern BrfKeyframe brf_dword_800C51F0[];

/* Frame-driven briefing animation. Each interval retains its original pause. */
void brf_800DA700(Work *work)
{
    POLY_FT4 *base;
    DG_TEX *tex;
    int frame;
    int x, y;

    frame = work->field_AD30;
    base = work->field_28C;
    if (frame < 31) {}
    else if (frame < 34)
    {
        y = (frame - 30) * 14 / 3 - 83;
        setXYWH(&base[23], -117, y, 40, 9);
        if (frame == 33) GM_SeSet2(0, 63, 105);
    }
    else if (frame < 43) {}
    else if (frame < 46)
    {
        y = (frame - 42) * 14 / 3 - 69;
        setXYWH(&base[23], -117, y, 40, 9);
        if (frame == 45) GM_SeSet2(0, 63, 105);
    }
    else if (frame < 49) {}
    else if (frame < 52)
    {
        y = (frame - 48) * 14 / 3 - 55;
        setXYWH(&base[23], -117, y, 40, 9);
        if (frame == 51) GM_SeSet2(0, 63, 105);
    }
    else if (frame < 72) {}
    else if (frame < 75)
    {
        y = -41 - (frame - 71) * 14 / 3;
        setXYWH(&base[23], -117, y, 40, 9);
        if (frame == 74) GM_SeSet2(0, 63, 105);
    }
    else if (frame < 78) {}
    else if (frame < 81)
    {
        y = -55 - (frame - 77) * 14 / 3;
        setXYWH(&base[23], -117, y, 40, 9);
    }
    else if (frame < 87)
    {
        if (frame == 83) GM_SeSet2(0, 63, 105);
    }
    else if (frame < 98)
    {
        if (frame == 87) GM_SeSet2(0, 63, 32);
        work->field_A597[20] = 7;
        work->field_A597[23] = 0;
        y = (frame - 86) * 50 / 11;
        setXYWH(&base[20], -75, -70, 42, y);
    }
    else if (frame < 104) work->field_A597[22] = 6;
    else if (frame < 107)
    {
        y = (frame - 103) * 10 / 3 - 69;
        setXYWH(&base[22], -75, y, 42, 9);
        if (frame == 106) GM_SeSet2(0, 63, 105);
    }
    else if (frame < 109) {}
    else if (frame < 112)
    {
        y = (frame - 108) * 10 / 3 - 59;
        setXYWH(&base[22], -75, y, 42, 9);
        if (frame == 111) GM_SeSet2(0, 63, 105);
    }
    else if (frame < 121) {}
    else if (frame < 124)
    {
        y = (frame - 120) * 10 / 3 - 49;
        setXYWH(&base[22], -75, y, 42, 9);
        if (frame == 123) GM_SeSet2(0, 63, 105);
    }
    else if (frame < 132) {}
    else if (frame < 147)
    {
        if (!(frame & 1)) work->field_A597[22] = 0;
        else work->field_A597[22] = 6;
        if (frame == 132) GM_SeSet2(0, 63, 105);
    }
    else if (frame < 152)
    {
        if (frame == 147)
        {
            work->field_A597[18] = 9;
            work->field_A597[20] = 0;
            work->field_A597[22] = 0;
            work->field_A597[33] = 12;
            work->field_A597[34] = 12;
            work->field_A597[35] = 12;
            work->field_A597[36] = 12;
            {
            int u, uw, v, vh;
            tex = brf_800CABF4(work, 0x4BC7);
            u = tex->off_x;
            uw = u + tex->w;
            v = tex->off_y;
            vh = v + tex->h + 1;
            base[33].u0 = u;
            base[33].v0 = v;
            base[33].u1 = uw;
            base[33].v1 = v;
            base[33].u2 = u;
            base[33].v2 = vh;
            base[33].u3 = uw;
            base[33].v3 = vh;
            base[33].tpage = tex->tpage;
            base[33].clut = tex->clut;
            }
            {
            int u, uw, v, vh;
            tex = brf_800CABF4(work, 0x4BC8);
            u = tex->off_x;
            uw = u + tex->w;
            v = tex->off_y;
            vh = v + tex->h + 1;
            base[34].u0 = u;
            base[34].v0 = v;
            base[34].u1 = uw;
            base[34].v1 = v;
            base[34].u2 = u;
            base[34].v2 = vh;
            base[34].u3 = uw;
            base[34].v3 = vh;
            base[34].tpage = tex->tpage;
            base[34].clut = tex->clut;
            }
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, 0x4BC9);
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[35].v0 = v;
            base[35].v1 = v;
            v = v + h;
            base[35].u0 = u;
            base[35].u1 = w;
            base[35].u2 = u;
            base[35].v2 = v;
            base[35].u3 = w;
            base[35].v3 = v;
            base[35].tpage = tex->tpage;
            base[35].clut = tex->clut;
            }
            {
            short u; int w, v, h; unsigned long tw;
            tex = brf_800CABF4(work, 0x4BCA);
            x = base[18].x0;
            y = base[18].y0;
            u = tex->off_x;
            tw = tex->w;
            w = tw;
            v = tex->off_y;
            h = tex->h;
            w = u + w;
            w++;
            base[36].v0 = v;
            base[36].v1 = v;
            v = v + h;
            base[36].u0 = u;
            base[36].u1 = w;
            base[36].u2 = u;
            base[36].v2 = v;
            base[36].u3 = w;
            base[36].v3 = v;
            base[36].tpage = tex->tpage;
            base[36].clut = tex->clut;
            }
            setXYWH(&base[33], -160, y + 4, x + 160, 1);
            setXYWH(&base[34], x + 8, y + 4, 160 - (x + 8), 1);
            setXYWH(&base[35], x + 4, -112, 4, y + 112);
            setXYWH(&base[36], x + 4, y + 8, 4, 112 - (y + 8));
        }
    }
    else if (frame < 181)
    {
        x = (frame - 151) * 46 / 29;
        y = -4 - (frame - 151) * 83 / 29;
        setXYWH(&base[18], x, y, 8, 8);
        x = base[18].x0;
        y = base[18].y0;
        setXYWH(&base[33], -160, y + 4, x + 160, 1);
        setXYWH(&base[34], x + 8, y + 4, 160 - (x + 8), 1);
        setXYWH(&base[35], x + 4, -112, 4, y + 112);
        setXYWH(&base[36], x + 4, y + 8, 4, 112 - (y + 8));
    }
    else if (frame < 201) {}
    else if (frame < 208)
    {
        if (!(frame & 1)) work->field_A597[21] = 0;
        else work->field_A597[21] = 10;
        if (frame == 201) GM_SeSet2(0, 63, 189);
    }
    else if (frame < 209)
    {
        work->field_A597[18] = 0;
        work->field_A597[21] = 0;
    }
    else if (frame < 220)
    {
        work->field_A597[27] = 11;
        x = (frame - 208) * 124 / 11;
        y = (frame - 208) * 94 / 11;
        setXY4(&base[27], 47-x/2, -86, 47+x/2, -86,
               47-x/2, -86+y, 47+x/2, -86+y);
        if (frame == 209) GM_SeSet2(0, 63, 187);
        if (frame == 218) work->field_A597[24] = 5;
    }
    else if (frame < 228)
    {
        work->field_A597[19] = 10;
        y = (frame - 218) * 3;
        setXYWH(&base[19], -15, 8, 124, y);
    }
    else if (frame < 452) {}
    else if (frame < 461)
    {
        y = 27 - (frame - 451) * 3;
        setXYWH(&base[19], -15, 8, 124, y);
    }
    else if (frame < 508) work->field_A597[19] = 0;
    else if (frame < 511)
    {
        x = (frame - 507) * 3;
        setXYWH(&base[24], 88-x, -13, 8, 8);
    }
    else if (frame < 515)
    {
        y = (frame - 510) * 9 / 4;
        setXYWH(&base[24], 79, y - 13, 8, 8);
        if (frame == 514) GM_SeSet2(0, 63, 189);
    }
    else if (frame < 518) {}
    else if (frame < 522)
    {
        work->field_A597[20] = 7;
        x = (frame - 517) * 11;
        y = (frame - 517) * 50 / 4;
        setXYWH(&base[20], 87-x, -5, x, y);
        if (frame == 518) GM_SeSet2(0, 63, 32);
    }
    else if (frame < 525) {}
    else if (frame < 530)
    {
        if (frame == 525)
        {
            {
            int u, uw, v, vh;
            tex = brf_800CABF4(work, 0x6792);
            u = tex->off_x;
            uw = u + tex->w;
            v = tex->off_y;
            vh = v + tex->h + 1;
            base[24].u0 = u;
            base[24].v0 = v;
            base[24].u1 = uw;
            base[24].v1 = v;
            base[24].u2 = u;
            base[24].v2 = vh;
            base[24].u3 = uw;
            base[24].v3 = vh;
            base[24].tpage = tex->tpage;
            base[24].clut = tex->clut;
            }
        }
        x = (frame - 524) * 34 / 5 + 8;
        setXYWH(&base[24], 87-x, -4, x, 8);
    }
    else if (frame < 533)
    {
        y = (frame - 529) * 10 / 3;
        setXYWH(&base[24], 45, y - 4, 42, 8);
        if (frame == 532) GM_SeSet2(0, 63, 105);
    }
    else if (frame < 535) {}
    else if (frame < 538)
    {
        y = (frame - 534) * 10 / 3;
        setXYWH(&base[24], 45, y + 6, 42, 8);
        if (frame == 537) GM_SeSet2(0, 63, 105);
    }
    else if (frame < 540) {}
    else if (frame < 543)
    {
        y = (frame - 539) * 10 / 3;
        setXYWH(&base[24], 45, y + 16, 42, 8);
        if (frame == 542) GM_SeSet2(0, 63, 105);
    }
    else if (frame < 555) {}
    else if (frame < 566)
    {
        if (!(frame & 1)) work->field_A597[24] = 5;
        else work->field_A597[24] = 0;
        if (frame == 555) GM_SeSet2(0, 63, 105);
    }
    else if (frame == 566)
    {
        work->field_A597[24] = 5;
        {
        short u; int w, v, h; unsigned long tw;
        tex = brf_800CABF4(work, 0x6792);
        u = tex->off_x;
        tw = tex->w;
        w = tw;
        v = tex->off_y;
        h = tex->h;
        w = u + w;
        w++;
        base[24].v0 = v;
        base[24].v1 = v;
        v = v + h;
        v++;
        base[24].u0 = u;
        base[24].u1 = w;
        base[24].u2 = u;
        base[24].v2 = v;
        base[24].u3 = w;
        base[24].v3 = v;
        base[24].tpage = tex->tpage;
        base[24].clut = tex->clut;
        }
        setXYWH(&base[24], 79, -4, 8, 8);
    }
    else if (frame < 571)
    {
        x = 44 - (frame - 566) * 11;
        y = 50 - (frame - 566) * 50 / 4;
        setXYWH(&base[20], 87-x, -5, x, y);
    }
    else if (frame < 579) work->field_A597[20] = 0;
    else if (frame < 626)
    {
        BrfKeyframe *position;
        int index;
        position = brf_dword_800C5100;
        index = frame - 579;
        x = position[index].field_0;
        y = position[index].field_2;
        setXYWH(&base[24], x, y, 8, 8);
    }
    else if (frame < 638)
    {
        if (!(frame & 1)) work->field_A597[24] = 0;
        else work->field_A597[24] = 5;
        if (frame == 626) GM_SeSet2(0, 63, 189);
    }
    else if (frame < 655)
    {
        work->field_A597[24] = 0;
        work->field_A597[26] = 10;
        x = (frame - 637) * 124 / 17;
        y = (frame - 637) * 94 / 17;
        setXYWH(&base[26], 15-x, -55, x, y);
        if (frame == 638) GM_SeSet2(0, 63, 187);
    }
    else if (frame < 683)
    {
        work->field_A597[24] = 5;
        setXYWH(&base[24], -6, 19, 8, 8);
    }
    else if (frame < 695)
    {
        BrfKeyframe *position;
        int index;
        position = brf_dword_800C51C0;
        index = frame - 683;
        x = position[index].field_0;
        y = position[index].field_2;
        setXYWH(&base[24], x, y, 8, 8);
    }
    else if (frame < 714) {}
    else if (frame < 730)
    {
        BrfKeyframe *position;
        int index;
        position = brf_dword_800C51F0;
        index = frame - 714;
        x = position[index].field_0;
        y = position[index].field_2;
        setXYWH(&base[24], x, y, 8, 8);
    }
    else if (frame < 740) {}
    else if (frame < 753)
    {
        if (!(frame & 1)) work->field_A597[24] = 0;
        else work->field_A597[24] = 5;
        if (frame == 740) GM_SeSet2(0, 63, 189);
    }
    else if (frame < 761) {}
    else if (frame < 780)
    {
        work->field_A597[25] = 9;
        x = (frame - 760) * 124 / 19;
        y = (frame - 760) * 94 / 19;
        setXYWH(&base[25], -5, -35, x, y);
        if (frame == 761) GM_SeSet2(0, 63, 187);
    }
    work->field_AD30++;
}

const char brf_dword_800E22BC[8] = "b_face";
const char brf_dword_800E22C4[8] = "c_inj_u";
const char brf_dword_800E22CC[8] = "c_inj_d";
const char brf_dword_800E22D4[20] = "c_inj_naomi_open_u";
const char brf_dword_800E22E8[20] = "c_inj_naomi_on_u";
const char brf_dword_800E22FC[20] = "c_inj_naomi_half_u";
const char brf_dword_800E2310[20] = "c_inj_naomi_close_u";
const char brf_dword_800E2324[16] = "b_eye_r_down";
const char brf_dword_800E2334[12] = "c_inj_on_u";
const char brf_dword_800E2340[4] = "map";
extern int brf_dword_800C39E4;
extern int brf_dword_800C3A5C;
void brf_800DA700(Work *work);

void brf_800DBA7C(Work *work)
{
    POLY_FT4 *base;
    POLY_FT4 *poly;
    DG_TEX *tex;

    base = work->field_28C;
    switch (work->field_AD20)
    {
    case 1:
        if (work->field_AD5C)
        {
            brf_800CC150(work);
            GM_StreamPlayStart();
            brf_800CC190(work);
            work->field_AD24 = 0;
            work->field_AD38 = 0;
            brf_800CF4A0(work, 0, 95, 250, 500, 10, (int)&brf_dword_800C39E4);
            work->field_A597[2] = 12;
            work->field_A597[3] = 10;
            work->field_A597[4] = 10;
        }
        brf_800DA04C(work, 3, 4, 31, 32);
        brf_800CC5E4(work, &base[2], &base[30]);
        break;
    case 2:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[2] = 12;
            work->field_A597[3] = 10;
            work->field_A597[5] = 10;
            work->field_AD30 = 0;
            setRGB0(&base[3], 128, 128, 128);
            setRGB0(&base[5], 0, 0, 0);
            setRGB0(&base[31], 128, 128, 128);
        }
        brf_800CD8B8(work, 16, 3, 5);
        brf_800CC5E4(work, &base[2], &base[30]);
        break;
    case 3:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[2] = 12;
            work->field_A597[5] = 10;
            work->field_A597[6] = 10;
            work->field_AD30 = 0;
            setRGB0(&base[5], 128, 128, 128);
            setRGB0(&base[6], 0, 0, 0);
            setRGB0(&base[31], 128, 128, 128);
        }
        brf_800CD8B8(work, 16, 5, 6);
        brf_800CC5E4(work, &base[2], &base[30]);
        break;
    case 4:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E21D4));
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E21D4));
                u = tex->off_x;
                uw = u + tex->w;
                v = tex->off_y;
                vh = v + tex->h;
                base[7].u0 = u;
                base[7].v0 = v;
                base[7].u1 = uw;
                base[7].v1 = v;
                base[7].u2 = u;
                base[7].v2 = vh;
                base[7].u3 = uw;
                base[7].v3 = vh;
                base[7].tpage = tex->tpage;
                base[7].clut = tex->clut;
            }
            setRGB0(&base[7], 128, 192, 192);
            work->field_A597[2] = 12;
            work->field_A597[6] = 10;
            work->field_A597[30] = 12;
            setRGB0(&base[6], 128, 128, 128);
        }
        brf_800CADD4(work, &base[6], 4);
        brf_800CC5E4(work, &base[2], &base[30]);
        break;
    case 6:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E22BC));
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E22BC));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[9].u0 = u;
                base[9].v0 = v;
                base[9].u1 = uw;
                base[9].v1 = v;
                base[9].u2 = u;
                base[9].v2 = vh;
                base[9].u3 = uw;
                base[9].v3 = vh;
                base[9].tpage = tex->tpage;
                base[9].clut = tex->clut;
            }
            work->field_A597[6] = 10;
            work->field_AD34 = 0;
            work->field_A597[2] = 12;
            work->field_A597[7] = 7;
            work->field_A597[30] = 12;
        }
        brf_800CADD4(work, &base[6], 4);
        brf_800DA3A8(work, &base[7]);
        brf_800CC5E4(work, &base[2], &base[30]);
        break;
    case 5:
    case 7:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[2] = 12;
            work->field_A597[6] = 10;
            work->field_A597[30] = 12;
        }
        brf_800CADD4(work, &base[6], 4);
        brf_800CC5E4(work, &base[2], &base[30]);
        break;
    case 8:
        if (work->field_AD5C)
        {
            brf_800CC28C(work);
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1E2C));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[11].u0 = u;
                base[11].v0 = v;
                base[11].u1 = uw;
                base[11].v1 = v;
                base[11].u2 = u;
                base[11].v2 = vh;
                base[11].u3 = uw;
                base[11].v3 = vh;
                base[11].tpage = tex->tpage;
                base[11].clut = tex->clut;
            }
            work->field_A597[9] = 10;
            work->field_A597[10] = 8;
            work->field_A597[11] = 8;
        }
        brf_800CADD4(work, &base[10], 7);
        brf_800CCBD4(work, &base[9]);
        break;
    case 9:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1D28));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[11].u0 = u;
                base[11].v0 = v;
                base[11].u1 = uw;
                base[11].v1 = v;
                base[11].u2 = u;
                base[11].v2 = vh;
                base[11].u3 = uw;
                base[11].v3 = vh;
                base[11].tpage = tex->tpage;
                base[11].clut = tex->clut;
            }
            work->field_AD34 = 0;
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E22C4));
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E22C4));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[12].u0 = u;
                base[12].v0 = v;
                base[12].u1 = uw;
                base[12].v1 = v;
                base[12].u2 = u;
                base[12].v2 = vh;
                base[12].u3 = uw;
                base[12].v3 = vh;
                base[12].tpage = tex->tpage;
                base[12].clut = tex->clut;
            }
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E22CC));
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E22CC));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[15].u0 = u;
                base[15].v0 = v;
                base[15].u1 = uw;
                base[15].v1 = v;
                base[15].u2 = u;
                base[15].v2 = vh;
                base[15].u3 = uw;
                base[15].v3 = vh;
                base[15].tpage = tex->tpage;
                base[15].clut = tex->clut;
            }
            work->field_A597[7] = 7;
            work->field_A597[9] = 10;
            work->field_A597[10] = 8;
            work->field_A597[11] = 8;
        }
        brf_800CADD4(work, &base[10], 7);
        brf_800CBB68(work, &base[11], 2);
        brf_800DA4E8(work, &base[7]);
        brf_800CCBD4(work, &base[9]);
        break;
    case 10:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD34 = 0;
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E22D4));
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E22D4));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[13].u0 = u;
                base[13].v0 = v;
                base[13].u1 = uw;
                base[13].v1 = v;
                base[13].u2 = u;
                base[13].v2 = vh;
                base[13].u3 = uw;
                base[13].v3 = vh;
                base[13].tpage = tex->tpage;
                base[13].clut = tex->clut;
            }
            work->field_A597[7] = 7;
            work->field_A597[9] = 10;
            work->field_A597[10] = 8;
            work->field_A597[11] = 8;
        }
        brf_800CADD4(work, &base[10], 7);
        brf_800CBB68(work, &base[11], 2);
        brf_800DA638(work, &base[7]);
        brf_800CCBD4(work, &base[9]);
        break;
    case 11:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E22E8));
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E22E8));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[14].u0 = u;
                base[14].v0 = v;
                base[14].u1 = uw;
                base[14].v1 = v;
                base[14].u2 = u;
                base[14].v2 = vh;
                base[14].u3 = uw;
                base[14].v3 = vh;
                base[14].tpage = tex->tpage;
                base[14].clut = tex->clut;
            }
            work->field_A597[7] = 7;
            work->field_A597[9] = 10;
            work->field_A597[10] = 8;
            work->field_A597[11] = 8;
            GM_SeSet2(0, 63, 186);
        }
        brf_800CADD4(work, &base[10], 7);
        brf_800CBB68(work, &base[11], 2);
        brf_800DA6E4((int)work, &base[7]);
        brf_800CCBD4(work, &base[9]);
        break;
    case 12:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E22FC));
            work->field_A597[7] = 7;
            work->field_A597[9] = 10;
            work->field_A597[10] = 8;
            work->field_A597[11] = 8;
        }
        brf_800CADD4(work, &base[10], 7);
        brf_800CBB68(work, &base[11], 2);
        brf_800CCBD4(work, &base[9]);
        break;
    case 13:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD34 = 0;
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E2310));
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1D28));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[11].u0 = u;
                base[11].v0 = v;
                base[11].u1 = uw;
                base[11].v1 = v;
                base[11].u2 = u;
                base[11].v2 = vh;
                base[11].u3 = uw;
                base[11].v3 = vh;
                base[11].tpage = tex->tpage;
                base[11].clut = tex->clut;
            }
            work->field_A597[7] = 7;
            work->field_A597[9] = 10;
            work->field_A597[10] = 8;
            work->field_A597[11] = 8;
        }
        brf_800CADD4(work, &base[10], 7);
        brf_800CBD5C(work, &base[11]);
        brf_800CCBD4(work, &base[9]);
        break;
    case 14:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[7] = 7;
            work->field_A597[9] = 10;
            work->field_AD34 = 0;
            work->field_A597[10] = 8;
            work->field_A597[11] = 8;
        }
        brf_800CADD4(work, &base[10], 7);
        brf_800CBB68(work, &base[11], 1);
        brf_800CCBD4(work, &base[9]);
        brf_800CDDD4(work, GV_StrCode(brf_dword_800E21DC), 7);
        break;
    case 15:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E2324));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[11].u0 = u;
                base[11].v0 = v;
                base[11].u1 = uw;
                base[11].v1 = v;
                base[11].u2 = u;
                base[11].v2 = vh;
                base[11].u3 = uw;
                base[11].v3 = vh;
                base[11].tpage = tex->tpage;
                base[11].clut = tex->clut;
            }
            work->field_A597[7] = 7;
            work->field_A597[9] = 10;
            work->field_A597[10] = 8;
            work->field_A597[11] = 8;
        }
        brf_800CADD4(work, &base[10], 7);
        brf_800CCBD4(work, &base[9]);
        break;
    case 16:
        if (work->field_AD5C)
        {
            brf_800CC388(work);
            brf_800CF4A0(work, 80, 50, 10, 16, 5, (int)&brf_dword_800C3A5C);
            work->field_A597[12] = 10;
            work->field_A597[15] = 10;
        }
        brf_800CC5E4(work, &base[12], &base[15]);
        break;
    case 17:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[12] = 10;
            work->field_A597[13] = 10;
            work->field_A597[15] = 10;
        }
        brf_800CD8B8(work, 16, 12, 13);
        brf_800CC5E4(work, &base[12], &base[15]);
        break;
    case 18:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E2334));
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E2334));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[29].u0 = u;
                base[29].v0 = v;
                base[29].u1 = uw;
                base[29].v1 = v;
                base[29].u2 = u;
                base[29].v2 = vh;
                base[29].u3 = uw;
                base[29].v3 = vh;
                base[29].tpage = tex->tpage;
                base[29].clut = tex->clut;
            }
            work->field_A597[13] = 10;
            work->field_A597[15] = 8;
        }
        poly = &base[13];
        brf_800CADD4(work, poly, 11);
        brf_800CC5E4(work, poly, &base[15]);
        break;
    case 19:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[13] = 10;
            work->field_A597[14] = 10;
            work->field_A597[15] = 10;
        }
        brf_800CD8B8(work, 16, 13, 14);
        brf_800CC5E4(work, &base[13], &base[15]);
        break;
    case 20:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E2340));
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E2340));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[16].u0 = u;
                base[16].v0 = v;
                base[16].u1 = uw;
                base[16].v1 = v;
                base[16].u2 = u;
                base[16].v2 = vh;
                base[16].u3 = uw;
                base[16].v3 = vh;
                base[16].tpage = tex->tpage;
                base[16].clut = tex->clut;
            }
            work->field_AD30 = 0;
            work->field_A597[14] = 10;
            work->field_A597[15] = 10;
            work->field_A597[29] = 10;
        }
        brf_800CD8B8(work, 16, 14, 29);
        brf_800CC5E4(work, &base[14], &base[15]);
        break;
    case 21:
        if (work->field_AD5C)
        {
            brf_800CC480(work);
            work->field_A597[16] = 14;
            work->field_A597[17] = 8;
            work->field_AD30 = 0;
            work->field_A597[23] = 6;
        }
        brf_800DA700(work);
        break;
    case 22:
        if (work->field_AD5C)
        {
            brf_800CC28C(work);
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1E2C));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[11].u0 = u;
                base[11].v0 = v;
                base[11].u1 = uw;
                base[11].v1 = v;
                base[11].u2 = u;
                base[11].v2 = vh;
                base[11].u3 = uw;
                base[11].v3 = vh;
                base[11].tpage = tex->tpage;
                base[11].clut = tex->clut;
            }
            work->field_A597[9] = 10;
            work->field_A597[10] = 8;
            work->field_A597[11] = 8;
        }
        brf_800CADD4(work, &base[10], 7);
        brf_800CCBD4(work, &base[9]);
        break;
    case 23:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            {
                int u, uw, v, vh;
                tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E1D28));
                u = tex->off_x;
                uw = u + tex->w + 1;
                v = tex->off_y;
                vh = v + tex->h + 1;
                base[11].u0 = u;
                base[11].v0 = v;
                base[11].u1 = uw;
                base[11].v1 = v;
                base[11].u2 = u;
                base[11].v2 = vh;
                base[11].u3 = uw;
                base[11].v3 = vh;
                base[11].tpage = tex->tpage;
                base[11].clut = tex->clut;
            }
            work->field_A597[9] = 10;
            work->field_A597[10] = 8;
            work->field_A597[11] = 8;
        }
        brf_800CADD4(work, &base[10], 7);
        brf_800CBB68(work, &base[11], 2);
        brf_800CCBD4(work, &base[9]);
        break;
    case -1:
    case 24:
        brf_800CF5A8(work);
        break;
    }
}

void brf_800DCAA8(Work *work)
{
    if (work->field_AD34 % 3 == 0)
    {
        POLY_FT4 *base = work->field_28C;
        int i;
        for (i = 0; i < 8; i++)
        {
            base[i].y0++;
            base[i].y1++;
            base[i].y2++;
            base[i].y3++;
        }
    }
    work->field_AD34++;
}
void brf_800DCB44(Work *work, POLY_FT4 *poly)
{
    int xl, xr, x;

    if (work->field_AD34 < 0xb)
    {
        x = -(work->field_AD34 * 8);
        xl = x + 0x7f;
        xr = x + 0x27b;
        poly->y0 = -0x11c;
        poly->y1 = -0x11c;
        poly->x0 = xl;
        poly->x1 = xr;
        poly->x2 = xl;
        poly->y2 = 0x64;
        poly->x3 = xr;
        poly->y3 = 0x64;
    }
    else if (work->field_AD34 < 0x3b)
    {
    }
    else if (work->field_AD34 < 0x91)
    {
        x = -((work->field_AD34 - 0x30) * 8);
        xl = x + 0x7f;
        xr = x + 0x27b;
        poly->y0 = -0x11c;
        poly->y1 = -0x11c;
        poly->x0 = xl;
        poly->x1 = xr;
        poly->x2 = xl;
        poly->y2 = 0x64;
        poly->x3 = xr;
        poly->y3 = 0x64;
    }
    else if (work->field_AD34 < 0xf1)
    {
    }
    else if (work->field_AD34 < 0x121)
    {
        x = (work->field_AD34 - 0xf0) * 8;
        xr = x - 0x7f;
        xl = x - 0x27b;
        poly->y0 = -0x11c;
        poly->y1 = -0x11c;
        poly->x0 = xl;
        poly->x1 = xr;
        poly->x2 = xl;
        poly->y2 = 0x64;
        poly->x3 = xr;
        poly->y3 = 0x64;
    }
    else if (work->field_AD34 < 0x151)
    {
    }
    else if (work->field_AD34 < 0x181)
    {
        x = (work->field_AD34 - 0x120) * 8;
        xr = x - 0x7f;
        xl = x - 0x27b;
        poly->y0 = -0x11c;
        poly->y1 = -0x11c;
        poly->x0 = xl;
        poly->x1 = xr;
        poly->x2 = xl;
        poly->y2 = 0x64;
        poly->x3 = xr;
        poly->y3 = 0x64;
    }
    switch (work->field_AD34)
    {
    case 0xa:
        GM_SeSet2(0x1f, 0x3f, 0xb4);
        break;
    case 0x3a:
        GM_SeSet2(0x1f, 0x3f, 0xb5);
        break;
    case 0x58:
        GM_SeSet2(0xa, 0x3f, 0xb4);
        break;
    case 0x76:
        GM_SeSet2(0xf5, 0x3f, 0xb5);
        break;
    case 0x90:
        GM_SeSet2(0xe0, 0x3f, 0xb4);
        break;
    case 0xf0:
        GM_SeSet2(0xe0, 0x3f, 0xbf);
        break;
    case 0x108:
        GM_SeSet2(0xf5, 0x3f, 0xb4);
        break;
    case 0x120:
        GM_SeSet2(0, 0x3f, 0xb5);
        break;
    case 0x150:
        GM_SeSet2(0, 0x3f, 0xbf);
        break;
    case 0x168:
        GM_SeSet2(0xa, 0x3f, 0xb5);
        break;
    case 0x180:
        GM_SeSet2(0x1f, 0x3f, 0xb4);
        break;
    }
    work->field_AD34++;
}
void brf_800DCD70(Work *work, POLY_FT4 *poly)
{
    int n;
    int x;
    int xl;
    int xr;

    n = work->field_AD34;
    if (n < 0x47)
    {
        x = -(n * 8);
        xl = x + 0x7F;
        xr = x + 0x27B;
        poly->y0 = -0x11C;
        poly->y1 = -0x11C;
        poly->x0 = xl;
        poly->x1 = xr;
        poly->x2 = xl;
        poly->y2 = 0x64;
        poly->x3 = xr;
        poly->y3 = 0x64;
    }
    else if (n < 0x81)
    {
    }
    else if (n < 0xA1)
    {
        x = -((n - 0x3A) * 8);
        xl = x + 0x7F;
        xr = x + 0x27B;
        poly->y0 = -0x11C;
        poly->y1 = -0x11C;
        poly->x0 = xl;
        poly->x1 = xr;
        poly->x2 = xl;
        poly->y2 = 0x64;
        poly->x3 = xr;
        poly->y3 = 0x64;
    }

    switch (work->field_AD34)
    {
    case 0:
        GM_SeSet2(0x1F, 0x3F, 0xB4);
        break;
    case 0x19:
        GM_SeSet2(0x0A, 0x3F, 0xB5);
        break;
    case 0x32:
        GM_SeSet2(0xF5, 0x3F, 0xB4);
        break;
    case 0x46:
        GM_SeSet2(0xE6, 0x3F, 0xB5);
        break;
    case 0x80:
        GM_SeSet2(0xE6, 0x3F, 0xB4);
        break;
    case 0xA0:
        GM_SeSet2(0xE0, 0x3F, 0xB5);
        break;
    }

    work->field_AD34++;
}

extern int brf_dword_800C3A98;
extern int brf_dword_800C3AF8;
extern int brf_dword_800C3B10;
extern const char brf_dword_800E1CB0[];
extern const char brf_dword_800E21D4[];
void brf_800CC5E4(Work *, POLY_FT4 *, POLY_FT4 *);

void brf_800DCED4(Work *work, POLY_FT4 *poly)
{
    int n, x, xl, xr;

    n = work->field_AD34;
    if (n < 41)
    {
    }
    else if (n < 61)
    {
        x = (n - 40) * 8;
        xl = x - 635;
        xr = x - 127;
        poly->x0 = xl;
        poly->y0 = -284;
        poly->y1 = -284;
        poly->x1 = xr;
        poly->x2 = xl;
        poly->y2 = 100;
        poly->x3 = xr;
        poly->y3 = 100;
    }
    switch (work->field_AD34)
    {
    case 40: GM_SeSet2(224, 63, 180); break;
    case 60: GM_SeSet2(235, 63, 181); break;
    }
    work->field_AD34++;
}

void brf_800DCFB4(Work *work)
{
    POLY_FT4 *base = work->field_28C;
    DG_TEX *tex;

    switch (work->field_AD20)
    {
    case 1:
        if (work->field_AD5C)
        {
            GM_StreamPlayStart();
            brf_800CC150(work);
            brf_800CC190(work);
            work->field_AD34 = 0;
            brf_800CF4A0(work, -50, -20, 250, 400, 8, (int)&brf_dword_800C3A98);
            work->field_A597[0] = 8;
            work->field_A597[1] = 8;
            work->field_A597[2] = 12;
            work->field_A597[3] = 10;
            work->field_A597[4] = 10;
            work->field_A597[7] = 10;
        }
        brf_800DCAA8(work);
        brf_800CC5E4(work, &base[2], &base[3]);
        break;
    case 2:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_ADBC = 1;
            work->field_AD30 = 0;
            work->field_ADB8 = 0;
            work->field_A597[0] = 8;
            work->field_A597[1] = 8;
            work->field_A597[2] = 12;
            work->field_A597[3] = 10;
            work->field_A597[4] = 10;
            work->field_A597[5] = 10;
            work->field_A597[7] = 10;
        }
        brf_800CD8B8(work, 16, 4, 5);
        brf_800CC5E4(work, &base[2], &base[3]);
        break;
    case 3:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[0] = 8;
            work->field_A597[1] = 8;
            work->field_A597[2] = 12;
            work->field_A597[3] = 10;
            work->field_A597[5] = 10;
            work->field_A597[6] = 10;
            work->field_A597[7] = 10;
        }
        brf_800CD8B8(work, 16, 5, 6);
        brf_800CC5E4(work, &base[2], &base[3]);
        break;
    case 4:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[0] = 8;
            work->field_A597[1] = 8;
            work->field_A597[2] = 12;
            work->field_A597[3] = 10;
            work->field_A597[6] = 10;
            work->field_A597[7] = 10;
        }
        brf_800CADD4(work, &base[6], 4);
        brf_800CC5E4(work, &base[2], &base[3]);
        break;
    case 5:
        if (work->field_AD5C)
        {
            brf_800CC28C(work);
            work->field_AD38 = 0;
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E1CB0));
            work->field_A597[8] = 10;
            work->field_A597[9] = 10;
        }
        brf_800CF4E0(work, 1, 500, 0, -10, 600, 2, (short *)&brf_dword_800C3AF8);
        brf_800CADD4(work, &base[9], 5);
        brf_800CBB68(work, &base[8], 0);
        brf_800CC5E4(work, &base[8], &base[9]);
        break;
    case 6:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[8] = 10;
            work->field_A597[9] = 10;
        }
        brf_800CF4E0(work, 1, 500, 0, -10, 600, 2, (short *)&brf_dword_800C3AF8);
        brf_800CADD4(work, &base[9], 5);
        brf_800CBE34(work, &base[8]);
        brf_800CC5E4(work, &base[8], &base[9]);
        break;
    case 7:
        if (work->field_AD5C)
        {
            brf_800CC190(work);
            brf_800CF4A0(work, 20, 90, 210, 400, 8, (int)&brf_dword_800C3B10);
            brf_800CAC7C(work, GV_StrCode(brf_dword_800E21D4));
            tex = brf_800CABF4(work, GV_StrCode(brf_dword_800E21D4));
            {
                unsigned short u, width;
                int v, height;
                u = tex->off_x;
                width = u + tex->w;
                v = tex->off_y;
                height = v + tex->h;
                base[10].v0 = v;
                base[10].v1 = v;
                v = height;
                base[10].u0 = u;
                base[10].u1 = width;
                base[10].u2 = u;
                base[10].v2 = v;
                base[10].u3 = width;
                base[10].v3 = v;
                base[10].tpage = tex->tpage;
                base[10].clut = tex->clut;
            }
            setRGB0(&base[10], 128, 192, 192);
            work->field_AD34 = 0;
            work->field_A597[0] = 8;
            work->field_A597[1] = 8;
            work->field_A597[2] = 12;
            work->field_A597[3] = 10;
            work->field_A597[6] = 10;
            work->field_A597[7] = 10;
            work->field_A597[10] = 9;
        }
        brf_800CADD4(work, &base[6], 4);
        brf_800DCB44(work, &base[10]);
        brf_800CC5E4(work, &base[2], &base[3]);
        break;
    case 8:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[0] = 8;
            work->field_A597[1] = 8;
            work->field_A597[2] = 12;
            work->field_A597[3] = 10;
            work->field_A597[6] = 10;
            work->field_A597[7] = 10;
            work->field_AD34 = 0;
            work->field_A597[10] = 9;
        }
        brf_800CADD4(work, &base[6], 4);
        brf_800DCD70(work, &base[10]);
        brf_800CC5E4(work, &base[2], &base[3]);
        break;
    case 9:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[0] = 8;
            work->field_A597[1] = 8;
            work->field_A597[2] = 12;
            work->field_A597[3] = 10;
            work->field_A597[6] = 10;
            work->field_A597[7] = 10;
            work->field_AD34 = 0;
            work->field_A597[10] = 9;
        }
        brf_800CADD4(work, &base[6], 4);
        brf_800DCED4(work, &base[10]);
        brf_800CC5E4(work, &base[2], &base[3]);
        break;
    case 10:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_A597[0] = 8;
            work->field_A597[1] = 8;
            work->field_A597[2] = 12;
            work->field_A597[3] = 10;
            work->field_A597[6] = 10;
            work->field_A597[7] = 10;
            work->field_A597[10] = 9;
        }
        brf_800CADD4(work, &base[6], 4);
        brf_800CC5E4(work, &base[2], &base[3]);
        break;
    case 11:
        if (work->field_AD5C)
        {
            brf_800CC560(work);
            work->field_AD30 = 0;
            work->field_A597[0] = 8;
            work->field_A597[1] = 8;
            work->field_A597[2] = 12;
            work->field_A597[3] = 10;
            work->field_A597[6] = 10;
            work->field_A597[7] = 10;
            work->field_A597[10] = 9;
            work->field_A597[11] = 10;
        }
        brf_800CD8B8(work, 16, 6, 11);
        brf_800CC5E4(work, &base[2], &base[3]);
        break;
    case -1:
    case 12:
        brf_800CF5A8(work);
        break;
    }
}

void brf_800DD648(Work *work)
{
    switch (work->field_AD20)
    {
    case 0:
        break;
    case 1:
        if (work->field_AD5C)
        {
            GM_StreamPlayStart();
            work->field_AD5C = 0;
        }
        break;
    case -1:
    case 2:
        work->field_A595[0] = 0;
        brf_800CF5A8(work);
        break;
    }
}
extern int brf_dword_800C4CB0;

void brf_800DD6DC(Work *work)
{
    work->field_AD28++;
    if (work->field_AD28 != work->field_AD54)
    {
        return;
    }
    if (work->field_AD20 == -1)
    {
        return;
    }

    work->field_AD5C = 1;
    work->field_AD20 = work->field_AD58;
    work->field_AD54 = ((BrfKeyframe **)&brf_dword_800C4CB0)[work->field_A588][work->field_AD50].field_0;
    work->field_AD58 = ((BrfKeyframe **)&brf_dword_800C4CB0)[work->field_A588][work->field_AD50].field_2;
    work->field_AD50++;
}
void brf_800DD77C(Work *work)
{
    int press = work->pad->press;

    if (work->field_ADC4 != 1 && (press & 0x40) && work->field_AD28 >= 0x33)
    {
        work->field_AD20 = -1;
        work->field_AD5C = 1;
    }
}
void brf_800DD7C8(POLY_FT4 *p, int scale)
{
    p->r0 = p->r0 * scale / 128;
    p->g0 = p->g0 * scale / 128;
    p->b0 = p->b0 * scale / 128;
}
void brf_800DD830(Work *work)
{
    POLY_FT4 *src;
    POLY_FT4 *dst;
    POLY_F4  *fsrc;
    POLY_F4  *fdst;
    int       i;

    src = work->field_24->packs[GV_Clock];
    for (i = 0; i < 2; i++)
    {
        *(short *)src = work->field_A595[i] << 8;
        src++;
    }

    src = work->field_85CC;
    dst = work->field_30->packs[GV_Clock];
    for (i = 0; i < 200; i++)
    {
        *dst = *src;
        dst++;
        *(short *)src = work->field_A8DF[i] << 8;
        work->field_A8DF[i] = 0;
        src++;
    }

    dst = work->field_28->packs[GV_Clock];
    if (work->field_ADB8 < 5)
    {
        work->field_A50C = BRF_FADE_POLY_BUFFER;
        src = BRF_FADE_POLY_BUFFER;
    }
    else
    {
        src = work->field_28C;
    }
    for (i = 0; i < brf_dword_800C3508[work->field_A588]; i++)
    {
        int fade;

        *dst = *src;
        fade = work->field_AD28 % 16;
        if (fade >= 9)
        {
            fade = 16 - fade;
        }
        brf_800DD7C8(dst, 128 - fade * 2);
        *(short *)dst = work->field_A597[i] << 8;
        src++;
        dst++;
    }

    fsrc = work->field_A510;
    fdst = (POLY_F4 *)work->field_20->packs[GV_Clock];
    for (i = 0; i < 5; i++)
    {
        *fdst = *fsrc;
        fsrc++;
        *(short *)fdst = work->field_A590[i] << 8;
        fdst++;
    }

    src = work->field_34;
    dst = work->field_2C->packs[GV_Clock];
    for (i = 0; i < 15; i++)
    {
        *dst = *src;
        src++;
        *(short *)dst = work->field_A9A7[i] << 8;
        dst++;
    }
}
extern const char brf_dword_800E23E4[];

void brf_800DDBC8(Work *work)
{
    int i;

    for (i = 0; i < work->field_AD14; i++)
    {
        GV_Free(work->field_AD1C[i]);
    }
    printf((char *)brf_dword_800E23E4);
}

extern int brf_dword_800C3530;
void brf_800CD164(Work *work);

void brf_800DDC40(Work *work)
{
    int no;
    int ofs;

    brf_800DD6DC(work);
    brf_800DD77C(work);
    brf_800DD830(work);
    no = work->field_A588;
    ofs = no * 4;
    (*(void (**)(Work *))(ofs + (int)&brf_dword_800C3530))(work);
    brf_800CD164(work);
}

void brf_800DDCA8(Work *work)
{
    GM_FreePrim(work->field_28);
    GM_FreePrim(work->field_2C);
    GM_FreePrim(work->field_20);
    GM_FreePrim(work->field_24);
    GM_FreePrim(work->field_30);
    brf_800DDBC8(work);
}
void brf_800DDCA8(Work *work); // Die

void brf_800DDD78(int a0, POLY_FT4 *poly, int x0, int y0, int x1, int y2, int abe)
{
    setPolyFT4(poly);
    setRGB0(poly, 0x80, 0x80, 0x80);
    poly->x0 = x0;
    poly->y0 = y0;
    poly->y1 = y0;
    poly->x2 = x0;
    poly->x1 = x1;
    poly->y2 = y2;
    poly->x3 = x1;
    poly->y3 = y2;
    SetSemiTrans(poly, abe);
}
void brf_800DDDE8(int a0, POLY_FT4 *poly, int x0, int y0, int x1, int y2, int abe)
{
    setPolyFT4(poly);
    setRGB0(poly, 0xFF, 0xD0, 0xD0);
    poly->x0 = x0;
    poly->y0 = y0;
    poly->y1 = y0;
    poly->x2 = x0;
    poly->x1 = x1;
    poly->y2 = y2;
    poly->x3 = x1;
    poly->y3 = y2;
    SetSemiTrans(poly, abe);
}
void brf_800DDE5C(int prim, int tex_id, POLY_FT4 *poly, int x0, int y0, int x1, int y2, int abe, int orient, int use_dg)
{
    DG_TEX *tex;

    brf_800DDD78(prim, poly, x0, y0, x1, y2, abe);
    if (!use_dg)
    {
        tex = (DG_TEX *)brf_800CABF4(prim, tex_id);
    }
    else
    {
        tex = DG_GetTexture(tex_id);
    }

    switch (orient)
    {
    case 0:
        {
            int u = tex->off_x, w = tex->w, v = tex->off_y, h = tex->h;
            poly->u0 = u;
            poly->v0 = v;
            poly->u1 = u + w + 1;
            poly->v1 = v;
            poly->u2 = u;
            poly->v2 = v + h + 1;
            poly->u3 = u + w + 1;
            poly->v3 = v + h + 1;
        }
        break;
    case 1:
        {
            int u = tex->off_x, w = tex->w, v = tex->off_y, h = tex->h;
            poly->u0 = u;
            poly->v0 = v;
            poly->u1 = u + w + 1;
            poly->v1 = v;
            poly->u2 = u;
            poly->v2 = v + h;
            poly->u3 = u + w + 1;
            poly->v3 = v + h;
        }
        break;
    case 2:
        {
            int u = tex->off_x, w = tex->w, v = tex->off_y, h = tex->h;
            poly->u0 = u;
            poly->v0 = v;
            poly->u1 = u + w;
            poly->v1 = v;
            poly->u2 = u;
            poly->v2 = v + h + 1;
            poly->u3 = u + w;
            poly->v3 = v + h + 1;
        }
        break;
    default:
        return;
    }

    poly->tpage = tex->tpage;
    poly->clut = tex->clut;
}
void brf_800DE004(int prim, int tex_id, POLY_FT4 *poly, int x0, int y0, int x1, int y2, int abe, int div)
{
    DG_TEX *tex;
    int     u, v, w, h;
    int     unused[2];

    (void)unused;
    brf_800DDD78(prim, poly, x0, y0, x1, y2, abe);
    tex = DG_GetTexture(tex_id);
    w = (tex->w + 1) / div;
    v = u = tex->off_y;
    h = tex->h + 1;
    u = tex->off_x;
    poly->v0 = v;
    poly->v1 = v;
    poly->v2 = v + h;
    poly->v3 = v + h;
    poly->u0 = u;
    poly->u2 = u;
    poly->u1 = u + w;
    poly->u3 = u + w;
    poly->tpage = tex->tpage;
    poly->clut = tex->clut;
}
void brf_800DE0F4(work, name, poly, x0, y0, x1, y2, abe, idx)
Work     *work;
int       name;
POLY_FT4 *poly;
int       x0;
int       y0;
int       x1;
int       y2;
int       abe;
int       idx;
{
    DG_TEX       *tex;
    unsigned char ch;
    int           glyph;

    ch = name;
    glyph = brf_800CD734(ch);
    tex = brf_800CD7DC(work, ch);
    if (ch == ' ')
    {
        work->field_A9B6[idx] = 0;
    }
    else
    {
        work->field_A9B6[idx] = 1;
    }

    brf_800DDDE8(work, poly, x0, y0, x1, y2, abe);

    {
        int width;
        int left;
        int right;
        int top;
        int height;
        int bottom;

        width = tex->w + 1;
        height = tex->h + 1;
        left = tex->off_x + width * glyph / 27;
        right = tex->off_x + width * (glyph + 1) / 27;
        top = tex->off_y;
        bottom = top + height;

        poly->u0 = left;
        poly->v0 = top;
        poly->u1 = right;
        poly->v1 = top;
        poly->u2 = left;
        poly->v2 = bottom;
        poly->u3 = right;
        poly->v3 = bottom;
    }
    poly->tpage = tex->tpage;
    poly->clut = tex->clut;
}
void brf_800DE270(int a0, POLY_F4 *poly, int x0, int y0, int x1, int y2, int abe, int gray)
{
    setPolyF4(poly);
    poly->x0 = x0;
    poly->y0 = y0;
    poly->y1 = y0;
    poly->x2 = x0;
    setRGB0(poly, gray, gray, gray);
    poly->x1 = x1;
    poly->y2 = y2;
    poly->x3 = x1;
    poly->y3 = y2;
    SetSemiTrans(poly, abe);
}
extern const char brf_dword_800E2408[];
extern const char brf_dword_800E2414[];
extern const char brf_dword_800E2420[];
extern const char brf_dword_800E2428[];
extern const char brf_dword_800E2430[];
extern const char brf_dword_800E2434[];
extern const char brf_dword_800E2438[];
extern const char brf_dword_800E243C[];
extern const char brf_dword_800E2440[];

void brf_800DE2E0(Work *work)
{
    int i;
    int j;
    int no;
    POLY_FT4 *p0, *p1, *poly;
    POLY_F4 *flat;

    no = work->field_A588;
    work->field_24 = GM_MakePrim(0x812, 2, 0, 0);
    work->field_2C = GM_MakePrim(0x812, 15, 0, 0);
    work->field_20 = GM_MakePrim(0x80E, 5, 0, 0);
    work->field_28 = GM_MakePrim(0x812, brf_dword_800C3508[no], 0, 0);
    work->field_30 = GM_MakePrim(0x812, 200, 0, 0);
    p0 = (POLY_FT4 *)work->field_24->packs[0];
    p1 = (POLY_FT4 *)work->field_24->packs[1];
    j = 0;
    brf_800DDE5C((int)work, GV_StrCode(brf_dword_800E2408), p0, -127, -104, 127, 88, 0, 1, 1);
    p0++;
    brf_800DDE5C((int)work, GV_StrCode(brf_dword_800E2408), p1, -127, -104, 127, 88, 0, 1, 1);
    setRGB0(p1, 120, 120, 120);
    p1++;
    work->field_A595[j++] = 6;
    brf_800DDE5C((int)work, GV_StrCode(brf_dword_800E2414), p0, -160, -104, 160, 88, 1, 2, 1);
    setRGB0(p0, 64, 64, 64);
    brf_800DDE5C((int)work, GV_StrCode(brf_dword_800E2414), p1, -160, -104, 160, 88, 1, 2, 1);
    setRGB0(p1, 48, 48, 48);
    work->field_A595[j] = 4;
    flat = work->field_A510;
    i = 0;
    brf_800DE270((int)work, flat, -160, -112, -127, 112, 0, 0);
    flat++;
    work->field_A590[i++] = 4;
    brf_800DE270((int)work, flat, 127, -112, 160, 112, 0, 0);
    flat++;
    work->field_A590[i++] = 4;
    brf_800DE270((int)work, flat, -127, 73, 127, 112, 0, 0);
    flat++;
    work->field_A590[i++] = 4;
    brf_800DE270((int)work, flat, -127, -112, 127, -104, 0, 0);
    flat++;
    work->field_A590[i++] = 4;
    brf_800DE270((int)work, flat, -160, -112, 160, 112, 0, 0);
    setRGB0(flat, 59, 46, 52);
    work->field_A590[i] = 0;
    i = 0;
    poly = &work->field_34[i];
    brf_800DDE5C((int)work, GV_StrCode(brf_dword_800E2420), poly, -140, -80, -104, -70, 1, 0, 1);
    setRGB0(poly, 255, 208, 208);
    work->field_A9A7[i++] = 2;
    poly = &work->field_34[i];
    brf_800DDE5C((int)work, GV_StrCode(brf_dword_800E2428), poly, -150, -80, -94, -69, 1, 0, 1);
    setRGB0(poly, 255, 208, 208);
    work->field_A9A7[i++] = 0;
    poly = &work->field_34[i];
    brf_800DE004((int)work, GV_StrCode(brf_dword_800E1D58), poly, -94, -80, -86, -69, 1, 3);
    setRGB0(poly, 255, 208, 208);
    work->field_A9A7[i++] = 0;
    poly = &work->field_34[i];
    brf_800DDE5C((int)work, GV_StrCode(brf_dword_800E2430), poly, -150, -65, -142, -54, 1, 0, 1);
    setRGB0(poly, 255, 208, 208);
    work->field_A9A7[i++] = 0;
    poly = &work->field_34[i];
    brf_800DDE5C((int)work, GV_StrCode(brf_dword_800E2434), poly, -142, -65, -134, -54, 1, 0, 1);
    setRGB0(poly, 255, 208, 208);
    work->field_A9A7[i++] = 0;
    poly = &work->field_34[i];
    brf_800DE004((int)work, GV_StrCode(brf_dword_800E1D5C), poly, -134, -65, -126, -54, 1, 10);
    setRGB0(poly, 255, 208, 208);
    work->field_A9A7[i++] = 0;
    poly = &work->field_34[i];
    brf_800DE004((int)work, GV_StrCode(brf_dword_800E1D5C), poly, -126, -65, -118, -54, 1, 10);
    setRGB0(poly, 255, 208, 208);
    work->field_A9A7[i++] = 0;
    poly = &work->field_34[i];
    brf_800DDE5C((int)work, GV_StrCode(brf_dword_800E2438), poly, -113, -65, -105, -54, 1, 0, 1);
    setRGB0(poly, 255, 208, 208);
    work->field_A9A7[i++] = 0;
    poly = &work->field_34[i];
    brf_800DDE5C((int)work, GV_StrCode(brf_dword_800E2434), poly, -105, -65, -97, -54, 1, 0, 1);
    setRGB0(poly, 255, 208, 208);
    work->field_A9A7[i++] = 0;
    poly = &work->field_34[i];
    brf_800DE004((int)work, GV_StrCode(brf_dword_800E1D5C), poly, -97, -65, -89, -54, 1, 10);
    setRGB0(poly, 255, 208, 208);
    poly++;
    work->field_A9A7[i++] = 0;
    brf_800DE004((int)work, GV_StrCode(brf_dword_800E1D5C), poly, -89, -65, -81, -54, 1, 10);
    setRGB0(poly, 255, 208, 208);
    work->field_A9A7[i++] = 0;
    poly = &work->field_34[i];
    brf_800DDE5C((int)work, GV_StrCode(brf_dword_800E243C), poly, -76, -65, -68, -54, 1, 0, 1);
    setRGB0(poly, 255, 208, 208);
    work->field_A9A7[i++] = 0;
    poly = &work->field_34[i];
    brf_800DDE5C((int)work, GV_StrCode(brf_dword_800E2434), poly, -68, -65, -60, -54, 1, 0, 1);
    setRGB0(poly, 255, 208, 208);
    work->field_A9A7[i++] = 0;
    poly = &work->field_34[i];
    brf_800DE004((int)work, GV_StrCode(brf_dword_800E1D5C), poly, -60, -65, -52, -54, 1, 10);
    setRGB0(poly, 255, 208, 208);
    work->field_A9A7[i++] = 0;
    poly = &work->field_34[i];
    brf_800DE004((int)work, GV_StrCode(brf_dword_800E1D5C), poly, -52, -65, -44, -54, 1, 10);
    setRGB0(poly, 255, 208, 208);
    work->field_A9A7[i++] = 0;
    poly = work->field_85CC;
    for (i = 0; i < 200; i++)
    {
        brf_800DDE5C((int)work, GV_StrCode(brf_dword_800E2440), poly, i - 160, i, i, i + 1, 1, 1, 1);
        poly++;
        work->field_A8DF[i] = 0;
    }
}

const char brf_dword_800E23E4[36] = "Memory for Texture Free Finish!\n";
const char brf_dword_800E2408[12] = "colorbar";
const char brf_dword_800E2414[12] = "scanline";
const char brf_dword_800E2420[8] = "play";
const char brf_dword_800E2428[8] = "camera";
const char brf_dword_800E2430[4] = "x";
const char brf_dword_800E2434[4] = "dot";
const char brf_dword_800E2438[4] = "y";
const char brf_dword_800E243C[4] = "z";
const char brf_dword_800E2440[8] = "b_line1";
const char brf_dword_800E2448[12] = "a_back_d";
const char brf_dword_800E2454[16] = "b_face_angry_u";
const char brf_dword_800E2464[24] = "liquid_simon_waku";

typedef struct BrfPageDescriptor {
    short type, abe, x0, y0, x1, y2;
    int texture;
} BrfPageDescriptor;
typedef struct BrfGlyphRow {
    int length;
    unsigned char *text;
} BrfGlyphRow;
extern BrfPageDescriptor *brf_dword_800C48E0[];
extern BrfGlyphRow brf_dword_800C4CFC[];
extern BrfGlyphRow brf_dword_800C4E3C[];
extern BrfGlyphRow brf_dword_800C4EBC[];
extern BrfGlyphRow brf_dword_800C4ED4[];
extern BrfGlyphRow brf_dword_800C4EDC[];
extern BrfGlyphRow brf_dword_800C4F1C[];
extern const char brf_dword_800E2448[];
extern const char brf_dword_800E2454[];
extern const char brf_dword_800E2464[];
void brf_800DECF8(Work *work, int page)
{
    POLY_FT4 *poly;
    BrfPageDescriptor *desc;
    int idx, i, len, row, k;
    int type, x0, y0, x1, y2, abe, tex;

    poly = work->field_28C;
    for (idx = 0; idx < brf_dword_800C3508[page]; idx++)
    {
        desc = &brf_dword_800C48E0[page][idx];
        type = desc->type;
        x0 = desc->x0;
        y0 = desc->y0;
        x1 = desc->x1;
        y2 = desc->y2;
        abe = desc->abe;
        tex = desc->texture;
        switch (type)
        {
        case 1:
            brf_800DDE5C((int)work, tex, poly, x0, y0, x1, y2, abe, 0, 0);
            break;
        case 2:
            brf_800DDD78((int)work, poly, x0, y0, x1, y2, abe);
            break;
        case 3:
            brf_800DDE5C((int)work, tex, poly, x0, y0, x1, y2, abe, 1, 0);
            break;
        case 4:
            row = 0;
            len = brf_dword_800C4CFC[row].length;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_dword_800C4CFC[row].text[i], poly,
                    i * 8 + (33), 40, (i + 1) * 8 + (33), 51, 1, idx);
                poly++;
                work->field_A597[idx] = 0;
                idx++;
            }
            row++;
            len = brf_dword_800C4CFC[row].length;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_dword_800C4CFC[row].text[i], poly,
                    i * 8 + (29), 54, (i + 1) * 8 + (29), 65, 1, idx);
                poly++;
                work->field_A597[idx] = 0;
                idx++;
            }
            row++;
            for (k = 0; k < 38; k++, row++)
            {
                len = brf_dword_800C4CFC[row].length;
                for (i = 0; i < len; i++)
                {
                    brf_800DE0F4(work, brf_dword_800C4CFC[row].text[i], poly,
                        i * 8 + (-150), 20, (i + 1) * 8 + (-150), 31, 1, idx);
                    poly++;
                    work->field_A597[idx] = 0;
                    idx++;
                }
            }
            break;
        case 5:
            row = 0;
            len = brf_dword_800C4E3C[row].length;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_dword_800C4E3C[row].text[i], poly,
                    i * 8 + (-85), 40, (i + 1) * 8 + (-85), 51, 1, idx);
                poly++;
                work->field_A597[idx] = 0;
                idx++;
            }
            row++;
            len = brf_dword_800C4E3C[row].length;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_dword_800C4E3C[row].text[i], poly,
                    i * 8 + (-109), 54, (i + 1) * 8 + (-109), 65, 1, idx);
                poly++;
                work->field_A597[idx] = 0;
                idx++;
            }
            row++;
            for (k = 0; k < 14; k++, row++)
            {
                len = brf_dword_800C4E3C[row].length;
                for (i = 0; i < len; i++)
                {
                    brf_800DE0F4(work, brf_dword_800C4E3C[row].text[i], poly,
                        i * 8 + (-56), 20, (i + 1) * 8 + (-56), 31, 1, idx);
                    poly++;
                    work->field_A597[idx] = 0;
                    idx++;
                }
            }
            break;
        case 6:
            len = brf_dword_800C4EBC[0].length;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_dword_800C4EBC[0].text[i], poly,
                    i * 8 + (17), 40, (i + 1) * 8 + (17), 51, 1, idx);
                poly++;
                work->field_A597[idx] = 0;
                idx++;
            }
            len = brf_dword_800C4EBC[1].length;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_dword_800C4EBC[1].text[i], poly,
                    i * 8 + (45), 54, (i + 1) * 8 + (45), 65, 1, idx);
                poly++;
                work->field_A597[idx] = 0;
                idx++;
            }
            len = brf_dword_800C4EBC[2].length;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_dword_800C4EBC[2].text[i], poly,
                    i * 8 + (-113), 40, (i + 1) * 8 + (-113), 51, 1, idx);
                poly++;
                work->field_A597[idx] = 0;
                idx++;
            }
            tex = GV_StrCode(brf_dword_800E21C8);
            brf_800DDE5C((int)work, tex, poly, -127, -104, 127, 0, 0, 0, 0);
            poly++;
            work->field_A597[idx] = 0;
            idx++;
            tex = GV_StrCode(brf_dword_800E2448);
            brf_800DDE5C((int)work, tex, poly, -127, -104, 127, 0, 0, 0, 0);
            work->field_A597[idx] = 0;
            break;
        case 7:
            row = 0;
            len = brf_dword_800C4ED4[row].length;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_dword_800C4ED4[row].text[i], poly,
                    i * 8 + (33), 55, (i + 1) * 8 + (33), 66, 1, idx);
                poly++;
                work->field_A597[idx] = 0;
                idx++;
            }
            break;
        case 8:
            row = 0;
            len = brf_dword_800C4EDC[row].length;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_dword_800C4EDC[row].text[i], poly,
                    i * 8 + (-89), 34, (i + 1) * 8 + (-89), 45, 1, idx);
                poly++;
                work->field_A597[idx] = 0;
                idx++;
            }
            row++;
            len = brf_dword_800C4EDC[row].length;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_dword_800C4EDC[row].text[i], poly,
                    i * 8 + (-89), 49, (i + 1) * 8 + (-89), 60, 1, idx);
                poly++;
                work->field_A597[idx] = 0;
                idx++;
            }
            row++;
            len = brf_dword_800C4EDC[row].length;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_dword_800C4EDC[row].text[i], poly,
                    i * 8 + (-33), 34, (i + 1) * 8 + (-33), 45, 1, idx);
                poly++;
                work->field_A597[idx] = 0;
                idx++;
            }
            row++;
            len = brf_dword_800C4EDC[row].length;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_dword_800C4EDC[row].text[i], poly,
                    i * 8 + (53), 34, (i + 1) * 8 + (53), 45, 1, idx);
                poly++;
                work->field_A597[idx] = 0;
                idx++;
            }
            row++;
            len = brf_dword_800C4EDC[row].length;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_dword_800C4EDC[row].text[i], poly,
                    i * 8 + (45), 49, (i + 1) * 8 + (45), 60, 1, idx);
                poly++;
                work->field_A597[idx] = 0;
                idx++;
            }
            row++;
            len = brf_dword_800C4EDC[row].length;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_dword_800C4EDC[row].text[i], poly,
                    i * 8 + (-21), 34, (i + 1) * 8 + (-21), 45, 1, idx);
                poly++;
                work->field_A597[idx] = 0;
                idx++;
            }
            row++;
            len = brf_dword_800C4EDC[row].length;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_dword_800C4EDC[row].text[i], poly,
                    i * 8 + (-97), 34, (i + 1) * 8 + (-97), 45, 1, idx);
                poly++;
                work->field_A597[idx] = 0;
                idx++;
            }
            row++;
            len = brf_dword_800C4EDC[row].length;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_dword_800C4EDC[row].text[i], poly,
                    i * 8 + (-89), 49, (i + 1) * 8 + (-89), 60, 1, idx);
                poly++;
                work->field_A597[idx] = 0;
                idx++;
            }
            tex = GV_StrCode(brf_dword_800E2454);
            brf_800DDE5C((int)work, tex, poly, -127, -104, 127, 0, 0, 0, 0);
            poly++;
            work->field_A597[idx] = 0;
            idx++;
            break;
        case 9:
            tex = GV_StrCode(brf_dword_800E2464);
            brf_800DDE5C((int)work, tex, poly, 18, 27, 54, 70, 1, 0, 0);
            poly++;
            work->field_A597[idx] = 0;
            idx++;
            tex = GV_StrCode(brf_dword_800E2464);
            brf_800DDE5C((int)work, tex, poly, 76, 27, 112, 70, 1, 0, 0);
            poly++;
            work->field_A597[idx] = 0;
            idx++;
            tex = GV_StrCode(brf_dword_800E1DF0);
            brf_800DDE5C((int)work, tex, poly, -127, -104, 127, 0, 1, 0, 0);
            poly++;
            work->field_A597[idx] = 0;
            idx++;
            tex = GV_StrCode(brf_dword_800E1DE4);
            brf_800DDE5C((int)work, tex, poly, -127, 0, 127, 88, 1, 0, 0);
            poly++;
            work->field_A597[idx] = 0;
            idx++;
            row = 0;
            len = brf_dword_800C4F1C[row].length;
            for (i = 0; i < len; i++)
            {
                brf_800DE0F4(work, brf_dword_800C4F1C[row].text[i], poly,
                    i * 8 + (-113), 54, (i + 1) * 8 + (-113), 65, 1, idx);
                poly++;
                work->field_A597[idx] = 0;
                idx++;
            }
            row++;
            for (k = 0; k < 34; k++, row++)
            {
                len = brf_dword_800C4F1C[row].length;
                for (i = 0; i < len; i++)
                {
                    brf_800DE0F4(work, brf_dword_800C4F1C[row].text[i], poly,
                        i * 8 + (-60), 10, (i + 1) * 8 + (-60), 21, 1, idx);
                    poly++;
                    work->field_A597[idx] = 0;
                    idx++;
                }
            }
            break;
        }
        poly++;
        work->field_A597[idx] = 0;
    }
    work->field_AD20 = ((short **)&brf_dword_800C4CB0)[work->field_A588][1];
    work->field_AD54 = ((short **)&brf_dword_800C4CB0)[work->field_A588][2];
    work->field_AD58 = ((short **)&brf_dword_800C4CB0)[work->field_A588][3];
    work->field_AD50 = 2;
}


void brf_800DE2E0(Work *work);
void brf_800DECF8(Work *work, int a1);

int brf_800DFCF8(Work *work, int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9) // GetResources
{
    work->field_AD10 = p2;
    work->field_AD0C = (int *)p3;
    work->pad = &GV_PadData[2];
    work->field_AD04 = p1;
    work->field_AD28 = 0;
    work->field_AD5C = 0;
    work->field_ADB0 = 0;
    work->field_ADB8 = 0x64;
    work->field_ADC4 = 0;
    GM_CurrentMap = p1;
    work->field_A588 = p5;
    work->field_AD08 = (void *)p4;
    work->field_AD14 = p7;
    work->field_AD18 = (int *)p8;
    work->field_AD1C = (void **)p9;
    brf_800DE2E0(work);
    brf_800DECF8(work, p5);
    return 0;
}

extern const char brf_dword_800E24A0[];

void *NewBriefingGraph(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8)
{
    Work *work;

    work = GV_NewActor(GV_ACTOR_USER, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(work, brf_800DDC40, brf_800DDCA8, brf_dword_800E24A0);
        if (brf_800DFCF8(work, arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }
    }
    return (void *)work;
}

const char brf_dword_800E24A0[12] = "b_graph.c";
