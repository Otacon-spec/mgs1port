#include "game/game.h"
#include "libgcl/libgcl.h"
#include "menu/radio.h"
#include "pocket.h"

typedef struct PktBackWork
{
    GV_ACT       actor;
    int          timer;       /* 0x20 */
    int          phase;       /* 0x24 */
    int          field_28;    /* 0x28 */
    DG_PRIM     *prim_ft4;    /* 0x2C */
    DG_PRIM     *prim_gt4;    /* 0x30 */
    int          n_updates;   /* 0x34 */
    PocketUpdate updates[ 8 ];/* 0x38 */
    GV_PAD      *pad;         /* 0x58 */
    int          flags;       /* 0x5C */
    int          field_60;    /* 0x60 */
    int          proc;        /* 0x64 */
    int          field_68;    /* 0x68 */
} PktBackWork;

extern int rank_dword_800E1974;
extern int rank_dword_800E1970;
extern int rank_dword_800CB334_array[];

extern const char rank_dword_800E07DC[];
extern const char rank_dword_800E07D4[];
void GV_Assert( char *file, int line );
void rank_800D090C( PktBackWork *work );
void rank_800D0820( PktBackWork *work );

PocketElem *rank_800CF1F4( int id, int n_prims, int gt4, int sort_z );
void rank_800CF938( PktBackWork *work, PocketElem *elem );
void rank_800CFD00( PktBackWork *work, PocketElem *elem );
void rank_800D0258( PktBackWork *work, PocketElem *elem );
void rank_800D03E8( PktBackWork *work, PocketElem *elem );
void rank_800CFF1C( PocketElem *elem, PocketElem *from );
int rank_800CEF5C( char *p, int gt4, int tex, int x, int y, int abe );

int rank_800CEE0C( void )
{
    int  cnt;
    int  cnt2;
    int  new_var;
    int *node;
    int *old;
    int *v0;
    int *hp;

    cnt = rank_dword_800E1970;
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

    hp  = &rank_dword_800E1974;
    old = (int *)*hp;
    new_var = rank_dword_800E1970;
    cnt2 = new_var;
    v0  = node;
    v0[ 1 ] = 0;
    v0[ 0 ] = 0;
    *hp = (int)v0;
    cnt2 += 1;
    v0[ 1 ] = (int)old;
    old[ 0 ] = (int)v0;
    rank_dword_800E1970 = cnt2;
    return (int)v0;
}

void rank_800CEE90(int *node)
{
    int *next;

    if (node == (int *)rank_dword_800E1974)
    {
        next = (int *)node[1];
        rank_dword_800E1974 = (int)next;
        next[0] = 0;
    }
    else
    {
        int *prev = (int *)node[0];
        prev[1] = node[1];
        prev = (int *)node[1];
        prev[0] = node[0];
    }

    if ((unsigned short)node[9] < 128)
    {
        GV_DelayedFree((void *)node[8]);
    }
    GV_DelayedFree(node);
    rank_dword_800E1970--;
}

void *rank_800CEF28( int count, int flag )
{
    int size;

    size = 0x34;
    if ( flag == 0 )
    {
        size = 0x28;
    }

    return GV_Malloc( count * size );
}

int rank_800CEF5C(char *packs, int gt4, int tex_id, int x, int y, int abe)
{
  int m;
  DG_TEX *tex;
  int x1;
  int y1;
  unsigned short u0;
  u_char w;
  long long new_var;
  u_char v0;
  u_char h;
  unsigned long clut;
  unsigned long clut2;
  m = tex_id & 0xFFFF;
  tex = DG_GetTexture(m);
  clut = (x + tex->w) + 1;
  x1 = clut;
  y1 = (y + tex->h) + 1;
  if (tex == 0)
  {
    return -1;
  }
  if (gt4 == 0)
  {
    packs[3] = 9;
    packs[7] = 0x2C;
    u0 = tex->off_x;
    w = tex->w;
    v0 = tex->off_y;
    h = tex->h;
    do
    {
      new_var = 0x1C;
      clut = h;
      w = u0 + w;
      w += 1;
      packs[0xD] = v0;
      packs[0x15] = v0;
      v0 = v0 + clut;
      v0 += 1;
      packs[0xC] = u0;
      packs[0x14] = w;
      packs[new_var] = u0;
      packs[0x1D] = v0;
      packs[0x24] = w;
      packs[0x25] = v0;
      *((short *) (packs + 0x16)) = tex->tpage;
      clut2 = tex->clut;
      *((short *) (packs + 0x8)) = x;
      *((short *) (packs + 0xA)) = y;
    }
    while (0);
    *((short *) (packs + 0x10)) = x1;
    *((short *) (packs + 0x12)) = y;
    *((short *) (packs + 0x18)) = x;
    *((short *) (packs + 0x1A)) = y1;
    *((short *) (packs + 0x20)) = x1;
    *((short *) (packs + 0x22)) = y1;
    *((short *) (packs + 0xE)) = clut2;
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
      h = (*tex).h;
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
      clut2 = tex->clut;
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
    *((short *) (packs + 0xE)) = clut2;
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
void rank_800CF11C( PktBackWork *work, int id, int active )
{
    if ( work->n_updates != 8 )
    {
        work->updates[ work->n_updates ].id = id;
        work->updates[ work->n_updates ].active = active;
        work->n_updates++;
    }
}
void rank_800CF160( PktBackWork *work )
{
    PocketUpdate *update;
    PocketElem   *iter;
    int           i;

    update = work->updates;
    i = 0;
    if ( work->n_updates > 0 )
    {
        do
        {
            for ( iter = (PocketElem *)rank_dword_800E1974; iter; iter = iter->next )
            {
                if ( iter->id == update->id )
                {
                    iter->active = update->active;
                    break;
                }
            }
            update++;
        } while ( work->n_updates > ++i );
    }
    work->n_updates = 0;
}

void rank_800CF1D4( PocketElem *elem )
{
    elem->sort_on = 0;
    elem->active = 0;
    elem->age = 0;
    elem->time = 0;
    elem->field_18 = 0;
    elem->state = 0;
    elem->input = 0;
}

PocketElem *rank_800CF1F4( int id, int n_prims, int gt4, int sort_z )
{
    PocketElem *elem;
    void       *buf;

    elem = (PocketElem *)rank_800CEE0C();
    if ( !elem )
    {
        return 0;
    }

    elem->n_prims = n_prims;
    elem->gt4 = gt4;
    elem->sort_z = sort_z;

    if ( n_prims > 0 )
    {
        buf = rank_800CEF28( n_prims, gt4 );
        if ( !buf )
        {
            return 0;
        }

        elem->prims = buf;
    }

    elem->id = id;
    return elem;
}
int rank_800CF288( int arg0 )
{
    int range;
    int gap;
    int r;
    int n;

    n = arg0;
    range = 1;
    if ( arg0 >= 2 )
    {
        do
        {
            n /= 2;
            range <<= 1;
        } while ( n >= 2 );
    }
    range <<= 1;
    gap = range - arg0;
    do
    {
        r = GV_RandU( range ) - gap;
    } while ( r < 0 );
    return r;
}
void rank_800CF2F0( char *work, int arg )
{
    unsigned short f = *(unsigned short *)( work + 0x16 );
    int base = f & 0xFFFF;

    *(short *)( work + 0x16 ) = ( base & 0x180 ) | ( ( arg & 3 ) << 5 ) | ( f & 0x10 ) | ( f & 0xF ) | ( base & 0x800 );
}

PocketElem *rank_800CF328( int id )
{
    PocketElem *iter;

    for ( iter = (PocketElem *)rank_dword_800E1974; iter; iter = iter->next )
    {
        if ( iter->id == id )
        {
            return iter;
        }
    }

    return 0;
}

void rank_800CF36C( int id, int mask )
{
    rank_800CF328( id )->input &= ~mask;
}

void rank_800CF3A0( int id )
{
    rank_800CF1D4( rank_800CF328( id ) );
}

void rank_800CF3C8( PktBackWork *work )
{
    GCL_ExecProc( work->proc, NULL );
    GV_DestroyActor( &work->actor );
}

void rank_800CF3FC( int arg0, int arg1, int arg2 )
{
    char *node;
    char *s3;
    char *s4;
    int   s2;
    int   one;

    node = (char *)rank_dword_800E1974;
    s4 = 0;
    s3 = 0;
    one = 1;

    for ( ; node; node = *(char **)( node + 4 ) )
    {
        if ( !node[ 0x13 ] ) continue;
        if ( !( *(u_short *)( node + 0x24 ) < 0x80 ) ) continue;

        if ( node[ 0x12 ] == 1 ) s3 = *(char **)( node + 0x20 );
        else                     s4 = *(char **)( node + 0x20 );

        s2 = *(u_short *)( node + 0x10 );
        s2 -= 1;
        for ( ; s2 >= 0; s2-- )
        {
            if ( node[ 0x12 ] == 1 )
            {
                s3[ 0x04 ] = s3[ 0x04 ] * arg0 / arg1;
                s3[ 0x05 ] = s3[ 0x05 ] * arg0 / arg1;
                s3[ 0x06 ] = s3[ 0x06 ] * arg0 / arg1;
                s3[ 0x10 ] = s3[ 0x10 ] * arg0 / arg1;
                s3[ 0x11 ] = s3[ 0x11 ] * arg0 / arg1;
                s3[ 0x12 ] = s3[ 0x12 ] * arg0 / arg1;
                s3[ 0x1C ] = s3[ 0x1C ] * arg0 / arg1;
                s3[ 0x1D ] = s3[ 0x1D ] * arg0 / arg1;
                s3[ 0x1E ] = s3[ 0x1E ] * arg0 / arg1;
                s3[ 0x28 ] = s3[ 0x28 ] * arg0 / arg1;
                s3[ 0x29 ] = s3[ 0x29 ] * arg0 / arg1;
                s3[ 0x2A ] = s3[ 0x2A ] * arg0 / arg1;
                s3 += 0x34;
            }
            else
            {
                s4[ 0x04 ] = s4[ 0x04 ] * arg0 / arg1;
                s4[ 0x05 ] = s4[ 0x05 ] * arg0 / arg1;
                s4[ 0x06 ] = s4[ 0x06 ] * arg0 / arg1;
                s4 += 0x28;
            }
        }
    }
}
void rank_800CF938( PktBackWork *prim, PocketElem *pElem )
{
    char *p;
    char *p2;
    char *e;
    int   ctr;
    int   color;
    int   i;

    p   = *(char **)( (char *)pElem + 0x20 );
    e   = (char *)pElem;
    ctr = *(short *)( e + 0xC );

    *(unsigned short *)( e + 0xC ) += 1;
    *(unsigned short *)( e + 0xE ) += 1;

    color = 0;

    if ( !( *(unsigned short *)( e + 0x1E ) & 1 ) )
    {
        *(unsigned short *)( e + 0x1E ) |= 1;
    }
    e[ 0x13 ] = 1;

    switch ( *(int *)( e + 0x14 ) )
    {
    case 0:
        if ( ctr == 0 )
        {
            rank_800CEF5C( (char *)p, 0, 0xFBF1, -0xA0, -0x70, 0 );
            rank_800CEF5C( (char *)( p + 0x28 ), 0, 0xFBF7, 0, -0x70, 0 );
            rank_800CEF5C( (char *)( p + 0x50 ), 0, 0xFBF1, 0xA0, -0x70, 0 );
        }
        if ( *(int *)( (char *)prim + 0x5C ) & 0x100000 )
        {
            color = 0x40;
        }
        else
        {
            color = ctr;
        }
        if ( ctr == 0x40 )
        {
            *(int *)( e + 0x14 ) += 1;
        }
        break;

    case 1:
        color = 0x40;
        if ( ctr == 0xA0 )
        {
            rank_800CEF5C( (char *)p, 0, 0xFBF7, -0xA0, -0x70, 0 );
            rank_800CEF5C( (char *)( p + 0x28 ), 0, 0xFBF1, 0, -0x70, 0 );
            rank_800CEF5C( (char *)( p + 0x50 ), 0, 0xFBF7, 0xA0, -0x70, 0 );
            *(short *)( e + 0xC ) = 1;
            *(int *)( e + 0x14 ) += 1;
        }
        break;

    case 2:
        color = 0x40;
        if ( ctr == 0xA0 )
        {
            rank_800CEF5C( (char *)p, 0, 0xFBF1, -0xA0, -0x70, 0 );
            rank_800CEF5C( (char *)( p + 0x28 ), 0, 0xFBF7, 0, -0x70, 0 );
            rank_800CEF5C( (char *)( p + 0x50 ), 0, 0xFBF1, 0xA0, -0x70, 0 );
            *(short *)( e + 0xC ) = 1;
            *(int *)( e + 0x14 ) = 1;
        }
        break;
    }

    i  = 0;
    p2 = p;
    do
    {
        short                   v0;
        unsigned short          v1;
        volatile unsigned short *vs;

        vs = (volatile unsigned short *)p2;
        v0 = vs[ 4 ];
        v1 = vs[ 5 ];
        v1 = vs[ 9 ];
        vs[ 4 ] = v0 - 1;
        v0 = vs[ 8 ];
        v1 = vs[ 0xD ];
        vs[ 8 ] = v0 - 1;
        v0 = vs[ 0xC ];
        v1 = vs[ 0x11 ];
        vs[ 0xC ] = v0 - 1;
        v0 = vs[ 0x10 ];
        *(volatile char *)( p2 + 4 ) = color;
        *(volatile char *)( p2 + 5 ) = color;
        *(volatile char *)( p2 + 6 ) = color;
        vs[ 0x10 ] = v0 - 1;
        i++;
        p2 += 0x28;
    } while ( i < 3 );
}

void rank_800CFBD8( char *packs, DG_TEX *tex, int div, int w, int h )
{
    int qw;
    int qh;
    int th;
    int ox;
    int oy;
    int x0;
    int y0;
    int tw;
    int r;
    int x1;
    int r2;

    qw = w / div;
    qh = h / div;

    tw = tex->w;
    th = tex->h;
    ox = tex->off_x;
    oy = tex->off_y;

    tw += 1;
    th += 1;

    r  = rank_800CF288( tw - qw );
    r2 = rank_800CF288( th - qh );

    x0 = ox + r;
    do {
        y0 = oy + r2;
    } while ( 0 );
    x1 = x0 + qw;

    packs[ 0xD ]  = y0;
    packs[ 0x15 ] = y0;
    y0 += qh;
    packs[ 0xC ]  = x0;
    packs[ 0x14 ] = x1;
    packs[ 0x1C ] = x0;
    packs[ 0x1D ] = y0;
    packs[ 0x24 ] = x1;
    packs[ 0x25 ] = y0;

    *(short *)( packs + 0x16 ) = tex->tpage;
    *(short *)( packs + 0xE )  = tex->clut;
}
void rank_800CFD00( PktBackWork *prim, PocketElem *pElem )
{
    char   *p;
    char   *e;
    int     color;
    int     ctr;
    int     thr;
    int     texid;
    int     one;
    DG_TEX *tex;

    e         = (char *)pElem;
    e[ 0x13 ] = 1;
    ctr       = *(short *)( e + 0xC );
    *(unsigned short *)( e + 0xC ) += 1;
    *(unsigned short *)( e + 0xE ) += 1;
    p         = *(char **)( e + 0x20 );
    color     = 0;
    one       = 1;

    switch ( *(int *)( e + 0x14 ) )
    {
    case 0:
        if ( ctr == 0 )
        {
            tex = DG_GetTexture( 0xFBF1 );
            rank_800CFBD8( p, tex, 6, 0x140, 0x1F4 );
            *(short *)( p + 8 )    = -0xA0;
            *(short *)( p + 0xA )  = -0x70;
            *(short *)( p + 0x10 ) = 0xA0;
            *(short *)( p + 0x12 ) = -0x70;
            *(short *)( p + 0x18 ) = -0xA0;
            *(short *)( p + 0x1A ) = 0x184;
            *(short *)( p + 0x20 ) = 0xA0;
            *(short *)( p + 0x22 ) = 0x184;
            p[ 3 ] = 9;
            p[ 7 ] = 0x2E;
            rank_800CF2F0( p, 2 );
            *(int *)( e + 0x18 ) = 0xFBF1;
        }
        if ( p )
        {
            color = ctr;
            thr   = 0x40;
            goto check;
        }
        else
        {
            color = ctr;
            thr   = 0x40;
            goto check;
        }

    case 1:
        color = 0x40;
        thr   = 0x94;

    check:
        if ( ctr == thr )
        {
            *(short *)( e + 0xC )  = one;
            *(int *)( e + 0x14 )  += 1;
        }
        break;

    case 2:
        thr = 0x40;
        if ( p )
        {
            color = thr - ctr;
        }
        else
        {
            color = thr - ctr;
        }
        if ( ctr == thr )
        {
            tex = DG_GetTexture( *(int *)( e + 0x18 ) );
            rank_800CFBD8( p, tex, 6, 0x140, 0x1F4 );
            *(short *)( p + 8 )    = -0xA0;
            *(short *)( p + 0xA )  = -0x70;
            *(short *)( p + 0x10 ) = 0xA0;
            *(short *)( p + 0x12 ) = -0x70;
            *(short *)( p + 0x18 ) = -0xA0;
            *(short *)( p + 0x1A ) = 0x175;
            *(short *)( p + 0x20 ) = 0xA0;
            *(short *)( p + 0x22 ) = 0x175;
            rank_800CF2F0( p, 2 );
            if ( *(int *)( e + 0x18 ) == 0xFBF1 )
            {
                texid = 0xFBF7;
            }
            else
            {
                texid = 0xFBF1;
            }
            *(int *)( e + 0x18 )     = texid;
            *(short *)( e + 0xC )    = one;
            *(int *)( e + 0x14 )     = 0;
        }
        break;

    default:
        break;
    }

    p[ 4 ] = color;
    p[ 5 ] = color;
    p[ 6 ] = color;
    *(short *)( p + 0xA )  -= 1;
    *(short *)( p + 0x12 ) -= 1;
    *(short *)( p + 0x1A ) -= 1;
    *(short *)( p + 0x22 ) -= 1;
}


void rank_800CFF1C( PocketElem *elem, PocketElem *from )
{
    POLY_FT4 *d;
    POLY_FT4 *s;
    POLY_FT4 *d2;
    int       left;
    int       right;
    int       u0;
    int       u1;

    d = elem->prims;
    s = from->prims;

    d[ 0 ] = s[ 0 ];
    d[ 1 ] = s[ 1 ];
    d[ 2 ] = s[ 2 ];

    left = (u_char)s[ 0 ].x0 + 0xA0;
    u0 = s[ 0 ].u0 - left;
    d[ 0 ].x2 = -0xA0;
    d[ 0 ].x0 = -0xA0;
    d2 = &d[ 2 ];
    d[ 0 ].u2 = u0;
    d[ 0 ].u0 = u0;

    right = (u_char)s[ 2 ].x1 + 0x60;
    u1 = s[ 2 ].u1 - right;
    d2->u3 = u1;
    d[ 2 ].u1 = u1;
    d2->x3 = 0xA0;
    d[ 2 ].x1 = 0xA0;

    d[ 0 ].code |= 2;
    d[ 1 ].code |= 2;
    d[ 2 ].code |= 2;

    elem->field_18 = d[ 0 ].x1;
}
void rank_800D007C( short *a0, int a1, int a2 )
{
    int v0;
    int t0;
    int t1;
    int v1;
    int a3;
    int t2;

    v0 = rank_dword_800CB334_array[64];
    t2 = a1;
    a1 = v0 + t2;
    t0 = a1 * 160;
    t1 = -t0;
    t1 /= v0;
    v1 = a1 * 112;
    a3 = -v1;
    a3 /= v0;
    t0 /= v0;
    v1 /= v0;
    t2 = a2 * a1;
    t2 /= v0;
    a2 += 0xA0;
    v0 = a2 * a1 / v0;

    a0[0x04] = t1;
    a0[0x05] = a3;
    a0[0x09] = a3;
    a0[0x0C] = t1;
    a0[0x0D] = v1;
    a0[0x11] = v1;
    a0[0x19] = a3;
    a0[0x1D] = a3;
    a0[0x21] = v1;
    a0[0x25] = v1;
    a0[0x2D] = a3;
    a0[0x30] = t0;
    a0[0x31] = a3;
    a0[0x35] = v1;
    a0[0x38] = t0;
    a0[0x39] = v1;
    a0[0x08] = t2;
    a0[0x10] = t2;
    a0[0x18] = t2;
    a0[0x20] = t2;
    a0[0x1C] = v0;
    a0[0x24] = v0;
    a0[0x2C] = v0;
    a0[0x34] = v0;
}
void rank_800D0258(PktBackWork *prim, PocketElem *elem)
{
  char *e;
  char *p;
  char *chunk;
  char *p2;
  unsigned short fade;
  int ctr;
  int sctr;
  int e16;
  int one;
  int i;
  e = (char *) elem;
  i = 0;
  fade = 0;
  ctr = *((unsigned short *) (e + 0xC));
  e16 = *((short *) (e + 0xE));
  p = *((char **) (e + 0x20));
  sctr = (short) ctr;
  e[0x13] = 1;
  *((unsigned short *) (e + 0xC)) = ctr + 1;
  *((unsigned short *) (e + 0xE)) += 1;
  chunk = (char *) rank_800CF328(0);
  if (e == 0)
  {
    ;
    GV_Assert((char *) rank_dword_800E07D4, 0xEB);
  }
  one = 1;
  switch (*((int *) (e + 0x14)))
  {
    case 0:
      if (sctr == 0)
    {
      fade = sctr;
      rank_800CFF1C( (PocketElem *)e, (PocketElem *)chunk );
    }
      fade = sctr;
      goto check;

    case 1:
      fade = 0x40;
      check:
    if (sctr == 0x40)
    {
      *((short *) (e + 0xC)) = one;
      *((int *) (e + 0x14)) += 1;
    }

      break;

    case 2:
      fade = 0x40 - (sctr / 2);
      if (sctr == 0x80)
    {
      rank_800CFF1C( (PocketElem *)e, (PocketElem *)chunk );
      *((short *) (e + 0xC)) = 1;
      *((int *) (e + 0x14)) = 0;
      *((short *) (e + 0xE)) = 0;
    }
      break;

    default:
      break;

  }

  i = 0;
  p2 = p;
  do
  {
    *((volatile char *) (p2 + 4)) = fade;
    *((volatile char *) (p2 + 5)) = fade;
    do
    {
      *((volatile char *) (p2 + 6)) = fade;
      if (1)
      {
      }
    }
    while (0);
    i++;
    p2 += 0x28;
  }
  while (i < 3);
  rank_800D007C((short *) p, e16, *((int *) (e + 0x18)));
}


void rank_800CF3FC( int arg0, int arg1, int arg2 );

void rank_800D03E8( PktBackWork *work, PocketElem *elem )
{
    int s0 = elem->time;
    int a2 = s0 * 4 / 3;

    elem->time++;
    elem->age++;

    rank_800CF3FC( ( -0x80 - a2 ) & 0xFF, 0x80, a2 );

    if ( s0 == 0x60 )
    {
        rank_800CF3A0( 0 );
        rank_800CF3A0( 1 );
        rank_800CF3A0( 2 );
        rank_800CF1D4( elem );
        GCL_ExecProc( work->proc, NULL );
        GV_DestroyActor( &work->actor );
    }
}
void rank_800D04A8( PktBackWork *work )
{
    int s0;
    int s2;
    int v1;

    s0 = work->timer;
    v1 = work->phase;

    if ( s0 <= 999999 )
    {
        work->timer = s0 + 1;
    }

    s2 = 1;

    switch ( v1 )
    {
    case 0:
        if ( s0 == 0 )
        {
            rank_800CF11C( work, 0, 1 );
        }
        if ( s0 == 0x1F )
        {
            work->phase = s2;
            work->timer = 0;
        }
        break;
    case 1:
        if ( s0 == 0 )
        {
            rank_800CF11C( work, 0, 1 );
            rank_800CF11C( work, 1, 1 );
        }
        if ( s0 == 0x5F )
        {
            work->phase = 2;
            work->timer = 0;
        }
        break;
    case 2:
        if ( s0 == 0 )
        {
            rank_800CF11C( work, 0, 1 );
            rank_800CF11C( work, 1, 1 );
            rank_800CF11C( work, 2, 1 );
        }
        break;
    case 3:
        if ( s0 == 0 )
        {
            work->field_28 = 0;
            GM_SetSound( 0x1FFFF0C, 0 );
            rank_800CF11C( work, 0, 0 );
            rank_800CF11C( work, 1, 0 );
            rank_800CF11C( work, 2, 0 );
            rank_800CF11C( work, 0x80, 1 );
            rank_800CF36C( 0, 1 );
        }
        break;
    }
}
void rank_800D04A8( PktBackWork *work );

extern int GV_Clock;
extern int rank_dword_800E1974;

void rank_800D0648( PktBackWork *work )
{
    PocketElem *elem;
    POLY_FT4   *ft4;
    POLY_GT4   *gt4;
    POLY_FT4   *out_ft4;
    POLY_GT4   *out_gt4;
    int         no_sort;
    int         z;
    int         zz;
    int         i;
    int         mask;
    int         m;
    int         flag;

    elem    = (PocketElem *)rank_dword_800E1974;
    out_ft4 = work->prim_ft4->packs[ GV_Clock ];
    out_gt4 = work->prim_gt4->packs[ GV_Clock ];
    m       = 0x1000000;
    flag    = work->flags & m;
    no_sort = ( flag != 0 );

    if ( elem == NULL )
    {
        return;
    }

    mask = 0xFFFFFF;
    do
    {
        if ( elem->id >= 0x80 )
        {
            goto next;
        }

        if ( elem->gt4 == 0 )
        {
            ft4 = elem->prims;
            z = 0;
            if ( elem->sort_on && !no_sort )
            {
                z = elem->sort_z << 8;
            }
            for ( i = 0; i < elem->n_prims; i++ )
            {
                zz = z;
                if ( ( *(u_long *)&ft4->r0 & mask ) == 0 )
                {
                    zz = 0;
                }
                *(u_short *)&ft4->tag = zz;
                *out_ft4++ = *ft4++;
            }
        }
        else
        {
            gt4 = elem->prims;
            z = 0;
            if ( elem->sort_on && !no_sort )
            {
                z = elem->sort_z << 8;
            }
            for ( i = 0; i < elem->n_prims; i++ )
            {
                *(u_short *)&gt4->tag = z;
                *out_gt4++ = *gt4++;
            }
        }
next:
        elem = elem->next;
    } while ( elem != NULL );
}


void rank_800D0820( PktBackWork *work )
{
    PocketElem *elem;

    if ( work->flags & 0x10000 )
    {
        rank_800CF3C8( work );
        return;
    }

    rank_800D04A8( work );
    rank_800CF160( work );

    elem = (PocketElem *)rank_dword_800E1974;
    while ( elem != NULL )
    {
        if ( elem->active == 1 )
        {
            elem->func( work, elem );

            if ( elem->time >= 0x7531 )
            {
                elem->time = 0x2710;
            }
            if ( elem->age >= 0x7531 )
            {
                elem->age = 0x2710;
            }
        }
        elem = elem->next;
    }

    rank_800D0648( work );
}
void rank_800D090C( PktBackWork *work )
{
    DG_PRIM *prim;

    if ( rank_dword_800E1970 > 0 )
    {
        do
        {
            rank_800CEE90( (int *)rank_dword_800E1974 );
        } while ( rank_dword_800E1970 > 0 );
    }

    prim = work->prim_ft4;
    if ( prim )
    {
        DG_DequeuePrim( prim );
        DG_FreePrim( prim );
    }

    prim = work->prim_gt4;
    if ( prim )
    {
        DG_DequeuePrim( prim );
        DG_FreePrim( prim );
    }
}
void rank_800D09AC( PktBackWork *work )
{
    int   i;
    char *str;
    int  *dst;

    if ( GCL_GetOption( 'p' ) )
    {
        i = 0;
        dst = &work->proc;

        for ( ;; )
        {
            str = GCL_NextStr();

            if ( !str )
            {
                break;
            }

            if ( i == 1 )
            {
                break;
            }

            *dst++ = GCL_StrToInt( str );
            i++;
        }
    }
}
int rank_800D0A24( PktBackWork *unused )
{
    PocketElem *elem = rank_800CF1F4( 0, 3, 0, 7 );

    if ( !elem )
        return -1;
    elem->func = (PocketElemFn)rank_800CF938;
    return 0;
}

int rank_800D0A70( PktBackWork *unused )
{
    PocketElem *elem = rank_800CF1F4( 1, 1, 0, 6 );

    if ( !elem )
        return -1;
    elem->func = (PocketElemFn)rank_800CFD00;
    return 0;
}
int rank_800D0ABC( PktBackWork *unused )
{
    PocketElem *elem = rank_800CF1F4( 2, 3, 0, 5 );

    if ( !elem )
        return -1;
    elem->func = (PocketElemFn)rank_800D0258;
    return 0;
}

int rank_800D0B08( PktBackWork *unused )
{
    PocketElem *elem = rank_800CF1F4( 0x80, 0, 0, 0 );

    if ( !elem )
        return -1;
    elem->func = (PocketElemFn)rank_800D03E8;
    return 0;
}
int rank_800D0B54( PktBackWork *work )
{
    if ( rank_800D0B08( work ) < 0 )
    {
        return -1;
    }

    if ( rank_800D0ABC( work ) < 0 )
    {
        return -1;
    }

    if ( rank_800D0A70( work ) < 0 )
    {
        return -1;
    }

    if ( rank_800D0A24( work ) < 0 )
    {
        return -1;
    }

    return 0;
}
int rank_800D0BC0( PktBackWork *work )
{
    PocketElem *elem;
    int         s1, s2;
    DG_PRIM    *s0;
    DG_PRIM    *s3;
    DG_PRIM    *s4;
    int         v0;

    s1 = s2 = 0;
    for ( elem = (PocketElem *)rank_dword_800E1974; elem; elem = elem->next )
    {
        if ( elem->id < 0x80 )
        {
            if ( elem->gt4 == 0 )
            {
                s1 += elem->n_prims;
            }
            else
            {
                s2 += elem->n_prims;
            }
        }
    }

    s3 = s4 = NULL;
    if ( s1 != 0 )
    {
        s0 = DG_MakePrim( 0x812, s1, 0, 0, 0 );
        if ( s0 != NULL )
        {
            DG_QueuePrim( s0 );
            v0 = GM_CurrentMap;
            s0->group_id = v0;
        }
        work->prim_ft4 = s3 = s0;
    }
    if ( s2 != 0 )
    {
        s0 = DG_MakePrim( 0x814, s2, 0, 0, 0 );
        if ( s0 != NULL )
        {
            DG_QueuePrim( s0 );
            v0 = GM_CurrentMap;
            s0->group_id = v0;
        }
        work->prim_gt4 = s4 = s0;
    }

    v0 = -1;
    if ( s1 != 0 && s3 == NULL )
    {
        return v0;
    }
    v0 = 0;
    if ( s2 == 0 || s4 != NULL )
    {
        return v0;
    }
    return -1;
}
int rank_800D0D24( PktBackWork *work, int arg )
{
    GM_CurrentMap = arg;
    rank_800D09AC( work );
    if ( rank_800D0B54( work ) < 0 )
        return -1;
    if ( rank_800D0BC0( work ) < 0 )
        return -1;

    work->pad = &GV_PadData[ 2 ];
    work->phase = 0;
    work->flags |= 0x100000;
    rank_800D0820( work );
    return 0;
}
int rank_800D0DA0( int argc, char **argv )
{
    PktBackWork *work;

    rank_dword_800E1970 = 0;
    GM_GameStatus |= STATE_ALL_OFF;
    rank_dword_800E1974 = 0;

    work = (PktBackWork *)GV_NewActor( 5, sizeof( PktBackWork ) );
    if ( work )
    {
        GV_SetNamedActor( &work->actor, (void *)rank_800D0820, (void *)rank_800D090C, rank_dword_800E07DC );

        if ( rank_800D0D24( work, (int)argv ) < 0 )
        {
            GV_DestroyActor( &work->actor );
            return 0;
        }
    }

    return (int)work;
}
