#include "game/game.h"
#include "menu/radio.h"
#include "libgcl/libgcl.h"
#include "libdg/libdg.h"

extern DG_CHANL DG_Chanls[];
extern char exe_name[];

extern int rank_dword_800E1978;
extern int rank_dword_800E197C_array[];
extern int rank_dword_800CB334_array[];
extern int rank_dword_800CB454;
extern int rank_dword_800E1998;
extern int rank_dword_800E59F0;
extern int rank_dword_800E59F4;
extern int rank_dword_800E199C_array[];
extern int rank_dword_800CB458_array[];
extern signed char rank_800CB554[];
extern int rank_dword_800E59A8_array[];
extern int rank_dword_800E59C8_array[];
extern int rank_dword_800E19A8;
extern int rank_dword_800E39A8;
extern const char rank_dword_800E0894[];

void rank_800D0E4C( void *a0 )
{
    int *p = (int *)rank_dword_800E1978;
    int *base = &rank_dword_800E1978;

    rank_dword_800E1978 = (int)p + 8;
    ( (char *)p )[ 3 ] = 1;
    p[ 1 ] = ( ( *(int *)( (char *)a0 + 8 ) >> 3 ) & 0x60 ) | 0xE100061F;
    p[ 0 ] = ( p[ 0 ] & 0xFF000000 ) | ( *(int *)base[ 1 ] & 0xFFFFFF );
    *(int *)base[ 1 ] = ( *(int *)base[ 1 ] & 0xFF000000 ) | ( (int)p & 0xFFFFFF );
}
void rank_800D0ECC( char *str, int flag )
{
    char     *p;
    MenuPrim *prim;
    int      *vars;
    int       x;
    u_long   *ot;
    int       clut;
    int       c;
    int       u;
    int       v;
    int       w;
    int       idx;
    char     *tbl;
    SPRT     *sprt;
    POLY_FT4 *poly;

    p    = str;
    prim = (MenuPrim *)&rank_dword_800E1978;
    vars = &rank_dword_800E1998;
    x    = vars[ 0 ];
    ot   = prim->ot;
    clut = vars[ 3 ];

    while ( *p )
    {
        c = *p | 0x20;
        if ( (unsigned)( c - '0' ) < 10 )
        {
            u = ( c - '0' ) * 8;
            v = 0xF8;
            w = 9;
        }
        else if ( (unsigned)( c - 'a' ) < 26 )
        {
            if ( c == 'i' )
            {
                x += ( flag + 1 ) * 3;
                u = 0x40;
                v = 0xF2;
                w = 6;
            }
            else
            {
                u = ( c - 'a' ) * 8;
                v = 0xF2;
                w = 9;
            }
        }
        else if ( c == ' ' )
        {
            x += ( flag + 1 ) * 9;
            goto next;
        }
        else
        {
            idx = 0;
            for ( tbl = (char *)( rank_dword_800CB334_array + 65 ); ; tbl += 2, idx += 8 )
            {
                if ( *tbl == c )
                {
                    if ( c == '!' || c == ':' || c == '[' || c == ']' )
                    {
                        x += ( flag + 1 ) * 3;
                        u = idx + 0x50;
                        v = 0xF8;
                        w = 6;
                    }
                    else
                    {
                        u = idx + 0x50;
                        v = 0xF8;
                        w = 9;
                    }
                    break;
                }
            }
        }

        if ( flag == 0 )
        {
            _NEW_PRIM( sprt, prim );
            *sprt = *(SPRT *)rank_dword_800E59A8_array;
            *(int *)&sprt->r0 = clut;
            sprt->x0 = x;
            sprt->y0 = vars[ 1 ];
            sprt->u0 = u;
            sprt->v0 = v;
            x += w;
            addPrim( ot, sprt );
        }
        else
        {
            _NEW_PRIM( poly, prim );
            *poly = *(POLY_FT4 *)rank_dword_800E59C8_array;
            *(int *)&poly->r0 = clut;
            poly->x0 = x;
            poly->y0 = vars[ 1 ];
            poly->x1 = x + 17;
            poly->y1 = vars[ 1 ];
            poly->x2 = x;
            poly->y2 = vars[ 1 ] + 12;
            poly->x3 = x + 17;
            poly->y3 = vars[ 1 ] + 12;
            poly->u0 = u;
            poly->v0 = v;
            poly->u1 = u + 7;
            poly->v1 = v;
            poly->u2 = u;
            poly->v2 = v + 5;
            poly->u3 = u + 7;
            poly->v3 = v + 5;
            poly->tpage = ( ( vars[ 2 ] >> 3 ) & 0x60 ) | 0x1F;
            x += w * 2;
            addPrim( ot, poly );
        }
next:
        p++;
    }
}

void rank_800D11EC( void )
{
    menu_draw_triangle( (MenuPrim *)&rank_dword_800E1978, (Menu_Triangle *)&rank_dword_800CB454 );
}

void rank_800D1218( int a0, int a1, int a2 )
{
    int *vars;

    vars = &rank_dword_800E1998;
    vars[ 0 ] = a0;
    vars[ 1 ] = a1;
    vars[ 2 ] = a2;
}

void rank_800D1230( char *name, int flag )
{
    char buf[0x40];
    int *vars;

    sprintf( buf, name );
    vars = &rank_dword_800E1998;
    rank_800D0ECC( buf, flag );
    if ( flag == 0 )
    {
        rank_800D0E4C( vars );
    }
}
void rank_800D128C( int a0, int a1, int a2, int a3 )
{
    int *vars;
    int  packed;
    int  code;

    vars = &rank_dword_800E1998;

    if ( a3 != 0 )
        goto nonzero;

    packed = a0 | ( a1 << 8 ) | ( a2 << 16 );
    code = 0x64000000;
    goto combine;

nonzero:
    packed = a0 | ( a1 << 8 ) | ( a2 << 16 );
    code = 0x2C000000;

combine:
    vars[ 3 ] = packed | code;
}
void rank_800D12D0( void )
{
    short buf[ 4 ];
    char *sprt;
    char *poly;
    int  *p;

    buf[ 0 ] = 0x3D0;
    buf[ 1 ] = 0x1FF;
    buf[ 2 ] = 0x10;
    buf[ 3 ] = 1;

    sprt = (char *)rank_dword_800E59A8_array;
    sprt[ 0xD ]  = 0xF2;
    *(short *)( sprt + 0x10 ) = 8;
    *(short *)( sprt + 0x12 ) = 6;
    sprt[ 3 ]    = 4;
    *(int *)( sprt + 4 )   = 0x80808080;
    sprt[ 0xC ]  = 0;
    sprt[ 7 ]    = 0x64;
    *(short *)( sprt + 0xE ) = 0x7FFD;

    poly = (char *)rank_dword_800E59C8_array;
    poly[ 3 ]    = 9;
    *(int *)( poly + 4 ) = 0x80808080;
    poly[ 7 ]    = 0x2C;
    *(short *)( poly + 0xE ) = 0x7FFD;

    p = &rank_dword_800E1978;
    {
        int addr = (int)&rank_dword_800E19A8;
        p[ 3 ] = addr;
        p[ 4 ] = addr + 0x2000;
    }
}
void rank_800D1380( void )
{
    MenuPrim *prim;

    prim = (MenuPrim *)&rank_dword_800E1978;
    prim->ot = DG_Chanl( 1 )->ot[ GV_Clock ];
    prim->next = prim->buf[ GV_Clock ];
}
void rank_800D13B8( char *a0, int a1 )
{
    RECT  rect;
    char *s2;
    char *s0;
    int  *arr;
    int   i3;

    i3 = a1 * 3;
    s2 = a0 + ( ( i3 * 4 - a1 ) * 4 + 0x10 );
    if ( *(int *)( a0 + 4 ) + 0x15 >= 0x200 )
    {
        *(int *)( a0 + 4 )   = 0x100;
        *(int *)( a0 )       = 0x380;
        *(int *)( a0 + 0xC ) = 0x114;
        *(int *)( a0 + 8 )   = *(int *)( a0 );
    }

    s0 = a0 + a1 * 0xE0;

    rect.x = *(unsigned short *)( a0 );
    rect.y = *(unsigned short *)( a0 + 4 );
    rect.w = 0x40;
    rect.h = 0x15;

    *(short *)( s0 + 0x50C ) = *(unsigned short *)( a0 );
    *(short *)( s0 + 0x50E ) = *(unsigned short *)( a0 + 4 );

    *(int *)( a0 + 4 ) += 0x15;
    font_init_kcb( s2, &rect, *(int *)( a0 + 8 ), *(int *)( a0 + 0xC ) );

    *(short *)( s0 + 0x510 ) = *(unsigned short *)( a0 + 8 );
    *(short *)( s0 + 0x512 ) = *(unsigned short *)( a0 + 0xC );
    *(int *)( a0 + 0xC ) += 0x15;

    font_set_kcb( s2, -1, -1, 0, 6, 2, 0 );
    font_set_buffer( s2, GV_AllocMemory( 2, font_get_buffer_size( s2 ) ) );
    arr = rank_dword_800CB458_array + 3;
    font_set_color( s2, 0, arr[ i3 + 2 ], 0 );
    font_clut_update( s2 );
}
void rank_800D152C( char *a0, int a1 )
{
    char *s2;
    char *s1;
    char *s0;
    char *str;
    int  *arr;
    int   v;

    s2  = a0 + a1 * 0xE0;
    str = *(char **)( s2 + 0x4FC );
    if ( str == NULL )
    {
        return;
    }

    s1 = a0 + ( a1 * 0x2C + 0x10 );
    font_print_string( s1, str );
    font_update( s1 );
    font_clut_update( s1 );
    *(short *)( s2 + 0x508 ) = *(unsigned char *)( s1 + 7 );
    *(short *)( s2 + 0x50A ) = *(short *)( s1 + 0x1E ) - 1;

    arr = &rank_dword_800CB458_array[ 3 + a1 * 3 ];
    if ( arr[ 0 ] == 0 )
    {
        *(short *)( s2 + 0x504 ) = *(short *)( (char *)arr + 4 );
        *(short *)( s2 + 0x506 ) = *(short *)( (char *)arr + 6 );
    }
    else if ( arr[ 0 ] == 1 )
    {
        *(short *)( s2 + 0x504 ) = *(short *)( (char *)arr + 4 ) - ( *(unsigned char *)( s1 + 7 ) >> 1 );
        *(short *)( s2 + 0x506 ) = *(short *)( (char *)arr + 6 ) - ( *(short *)( s1 + 0x1E ) / 2 );
    }

        s0 = a0 + a1 * 0xE0;
    *(int *)( s0 + 0x4FC )   = 0;
    *(short *)( s0 + 0x500 ) = 1;
}

typedef struct {
    SPRT    sprt[ 10 ];
    char   *string;
    short   active;
    short   pad;
    short   x, y;
    short   w, h;
    short   u, v;
    u_short cx, cy;
} RankD1670Text;

typedef struct {
    char          pad0[ 0x434 ];
    RankD1670Text text[ 24 ];
    DR_TPAGE      tpage[ 3 ];
} RankD1670Work;

static inline void rank_AddTpage( RankD1670Work *work, u_long *ot, int found, int i )
{
    int       tp;
    DR_TPAGE *tpage;

    if ( found != 0 )
    {
        tp = getTPage( 0, 0, 832 + i * 64, 256 );
        tpage = &work->tpage[ i ];
        setDrawTPage( tpage, 1, 0, tp );
        addPrim( ot, tpage );
    }
}

void rank_800D1670( RankD1670Work *work, u_long *ot )
{
    int            count;
    int            found;
    int            i, j, k;
    SPRT          *sprt;
    SPRT          *sprt2;

    count = 0;
    for ( i = 0; i < 2; i++ )
    {
        found = 0;
        for ( j = 0; j < 12; j++ )
        {
            if ( work->text[ count ].active == 1 )
            {
                found = 1;

                sprt = &work->text[ count ].sprt[ GV_Clock ];
                LSTORE( 0x808080, &sprt->r0 );
                LCOPY( &work->text[ count ].x, &sprt->x0 );
                LCOPY( &work->text[ count ].w, &sprt->w );
                setUV0( sprt, 0, work->text[ count ].v );
                setClut( sprt, work->text[ count ].cx, work->text[ count ].cy );
                setSprt( sprt );
                addPrim( ot, sprt );

                sprt2 = &work->text[ count ].sprt[ GV_Clock * 4 + 2 ];
                for ( k = 0; k < 8; k += 2 )
                {
                    *sprt2 = *sprt;
                    LSTORE( 0x64000000, &sprt2->r0 );
                    sprt2->x0 += rank_800CB554[ k ];
                    sprt2->y0 += rank_800CB554[ k + 1 ];
                    addPrim( ot, sprt2 );
                    sprt2++;
                }

                count++;
            }
        }

        rank_AddTpage( work, ot, found, i );
    }

    if ( found )
    {
        found = (int)ot & ~(int)ot;
    }
    else
    {
        found = (int)ot & ~(int)ot;
    }
    rank_AddTpage( work, ot, found, i );
}
void rank_800D1988( char *a0, int a1, int a2 )
{
    KCB *s0 = (KCB *)( a0 + ( a1 * 44 + 16 ) );

    font_set_color( s0, 0, a2, 0 );
    font_clut_update( s0 );
}

void *rank_800D19D8( KCB *kcb )
{
    return kcb->cbuffer;
}

void rank_800D19E4( char *work )
{
    int i;

    for ( i = 0; i < *(int *)( work + 0x430 ); i++ )
    {
        rank_800D1988( work, i, 0 );
    }
}

void rank_800D1A40( char *a0, int a1 )
{
    rank_800D1988( a0 + 0x30, a1, 0x6739 );
}


/* Move a pocket-station window node to (a2, a3) and shift the attached
   panels by the same delta.  a1 selects the panel layout: 0 updates the
   horizontal pair, any other value the diagonal pair.  The one-shot blocks
   are a scheduler barrier, as in the rest of this overlay: the origin read
   stays ahead of the delta reads, which is the order retail emits. */
void rank_800D1A64( short *p, int a1, int a2, int a3 )
{
    if ( a1 == 0 )
    {
        int x0;
        int y0;
        int dx;
        int dy;
        int nx;
        int ny;

        do
        {
            x0 = p[ 4 ];
        }
        while ( 0 );

        do
        {
            y0 = p[ 5 ];
            dx = p[ 0x10 ];
            dy = p[ 0x11 ];
            p[ 4 ] = a2;
            p[ 5 ] = a3;
            p[ 9 ] = a3;
            p[ 0xC ] = a2;
            dx -= x0;
            dy -= y0;
            nx = a2 + dx;
            ny = a3 + dy;
            p[ 8 ] = nx;
            p[ 0xD ] = ny;
            p[ 0x10 ] = nx;
            p[ 0x11 ] = ny;
        }
        while ( 0 );
        return;
    }

    {
        int x0;
        int y0;
        int dx;
        int dy;
        int nx;
        int ny;

        do
        {
            x0 = p[ 4 ];
        }
        while ( 0 );

        do
        {
            y0 = p[ 5 ];
            dx = p[ 0x16 ];
            dy = p[ 0x17 ];
            p[ 4 ] = a2;
            p[ 5 ] = a3;
            p[ 0xB ] = a3;
            p[ 0x10 ] = a2;
            dx -= x0;
            dy -= y0;
            nx = a2 + dx;
            ny = a3 + dy;
            p[ 0xA ] = nx;
            p[ 0x11 ] = ny;
            p[ 0x16 ] = nx;
            p[ 0x17 ] = ny;
        }
        while ( 0 );
    }
}

int rank_800D1AF4( int id )
{
    int  cnt;
    int  cnt2;
    int  new_var;
    int *node;
    int *new_var3;
    int *old;
    int *new_var2;
    int *v0;
    int *hp;

    cnt = rank_dword_800E59F0;
    if ( cnt == 8 )
    {
        return 0;
    }
    node = (int *)GV_Malloc( 0x2C );
    if ( node == NULL )
    {
        return 0;
    }
    GV_ZeroMemory( node, 0x2C );

    hp  = &rank_dword_800E59F4;
    new_var3 = (int *)*hp;
    new_var = rank_dword_800E59F0;
    cnt2 = new_var;
    old = new_var3;
    v0  = node;
    v0[ 1 ] = 0;
    v0[ 0 ] = 0;
    *hp = (int)v0;
    cnt2 += 1;
    new_var2 = old;
    v0[ 1 ] = (int)new_var2;
    old[ 0 ] = (int)v0;
    rank_dword_800E59F0 = cnt2;
    return (int)v0;
}

void rank_800D1B78( int *node )
{
    int *next;

    if ( node == (int *)rank_dword_800E59F4 )
    {
        next = (int *)node[ 1 ];
        rank_dword_800E59F4 = (int)next;
        next[ 0 ] = 0;
    }
    else
    {
        int *prev = (int *)node[ 0 ];
        prev[ 1 ] = node[ 1 ];
        prev = (int *)node[ 1 ];
        prev[ 0 ] = node[ 0 ];
    }

    if ( (unsigned short)node[ 9 ] < 128 )
    {
        GV_DelayedFree( (void *)node[ 8 ] );
    }
    GV_DelayedFree( node );
    rank_dword_800E59F0--;
}

void *rank_800D1C10( int count, int flag )
{
    int size;

    size = 0x34;
    if ( flag == 0 )
    {
        size = 0x28;
    }

    return GV_Malloc( count * size );
}

int rank_800D1C44(char *packs, int gt4, int tex_id, int x, int y, int abe)
{
  DG_TEX *tex;
  int x1;
  int y1;
  unsigned short u0;
  u_char w;
  u_char v0;
  u_char h;
  unsigned long clut;
  int m;
  m = tex_id & 0xFFFF;
  tex = DG_GetTexture(m);
  if (tex == 0)
  {
    return -1;
  }
  x1 = (x + tex->w) + 1;
  y1 = (y + tex->h) + 1;
  if (gt4 == 0)
  {
    packs[3] = 9;
    packs[7] = 0x2C;
    u0 = tex->off_x;
    w = tex->w;
    v0 = tex->off_y;
    do
    {
      h = tex->h;
      w = u0 + w;
      w += 1;
      packs[0xD] = v0;
      packs[0x15] = v0;
      do { v0 = v0 + h; v0 += 1; packs[0xC] = u0; } while (0);
      packs[0x14] = w;
      packs[0x1C] = u0;
      packs[0x1D] = v0;
      packs[0x24] = w;
      packs[0x25] = v0;
      *((short *) (packs + 0x16)) = tex->tpage;
      clut = tex->clut;
      *((short *) (packs + 0x8)) = x;
      *((short *) (packs + 0xA)) = y;
      *((short *) (packs + 0x10)) = x1;
      *((short *) (packs + 0x12)) = y;
      *((short *) (packs + 0x18)) = x;
      *((short *) (packs + 0x1A)) = y1;
      *((short *) (packs + 0x20)) = x1;
      *((short *) (packs + 0x22)) = y1;
    }
    while (0);
    *((short *) (packs + 0xE)) = clut;
    if (abe != 0)
    {
      packs[7] = packs[7] | 0x2;
    }
    else
    {
      packs[7] = packs[7] & (~0x2);
    }
  }
  else
  {
    packs[3] = 0xC;
    packs[7] = 0x3C;
    u0 = tex->off_x;
    w = tex->w;
    v0 = tex->off_y;
    do
    {
      h = tex->h;
      w = u0 + w;
      w += 1;
      packs[0xD] = v0;
      packs[0x19] = v0;
      v0 = v0 + h;
      v0 += 1;
      packs[0xC] = u0;
      packs[0x18] = w;
      packs[0x24] = u0;
      packs[0x25] = v0;
      packs[0x30] = w;
      packs[0x31] = v0;
      *((short *) (packs + 0x1A)) = tex->tpage;
      clut = tex->clut;
      *((short *) (packs + 0x8)) = x;
      *((short *) (packs + 0xA)) = y;
      *((short *) (packs + 0x14)) = x1;
      *((short *) (packs + 0x16)) = y;
      *((short *) (packs + 0x20)) = x;
      *((short *) (packs + 0x22)) = y1;
      *((short *) (packs + 0x2C)) = x1;
      *((short *) (packs + 0x2E)) = y1;
    }
    while (0);
    *((short *) (packs + 0xE)) = clut;
    if (abe != 0)
    {
      packs[7] = packs[7] | 0x2;
    }
    else
    {
      packs[7] = packs[7] & (~0x2);
    }
  }
  return 0;
}

int rank_800D1E00( char *packs, int gt4, int tex_id, int y, int abe )
{
    DG_TEX *tex;
    int     x0;
    int     x1;
    int     y1;
    u_char  wt;
    u_char  u0;
    u_char  w;
    u_char  w1;
    u_char  v0;
    u_char  h;
    u_short clut;
    int     m;

    m   = tex_id & 0xFFFF;
    tex = DG_GetTexture( m );
    wt  = tex->w;
    x0  = -(wt >> 1);
    x1  = x0 + wt + 1;
    y1  = y + tex->h + 1;
    if ( tex == 0 )
    {
        return -1;
    }

    if ( gt4 == 0 )
    {
        packs[3] = 9;
        packs[7] = 0x2C;
        u0 = tex->off_x;
        w  = tex->w;
        v0 = tex->off_y;
        do
        {
            h  = tex->h;
            w1 = u0 + w;
            w1 += 1;
            packs[0xD]  = v0;
            packs[0x15] = v0;
            v0 = v0 + h;
            v0 += 1;
            packs[0xC]  = u0;
            packs[0x14] = w1;
            packs[0x1C] = u0;
            packs[0x1D] = v0;
            packs[0x24] = w1;
            packs[0x25] = v0;
        }
        while ( 0 );
        *(short *)( packs + 0x16 ) = *(short *)( (char *)tex + 0x4 );
        clut = *(u_short *)( (char *)tex + 0x6 );
        *(short *)( packs + 0x8 )  = x0;
        *(short *)( packs + 0xA )  = y;
        *(short *)( packs + 0x10 ) = x1;
        *(short *)( packs + 0x12 ) = y;
        *(short *)( packs + 0x18 ) = x0;
        *(short *)( packs + 0x1A ) = y1;
        *(short *)( packs + 0x20 ) = x1;
        *(short *)( packs + 0x22 ) = y1;
        *(short *)( packs + 0xE )  = clut;
        if ( abe != 0 )
        {
            packs[7] = packs[7] | 0x2;
        }
        else
        {
            packs[7] = packs[7] & ~0x2;
        }
    }
    else
    {
        packs[3] = 0xC;
        packs[7] = 0x3C;
        u0 = tex->off_x;
        w  = tex->w;
        v0 = tex->off_y;
        do
        {
            h  = tex->h;
            w1 = u0 + w;
            w1 += 1;
            packs[0xD]  = v0;
            packs[0x19] = v0;
            v0 = v0 + h;
            v0 += 1;
            packs[0xC]  = u0;
            packs[0x18] = w1;
            packs[0x24] = u0;
            packs[0x25] = v0;
            packs[0x30] = w1;
            packs[0x31] = v0;
        }
        while ( 0 );
        *(short *)( packs + 0x1A ) = *(short *)( (char *)tex + 0x4 );
        clut = *(u_short *)( (char *)tex + 0x6 );
        *(short *)( packs + 0x8 )  = x0;
        *(short *)( packs + 0xA )  = y;
        *(short *)( packs + 0x14 ) = x1;
        *(short *)( packs + 0x16 ) = y;
        *(short *)( packs + 0x20 ) = x0;
        *(short *)( packs + 0x22 ) = y1;
        *(short *)( packs + 0x2C ) = x1;
        *(short *)( packs + 0x2E ) = y1;
        *(short *)( packs + 0xE )  = clut;
        if ( abe != 0 )
        {
            packs[7] = packs[7] | 0x2;
        }
        else
        {
            packs[7] = packs[7] & ~0x2;
        }
    }
    return 0;
}
void rank_800D1FC0( char *work, int a1, int a2 )
{
    char *p;

    if ( *(int *)( work + 0x1998 ) != 8 )
    {
        p = work;
        p += *(int *)( work + 0x1998 ) * 4;
        *(short *)( p + 0x199C ) = a1;
        p = work;
        p += *(int *)( work + 0x1998 ) * 4;
        *(short *)( p + 0x199E ) = a2;
        ( *(int *)( work + 0x1998 ) )++;
    }
}
void rank_800D2004( char *work )
{
    unsigned short *update;
    char           *iter;
    int             i;

    update = (unsigned short *)( work + 0x199C );
    i = 0;
    if ( *(int *)( work + 0x1998 ) > 0 )
    {
        do
        {
            for ( iter = (char *)rank_dword_800E59F4; iter; iter = *(char **)( iter + 4 ) )
            {
                if ( *(unsigned short *)( iter + 0x24 ) == update[ 0 ] )
                {
                    *(short *)( iter + 0x26 ) = update[ 1 ];
                    break;
                }
            }
            update += 2;
        } while ( *(int *)( work + 0x1998 ) > ++i );
    }
    *(int *)( work + 0x1998 ) = 0;
}

int rank_800D2078( int proc_id, long *argv, int argc )
{
    GCL_ARGS  args;
    GCL_ARGS *pArgs;

    pArgs = NULL;
    if ( argc )
    {
        pArgs = &args;
        args.argc = argc;
        args.argv = argv;
    }

    return GCL_ExecProc( proc_id, pArgs );
}

void *rank_800D20B0( int a0, int a1, int a2, int a3 )
{
    char *work;
    void *buf;

    work = (char *)rank_800D1AF4( a0 );
    if ( !work )
    {
        return 0;
    }

    *(short *)( work + 0x10 ) = a1;
    work[ 0x12 ] = a2;
    work[ 0x1C ] = a3;

    if ( a1 > 0 )
    {
        buf = rank_800D1C10( a1, a2 );
        if ( !buf )
        {
            return 0;
        }

        *(int *)( work + 0x20 ) = (int)buf;
    }

    *(short *)( work + 0x24 ) = a0;
    return work;
}

char *rank_800D2144( int id )
{
    char *iter;

    for ( iter = (char *)rank_dword_800E59F4; iter; iter = *(char **)( iter + 4 ) )
    {
        if ( *(unsigned short *)( iter + 0x24 ) == id )
        {
            return iter;
        }
    }

    return 0;
}

void rank_800D2188( int id, int mask )
{
    unsigned short *flags;

    flags = (unsigned short *)( rank_800D2144( id ) + 0x1E );
    *flags |= mask;
}

void rank_800D21BC( unsigned char *a0, unsigned int a1 )
{
    unsigned int v0;

    v0 = a0[ 7 ];
    v0 &= 2;
    v0 |= 0x2C;
    v0 <<= 24;
    a1 |= v0;
    *(unsigned int *)( a0 + 4 ) = a1;
}

void rank_800D21DC( void *work )
{
    long arg;

    arg = 0;
    rank_800D2078( *(int *)( (char *)work + 0x19D8 ), &arg, 1 );
    GV_DestroyActor( work );
}
static inline int inline_fn( int arg0, int arg1 )
{
    return arg0 + arg1;
}

void rank_800D2218(POLY_FT4 *packs, int tex_id, int abe, int rot)
{
    DG_TEX *tex;
    POLY_FT4 *new_var;
    tex = DG_GetTexture(tex_id);
    if (!tex)
    {
      printf(rank_dword_800E0894, tex_id);
      return;
    }
    ((P_TAG *) packs)->len = (u_char) 9;
    packs->code = 0x2C;
    switch (rot)
    {
      case 0:
      {
        int x = tex->off_x;
        int w = tex->w;
        int y = tex->off_y;
        int h = tex->h;
        int u1;
        int v2;
        u1 = inline_fn(x, w);
        u1 += 1;
        do
        {
          packs->v0 = y;
          packs->v1 = y;
        }
        while (0);
        v2 = inline_fn(y, h);
        v2 += 1;
        packs->u0 = x;
        packs->u1 = u1;
        packs->u2 = x;
        packs->v2 = v2;
        packs->u3 = u1;
        packs->v3 = v2;
        packs->tpage = tex->tpage;
        packs->clut = tex->clut;
        break;
      }

      case 1:
      {
        int x = tex->off_x;
        int w = tex->w;
        int y = tex->off_y;
        int h = tex->h;
        int u1;
        int v2;
        do
        {
          u1 = inline_fn(x, w);
          u1 += 1;
          packs->v0 = y;
          packs->v1 = y;
          v2 = inline_fn(y, h);
          packs->u0 = x;
          packs->u1 = u1;
          packs->u2 = x;
        }
        while (0);
        packs->v2 = v2;
        packs->u3 = u1;
        packs->v3 = v2;
        packs->tpage = tex->tpage;
        packs->clut = tex->clut;
        break;
      }

      case 2:
      {
        int x = tex->off_x;
        int w = tex->w;
        int y = tex->off_y;
        int h = tex->h;
        unsigned short u1;
        int v2;
        u1 = inline_fn(x, w);
        packs->v0 = y;
        packs->v1 = y;
        v2 = inline_fn(y, h);
        v2 += 1;
        packs->u0 = x;
        new_var = packs;
        new_var->u1 = u1;
        new_var->u2 = x;
        new_var->v2 = v2;
        new_var->u3 = u1;
        packs->v3 = v2;
        packs->tpage = tex->tpage;
        packs->clut = tex->clut;
        break;
      }

      case 3:
      {
        int x = tex->off_x;
        int w = tex->w;
        int y = tex->off_y;
        int h = tex->h;
        int u1;
        int v2;
        u1 = inline_fn(x, w);
        do
        {
          packs->v0 = y;
        }
        while (0);
        do
        {
          packs->v1 = y;
          v2 = inline_fn(y, h);
        }
        while (0);
        packs->u0 = x;
        packs->u1 = u1;
        packs->u2 = x;
        packs->v2 = v2;
        packs->u3 = u1;
        packs->v3 = v2;
        packs->tpage = tex->tpage;
        packs->clut = tex->clut;
        break;
      }

    }

    if (abe)
    {
      packs->code |= 0x02;
    }
    else
    {
      packs->code &= ~0x02;
    }
}

void rank_800D23F0( void )
{
    /* do nothing */
}

void rank_800D23F8( int *work )
{
    if ( work[ 9 ] == 0 )
    {
        rank_800D2188( 0, 4 );
    }
}

void rank_800D2428( int *work )
{
    if ( work[ 9 ] == 0 )
    {
        rank_800D2188( 0, 1 );
    }
}

void rank_800D2458( int *a0, int a1, int a2 )
{
    if ( a0[ 9 ] != 0 )
    {
        return;
    }
    if ( a2 & 0x1000 )
    {
        a0[ 0xA ] = 0;
        a0[ 0xB ] = 4;
        return;
    }
    if ( a2 & 0x4000 )
    {
        a0[ 0xA ] = 1;
        a0[ 0xB ] = 4;
        return;
    }
    if ( a2 & 0x8000 )
    {
        a0[ 0xA ] = 2;
        a0[ 0xB ] = 4;
        return;
    }
    if ( a2 & 0x2000 )
    {
        a0[ 0xA ] = 3;
        a0[ 0xB ] = 4;
        return;
    }
    if ( a1 & 0x1000 )
    {
        if ( a0[ 0xA ] == 0 )
        {
            a0[ 0xB ] += 1;
            return;
        }
    }
    if ( a1 & 0x4000 )
    {
        if ( a0[ 0xA ] == 1 )
        {
            a0[ 0xB ] += 1;
            return;
        }
    }
    if ( a1 & 0x8000 )
    {
        if ( a0[ 0xA ] == 2 )
        {
            a0[ 0xB ] += 1;
            return;
        }
    }
    if ( a1 & 0x2000 )
    {
        if ( a0[ 0xA ] == 3 )
        {
            a0[ 0xB ] += 1;
            return;
        }
    }
    a0[ 0xA ] = -1;
    a0[ 0xB ] = 0;
    return;
}

void rank_800D2544( int *work )
{
    if ( work[ 9 ] == 0 )
    {
        rank_800D2188( 0, 2 );
    }
}

void rank_800D2574( char *work )
{
    int s0;
    int s1;

    if ( *(int *)( work + 0x19C0 ) & 0x1000 )
    {
        return;
    }

    s0 = *(unsigned short *)*(int *)( work + 0x19BC );
    s1 = *(unsigned short *)( *(int *)( work + 0x19BC ) + 2 );

    if ( s0 != 0 )
    {
        rank_800D23F0();
    }
    if ( s1 & 0x800 )
    {
        rank_800D23F8( work );
        return;
    }
    if ( s0 & 0xF000 )
    {
        rank_800D2458( work, s0, s1 );
        return;
    }
    if ( s1 & 0x20 )
    {
        rank_800D2428( work );
        return;
    }
    if ( s1 & 0x40 )
    {
        rank_800D2544( work );
    }
}

void rank_800D263C( void )
{
    /* do nothing */
}

void rank_800D2644(int cx, int cy, int w, int h, int color, int flag)
{
  volatile POLY_FT4 *pp;
  char *r;
  int i;
  int inner;
  int outer;
  int x0;
  int y0;
  int x1;
  int y1;
  int x2;
  int x3;
  int y2;
  int y3;
  r = rank_800D2144(1);
  r = *((char **) (r + 0x20));
  outer = 8;
  inner = 0;
  if (flag == 1)
  {
    outer = 6;
    inner = 2;
    i = 0;
    pp = (POLY_FT4 *) r;
  }
  else
  {
    i = 0;
    pp = (POLY_FT4 *) r;
  }
  do
  {
    x0 = cx - outer;
    y0 = cy - outer;
    x1 = cx + inner;
    y1 = cy + inner;
  }
  while (0);
  do
  {
    x3 = cx + w;
    x2 = x3 - inner;
    x3 = x3 + outer;
    y3 = cy + h;
    y2 = y3 - inner;
    y3 = y3 + outer;
  }
  while (0);
  pp[0].x0 = x0;
  pp[0].y0 = y0;
  pp[0].x1 = x1;
  pp[0].y1 = y0;
  pp[0].x2 = x0;
  pp[0].y2 = y1;
  pp[0].x3 = x1;
  pp[0].y3 = y1;
  pp[1].x0 = x2;
  pp[1].y0 = y0;
  pp[1].x1 = x3;
  pp[1].y1 = y0;
  pp[1].x2 = x2;
  pp[1].y2 = y1;
  pp[1].x3 = x3;
  pp[1].y3 = y1;
  pp[2].x0 = x0;
  pp[2].y0 = y2;
  pp[2].x1 = x1;
  pp[2].y1 = y2;
  pp[2].x2 = x0;
  pp[2].y2 = y3;
  pp[2].x3 = x1;
  pp[2].y3 = y3;
  do
  {
    pp[3].x0 = x2;
    pp[3].y0 = y2;
    pp[3].x1 = x3;
    pp[3].y1 = y2;
    pp[3].x2 = x2;
    pp[3].y2 = y3;
    pp[3].x3 = x3;
    pp[3].y3 = y3;
    pp[4].x0 = x1;
    pp[4].y0 = y0;
    pp[4].x1 = x2;
    pp[4].y1 = y0;
    pp[4].x2 = x1;
    pp[4].y2 = y1;
    pp[4].x3 = x2;
    pp[4].y3 = y1;
    pp[5].x0 = x1;
    pp[5].y0 = y2;
    pp[5].x1 = x2;
    pp[5].y1 = y2;
    pp[5].x2 = x1;
    pp[5].y2 = y3;
    pp[5].x3 = x2;
    pp[5].y3 = y3;
    pp[6].x0 = x0;
    pp[6].y0 = y1;
    pp[6].x1 = x1;
    pp[6].y1 = y1;
    pp[6].x2 = x0;
    pp[6].y2 = y2;
    pp[6].x3 = x1;
    pp[6].y3 = y2;
    pp[7].x0 = x2;
    pp[7].y0 = y1;
    pp[7].x1 = x3;
    pp[7].y1 = y1;
    pp[7].x2 = x2;
    pp[7].y2 = y2;
    pp[7].x3 = x3;
    pp[7].y3 = y2;
    pp[8].x0 = x1;
    pp[8].y0 = y1;
    pp[8].x1 = x2;
    pp[8].y1 = y1;
    pp[8].x2 = x1;
    pp[8].y2 = y2;
    pp[8].x3 = x2;
    pp[8].y3 = y2;
    do
    {
      pp->r0 = color;
      pp->g0 = color;
      pp->b0 = color;
      pp++;
      i++;
    }
  while (i < 9);
  }
  while (0);
}


void rank_800D2830( int arg0 )
{
    char *ptr;

    ptr = rank_800D2144( 1 );
    ptr[ 0x13 ] = 1;
    ptr[ 0x1C ] = arg0;
}

void rank_800D2864( void )
{
    char *ptr;

    ptr = rank_800D2144( 1 );
    ptr[ 0x13 ] = 0;
}

int rank_800D2888( unsigned char *str, int n )
{
    int i;
    int found;

    if ( n == 0 )
        return 0;

    found = 0;
    for ( i = 0; i < n; i++ )
    {
        if ( str[ i ] != ' ' )
            found = 1;
    }
    return found;
}
extern const char rank_dword_800E0930[];
extern const char rank_dword_800E0938[];
extern const char rank_dword_800E0940[];
extern const char rank_dword_800E0948[];
extern const char rank_dword_800E0950[];
extern const char rank_dword_800E0958[];
extern const char rank_dword_800E0960[];
extern const char rank_dword_800E0968[];
extern const char rank_dword_800E0970[];
extern const char rank_dword_800E0978[];
const char rank_dword_800E07E8[] = {0x0, 0x0, 0x0, 0x0};
const char rank_dword_800E07EC[] = " ";
const char rank_dword_800E07F0[] = "?";
const char rank_dword_800E07F4[] = "!";
const char rank_dword_800E07F8[] = "]";
const char rank_dword_800E07FC[] = "[";
const char rank_dword_800E0800[] = ":";
const char rank_dword_800E0804[] = "9";
const char rank_dword_800E0808[] = "8";
const char rank_dword_800E080C[] = "7";
const char rank_dword_800E0810[] = "6";
const char rank_dword_800E0814[] = "5";
const char rank_dword_800E0818[] = "4";
const char rank_dword_800E081C[] = "3";
const char rank_dword_800E0820[] = "2";
const char rank_dword_800E0824[] = "1";
const char rank_dword_800E0828[] = "0";
const char rank_dword_800E082C[] = "Z";
const char rank_dword_800E0830[] = "Y";
const char rank_dword_800E0834[] = "X";
const char rank_dword_800E0838[] = "W";
const char rank_dword_800E083C[] = "V";
const char rank_dword_800E0840[] = "U";
const char rank_dword_800E0844[] = "T";
const char rank_dword_800E0848[] = "S";
const char rank_dword_800E084C[] = "R";
const char rank_dword_800E0850[] = "Q";
const char rank_dword_800E0854[] = "P";
const char rank_dword_800E0858[] = "O";
const char rank_dword_800E085C[] = "N";
const char rank_dword_800E0860[] = "M";
const char rank_dword_800E0864[] = "L";
const char rank_dword_800E0868[] = "K";
const char rank_dword_800E086C[] = "J";
const char rank_dword_800E0870[] = "I";
const char rank_dword_800E0874[] = "H";
const char rank_dword_800E0878[] = "G";
const char rank_dword_800E087C[] = "F";
const char rank_dword_800E0880[] = "E";
const char rank_dword_800E0884[] = "D";
const char rank_dword_800E0888[] = "C";
const char rank_dword_800E088C[] = "B";
const char rank_dword_800E0890[] = "A";
const char rank_dword_800E0894[] = "texture %d not found\n";


const char rank_dword_800E08AC[] = "cam_name_entry_l";
const char rank_dword_800E08C0[] = "cam_name_entry_r";
const char rank_dword_800E08D4[] = "cam_name";
const char rank_dword_800E08E0[] = "d3_sp_Pocke_head";
const char rank_dword_800E08F4[] = "-";
const char rank_dword_800E08F8[] = "--------";
const char rank_dword_800E0904[] = {0x0, 0x0, 0x0, 0x0};

typedef struct RankD28D4Elem
{
    char   pad_0[ 0xC ];
    short  field_C;
    short  field_E;
    char   pad_10[ 3 ];
    char   field_13;
    int    field_14;
    int    field_18;
    short  field_1C;
    short  field_1E;
    int    field_20;
    int    field_24;
    int    field_28;
} RankD28D4Elem;

typedef struct RankD28D4Work
{
    char  pad_0[ 0x28 ];
    int   field_28;
    int   field_2C;
    char  pad_30[ 0x1998 ];
    int   field_19C8;
    int   field_19CC;
    int   field_19D0;
    int   field_19D4;
    char  pad_19D8[ 4 ];
    char  field_19DC[ 8 ];
    int   field_19E4;
    int   field_19E8;
    int   field_19EC;
    int   field_19F0;
    int   field_19F4;
    int   field_19F8;
    int   field_19FC;
} RankD28D4Work;

void rank_800D28D4( RankD28D4Work *work, RadioFileModeStruElem *pElem_ )
{
    RankD28D4Elem *pElem = (RankD28D4Elem *)pElem_;
    int            s4;
    int            s1;
    char          *s5;
    int           *s0;
    int            s0_val;

    s1 = pElem->field_28;
    pElem->field_13 = 1;
    s4 = pElem->field_C;
    pElem->field_C++;
    s5 = (char *)pElem->field_20;
    pElem->field_E++;

    switch ( pElem->field_14 )
    {
    case 0:
        if ( s4 == 0 )
        {
            int s1v = 0xC, s0v = 1;
            rank_800D1C44( s5, 0, GV_StrCode( rank_dword_800E08AC ), -0x80, s1v, s0v );
            rank_800D1C44( s5 + 0x28, 0, GV_StrCode( rank_dword_800E08C0 ), 0, s1v, s0v );
            rank_800D1C44( s5 + 0x50, 0, GV_StrCode( rank_dword_800E08D4 ), -0x80, -0x51, s0v );
            rank_800D21BC( (unsigned char *)s5, 0 );
            rank_800D21BC( (unsigned char *)s5 + 0x28, 0 );
            rank_800D21BC( (unsigned char *)s5 + 0x50, 0 );
            rank_800D1E00( s5 + 0x78, 0, GV_StrCode( rank_dword_800E08E0 ), -0x28, 0 );
            if ( work->field_19F8 == 0 )
            {
                rank_800D21BC( (unsigned char *)s5 + 0x78, 0x748956 );
                *(char *)&GM_PDA_ClearRank = ( (char *)&rank_dword_800CB458_array[ 51 ] )[ (unsigned char)*(char *)&GM_PDA_ClearRank ];
                GM_SeSet2( 0, 0x3F, 0x20 );
                pElem->field_28 = 0;
            }
            else
            {
                rank_800D21BC( (unsigned char *)s5 + 0x78, 0 );
                pElem->field_28 = 0;
            }
        }
        if ( s4 < 9 )
        {
            rank_800D1A64( (short *)( s5 + 0x78 ), 0, -0x48, -0x28 - ( ( s4 - 8 ) * -84 ) / 8 );
        }
        if ( s4 != 8 )
        {
            break;
        }
        pElem->field_14 = 1;
        goto reset_counter;
    case 1:
        if ( s4 == 0 )
        {
            work->field_19F4 = 1;
            if ( work->field_19F8 == 1 || work->field_19FC == 1 )
            {
                rank_800D2830( 2 );
                rank_800D2644( 0x23, 0x5A, 0x1B, 0xE, 0xFF, 1 );
            }
            work->field_28 = -1;
        }
        if ( work->field_19F8 == 0 )
        {
            if ( *(char *)&GM_PDA_ClearRank == 0 )
            {
                rank_800D1A40( (char *)work, 0xE );
            }
            else
            {
                rank_800D1A40( (char *)work, 0xA );
            }
            if ( work->field_19FC == 0 )
            {
                rank_800D1A40( (char *)work, 1 );
            }
            else
            {
                rank_800D1A40( (char *)work, 0xB );
            }
        }
        else
        {
            rank_800D1A40( (char *)work, 0xF );
            rank_800D1A40( (char *)work, 0xB );
        }
        if ( pElem->field_1E & 1 )
        {
            if ( work->field_19F4 == 0 )
            {
                GM_SeSet2( 0, 0x3F, 0x21 );
                GCL_ExecProc( work->field_19CC, 0 );
                GV_DestroyActor( work );
                goto tail;
            }
            GM_SeSet2( 0, 0x3F, 0x20 );
            rank_800D2864();
            if ( work->field_19F8 != 0 )
            {
                GCL_ExecProc( work->field_19D4, 0 );
                GV_DestroyActor( work );
                goto ret;
            }
            work->field_19F8 = 0;
            work->field_19FC = 1;
            if ( rank_800CC104( 0 ) )
            {
                pElem->field_14 = 4;
                goto clear_state;
            }
            if ( rank_800CC104( 1 ) )
            {
                pElem->field_14 = 4;
                goto clear_state;
            }
            pElem->field_14 = 2;
            goto clear_state;
        }
        {
            int dir = work->field_28;
            if ( dir == 3 )
            {
                if ( work->field_19F8 != 0 || work->field_19FC != 0 )
                {
                    if ( work->field_19F4 == 1 )
                    {
                        GM_SeSet2( 0, 0x3F, 0x1F );
                    }
                    work->field_19F4 = 0;
                    rank_800D2644( 0x48, 0x5A, 0x26, 0xE, 0xFF, 1 );
                    goto tail;
                }
            }
            if ( dir != 2 )
            {
                goto tail;
            }
            if ( work->field_19F8 == 0 && work->field_19FC == 0 )
            {
                goto tail;
            }
            if ( work->field_19F4 == 0 )
            {
                GM_SeSet2( 0, 0x3F, 0x1F );
            }
            work->field_19F4 = 1;
            rank_800D2644( 0x23, 0x5A, 0x1B, 0xE, 0xFF, 1 );
            goto tail;
        }
    case 2:
        rank_800D2864();
        rank_800D1A40( (char *)work, 6 );
        rank_800D1A40( (char *)work, 7 );
        if ( pElem->field_1E & 1 )
        {
            GM_SeSet2( 0, 0x3F, 0x20 );
            if ( rank_800CC104( 0 ) )
            {
                pElem->field_14 = 4;
                goto clear_state;
            }
            if ( rank_800CC104( 1 ) )
            {
                pElem->field_14 = 4;
                goto clear_state;
            }
            pElem->field_14 = 3;
            goto clear_state;
        }
        break;
    case 3:
        rank_800D1A40( (char *)work, 0xC );
        rank_800D1A40( (char *)work, 0xD );
        if ( s4 == 0x40 )
        {
            pElem->field_14 = 1;
            goto clear_state;
        }
        break;
    case 4:
        if ( s4 < 9 )
        {
            rank_800D1A64( (short *)( s5 + 0x78 ), 0, -0x48, -0x28 - ( -s4 * -84 ) / 8 );
        }
        if ( s4 == 8 )
        {
            rank_800D21BC( (unsigned char *)s5, 0x748956 );
            rank_800D21BC( (unsigned char *)s5 + 0x28, 0x748956 );
            rank_800D21BC( (unsigned char *)s5 + 0x50, 0x748956 );
            rank_800D21BC( (unsigned char *)s5 + 0x78, 0 );
        }
        if ( (unsigned)( s4 - 8 ) < 9 )
        {
            int i1 = s4 - 0x10;
            int k  = i1 * 3;
            int t  = i1 * 100;
            int q  = t >> 3;
            int d;
            if ( t < 0 )
            {
                t = t + 7;
                q = t >> 3;
            }
            t = 0xC;
            s0_val = t - q;
            rank_800D1A64( (short *)s5, 0, -0x80, s0_val );
            rank_800D1A64( (short *)( s5 + 0x28 ), 0, 0, s0_val );
            d = i1 - ( k * 4 - i1 ) * 4;
            rank_800D1A64( (short *)( s5 + 0x50 ), 0, -0x80, -0x51 - ( d / 8 ) );
        }
        if ( s4 == 0x10 )
        {
            pElem->field_14 = 5;
            goto reset_counter;
        }
        break;
    case 5:
        if ( s4 == 0 )
        {
            rank_800D2830( 2 );
            rank_800D2644( -0x7A, 0x1E, 0xA, 8, 0xFF, 1 );
        }
        rank_800D1A40( (char *)work, 2 );
        s0 = (int *)( (char *)&rank_dword_800CB458_array[ 67 ] + s1 * 28 );
        {
            int pad = (unsigned short)pElem->field_1E;
            int dir = work->field_28;
            if ( pad & 4 )
            {
                if ( s1 == 0x2C )
                {
                    goto do_sel;
                }
                s1 = 0x2C;
                goto reload_and_pos;
            }
            else if ( pad & 2 )
            {
                s1 = 0x2A;
                goto do_sel;
            }
            else if ( pad & 1 )
            {
                if ( *s0 != (int)&rank_dword_800E07E8 )
                {
                    goto name_store;
                }
                goto do_sel;
            }
            else
            {
                goto sel_default;
            }
        do_sel:
            switch ( s1 )
            {
            case 0x2A:
                work->field_19EC--;
                if ( work->field_19EC < 0 )
                {
                    work->field_19EC = 0;
                }
                goto tail;
            case 0x2B:
                work->field_19EC++;
                if ( work->field_19EC >= 8 )
                {
                    work->field_19EC = 7;
                }
                if ( work->field_19EC > work->field_19E8 )
                {
                    work->field_19EC = work->field_19E8;
                }
                goto tail;
            case 0x2C:
                if ( rank_800D2888( (unsigned char *)work->field_19DC, work->field_19E8 ) )
                {
                    GM_SeSet2( 0, 0x3F, 0x20 );
                    pElem->field_14 = 6;
                    goto clear_state;
                }
                goto tail;
            case 0x2D:
                GM_SeSet2( 0, 0x3F, 0x21 );
                pElem->field_14 = 7;
                goto clear_state;
            }
            goto tail;

        name_store:
            {
                int flag;
                GM_SeSet2( 0, 0x3F, 0xB2 );
                work->field_19DC[ work->field_19EC ] = *(char *)*s0;
                flag = 0;
                if ( work->field_19EC == work->field_19E8 )
                {
                    work->field_19F0++;
                    if ( work->field_19F0 >= 9 )
                    {
                        work->field_19F0 = 8;
                    }
                }
                if ( work->field_19EC < 7 )
                {
                    work->field_19EC++;
                }
                else
                {
                    flag = 1;
                }
                if ( work->field_19F0 > work->field_19E8 )
                {
                    work->field_19E8 = work->field_19F0;
                    work->field_19DC[ work->field_19F0 ] = 0;
                }
                if ( flag == 0 )
                {
                    goto tail;
                }
                s1 = 0x2C;
                goto reload_and_pos;
            }

        sel_default:
            if ( dir < 0 )
            {
                goto tail;
            }
            if ( work->field_2C != 4 )
            {
                goto tail;
            }
            {
                int *p = s0 + dir;
                s1 = p[ 3 ];
            }
            GM_SeSet2( 0, 0x3F, 0x67 );
        }
    reload_and_pos:
    s0 = (int *)( (char *)&rank_dword_800CB458_array[ 67 ] + s1 * 28 );
    {
        int w = *(short *)( (char *)s0 + 8 );
        int x0, h0;
        if ( w < 0 )
        {
            w = 0xA;
            h0 = 8;
            x0 = ( *(short *)( (char *)s0 + 4 ) * 14 ) - 0x7A;
            s0_val = ( *(short *)( (char *)s0 + 6 ) * 11 ) + 0x1E;
        }
        else
        {
            h0 = *(short *)( (char *)s0 + 0xA );
            x0 = *(short *)( (char *)s0 + 4 ) - 0x80;
            s0_val = *(short *)( (char *)s0 + 6 ) + 0xC;
        }
        rank_800D2644( x0, s0_val, w, h0, 0xFF, 1 );
    }
    pElem->field_28 = s1;
    work->field_2C = 0;
    goto tail;

    case 6:
        if ( s4 == 0 )
        {
            work->field_19F4 = 1;
            rank_800D2644( 0x10, 0x4E, 0x1B, 0xE, 0xFF, 1 );
            work->field_28 = -1;
        }
        rank_800D1A40( (char *)work, 3 );
        {
            int pad = (unsigned short)pElem->field_1E;
            if ( pad & 2 )
            {
                work->field_19F4 = 0;
                pElem->field_1E |= 1;
                goto chk_19f4;
            }
            if ( pad & 1 )
            {
            chk_19f4:
                if ( work->field_19F4 == 0 )
                {
                    goto state5_blk;
                }
                pElem->field_14 = 8;
                goto clear_state;
            }
        }
        {
            int dir = work->field_28;
            if ( dir == 3 )
            {
                if ( work->field_19F4 == 1 )
                {
                    GM_SeSet2( 0, 0x3F, 0x1F );
                }
                work->field_19F4 = 0;
                rank_800D2644( 0x34, 0x4E, 0x26, 0xE, 0xFF, 1 );
                goto tail;
            }
            if ( dir != 2 )
            {
                goto tail;
            }
            if ( work->field_19F4 == 0 )
            {
                GM_SeSet2( 0, 0x3F, 0x1F );
            }
            work->field_19F4 = 1;
            rank_800D2644( 0x10, 0x4E, 0x1B, 0xE, 0xFF, 1 );
            goto tail;
        }
    case 7:
        if ( s4 == 0 )
        {
            work->field_19F4 = 0;
            rank_800D2644( 0x4B, 0x59, 0x26, 0xE, 0xFF, 1 );
            work->field_28 = -1;
        }
        rank_800D1A40( (char *)work, 4 );
        rank_800D1A40( (char *)work, 5 );
        if ( pElem->field_1E & 1 )
        {
            if ( work->field_19F4 != 0 )
            {
                goto sel_snd20;
            }
        state5_blk:
            pElem->field_14 = 5;
            pElem->field_C = 0;
            pElem->field_28 = 0;
            rank_800D2644( -0x7A, 0x1E, 0xA, 8, 0xFF, 1 );
            work->field_19EC = 0;
            GM_SeSet2( 0, 0x3F, 0x21 );
            goto tail;
        sel_snd20:
            GM_SeSet2( 0, 0x3F, 0x20 );
            GCL_ExecProc( work->field_19CC, 0 );
            GV_DestroyActor( work );
            goto tail;
        }
        {
            int dir = work->field_28;
            if ( dir == 3 )
            {
                if ( work->field_19F4 == 1 )
                {
                    GM_SeSet2( 0, 0x3F, 0x1F );
                }
                work->field_19F4 = 0;
                rank_800D2644( 0x4B, 0x59, 0x26, 0xE, 0xFF, 1 );
                goto tail;
            }
            if ( dir != 2 )
            {
                goto tail;
            }
            if ( work->field_19F4 == 0 )
            {
                GM_SeSet2( 0, 0x3F, 0x1F );
            }
            work->field_19F4 = 1;
            rank_800D2644( 0x26, 0x59, 0x1B, 0xE, 0xFF, 1 );
            goto tail;
        }
    case 8:
        if ( s4 != 0 )
        {
            goto tail;
        }
        {
            strcpy( exe_name + 0x70, work->field_19DC );
            rank_800CBD14( linkvarbuf[ 0 ], (unsigned char)*(char *)&GM_PDA_ClearRank, exe_name + 0x70 );
            GCL_ExecProc( work->field_19D0, 0 );
            pElem->field_14 = 9;
            pElem->field_C = 0;
            linkvarbuf[ 5 ] = -1;
            goto tail;
        }
    case 9:
        {
            int st = linkvarbuf[ 5 ];
            if ( st < 0 )
            {
                goto tail;
            }
            if ( st != 0 )
            {
                goto case9_sel;
            }
        }
        GCL_ExecProc( work->field_19C8, 0 );
        GV_DestroyActor( work );
        goto tail;
    case9_sel:
        rank_800D2830( 2 );
        pElem->field_14 = 7;
        goto clear_state;
    }

    goto tail;

clear_state:
    pElem->field_C = 0;
    goto tail;

reset_counter:
    pElem->field_C = 0;

tail:
    if ( pElem->field_14 >= 5 )
    {
        if ( work->field_19F0 > 0 )
        {
            rank_800D1218( 0x2C, 0x7F, 0x10 );
            rank_800D128C( 0x70, 0xC0, 0x80, 0 );
            rank_800D1230( work->field_19DC, 0 );
            rank_800D1218( 0x58, 0x4A, 0x10 );
            rank_800D128C( 0x70, 0xC0, 0x80, 1 );
            rank_800D1230( work->field_19DC, 1 );
        }
        MENU_Locate( work->field_19EC * 9 + 0x2C, 0x84, 0x10 );
        MENU_Color( 0x70, 0xC0, 0x80 );
        MENU_Printf( rank_dword_800E08F4 );
        MENU_Locate( 0x2C, 0x84, 0x10 );
        MENU_Color( 0x36, 0x69, 0x54 );
        MENU_Printf( rank_dword_800E08F8 );
        rank_800D1218( work->field_19EC * 18 + 0x58, 0x54, 0x10 );
        rank_800D128C( 0x70, 0xC0, 0x80, 1 );
        rank_800D1230( (char *)rank_dword_800E08F4, 1 );
        rank_800D1218( 0x58, 0x54, 0x10 );
        rank_800D128C( 0x36, 0x69, 0x54, 1 );
        rank_800D1230( (char *)rank_dword_800E08F8, 1 );
    }
    pElem->field_1E &= ~7;

ret:
    return;
}
const char rank_dword_800E0930[] = "cur_lu";
const char rank_dword_800E0938[] = "cur_ru";
const char rank_dword_800E0940[] = "cur_ld";
const char rank_dword_800E0948[] = "cur_rd";
const char rank_dword_800E0950[] = "cur_u";
const char rank_dword_800E0958[] = "cur_d";
const char rank_dword_800E0960[] = "cur_l";
const char rank_dword_800E0968[] = "cur_r";
const char rank_dword_800E0970[] = "cur_c";
const char rank_dword_800E0978[] = "ft4 = %d, gt4 = %d\n";
const char rank_dword_800E098C[] = "entry.c";

void rank_800D369C( char *work )
{
    int count;
    int flag;

    count = *(int *)( work + 0x20 );
    flag  = *(int *)( work + 0x24 );

    if ( count <= 999999 )
    {
        *(int *)( work + 0x20 ) = count + 1;
    }

    if ( flag == 0 && count == 0 )
    {
        rank_800D1FC0( work, 0, 1 );
        rank_800D1FC0( work, 1, 1 );
    }
}
void rank_800D3708( char *work )
{
    int   *a3;
    int    a1;
    int   *v0p;
    int   *v1p;
    int   *t3;
    int   *t2;
    int    t4;
    int    v0;
    int    t1;
    char  *a2;
    char  *a0p;
    char  *lim;
    int   *dst;
    int   *src;
    int   *end;
    int    i;
    int    mask;

    a3  = rank_dword_800E59F4;
    a1  = GV_Clock;
    a1  = a1 * 4;
    v0p = (int *)( *(int *)( work + 0x1990 ) + a1 );
    v1p = (int *)( *(int *)( work + 0x1994 ) + a1 );
    t3  = (int *)v0p[ 16 ];
    t2  = (int *)v1p[ 16 ];

    a1 = *(unsigned char *)( work + 0x19C1 ) & 1;
    t4 = a1;
    if ( a3 == 0 )
    {
        return;
    }
    mask = 0xFFFFFF;
    do
    {
        if ( *(u_short *)( (char *)a3 + 0x24 ) >= 0x80 )
        {
            goto next;
        }
        if ( *(unsigned char *)( (char *)a3 + 0x12 ) == 0 )
        {
            a2 = *(char **)( (char *)a3 + 0x20 );
            t1 = 0;
            if ( *(unsigned char *)( (char *)a3 + 0x13 ) && !t4 )
            {
                t1 = *(unsigned char *)( (char *)a3 + 0x1C ) << 8;
            }
            a1 = 0;
            if ( *(u_short *)( (char *)a3 + 0x10 ) != 0 )
            {
                do
                {
                    v0  = t1;
                    end = (int *)( a2 + 0x20 );
                    if ( ( end[ -7 ] & 0xFFFFFF ) == 0 )
                    {
                        v0 = 0;
                    }
                    *(short *)a2 = v0;
                    dst = t3;
                    src = (int *)a2;
                    work = (char *)end;
                    *((POLY_FT4 *) dst) = *((POLY_FT4 *) src);
                    a2 += 0x28;
                    t3 += 10;
                    a1++;
                } while ( a1 < *(u_short *)( (char *)a3 + 0x10 ) );
            }
        }
        else
        {
            a0p = *(char **)( (char *)a3 + 0x20 );
            t1 = 0;
            if ( *(unsigned char *)( (char *)a3 + 0x13 ) && !t4 )
            {
                t1 = *(unsigned char *)( (char *)a3 + 0x1C ) << 8;
            }
            a1 = 0;
            if ( *(u_short *)( (char *)a3 + 0x10 ) != 0 )
            {
                do
                {
                    *(short *)a0p = t1;
                    dst = t2;
                    src = (int *)a0p;
                    work = a0p + 0x30;
                    *((POLY_GT4 *) dst) = *((POLY_GT4 *) src);
                    a0p += 0x34;
                    t2 += 13;
                    a1++;
                } while ( a1 < *(u_short *)( (char *)a3 + 0x10 ) );
            }
        }
next:
        a3 = (int *)a3[ 1 ];
    } while ( a3 != 0 );
}

void rank_800D38D8( char *work )
{
    char *s3;
    int  *s0;

    if ( *(int *)( work + 0x19C0 ) & 1 )
    {
        rank_800D21DC( work );
        return;
    }

    s3 = work + 0x30;
    rank_800D1380();
    rank_800D19E4( s3 );
    rank_800D2574( work );
    rank_800D369C( work );
    rank_800D2004( work );

    s0 = (int *)rank_dword_800E59F4;
    for ( ; s0 != NULL; s0 = (int *)s0[ 1 ] )
    {
        if ( *(unsigned short *)( (char *)s0 + 0x26 ) == 1 )
        {
            ( (void ( * )( char *, int * ) )s0[ 2 ] )( work, s0 );
            if ( *(short *)( (char *)s0 + 0xC ) >= 0x7531 )
            {
                *(short *)( (char *)s0 + 0xC ) = 0x2710;
            }
            if ( *(short *)( (char *)s0 + 0xE ) >= 0x7531 )
            {
                *(short *)( (char *)s0 + 0xE ) = 0x2710;
            }
        }
    }

    rank_800D3708( work );

    if ( *(int *)( work + 0x19C0 ) & 0x10100 )
    {
        rank_800D19E4( s3 );
    }

    rank_800D1670( (RankD1670Work *)s3, (u_long *)DG_ChanlOTag( 1 ) );
}

void rank_800D3A28( char *work )
{
    int   new_var;
    char *node;
    int   i;
    int   v0;
    int   s0;

    if ( rank_dword_800E59F0 > 0 )
    {
        do
        {
            node = (char *)rank_dword_800E59F4;
            rank_800D1B78( (int *)node );
        } while ( rank_dword_800E59F0 > 0 );
    }

    v0 = *(int *)( work + 0x1990 );
    s0 = v0;
    if ( s0 != 0 )
    {
        DG_DequeuePrim( (DG_PRIM *)s0 );
        DG_FreePrim( (DG_PRIM *)s0 );
    }

    v0 = *(int *)( work + 0x1994 );
    new_var = 0;
    s0 = v0;
    i = s0;
    if ( s0 != new_var )
    {
        DG_DequeuePrim( (DG_PRIM *)s0 );
        DG_FreePrim( (DG_PRIM *)i );
    }

    if ( *(int *)( work + 0x460 ) > 0 )
    {
        i = 0;
        do
        {
            GV_FreeMemory( 2, rank_800D19D8( (KCB *)( ( work + 0x40 ) + ( i * 0x2C ) ) ) );
            i++;
        } while ( i < *(int *)( work + 0x460 ) );
    }
}

void rank_800D3B04( char *work )
{
    int   i;
    char *str;
    int  *dst;

    if ( GCL_GetOption( 'p' ) )
    {
        i = 0;
        dst = (int *)( work + 0x19C8 );

        for ( ;; )
        {
            str = GCL_NextStr();

            if ( !str )
            {
                break;
            }

            if ( i == 4 )
            {
                break;
            }

            *dst++ = GCL_StrToInt( str );
            i++;
        }
    }
}
void rank_800D13B8( char *a0, int a1 );
void rank_800D152C( char *a0, int a1 );

int rank_800D3B7C( char *work )
{
    int   i;
    int   lim;
    char *s2;
    char *s0;
    char *opt;

    i   = 0;
    lim = 0;
    s2 = work + 0x30;
    *(int *)s2 = 0x340;
    *(int *)( s2 + 4 ) = 0x100;
    *(int *)( s2 + 8 ) = 0x340;
    *(int *)( s2 + 0xC ) = 0x114;

    GCL_GetOption( 't' );

    lim = 0x18;
    s0 = work + 0x530;
    do
    {
        opt = GCL_NextStr();
        if ( opt == NULL )
        {
            break;
        }
        *(char **)( s0 - 4 ) = GCL_GetString( opt );
        *(short *)s0 = 0;
        rank_800D13B8( s2, i );
        rank_800D152C( s2, i );
        rank_800D1988( s2, i, 0 );
        i++;
        s0 += 0xE0;
    } while ( i != lim );

    *(int *)( s2 + 0x430 ) = i;
    return 0;
}
void *rank_800D20B0( int a0, int a1, int a2, int a3 );
void rank_800D28D4( RankD28D4Work *work, RadioFileModeStruElem *pElem );

int rank_800D3C44( char *work )
{
    char *act;

    act = rank_800D20B0( 0, 4, 0, 2 );
    if ( !act )
    {
        return -1;
    }

    *(void **)( act + 8 ) = rank_800D28D4;
    *(int *)( work + 0x28 ) = -1;
    *(int *)( work + 0x2C ) = 0;
    return 0;
}
int rank_800D3CA4( char *work )
{
    int  *v1;
    int   s0;

    v1 = (int *)rank_800D20B0( 1, 9, 0, 2 );
    if ( v1 == NULL )
    {
        return -1;
    }

    s0 = v1[ 8 ];
    v1[ 2 ] = (int)rank_800D263C;

    rank_800D2218( s0,        GV_StrCode( rank_dword_800E0930 ), 1, 0 );
    rank_800D2218( s0 + 0x28, GV_StrCode( rank_dword_800E0938 ), 1, 0 );
    rank_800D2218( s0 + 0x50, GV_StrCode( rank_dword_800E0940 ), 1, 0 );
    rank_800D2218( s0 + 0x78, GV_StrCode( rank_dword_800E0948 ), 1, 0 );
    rank_800D2218( s0 + 0xA0, GV_StrCode( rank_dword_800E0950 ), 1, 2 );
    rank_800D2218( s0 + 0xC8, GV_StrCode( rank_dword_800E0958 ), 1, 2 );
    rank_800D2218( s0 + 0xF0, GV_StrCode( rank_dword_800E0960 ), 1, 1 );
    rank_800D2218( s0 + 0x118, GV_StrCode( rank_dword_800E0968 ), 1, 1 );
    rank_800D2218( s0 + 0x140, GV_StrCode( rank_dword_800E0970 ), 1, 3 );
    return 0;
}
int rank_800D3E18( char *work )
{
    char    *node;
    int      s1, s2;
    DG_PRIM *s0;
    DG_PRIM *s3;
    DG_PRIM *s4;
    int      v0;

    s1 = s2 = 0;
    for ( node = (char *)rank_dword_800E59F4; node; node = *(char **)( node + 4 ) )
    {
        if ( *(unsigned short *)( node + 0x24 ) < 0x80 )
        {
            if ( *(unsigned char *)( node + 0x12 ) == 0 )
            {
                s1 += *(unsigned short *)( node + 0x10 );
            }
            else
            {
                s2 += *(unsigned short *)( node + 0x10 );
            }
        }
    }

    s3 = s4 = NULL;
    if ( s1 != 0 )
    {
        s0 = DG_MakePrim( 0x812, s1, 0, NULL, NULL );
        if ( s0 != NULL )
        {
            DG_QueuePrim( s0 );
            v0 = GM_CurrentMap;
            *(short *)( (char *)s0 + 0x28 ) = v0;
        }
        *(int *)( work + 0x1990 ) = (int)( s3 = s0 );
    }
    if ( s2 != 0 )
    {
        s0 = DG_MakePrim( 0x814, s2, 0, NULL, NULL );
        if ( s0 != NULL )
        {
            DG_QueuePrim( s0 );
            v0 = GM_CurrentMap;
            *(short *)( (char *)s0 + 0x28 ) = v0;
        }
        *(int *)( work + 0x1994 ) = (int)( s4 = s0 );
    }

    if ( s1 != 0 && s3 == NULL )
    {
        return -1;
    }
    if ( s2 != 0 && s4 == NULL )
    {
        return -1;
    }
    printf( rank_dword_800E0978, s1, s2 );
    return 0;
}
extern const char rank_dword_800E098C[];
void rank_800D38D8( char *work );
void rank_800D3A28( char *work );
int rank_800D3B7C( char *work );
int rank_800D3CA4( char *work );
int rank_800D3E18( char *work );

int rank_800D3F94( char *work, int arg )
{
    int ret;

    GM_CurrentMap = arg;
    rank_800D3B04( work );
    if ( rank_800D3B7C( work ) < 0 ) return -1;
    if ( rank_800D3C44( work ) < 0 ) return -1;
    if ( rank_800D3CA4( work ) < 0 ) return -1;
    ret = rank_800D3E18( work );
    if ( ret < 0 ) return -1;
    *(int *)( work + 0x19BC ) = (int)&GV_PadData[ 2 ];
    if ( GCL_GetOption( 'f' ) )
    {
        *(int *)( work + 0x19F8 ) = GCL_GetNextInt();
    }
    rank_800D12D0();
    *(int *)( work + 0x24 ) = 0;
    rank_800D38D8( work );
    return 0;
}
int rank_800D4044( int a0, int a1 )
{
    void *act;

    rank_dword_800E59F0 = 0;
    GM_GameStatus |= STATE_ALL_OFF;
    rank_dword_800E59F4 = 0;

    act = GV_NewActor( 6, 0x1A00 );
    if ( act )
    {
        GV_SetNamedActor( act, (void *)rank_800D38D8, (void *)rank_800D3A28, rank_dword_800E098C );

        if ( rank_800D3F94( act, a1 ) < 0 )
        {
            GV_DestroyActor( act );
            return 0;
        }
    }

    return (int)act;
}
