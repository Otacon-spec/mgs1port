#include <stdio.h>
#include "mts/mts.h"
#include "libgcl/libgcl.h"
#include "game/game.h"
#include "menu/radio.h"

/*---------------------------------------------------------------------------*/

typedef struct _Work {
    GV_ACT    actor;
    KCB       kcb;
    int       proc_id;
    int       field_50;
    MenuPrim *prim_ptr;
    MenuPrim  prim;
    char      primbuf[ 2 ][ 0x2000 ];
} Work;

typedef struct {
    int a, b;
} Copy8;

const char rank_dword_800E03BC[] = "id::%d\n";
const char rank_dword_800E03C4[] = "------------\n";
const char rank_dword_800E03D4[] = "SERIAL:0x%08x=%d(10)\n";
const char rank_dword_800E03EC[] = "------------CHANGE BIGBOSS\n";
const char rank_dword_800E0408[] = "------------%08x\n";
const char rank_dword_800E041C[] = "-----------------------------\n";

/*---------------------------------------------------------------------------*/

extern GV_PAD *GM_CurrentPadData;

extern char *MGS_MemoryCardName;

void rank_800CD1A8( MenuPrim *prim, RadioFileModeStruElem *elem );
void rank_800CD230( MenuPrim *prim, RadioFileModeStruElem *elem );
void rank_800CD32C( MenuPrim *prim, RadioFileModeStruElem *elem );
void rank_800CDFC8( MenuPrim *prim, SELECT_INFO *info );
extern char  rank_dword_800C326C[];
extern const char rank_dword_800E06E4[];
extern const char rank_dword_800E06D0[];

extern int    rank_dword_800C330C;
extern int    rank_dword_800C3270_array[];
#define rank_dword_800C330C_array  (&rank_dword_800C330C)
extern int    rank_dword_800C3278;
extern int    rank_dword_800C327C;
extern int    rank_dword_800C3320_array[];
extern const char rank_dword_800E0718[];
extern int    rank_dword_800C3280;
extern int    rank_dword_800C3284;
extern int    rank_dword_800C3288;
extern int    rank_dword_800C3330;
extern unsigned char pocket_image[];
extern int    rank_dword_800E0F64_array[];
extern int    rank_dword_800E0F60;
extern int    rank_dword_800CBC14;
extern int    rank_dword_800CBC1C;
extern int    rank_dword_800CBC20;
extern int    rank_dword_800CBC28;
extern int    rank_dword_800CBB08;
extern int    rank_dword_800CBB0C;
extern int    rank_dword_800CBB10;
extern int    rank_dword_800CBB14;
extern int    rank_dword_800E0F70;
extern int    rank_dword_800E1870;
extern int    rank_dword_800E1874;
extern int    rank_dword_800E1878;
extern int    rank_dword_800E187C;
extern RadioFileModeStruElem *rank_dword_800E189C;
extern int    rank_dword_800E1890;
extern int    rank_dword_800E1894;
extern int    rank_dword_800E1898;
extern int    rank_dword_800E18A0;
extern int    rank_dword_800E18A4;
extern int    rank_dword_800E18A8;
extern int    rank_dword_800C330C;
extern int    rank_dword_800C3310;
extern int    rank_dword_800C3318;

/*---------------------------------------------------------------------------*/

extern int rank_dword_800C3260;
extern int rank_dword_800E18A4;
#define rank_dword_800E18A4_array  (&rank_dword_800E18A4)
extern int rank_dword_800CB334_array[];
void rank_800CC19C( char *buf );

void rank_800CBD14( int arg0, int arg1, char *arg2 )
{
    int   *p;
    int    i;
    int    j;
    int    w;
    int    c;
    int    cnt;
    int    lo;
    int   *base;
    int   *hdr;
    const int flags = 0x00093A80;
    char  *s2 = arg2;
    int    s0 = arg0;
    int    s3 = arg1;

    w = 0;
    base = (int *)( (char *)pocket_image + rank_dword_800C3330 - 0x80 );
    p = (int *)( (char *)base - 0x180 );
    for ( i = 0; i < 0x80; i++ )
    {
        *p = w;
        p++;
    }

    base = (int *)( (char *)pocket_image + rank_dword_800C3330 - 0x80 );
    p = (int *)( (char *)base - 0x180 );
    for ( i = 0; i < 0x40; i++ )
    {
        w = 0;
        for ( j = 0; j < 4; j++ )
        {
            w <<= 8;
            w |= ( (char *)rank_dword_800CB334_array )[ i * 4 + 3 - j ];
        }
        *p = w;
        p++;
    }

    cnt = 0;
    for ( i = 0; i < 8; i++ )
    {
        c = s2[ i ] & 0xFF;
        if ( (unsigned)( c - 0x41 ) < 0x1A )
        {
            s2[ i ] = c - 0x21;
        }
        else
        {
            int d = c - 0x30;
            if ( (unsigned)( d & 0xFF ) < 0xA )
            {
                cnt++;
                s2[ i ] = d;
            }
            else
            {
                c = c & 0xFF;
                if ( c == 0x21 )      s2[ i ] = 0x3A;
                else if ( c == 0x3F ) s2[ i ] = 0x3B;
                else if ( c == 0x3A ) s2[ i ] = 0x0F;
                else if ( c == 0x5B ) s2[ i ] = 0x3D;
                else if ( c == 0x5D ) s2[ i ] = 0x3E;
                else                  s2[ i ] = 0x1F;
            }
        }
        s2[ i ] = s2[ i ] & 0x3F;
    }

    if ( cnt == 8 )
    {
        rank_dword_800E18A4_array[50] = 0;
        for ( i = 0; i < 8; i++ )
        {
            rank_dword_800E18A4_array[50] = rank_dword_800E18A4_array[50] * 10 + s2[ i ];
        }
        printf( rank_dword_800E03BC, rank_dword_800E18A4_array[50] );
    }

    lo = ( ( s0 & 0xFF ) << 6 ) | ( s3 & 0xFF );
    w = s2[ 4 ] | 0x80;
    w <<= 6;
    w |= s2[ 3 ];
    w <<= 6;
    w |= s2[ 2 ];
    w <<= 6;
    w |= s2[ 1 ];
    w <<= 6;
    w |= s2[ 0 ];
    lo <<= 6;
    lo |= s2[ 7 ];
    lo <<= 6;
    lo |= s2[ 6 ];
    lo <<= 6;
    lo |= s2[ 5 ];
    hdr = (int *)( (char *)pocket_image + rank_dword_800C3330 - 0x80 );
    hdr[ -0x78 / 4 ] = flags;
    hdr[ -0x68 / 4 ] = flags;
    hdr[ -0x64 / 4 ] = 0;
    hdr[ -0x70 / 4 ] = w;
    hdr[ -0x6C / 4 ] = lo;
    p = hdr;
    p[ 0x4 / 4 ] = w;
    p[ 0x8 / 4 ] = lo;
    p -= 4;
    rank_800CC19C( (char *)&rank_dword_800C3260 );
    for ( i = 0; i < 4; i++ )
    {
        w = 0;
        for ( j = 0; j < 4; j++ )
        {
            w <<= 8;
            w |= ( (char *)&rank_dword_800C3260 )[ i * 4 + 3 - j ];
        }
        *p = w;
        p++;
    }
}
extern int rank_dword_800E18A4;
#define rank_dword_800E18A4_array  (&rank_dword_800E18A4)
void McxGetSerial( int arg0, int *arg1 );

void rank_800CC014( int arg0 )
{
    int   sp10;
    int   sp14;
    int   sp18;
    int   v;
    char *base;

    McxGetSerial( arg0, &sp10 );
    McxSync( 0, &sp14, &sp18 );
    printf( rank_dword_800E03C4 );
    printf( rank_dword_800E03D4, sp10, sp10 );
    printf( rank_dword_800E03C4 );

    base = (char *)pocket_image + rank_dword_800C3330 - 0x80;
    *(int *)( base - 0x74 ) = sp10;

    if ( rank_dword_800E18A4_array[ 50 ] == ( sp10 & 0xFFFFFF ) )
    {
        char *p;
        printf( rank_dword_800E03EC );
        p = (char *)pocket_image + rank_dword_800C3330 - 0x80;
        printf( rank_dword_800E0408, *(int *)( p - 0x6C ) );
        v = *(int *)( p - 0x6C ) & 0xFF03FFFF;
        *(int *)( p - 0x6C ) = v;
        base = (char *)pocket_image + rank_dword_800C3330 - 0x80;
        *(int *)( base + 8 ) = v;
    }
}
void McxCardType( int arg0 );
int McxSync( int arg0, int *arg1, int *arg2 );
int rank_800CC3D4( void );

int rank_800CC104( int arg0 )
{
    int sp10;
    int sp14;
    int retries;
    int two;
    int ret;

    retries = 4;
    two     = 2;
    do
    {
        McxCardType( arg0 << 4 );
        for ( ;; )
        {
            if ( McxSync( 1, &sp10, &sp14 ) != 0 )
            {
                break;
            }
            mts_wait_vbl( 1 );
        }
        if ( sp14 != two )
        {
            break;
        }
        retries--;
    } while ( retries > 0 );

    if ( sp14 == 0 || sp14 == 3 )
    {
        ret = 1;
    }
    else
    {
        ret = 0;
    }
    return ret;
}
void rank_800CC19C( char *buf )
{
    strcpy( buf, MGS_MemoryCardName );
    buf[ 6 ] = 0x50;
    buf[ 0xC ] = 0x51;
    buf[ 0xD ] = 0x30;
}
int rank_800CC1E0( char *buf, char *name )
{
    char *n;
    int   i;

    n = name;
    i = 0;
    if ( buf[ 2 ] == 0 )
        return -1;

    do
    {
        if ( strncmp( buf + 4 + i * 0x1C, n, 0xD ) == 0 )
        {
            return i;
        }
        i++;
    } while ( i < buf[ 2 ] );

    return -1;
}
void rank_800CC014( int arg0 );
void McxShowTrans( int arg0, int arg1, int arg2 );
void McxHideTrans( int arg0 );
extern int rank_dword_800C3260;

int rank_800CC260( char *arg0 )
{
    int sp18;
    int sp1C;
    int s1;

    s1 = *arg0 << 4;
    rank_800CC014( s1 );
    McxShowTrans( s1, 1, 0xA );
    McxSync( 0, &sp18, &sp1C );
    if ( sp1C != 0 )
    {
        return 0;
    }

    memcard_write( *arg0, (const char *)&rank_dword_800C3260, 0, (char *)pocket_image, rank_dword_800C3330 );

    while ( memcard_get_status() > 0 )
    {
        rank_dword_800E0F60 = ( rank_dword_800C3330 - memcard_get_status() ) * 100 / rank_dword_800C3330;
        mts_wait_vbl( 2 );
    }

    if ( memcard_get_status() != 0 )
    {
        return 0;
    }

    rank_dword_800E0F60 = 100;
    mts_wait_vbl( 2 );
    mts_wait_vbl( 0x1E );
    McxHideTrans( s1 );
    McxSync( 0, &sp18, &sp1C );
    return !sp1C;
}
typedef struct {
    int           count;
    unsigned char name[ 12 ];
    unsigned char f10;
    unsigned char f11;
    unsigned char f12;
    unsigned char pad;
    int           f14;
    unsigned char pad2[ 8 ];
    struct {
        unsigned char name[ 12 ];
        unsigned char f0C;
        unsigned char f0D;
        unsigned char pad[ 6 ];
    } entries[ 8 ];
} RankPocketOut;

#define g_pocket_out ( *(RankPocketOut *)( rank_dword_800E18A4_array + 3 ) )

int rank_800CC3D4( void )
{
    unsigned char buf[ 8 ][ 12 ];
    unsigned char sp60[ 8 ];
    unsigned char sp68[ 16 ];
    int          *p;
    int           w, t, c, i, j, n;
    unsigned int  d;
    RankPocketOut *out;

    p = &rank_dword_800E0F64_array[ 3 ];
    p += 0x21;
    t = 0;
#ifdef MGS_PC_PORT
    memset( buf, 0, sizeof( buf ) );
    for ( i = 0; i < 8; i++ )
#else
    for ( i = 0; i < 10; i++ )
#endif
    {
        w = p[ 0 ];
        t = (int)( w & 0x80000000 );
        if ( !t )
            break;
        t = w;
        buf[ i ][ 0 ] = t & 0x3F;
        t >>= 6; buf[ i ][ 1 ] = t & 0x3F;
        t >>= 6; buf[ i ][ 2 ] = t & 0x3F;
        t >>= 6; buf[ i ][ 3 ] = t & 0x3F;
        t >>= 6; buf[ i ][ 4 ] = t & 0x3F;
        p++;
        t = *p++;
        p++;
        buf[ i ][ 5 ] = t & 0x3F;
        t >>= 6; buf[ i ][ 6 ] = t & 0x3F;
        t >>= 6; buf[ i ][ 7 ] = t & 0x3F;
        t >>= 6; sp68[ i ] = t & 0x3F;
        t >>= 6; sp60[ i ] = t;
    }
    n = i;
    if ( n <= 0 )
        return 0;
    for ( i = 0; i < n; i++ )
    {
        for ( j = 0; j < 8; j++ )
        {
            c = buf[ i ][ j ];
            if ( (unsigned)( c - 0x20 ) < 0x1A )
                buf[ i ][ j ] = c + 0x21;
            else if ( ( d = c & 0xFF ) < 10 )
                buf[ i ][ j ] = c + 0x30;
            else if ( d == 0x3A )
                buf[ i ][ j ] = 0x21;
            else if ( d == 0x3B )
                buf[ i ][ j ] = 0x3F;
            else if ( d == 0xF )
                buf[ i ][ j ] = 0x3A;
            else if ( d == 0x3D )
                buf[ i ][ j ] = 0x5B;
            else if ( d == 0x3E )
                buf[ i ][ j ] = 0x5D;
            else
                buf[ i ][ j ] = 0x20;
        }
        buf[ i ][ 8 ] = 0;
    }
    for ( i = 0; i < 0xC; i++ )
        g_pocket_out.name[ i ] = buf[ 0 ][ i ];
    /* The always-false condition folds in combine after flow, leaving a
       temporary block boundary so sched1 keeps the address materialization
       ahead of the independent constants (same device as rank_800D1A64). */
    out = &g_pocket_out;
    if ( ( (int)buf & ~(int)buf ) )
    {
        out = (RankPocketOut *)0;
    }
    out = &g_pocket_out;
    out->count = n;
    out->f12 = 0;
    out->f10 = sp60[ 0 ];
    out->f11 = sp68[ 0 ];
    p = rank_dword_800E0F64_array;
    t = p[ 5 ] & 0x3FFFFF;
    out->f14 = t;
    for ( i = 1; i < n; i++ )
    {
        for ( j = 0; j < 0xC; j++ )
            g_pocket_out.entries[ i - 1 ].name[ j ] = buf[ i ][ j ];
        g_pocket_out.entries[ i - 1 ].f0C = sp60[ i ];
        g_pocket_out.entries[ i - 1 ].f0D = sp68[ i ];
    }
    return 1;
}
int rank_800CC658( char *s1, char *s2 )
{
    printf( rank_dword_800E041C );
    printf( rank_dword_800E041C );
    printf( rank_dword_800E041C );
    memcard_read( s1[ 0 ], s2, rank_dword_800C3330 - 0x100, (char *)&rank_dword_800E0F64_array[ 3 ], 0x100 );

    while ( memcard_get_status() > 0 )
    {
        mts_wait_vbl( 2 );
    }

    if ( memcard_get_status() == 0 )
        return rank_800CC3D4();
    return 0;
}

int rank_800CC70C( int arg0 )
{
    rank_dword_800E1874 = arg0;
    mts_slp_tsk();
    return rank_dword_800E1878;
}

void rank_800CC738( void )
{
    int mask;
    int i;

    mask = 0;
    for ( i = 0; i < 2; i++ )
    {
        if ( rank_800CC104( i ) )
        {
            mask |= 1 << i;
        }
    }
    rank_dword_800E1878 = mask;
}
extern int rank_dword_800E1880;
#define rank_dword_800E1880_array  (&rank_dword_800E1880)
extern int rank_dword_800C3260;

static inline int rank_TestBit( int flags, int n )
{
    return flags & ( 1 << n );
}

void rank_800CC798( int arg0 )
{
    int        temp_a0;
    int        temp_a0_2;
    int        temp_s0;
    int        err;
    int        temp_v0;
    int        temp_v0_2;
    int        fidx;
    int        temp_v1;
    int        temp_v1_2;
    int        port;
    int        var_s2;
    MEM_CARD  *pMem;
    MEM_CARD  *pMemcard;
    int        s6;
    char      *s4;

    s6 = arg0;

loop_3:
    rank_dword_800C327C = -1;
    rank_800CC70C( 0x0100000A );

    temp_a0 = rank_dword_800C327C;
    var_s2 = 0;

    if ( temp_a0 == -1 )
    {
        rank_dword_800C3278 = 0;

        for ( port = 0; port < 2; port++ )
        {
            temp_v0 = memcard_check( port );
            temp_v1 = temp_v0 & 0xFF;
            rank_dword_800E1880_array[ port ] = temp_v1;

            if ( ( temp_v0 & 0x1000000 ) && rank_dword_800C3280 == port )
            {
                rank_dword_800C3280 = -1;
            }

            if ( temp_v1 != 3 )
            {
                if ( rank_800CC104( port ) )
                {
                    var_s2 += 1;
                    rank_dword_800C3278 |= 1 << port;
                }
                else
                {
                    memcard_get_files( port );
                }
            }
        }

        if ( var_s2 == 0 )
        {
            rank_800CC70C( 0x41000008 );

            for ( port = 0; port < 2; port++ )
            {
                if ( memcard_check( port ) & 0x1000000 )
                {
                    goto loop_3;
                }
            }

            rank_dword_800C3280 = -1;
            goto block_72;
        }

        rank_dword_800E1878 = -2;
        rank_dword_800E1874 = 0x20000001;
        rank_dword_800C3278 &= ~0x80;

        do
        {
            for ( port = 0; port < 2; port++ )
            {
                temp_a0_2 = memcard_check( port ) & 0xFF;
                if ( temp_a0_2 != rank_dword_800E1880_array[ port ] )
                {
                    rank_dword_800E1880_array[ port ] = temp_a0_2;
                    if ( temp_a0_2 == 3 )
                    {
                        rank_dword_800C3278 &= ~( 1 << port );
                        if ( rank_dword_800C3280 == port )
                        {
                            rank_dword_800C3280 = -1;
                        }
                    }
                    else if ( temp_a0_2 != 0x80000000 )
                    {
                        if ( rank_800CC104( port ) )
                        {
                            rank_dword_800C3278 |= ( 1 << port );
                        }
                    }
                    rank_dword_800C3278 |= 0x80;
                }
            }

            temp_v1_2 = rank_dword_800E1878;

            if ( temp_v1_2 >= 0 )
            {
                if ( ( rank_dword_800C3278 == 0 ) || !rank_TestBit( rank_dword_800C3278, temp_v1_2 ) )
                {
                    rank_dword_800C327C = -1;
                    rank_dword_800C3280 = -1;
                    goto loop_3;
                }
                rank_dword_800C327C = temp_v1_2;
                if ( rank_dword_800C3280 != temp_v1_2 )
                {
                    rank_dword_800C3284 = -1;
                }
                rank_dword_800C3280 = temp_v1_2;
            }
            else if ( temp_v1_2 == -1 )
            {
                goto exit_cancel;
            }
        }
        while ( temp_v1_2 == -2 );
    }
    else
    {
        temp_v0_2 = memcard_check( temp_a0 );
        if ( temp_v0_2 & 0x1000000 )
        {
            rank_dword_800C3284 = -1;
        }
        temp_v0_2 &= 0xFF;

        rank_dword_800E1880_array[ rank_dword_800C327C ] = temp_v0_2;
        if ( temp_v0_2 == 3 )
        {
            rank_dword_800C327C = -1;
            rank_dword_800C3284 = -1;
            goto loop_3;
        }
    }

    {
        int *arr = rank_dword_800E1880_array;
        temp_s0 = arr[ rank_dword_800C327C ];
    }
    if ( temp_s0 != 0x80000000 )
    {
        if ( temp_s0 == 1 )
        {
            rank_800CC70C( 0x43000005 );
            if ( s6 == 0 )
            {
                if ( rank_800CC70C( 0x10000001 ) == 0 )
                {
                    err = memcard_check( rank_dword_800C327C ) & 0xFF;
                    if ( err != temp_s0 )
                    {
                        rank_800CC70C( 0x45000003 );
                        goto loop_3;
                    }

                    rank_800CC70C( 0x0100000B );

                    if ( !memcard_format( rank_dword_800C327C ) )
                    {
                        rank_dword_800C327C = -1;
                        rank_800CC70C( 0x45000007 );
                        goto block_72;
                    }

                    rank_dword_800E1880_array[ rank_dword_800C327C ] = memcard_check( rank_dword_800C327C ) & 0xFF;

                    if ( rank_dword_800E1880_array[ rank_dword_800C327C ] == 0 )
                    {
                        rank_dword_800C3288 = err;
                        goto block_51;
                    }
                    else
                    {
                        rank_800CC70C( 0x45000003 );
                        goto block_72;
                    }
                }
                else
                {
                    rank_dword_800C327C = -1;
                    goto loop_3;
                }
            }
            else
            {
                rank_dword_800C327C = -1;
                goto loop_3;
            }
        }

block_51:
        pMem = memcard_get_files( rank_dword_800C327C );
        pMemcard = pMem;
        rank_dword_800E1880_array[ rank_dword_800C327C + 2 ] = (int)pMem;

        if ( pMem == NULL )
        {
            rank_800CC70C( 0x45000003 );
            goto loop_3;
        }

        s4 = (char *)&rank_dword_800C3260;
        rank_800CC19C( s4 );

        if ( s6 == 0 )
        {
            fidx = rank_800CC1E0( (char *)pMem, s4 );

            if ( fidx >= 0 )
            {
                rank_800CC70C( 0x4300000C );
                rank_800CC70C( 0x4300000D );

                if ( rank_800CC70C( 0x10000000 ) != 0 )
                {
                    goto loop_3;
                }

                if ( memcard_check( rank_dword_800C327C ) != 0 )
                {
                    rank_800CC70C( 0x45000003 );
                    rank_dword_800C327C = -1;
                    goto loop_3;
                }

                if ( memcard_delete( rank_dword_800C327C, pMem->files[ fidx ].name ) == 0 )
                {
                    rank_800CC70C( 0x45000003 );
                    goto block_72;
                }

                pMemcard = memcard_get_files( rank_dword_800C327C );
                rank_dword_800E1880_array[ rank_dword_800C327C + 2 ] = (int)pMemcard;
            }

            if ( pMemcard->free_blocks < 4 )
            {
                rank_800CC70C( 0x43200004 );
                goto block_72;
            }

            rank_dword_800E0F60 = 0;
            rank_800CC70C( 0x01000009 );

            GM_PadResetDisable = 1;

            if ( rank_800CC260( (char *)pMemcard ) == 0 )
            {
                goto block_71;
            }
            goto block_75;
        }
        else
        {
            fidx = rank_800CC1E0( (char *)pMem, s4 );

            if ( fidx < 0 )
            {
                rank_800CC70C( 0x43200004 );
                goto block_72;
            }

            rank_800CC70C( 0x01000009 );
            strcpy( s4, pMem->files[ fidx ].name );
            GM_PadResetDisable = 1;

            if ( rank_800CC658( (char *)pMem, s4 ) != 0 )
            {
                goto block_75;
            }
        }
    }
    else
    {
        goto block_71_4500;
    }

block_71:
    rank_800CC70C( 0x010000FF );
block_71_4500:
    rank_800CC70C( 0x45000003 );
    goto block_72;

block_75:
    rank_800CC70C( 0x010000FF );
    GM_PadResetDisable = 0;
    rank_dword_800E1870 = 0;
    rank_800CC70C( 0xC1000001 );
    return;

exit_cancel:
    rank_800CC70C( 0x80000000 );
    rank_dword_800E1870 = 1;
    return;

block_72:
    GM_PadResetDisable = 0;
    rank_dword_800E1870 = 5;
    rank_800CC70C( 0xC5000002 );
}

void McxStartCom( void );
void McxStopCom( void );
void rank_800CC798( int arg0 );

void rank_800CCDC4( void )
{
    int st;

    mts_set_vsync_task();
    mts_wait_vbl( 1 );
    PadStopCom();
    McxStartCom();
    mts_wait_vbl( 1 );
    PadStartCom();

    st = rank_dword_800E187C;
    if ( st != -1 )
    {
        do
        {
            mts_slp_tsk();
            st = rank_dword_800E187C;
            switch ( st )
            {
            case 1:
                rank_800CC738();
                break;
            case 2:
                rank_800CC798( 0 );
                break;
            case 3:
                rank_800CC798( 1 );
                break;
            }
            st = rank_dword_800E187C;
        } while ( st != -1 );
    }

    mts_wait_vbl( 1 );
    PadStopCom();
    McxStopCom();
    mts_wait_vbl( 1 );
    PadStartCom();
}
int rank_800CCEC4( void )
{
    rank_dword_800E187C = -1;
    mts_wup_tsk( 8 );
    while ( mts_get_task_status( 8 ) )
    {
        mts_wait_vbl( 2 );
    }
    return 1;
}
void rank_800CCDC4( void );

int rank_800CCF10( void )
{
    rank_dword_800E187C = 0;
    mts_set_stack_check( 8, (void *)&rank_dword_800E1870, 0x800 );
    mts_sta_tsk( 8, rank_800CCDC4, (void *)&rank_dword_800E1870 );
    return 1;
}
void rank_800CCF64( char *work )
{
    GCL_ARGS arg;
    long     data[ 1 ];

    if ( rank_dword_800E1878 >= 0 )
    {
        if ( *(int *)( work + 0x20 ) >= 0 )
        {
            arg.argc = 1;
            data[ 0 ] = rank_dword_800E1878;
            arg.argv = data;
            GCL_ExecProc( *(int *)( work + 0x20 ), &arg );
        }
        GV_DestroyActor( work );
    }
}
int rank_800CCFC4( void )
{
    int *act;
    int  v;

    act = (int *)GV_NewActor( 5, 0x24 );
    if ( GCL_GetOption( 'p' ) )
    {
        v = GCL_GetNextInt();
    }
    else
    {
        v = -1;
    }
    act[ 8 ] = v;
    if ( act != NULL )
    {
        GV_SetNamedActor( act, rank_800CCF64, NULL, "pocket.c" );
    }
    while ( mts_get_task_status( 8 ) == 0 )
    {
        mts_wait_vbl( 2 );
    }
    rank_dword_800E187C = 1;
    rank_dword_800E1878 = -1;
    mts_wup_tsk( 8 );
    return (int)act;
}

void rank_800CD074( Work *work )
{
    KCB  *kcb;
    RECT *rect;

    kcb = &work->kcb;
    GV_ZeroMemory( kcb, sizeof( KCB ) );
    rect = (RECT *)&rank_dword_800C3270_array[ 37 ];
    ClearImage( rect, 0, 0, 0 );
    font_init_kcb( kcb, rect, 0x3C0, 0x1FE );
    font_set_kcb( kcb, -1, -1, 0, 6, 2, 0 );
    font_set_buffer( kcb, GV_AllocMemory( 0, font_get_buffer_size( kcb ) ) );
    font_set_color( kcb, 0, 0x6739, 0 );
    font_set_color( kcb, 1, 0x3BEF, 0 );
    font_set_color( kcb, 2, 0x3A4B, 0 );
    font_set_color( kcb, 3, 0x1094, 0 );
    font_clut_update( kcb );
}
void rank_800CD074( Work *work );

void rank_800CD178( int *arr, int len )
{
    int i;

    for ( i = 0; i < len; i++, arr += 2 )
    {
        arr[ 0 ] += arr[ 1 ];
    }
}

void rank_800CD1A8( MenuPrim *prim, RadioFileModeStruElem *elem )
{
    TextConfig        textConfig;
    RadioFileModeUnk1 *unk;

    unk = elem->field_C_unk1;
    if ( elem->field_0 == 1 )
    {
        rank_800CD178( &unk->field_8, 2 );
        unk->field_18 = 0x3d482e;
    }

    textConfig.xpos = unk->field_8 >> 16;
    textConfig.ypos = unk->field_10 >> 16;
    textConfig.flags = 0x12;
    textConfig.color = unk->field_18 | 0x66000000;

    _menu_number_draw_string2( prim, &textConfig, (char *)unk->field_4 );
}
void rank_800CD230( MenuPrim *prim, RadioFileModeStruElem *elem )
{
    RadioFileModeUnk1 *unk;
    LINE_F2 *pLine;

    unk = elem->field_C_unk1;
    if ( elem->field_0 == 1 )
    {
        rank_800CD178( &unk->field_4, 4 );
    }

    if ( unk->field_4 != unk->field_14 || unk->field_C != unk->field_1C )
    {
        _NEW_PRIM( pLine, prim );
        LSTORE( unk->field_24, &pLine->r0 );
        pLine->x0 = unk->field_4 >> 16;
        pLine->y0 = unk->field_C >> 16;
        pLine->x1 = unk->field_14 >> 16;
        pLine->y1 = unk->field_1C >> 16;
        setlen( pLine, 3 );
        pLine->code = 0x40;
        addPrim( prim->ot, pLine );
    }
}
void rank_800CD32C( MenuPrim *prim, RadioFileModeStruElem *elem )
{
    RadioFileModeUnk1 *unk;
    TILE *pTile;
    int x, y, w, h;

    unk = elem->field_C_unk1;
    if ( elem->field_0 == 1 )
    {
        rank_800CD178( &unk->field_4, 4 );
    }

    x = *(short *)( (char *)unk + 6 );
    w = unk->field_14 >> 16;
    y = *(short *)( (char *)unk + 0xE );
    h = unk->field_1C >> 16;
    x -= w / 2;
    y -= h / 2;

    _NEW_PRIM( pTile, prim );
    LSTORE( 0x72A452, &pTile->r0 );
    pTile->code = 0x60;
    setlen( pTile, 3 );
    pTile->x0   = x;
    pTile->y0   = y;
    pTile->w    = w;
    pTile->h    = h;
    setSemiTrans( pTile, 0 );
    addPrim( prim->ot, pTile );

    radio_draw_face_frame( prim, x, y, w, h );
    radio_draw_face_frame( prim, x, y, w, h );
}
void rank_800CD474( MenuPrim *prim, RadioFileModeStruElem *elem )
{
    RadioFileModeUnk1 *unk;

    unk = elem->field_C_unk1;
    if ( elem->field_0 == 1 )
    {
        rank_800CD178( &unk->field_4, 2 );
    }

    *(short *)unk->field_14 = unk->field_4 >> 16;
    *(short *)( unk->field_14 + 2 ) = unk->field_C >> 16;
    rank_800CDFC8( prim, (SELECT_INFO *)unk->field_14 );
}

void rank_800CD4E4( void )
{
    int i;

    rank_dword_800E189C = GV_AllocMemory( 0, 0x260 );
    if ( !rank_dword_800E189C )
    {
        printf( rank_dword_800E06D0 );
    }

    for ( i = 11; i >= 0; i-- )
    {
        rank_dword_800E189C[ i ].field_0 = 0;
    }
}
void rank_800CD4E4( void );

void rank_800CD540( void )
{
    GV_FreeMemory( GV_PACKET_MEMORY0, rank_dword_800E189C );
}

void rank_800CD568( int idx, int x, int y, int divisor, int idx2 )
{
    RadioFileModeStru_800ABB7C *rfm;
    RadioFileModeUnk2          *unk;
    RadioFileModeStruElem      *elem;

    rfm = (RadioFileModeStru_800ABB7C *)rank_dword_800E189C;
    unk = &rfm->field_c0_array[ idx ];
    elem = &rfm->field_0_array[ idx ];

    unk->field_4 = (const char *)rank_dword_800C330C_array[ idx2 ];

    elem->field_8_pFn = rank_800CD1A8;
    elem->field_C_unk1 = (RadioFileModeUnk1 *)unk;

    if ( idx2 < 0 )
    {
        elem->field_0 = 0;
        return;
    }

    if ( divisor <= 0 )
    {
        unk->field_8 = x * 65536;
        unk->field_10 = y * 65536;
        elem->field_0 = 2;
    }
    else
    {
        unk->field_C = ( x * 65536 - unk->field_8 ) / divisor;
        unk->field_14 = ( y * 65536 - unk->field_10 ) / divisor;
        elem->field_0 = 1;
    }

    unk->field_18 = 0x748956;
    elem->field_4 = divisor;
}
void rank_800CD688( int idx, int x, int y, int divisor, SELECT_INFO *info )
{
    RadioFileModeStru_800ABB7C *rfm;
    RadioFileModeUnk1          *unk;
    RadioFileModeStruElem      *elem;

    rfm = (RadioFileModeStru_800ABB7C *)rank_dword_800E189C;
    elem = &rfm->field_0_array[ idx ];
    unk = &rfm->field_220_unk1;

    elem->field_8_pFn = rank_800CD474;
    elem->field_C_unk1 = unk;

    if ( divisor <= 0 )
    {
        unk->field_4 = x * 65536;
        unk->field_C = y * 65536;
        elem->field_0 = 2;
    }
    else
    {
        unk->field_8 = ( x * 65536 - unk->field_4 ) / divisor;
        unk->field_10 = ( y * 65536 - unk->field_C ) / divisor;
        elem->field_0 = 1;
    }

    unk->field_14 = (int)info;
    elem->field_4 = divisor;
}

void rank_800CD760( int idx, int x0, int y0, int x1, int y1, int divisor )
{
    RadioFileModeStru_800ABB7C *rfm;
    RadioFileModeUnk1          *unk;
    RadioFileModeStruElem      *elem;

    rfm = (RadioFileModeStru_800ABB7C *)rank_dword_800E189C;
    elem = &rfm->field_0_array[ idx ];
    unk = &rfm->field_130_array[ idx - 5 ];

    elem->field_8_pFn = rank_800CD230;
    elem->field_C_unk1 = unk;
    if ( divisor <= 0 )
    {
        unk->field_4 = x0 * 65536;
        unk->field_C = y0 * 65536;
        unk->field_14 = x1 * 65536;
        unk->field_1C = y1 * 65536;
        elem->field_0 = 2;
    }
    else
    {
        unk->field_8 = ( x0 * 65536 - unk->field_4 ) / divisor;
        unk->field_10 = ( y0 * 65536 - unk->field_C ) / divisor;
        unk->field_18 = ( x1 * 65536 - unk->field_14 ) / divisor;
        unk->field_20 = ( y1 * 65536 - unk->field_1C ) / divisor;
        elem->field_0 = 1;
    }

    unk->field_24 = 0x3d482e;
    elem->field_4 = divisor;
}

void rank_800CD8D8( int index )
{
    RadioFileModeStruElem *entry;

    entry = &rank_dword_800E189C[ index ];
    entry->field_0 = 0;
}

void rank_800CD8F0( int x0, int y0, int x1, int y1, int divisor )
{
    RadioFileModeStru_800ABB7C *rfm;
    RadioFileModeStruElem      *elem;
    RadioFileModeUnk1          *unk;

    rfm = (RadioFileModeStru_800ABB7C *)rank_dword_800E189C;
    elem = &rfm->field_0_array[ 11 ];
    unk = (RadioFileModeUnk1 *)&rfm->field_220_unk1.field_18;

    elem->field_8_pFn = rank_800CD32C;
    elem->field_C_unk1 = unk;

    if ( divisor <= 0 )
    {
        unk->field_4 = x0 * 65536;
        unk->field_C = y0 * 65536;
        unk->field_14 = x1 * 65536;
        unk->field_1C = y1 * 65536;
        elem->field_0 = 2;
    }
    else
    {
        unk->field_8 = ( x0 * 65536 - unk->field_4 ) / divisor;
        unk->field_10 = ( y0 * 65536 - unk->field_C ) / divisor;
        unk->field_18 = ( x1 * 65536 - unk->field_14 ) / divisor;
        unk->field_20 = ( y1 * 65536 - unk->field_1C ) / divisor;
        elem->field_0 = 1;
    }

    elem->field_4 = divisor;
}

void rank_800CDA44( void *prim )
{
    RadioFileModeStruElem *entry;
    int i;

    entry = rank_dword_800E189C;
    for ( i = 0; i < 12; i++, entry++ )
    {
        if ( entry->field_0 == 0 ) continue;

        if ( entry->field_4 < 0 )
        {
            entry->field_4++;
        }
        else
        {
            entry->field_8_pFn( prim, entry );
            if ( entry->field_0 == 1 && --entry->field_4 == 0 ) entry->field_0 = 2;
        }
    }
}

void rank_800CDB1C( SPRT *sprt )
{
    LSTORE( 0x80808080, &sprt->r0 );
    setSprt( sprt );
    setClut( sprt, 960, 510 );
}

void rank_800CDB44( Work *work, char *string )
{
    KCB *kcb;
    int height;

    kcb = &work->kcb;

    height = kcb->height;
    kcb->height = 14;
    font_clear( kcb );
    kcb->height = height;

    font_draw_string( kcb, 0, 0, string, 0 );
    font_update( kcb );
}

void rank_800CDBB0( Work *work, u_long *ot, SELECT_INFO *info )
{
    KCB *kcb;
    SPRT *sprt;

    kcb = &work->kcb;
    _NEW_PRIM( sprt, work->prim_ptr );
    rank_800CDB1C( sprt );
    setXY0( sprt, 160 - kcb->max_width / 2, 200 );
    setUV0( sprt, 0, 4 );
    setWH( sprt, 252, 14 );
    addPrim( ot, sprt );
}

void rank_800CDC70( SELECT_INFO *info )
{
    if ( info != NULL ) GV_FreeMemory( GV_PACKET_MEMORY0, info );
}

void rank_800CDC98( SELECT_INFO **info, int num )
{
    if ( *info != NULL ) return;
    *info = GV_AllocMemory( GV_PACKET_MEMORY0, sizeof(SELECT_INFO) + num * sizeof(MENU_CURPOS) );
    if ( *info == NULL ) printf( rank_dword_800E06E4 );
}

void rank_800CDCF4( Work *work, char *message, SELECT_INFO *info )
{
    MENU_CURPOS *s2;
    char        *s1;
    int         *s4;
    int          s0;
    int          s5;
    int          a1;
    int          v0;
    int         *s6;
    register int         *t2;
    int          t0;
    int          v1;
    char        *new_var;
    SELECT_INFO *new_var2;
    char        *new_var3;
    int          new_var5;
    int          new_var6;
    int          new_var7;

    s2 = info->menu;
    s5 = -1;
    s0 = 0;
    s6 = (int *)(0x800C << 16);
    s4 = rank_dword_800C3320_array;
    s1 = (char *)info;
    do
    {
        v0 = 1;
        v0 <<= s0;
        new_var3 = s2->mes;
        if ( s6[ 0xC9E ] & v0 )
        {
            strcpy( new_var3, (char *)s4[ 0 ] );
            new_var = s1;
            new_var7 = rank_dword_800C3280;
            *(int *)( new_var + 0x44 ) = s0;
            if ( s0 == new_var7 )
            {
                s5 = (MENU_CURPOS *)new_var - (MENU_CURPOS *)info;
            }
            if ( s0 )
            {
                s1 += 0x24;
                s2++;
            }
            else
            {
                s1 += 0x24;
                s2++;
            }
        }
        s0++;
        s4++;
    } while ( s0 <= ( 2 + ( -1 ) ) );

    a1 = s5;
    new_var2 = info;
    if ( s2 == new_var2->menu )
    {
        t2 = (int *)rank_dword_800E0718;
        *(Copy8 *)( (char *)new_var2 + 0x24 ) = *(Copy8 *)t2;
        s2->field_20 = 2;
        s2++;
    }

    info->field_1C_kcb  = &work->kcb;
    new_var2->max_num   = (char)( s2 - info->menu );
    if ( a1 < 0 )
    {
        a1 = 0;
    }
    new_var5 = -1;
    do
    {
        new_var6 = 0xA0;
    }
    while ( 0 );
    info->field_0_xpos  = new_var6;
    info->current_index = a1;
    info->top           = 0;
    info->message       = message;
    info->field_E       = new_var5;
    info->field_2_ypos  = 0x64;
    info->field_10      = 0x80;
    info->open_count    = 4;
    info->field_18      = new_var5;
    info->field_12      = 0x80;
    info->field_14      = 1;
    info->current_dir   = 0;
}

void rank_800CDEB8( Work *work, char **menu_text, int menu_num, int initial, char *message, SELECT_INFO *info )
{
    MENU_CURPOS *menu;
    int i;

    menu = info->menu;
    for ( i = 0; i < menu_num; i++ )
    {
        strcpy( menu->mes, menu_text[ i ] );
        menu->field_20 = i;
        menu++;
    }

    info->field_1C_kcb = &work->kcb;
    info->max_num = menu - info->menu;
    info->current_index = initial;
    info->top = 0;
    info->message = message;
    info->field_E = 1;
    info->field_0_xpos = 160;
    info->field_2_ypos = 128;
    info->field_10 = 64;
    info->field_12 = 32;
    info->current_dir = 0;
    info->field_14 = 1;
}

void rank_800CDFC8( MenuPrim *prim, SELECT_INFO *info )
{
    int        i;
    int        xpos, ypos;
    TextConfig config;

    config.flags = 0x12;
    if ( info->field_14 != 0 )
    {
        config.color = 0x66748956;
    }
    else
    {
        config.color = 0x663d482e;
    }
    config.xpos = info->field_0_xpos;
    config.ypos = info->field_2_ypos;
    _menu_number_draw_string2( prim, &config, info->message );

    if ( info->max_num == 1 )
    {
        xpos = info->field_0_xpos;
    }
    else
    {
        xpos = info->field_0_xpos - info->field_10 / 2;
    }

    for ( i = 0; i < info->max_num; i++, xpos += info->field_10 )
    {
        config.xpos = xpos;
        ypos = info->field_2_ypos;
        config.ypos = ypos + 12;

        if ( i == info->current_index )
        {
            config.color = 0x66748956;
            if ( info->field_14 != 0 )
            {
                ypos += 16;
                rank_800CD8F0( config.xpos, ypos, info->field_12, 12, 2 );
            }
        }
        else
        {
            config.color = 0x663d482e;
        }
        _menu_number_draw_string2( prim, &config, info->menu[ i ].mes );
    }
}

int rank_800CE148( GV_PAD *pad, int *res, SELECT_INFO *info )
{
    u_short status;

    status = pad->status;
    if ( info->max_num > 1 )
    {
        if ( status & PAD_LEFT )
        {
            if ( info->current_index != 0 )
            {
                GM_SeSet2( 0, 63, SE_MENU_CURSOR );
                info->current_index = 0;
            }
        }
        else if ( status & PAD_RIGHT )
        {
            if ( info->current_index == 0 )
            {
                GM_SeSet2( 0, 63, SE_MENU_CURSOR );
                info->current_index = 1;
            }
        }
    }

    if ( pad->press & PAD_CIRCLE )
    {
        *res = info->menu[ info->current_index ].field_20;
        GM_SeSet2( 0, 63, SE_MENU_SELECT );
        return 1;
    }

    if ( pad->press & PAD_CROSS )
    {
        GM_SeSet2( 0, 63, SE_MENU_EXIT );
        *res = info->field_E;
        return 1;
    }

    return 0;
}

void rank_800CE260( MenuPrim *prim, u_long *ot )
{
    POLY_F3 *poly;

    if ( ( GV_Time % 16 ) >= 4 )
    {
        _NEW_PRIM( poly, prim );

        poly->x1 = 288;
        poly->y1 = 210;
        poly->x0 = poly->x1 - 4;
        poly->x2 = poly->x1 + 4;
        poly->y2 = poly->y1 - 4;
        poly->y0 = poly->y2;

        LSTORE( 0x80808080, &poly->r0 );
        setPolyF3( poly );
        addPrim( ot, poly );
    }
}

extern short linkvarbuf[];
const char rank_dword_800E0448[] = {0x91, 0xb, 0x90, '\''};
const char rank_dword_800E044C[] = {0x81, 0xd, 0x81, 0x19};
const char rank_dword_800E0450[] = {0x81, 'K', 0x81, '('};
const char rank_dword_800E0454[] = {'F', 'O', 'X', 'D'};
const char rank_dword_800E0458[] = {'I', 'E', 0x81, '/'};
const char rank_dword_800E045C[] = {0x91, 0x10, 0x91, 0x11};
const char rank_dword_800E0460[] = {0x90, 'd', 0x81, 0x15};
const char rank_dword_800E0464[] = {0x81, 'L', 0x81, '>'};
const char rank_dword_800E0468[] = {0x81, 0x19, 0xd0, 0x3};
const char rank_dword_800E046C[] = {0x0, 0x0, 0x0, 0x0};
const char rank_dword_800E0470[] = {0x81, 0x19, 0x81, '\''};
const char rank_dword_800E0474[] = {0x81, '+', 'F', 'O'};
const char rank_dword_800E0478[] = {'X', 'D', 'I', 'E'};
const char rank_dword_800E047C[] = {0x81, 0xc, 0x82, ' '};
const char rank_dword_800E0480[] = {0x82, 0x6, 0x82, 'S'};
const char rank_dword_800E0484[] = {0x82, 'M', 0xd0, 0x6};
const char rank_dword_800E0488[] = {0x82, ')', 0x81, 0x15};
const char rank_dword_800E048C[] = {0x81, 'L', 0x81, '&'};
const char rank_dword_800E0490[] = {0x81, 0x4, 0x81, '>'};
const char rank_dword_800E0494[] = {0x81, 0x19, 0xd0, 0x3};
const char rank_dword_800E0498[] = {0x0, 0x0, 0x0, 0x0};
const char rank_dword_800E049C[] = {0x82, '5', 0xc2, 0x9};
const char rank_dword_800E04A0[] = {0xd0, 0x6, 0x82, '>'};
const char rank_dword_800E04A4[] = {0xc2, '#', 0x82, '('};
const char rank_dword_800E04A8[] = {0x81, 0x17, 0x81, '&'};
const char rank_dword_800E04AC[] = {0x81, 0x4, 0x81, '>'};
const char rank_dword_800E04B0[] = {0x81, 0x19, 0xd0, 0x3};
const char rank_dword_800E04B4[] = {0x0, 0x0, 0x0, 0x0};
const char rank_dword_800E04B8[] = {'P', 'o', 'c', 'k'};
const char rank_dword_800E04BC[] = {'e', 't', 'S', 't'};
const char rank_dword_800E04C0[] = {'a', 't', 'i', 'o'};
const char rank_dword_800E04C4[] = {'n', 0x81, 'R', 0x82};
const char rank_dword_800E04C8[] = {'!', 0xc2, 0x7, 0xc2};
const char rank_dword_800E04CC[] = {'#', 0x82, 0xf, 0x81};
const char rank_dword_800E04D0[] = {0x17, 0x81, '&', 0x81};
const char rank_dword_800E04D4[] = {0x4, 0x81, '>', 0x81};
const char rank_dword_800E04D8[] = {0x19, 0xd0, 0x3, 0x0};
const char rank_dword_800E04DC[] = {0x82, ' ', 0x82, 0x6};
const char rank_dword_800E04E0[] = {0x82, 'S', 0x82, 'M'};
const char rank_dword_800E04E4[] = {0xd0, 0x6, 0x82, ')'};
const char rank_dword_800E04E8[] = {0x90, 0xcd, 0x81, '\''};
const char rank_dword_800E04EC[] = {0x81, 0x19, 0xd0, 0x3};
const char rank_dword_800E04F0[] = {0x0, 0x0, 0x0, 0x0};
const char rank_dword_800E04F4[] = {'P', 'o', 'c', 'k'};
const char rank_dword_800E04F8[] = {'e', 't', 'S', 't'};
const char rank_dword_800E04FC[] = {'a', 't', 'i', 'o'};
const char rank_dword_800E0500[] = {'n', 0x81, 0xc, 0x81};
const char rank_dword_800E0504[] = {0x15, 0x81, 0x15, 0x81};
const char rank_dword_800E0508[] = {'L', 0x81, '&', 0x81};
const char rank_dword_800E050C[] = {0x4, 0x81, '>', 0x81};
const char rank_dword_800E0510[] = {0x1b, 0x81, 'S', 0xd0};
const char rank_dword_800E0514[] = {0x3, 0x0, 0x0, 0x0};
const char rank_dword_800E0518[] = {0x82, '5', 0xc2, 0x9};
const char rank_dword_800E051C[] = {0xd0, 0x6, 0x82, '>'};
const char rank_dword_800E0520[] = {0xc2, '#', 0x82, '('};
const char rank_dword_800E0524[] = {0x81, '+', 0x91, 0x9};
const char rank_dword_800E0528[] = {0x91, '\n', 0x81, 0x17};
const char rank_dword_800E052C[] = {0x81, '>', 0x81, 0x17};
const char rank_dword_800E0530[] = {0x81, 0x1f, 0xd0, 0x3};
const char rank_dword_800E0534[] = {0x0, 0x0, 0x0, 0x0};
const char rank_dword_800E0538[] = {0x82, ' ', 0x82, 0x6};
const char rank_dword_800E053C[] = {0x82, 'S', 0x82, 'M'};
const char rank_dword_800E0540[] = {0xd0, 0x6, 0x82, ')'};
const char rank_dword_800E0544[] = {0x81, 0x17, 0x81, '>'};
const char rank_dword_800E0548[] = {0x81, 0x17, 0x81, 0x1f};
const char rank_dword_800E054C[] = {0xd0, 0x3, 0x0, 0x0};
const char rank_dword_800E0550[] = {'P', 'o', 'c', 'k'};
const char rank_dword_800E0554[] = {'e', 't', 'S', 't'};
const char rank_dword_800E0558[] = {'a', 't', 'i', 'o'};
const char rank_dword_800E055C[] = {'n', 0x81, 0xc, 0x91};
const char rank_dword_800E0560[] = {0x10, 0x91, 0x11, 0x90};
const char rank_dword_800E0564[] = {'d', 0x81, 0x15, 0x81};
const char rank_dword_800E0568[] = {'L', 0x81, '&', 0x81};
const char rank_dword_800E056C[] = {0x4, 0x81, '>', 0x81};
const char rank_dword_800E0570[] = {0x1b, 0x81, 'S', 0xd0};
const char rank_dword_800E0574[] = {0x3, 0x0, 0x0, 0x0};
const char rank_dword_800E0578[] = {0x90, 0x92, 0x81, 0xd};
const char rank_dword_800E057C[] = {0x82, '6', 0x82, 'M'};
const char rank_dword_800E0580[] = {0xc2, '#', 0x82, 0xf};
const char rank_dword_800E0584[] = {0x81, 0xc, 0x81, 0x1f};
const char rank_dword_800E0588[] = {0x81, 'J', 0x81, '>'};
const char rank_dword_800E058C[] = {0x81, 0x1b, 0x81, 'S'};
const char rank_dword_800E0590[] = {0xd0, 0x3, 0x0, 0x0};
const char rank_dword_800E0594[] = {0x82, 0x8, 0x82, 'I'};
const char rank_dword_800E0598[] = {0xd0, 0x6, 0x81, 0xc};
const char rank_dword_800E059C[] = {0x90, '~', 0x90, 0xca};
const char rank_dword_800E05A0[] = {0x81, 0x17, 0x81, '>'};
const char rank_dword_800E05A4[] = {0x81, 0x17, 0x81, 0x1f};
const char rank_dword_800E05A8[] = {0xd0, 0x3, 0x0, 0x0};
const char rank_dword_800E05AC[] = {0x82, ' ', 0x82, 0x6};
const char rank_dword_800E05B0[] = {0x82, 'S', 0x82, 'M'};
const char rank_dword_800E05B4[] = {0xd0, 0x6, 0x82, ')'};
const char rank_dword_800E05B8[] = {0x81, '\'', 0x81, 0xd};
const char rank_dword_800E05BC[] = {0x81, '>', 0x81, 0x1b};
const char rank_dword_800E05C0[] = {0x81, 'S', 0x81, '\''};
const char rank_dword_800E05C4[] = {0x81, 0x17, 0x81, 0x1f};
const char rank_dword_800E05C8[] = {0xd0, 0x3, 0x0, 0x0};
const char rank_dword_800E05CC[] = {0x82, ' ', 0x82, 0x6};
const char rank_dword_800E05D0[] = {0x82, 'S', 0x82, 'M'};
const char rank_dword_800E05D4[] = {0xd0, 0x6, 0x82, ')'};
const char rank_dword_800E05D8[] = {0x81, 0xc, 0x91, 0x7};
const char rank_dword_800E05DC[] = {0x91, 0x8, 0x81, 0x17};
const char rank_dword_800E05E0[] = {0x81, '>', 0x81, 0x17};
const char rank_dword_800E05E4[] = {0x81, 0x1f, 0xd0, 0x3};
const char rank_dword_800E05E8[] = {0x0, 0x0, 0x0, 0x0};
const char rank_dword_800E05EC[] = {0x0, 0x0, 0x0, 0x0};
const char rank_dword_800E05F0[] = {0x82, '!', 0xc2, 0x7};
const char rank_dword_800E05F4[] = {0xc2, '#', 0x82, 0xf};
const char rank_dword_800E05F8[] = {0x90, 0xcd, 0x81, '\''};
const char rank_dword_800E05FC[] = {0x81, 0x19, 0xd0, 0x3};
const char rank_dword_800E0600[] = {0x0, 0x0, 0x0, 0x0};
const char rank_dword_800E0604[] = {0x82, '!', 0xc2, 0x7};
const char rank_dword_800E0608[] = {0xc2, '#', 0x82, 0xf};
const char rank_dword_800E060C[] = {0x81, 0x17, 0x81, '>'};
const char rank_dword_800E0610[] = {0x81, 0x17, 0x81, 0x1f};
const char rank_dword_800E0614[] = {0xd0, 0x3, 0x0, 0x0};
const char rank_dword_800E0618[] = {'F', 'O', 'X', 'D'};
const char rank_dword_800E061C[] = {'I', 'E', 0x81, 0xc};
const char rank_dword_800E0620[] = {0x81, '?', 0x81, '$'};
const char rank_dword_800E0624[] = {0x81, 0xb, 0x81, 'J'};
const char rank_dword_800E0628[] = {0x81, '>', 0x81, 0x1b};
const char rank_dword_800E062C[] = {0x81, 'S', 0xd0, 0x3};
const char rank_dword_800E0630[] = {0x0, 0x0, 0x0, 0x0};
const char rank_dword_800E0634[] = {0x82, '!', 0xc2, 0x7};
const char rank_dword_800E0638[] = {0xc2, '#', 0x82, 0xf};
const char rank_dword_800E063C[] = {0x81, '\'', 0x81, 0xd};
const char rank_dword_800E0640[] = {0x81, '>', 0x81, 0x1b};
const char rank_dword_800E0644[] = {0x81, 'S', 0x81, '\''};
const char rank_dword_800E0648[] = {0x81, 0x17, 0x81, 0x1f};
const char rank_dword_800E064C[] = {0xd0, 0x3, 0x0, 0x0};
const char rank_dword_800E0650[] = {0x82, '!', 0xc2, 0x7};
const char rank_dword_800E0654[] = {0xc2, '#', 0x82, 0xf};
const char rank_dword_800E0658[] = {0x81, 0xc, 0x91, 0x7};
const char rank_dword_800E065C[] = {0x91, 0x8, 0x81, 0x17};
const char rank_dword_800E0660[] = {0x81, '>', 0x81, 0x17};
const char rank_dword_800E0664[] = {0x81, 0x1f, 0xd0, 0x3};
const char rank_dword_800E0668[] = {0x0, 0x0, 0x0, 0x0};
const char rank_dword_800E066C[] = {0x82, '5', 0xc2, 0x9};
const char rank_dword_800E0670[] = {0xd0, 0x6, 0x82, '>'};
const char rank_dword_800E0674[] = {0xc2, '#', 0x82, '('};
const char rank_dword_800E0678[] = {0x81, 0x17, 0x81, '>'};
const char rank_dword_800E067C[] = {0x81, 0x19, 0x81, 0xb};
const char rank_dword_800E0680[] = {0xc0, '?', 0x0, 0x0};
const char rank_dword_800E0684[] = {0x91, 0xb, 0x90, '\''};
const char rank_dword_800E0688[] = {0x81, 0xd, 0x81, 0x17};
const char rank_dword_800E068C[] = {0x81, '&', 0x81, 'H'};
const char rank_dword_800E0690[] = {0x81, 'M', 0x81, 0x17};
const char rank_dword_800E0694[] = {0x81, 0x4, 0x81, '\''};
const char rank_dword_800E0698[] = {0x81, 0x19, 0x81, 0xb};
const char rank_dword_800E069C[] = {0xc0, '?', 0x0, 0x0};
const char rank_dword_800E06A0[] = "FORMAT OK?";
const char rank_dword_800E06AC[] = "OVERWRITE OK?";
const char rank_dword_800E06BC[] = "ERROR";
const char rank_dword_800E06C4[] = "COMPLETE";
const char rank_dword_800E06D0[] = "NO MEMORY FOR OBJ\n";
const char rank_dword_800E06E4[] = "NO MEMORY FOR INFO\n";
const char rank_dword_800E06F8[] = "MEMORY CARD 2";
const char rank_dword_800E0708[] = "MEMORY CARD 1";
const char rank_dword_800E0718[] = "NO CARD";
const char rank_dword_800E0720[] = "DOWNLOAD";
const char rank_dword_800E072C[] = {0x0, 0x0, 0x0, 0x0};
const char rank_dword_800E0730[] = "NO SPACE";
const char rank_dword_800E073C[] = "FOXDIE";
const char rank_dword_800E0744[] = "CHECKING";
const char rank_dword_800E0750[] = "NO FILE";
const char rank_dword_800E0758[] = "SELECT MEMORY CARD";
const char rank_dword_800E076C[] = "NO";
const char rank_dword_800E0770[] = "YES";
const char rank_dword_800E0774[] = "PRESS * TO EXIT";
const char rank_dword_800E0784[] = "Res %d\n";
const char rank_dword_800E078C[] = "%d/100";
const char rank_dword_800E0794[] = "END SAVE MODE\n";
const char rank_dword_800E07A4[] = "END STATE %d\n";
extern int   rank_dword_800C328C_array[];
extern int   rank_dword_800C32F4_array[];
extern int   rank_dword_800C32FC_array[];
extern int   rank_dword_800C3320_array[];
extern int   rank_dword_800E1878;
extern int   rank_dword_800E1880;
#define rank_dword_800E1880_array  (&rank_dword_800E1880)
extern RadioFileModeStruElem *rank_dword_800E189C;
extern int   rank_dword_800E18A0;
extern int   rank_dword_800E18A4;
#define rank_dword_800E18A4_array  (&rank_dword_800E18A4)
extern int   rank_dword_800E0F60;
void rank_800CDCF4( Work *work, char *message, SELECT_INFO *info );

int rank_800CE330( Work *work, GV_PAD *pad, int field_50 )
{
    TextConfig     config;
    u_long        *ot;
    GV_PAD       *pPad;
    char        **captions;
    unsigned int  flags;
    int           res;
    int           res2;
    int           divisor;
    int           flagsExtracted;
    DR_TPAGE     *tpage;
    char          sp28[0x20];

    ot = work->prim_ptr->ot;
    if ( field_50 == 0 )
    {
        captions = (char **)&rank_dword_800C3270_array[ 7 ];
        rank_dword_800C330C = (int)rank_dword_800E0720;
        rank_dword_800C330C_array[ 1 ] = (int)rank_dword_800E072C;
        rank_dword_800C330C_array[ 3 ] = (int)rank_dword_800E0730;
    }
    else
    {
        captions = (char **)&rank_dword_800C3270_array[ 21 ];
        rank_dword_800C330C = (int)rank_dword_800E073C;
        rank_dword_800C330C_array[ 1 ] = (int)rank_dword_800E0744;
        rank_dword_800C330C_array[ 3 ] = (int)rank_dword_800E0750;
    }
    switch ( rank_dword_800E18A0 )
    {
    case 0:
        sub_80048124();
        rank_dword_800E18A4 = 0;
        font_set_color( &work->kcb, 1, 0x19F2, 0 );
        font_clut_update( &work->kcb );
        rank_dword_800E18A0 = 1;
        rank_dword_800E18A8 = 0;
        rank_dword_800E1898 = 0;
        rank_dword_800E1894 = 0;
        rank_dword_800E1890 = 0;
        rank_800CD568( 0, 0xA0, 0x64, 0, 0 );
        rank_800CD8F0( 0xA0, 0x67, 0x60, 0xC, 0 );
        GM_SeSet2( 0, 0x3F, 0x20 );
        rank_dword_800C3288 = 0;
        rank_dword_800C327C = -1;
        break;
    case 1:
        rank_800CD568( 3, 0xA0, 0x80, 0, -1 );
        flags = rank_dword_800E1874;
        if ( flags == 0 )
        {
            break;
        }
        if ( flags == (int)0xC1000001 )
        {
            rank_800CD568( 2, 0xA0, 0x80, 0, 2 );
        }
        if ( flags == 0x1000009 )
        {
            rank_800CD568( 2, 0xA0, 0x80, 0, 1 );
            rank_800CD8F0( 0xA0, 0x83, 0x60, 0xC, 4 );
            rank_dword_800E18A0 = 6;
            rank_dword_800E1874 = 0;
            mts_wup_tsk( 8 );
            rank_800CDB44( work, captions[ 9 ] );
            rank_dword_800E18A4 = 0xF;
            break;
        }
        if ( flags & 0x4000000 )
        {
            rank_800CD568( 2, 0xA0, 0x80, 0, 4 );
            rank_800CD8F0( 0xA0, 0x83, 0x60, 0xC, 4 );
        }
        if ( flags & 0x1000000 )
        {
            rank_800CDB44( work, captions[ (unsigned char)rank_dword_800E1874 ] );
            rank_dword_800E18A4 = 0xF;
        }
        if ( flags & 0x40000000 )
        {
            rank_dword_800E18A0 = 2;
            rank_dword_800E18A4 = 1;
        }
        else if ( flags & 0x20000000 )
        {
            rank_dword_800E18A4 = 0;
            switch ( (unsigned char)rank_dword_800E1874 )
            {
            case 1:
                if ( rank_dword_800E1894 != 0 )
                {
                    divisor = 4;
                }
                else
                {
                    divisor = -4;
                }
                if ( rank_dword_800E1890 != 0 )
                {
                    rank_800CDC70( (SELECT_INFO *)rank_dword_800E1890 );
                    rank_dword_800E1890 = 0;
                }
                rank_800CDC98( (SELECT_INFO **)&rank_dword_800E1894, 3 );
                rank_dword_800E18A8 = rank_dword_800E1894;
                rank_800CDCF4( work, rank_dword_800E0758, (SELECT_INFO *)rank_dword_800E1894 );
                rank_dword_800E18A0 = 3;
                rank_800CD568( 0, 0xA0, 0x18, 4, 0 );
                rank_800CD688( 4, 0xA0, 0x64, divisor, (SELECT_INFO *)rank_dword_800E1894 );
                rank_800CD760( 5, 0xA0, 0x1A, 0xA0, 0x1A, divisor );
                rank_800CD760( 6, 0xA0, 0x20, 0xA0, 0x60, divisor );
                rank_800CD8D8( 7 );
                rank_800CD8D8( 8 );
                break;
            }
        }
        else if ( flags & 0x10000000 )
        {
            flagsExtracted = ( ( flags >> 20 ) ^ 1 );
            flagsExtracted &= 1;
            rank_dword_800E18A0 = 5;
            rank_800CDC98( (SELECT_INFO **)&rank_dword_800E1898, 2 );
            rank_dword_800E18A8 = rank_dword_800E1898;
            rank_800CDEB8( work, (char **)&rank_dword_800C3320_array[ 2 ], 2, flagsExtracted,
                           (char *)( (char **)rank_dword_800C32FC_array )[ (unsigned char)rank_dword_800E1874 ],
                           (SELECT_INFO *)rank_dword_800E1898 );
            rank_800CDB44( work, (char *)( (char **)rank_dword_800C32F4_array )[ (unsigned char)rank_dword_800E1874 ] );
            rank_dword_800E18A4 = 1;
        }
        else if ( (int)flags < 0 )
        {
            rank_dword_800E18A0 = 7;
            rank_dword_800E1874 = 0;
            mts_wup_tsk( 8 );
        }
        else
        {
            rank_dword_800E18A0 = 1;
            rank_dword_800E1874 = 0;
            mts_wup_tsk( 8 );
        }
        break;
    case 2:
        if ( pad->press & 0xF0 )
        {
            rank_dword_800E18A4 = 0;
            if ( rank_dword_800E1874 < 0 )
            {
                rank_dword_800E18A0 = 7;
            }
            else
            {
                rank_dword_800E18A0 = 1;
            }
            rank_dword_800E1874 = 0;
            mts_wup_tsk( 8 );
            rank_800CD568( 3, 0xA0, 0x80, 0, -1 );
            rank_800CD568( 2, 0xA0, 0x80, 0, -1 );
        }
        else
        {
            rank_800CE260( work->prim_ptr, ot );
        }
        break;
    case 3:
        if ( rank_dword_800C3278 & 0x80 )
        {
            rank_800CDCF4( work, rank_dword_800E0758, rank_dword_800E1894 );
            rank_dword_800C3278 &= ~0x80;
        }
        config.xpos  = 0xA0;
        config.ypos  = 0xC8;
        config.flags = 0x12;
        config.color = 0x66748956;
        _menu_number_draw_string2( work->prim_ptr, &config, rank_dword_800E0774 );
        if ( rank_800CE148( pad, &res, (SELECT_INFO *)rank_dword_800E1894 ) != 0 )
        {
            printf( rank_dword_800E0784, res );
            rank_dword_800E1874 = 0;
            rank_dword_800E18A0 = 1;
            rank_dword_800E18A4 = 0;
            ((SELECT_INFO *)rank_dword_800E1894)->field_14 = 0;
            rank_dword_800E1878 = res;
        }
        break;
    case 5:
        if ( rank_800CE148( pad, &res2, (SELECT_INFO *)rank_dword_800E1898 ) != 0 )
        {
            printf( rank_dword_800E0784, res2 );
            ((SELECT_INFO *)rank_dword_800E1898)->field_14 = 0;
            if ( res2 == -1 )
            {
                rank_800CD8D8( 8 );
            }
            rank_dword_800E1874 = 0;
            rank_dword_800E1878 = res2;
            mts_wup_tsk( 8 );
            rank_dword_800E18A0 = 1;
            rank_dword_800E18A4 = 0;
        }
        else
        {
            rank_800CDFC8( work->prim_ptr, (SELECT_INFO *)rank_dword_800E18A8 );
        }
        break;
    case 6:
        if ( field_50 == 0 )
        {
            char *buf = sp28;
            sprintf( buf, rank_dword_800E078C, rank_dword_800E0F60 );
            *(char **)( (char *)rank_dword_800E189C + 0xFC ) = buf;
        }
        if ( rank_dword_800E1874 == 0x10000FF )
        {
            rank_dword_800E1874 = 0;
            mts_wup_tsk( 8 );
            rank_dword_800E18A0 = 1;
        }
        break;
    case 7:
        printf( rank_dword_800E0794 );
        rank_800CDC70( (SELECT_INFO *)rank_dword_800E1890 );
        rank_800CDC70( (SELECT_INFO *)rank_dword_800E1894 );
        rank_800CDC70( (SELECT_INFO *)rank_dword_800E1898 );
        rank_800CD540();
        printf( rank_dword_800E07A4, GM_LastResultFlag );
        return 1;
    }
    if ( rank_dword_800E18A4 >= 2 )
    {
        rank_dword_800E18A4--;
    }
    else if ( rank_dword_800E18A4 > 0 )
    {
        rank_800CDBB0( work, ot, (SELECT_INFO *)rank_dword_800E18A8 );
    }
    _NEW_PRIM( tpage, work->prim_ptr );
    setDrawTPage( tpage, 0, 1, getTPage( 0, 1, 960, 256 ) );
    addPrim( ot, tpage );
    rank_800CDA44( work->prim_ptr );
    return 0;
}

void rank_800CEBA8( Work *work )
{
    u_long *ot;

    work->prim_ptr->next = work->prim_ptr->buf[ GV_Clock ];
    work->prim_ptr->end = work->prim_ptr->next + 0x2000;

    ot = DG_Chanl( 1 )->ot[ GV_Clock ];
    work->prim_ptr->ot = ot;

    if ( rank_800CE330( work, &GM_CurrentPadData[ 2 ], work->field_50 ) )
    {
        GV_DestroyActor( work );
    }
}

void rank_800CEC40( Work *work )
{
    GCL_ARGS arg;
    long data[ 2 ];

    GV_ResetPacketMemory();
    GV_PauseLevel &= ~GV_PAUSE_STOP;
    DG_RestartMainChanlSystem();

    if ( work->proc_id >= 0 )
    {
        arg.argc = 2;
        arg.argv = data;
        data[ 0 ] = rank_dword_800E1870;
        data[ 1 ] = rank_dword_800C326C[ 1 ] - 48;
        GCL_ForceExecProc( work->proc_id, &arg );
    }
}

void *rank_800CECC0( int arg0 )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_MANAGER, sizeof(Work) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, rank_800CEBA8, rank_800CEC40, "pocket.c" );

        if ( GCL_GetOption( 'p' ) )
        {
            work->proc_id = GCL_GetNextInt();
        }
        else
        {
            work->proc_id = -1;
        }

        work->prim.buf[ 0 ] = work->primbuf[ 0 ];
        work->prim.buf[ 1 ] = work->primbuf[ 1 ];
        work->prim_ptr = &work->prim;

        GV_PauseLevel |= GV_PAUSE_STOP;

        DG_FreeObjectQueue();
        DG_BackGroundBlack();
        GV_SetPacketTempMemory();

        rank_800CD074( work );
        rank_800CD4E4();

        work->field_50 = arg0;

        if ( arg0 == 0 )
        {
            rank_dword_800E187C = 2;
        }
        else
        {
            rank_dword_800E187C = 3;
        }

        rank_dword_800E1878 = -1;

        mts_wup_tsk( 8 /* MTSID_POCKET */ );

        rank_dword_800E18A0 = 0;
    }
    return (void *)work;
}

void *rank_800CEDCC( void )
{
    return rank_800CECC0( 0 );
}

void *rank_800CEDEC( void )
{
    return rank_800CECC0( 1 );
}
