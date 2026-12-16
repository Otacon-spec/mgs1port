#include "common.h"
#include "libgcl/libgcl.h"

int s10a_800C9D5C( int a0, short *buf )
{
    int   count;
    char *str;

    count = 0;
    while ( ( str = GCL_NextStr() ) != NULL )
    {
        *buf++ = GCL_StrToInt( str );
        count++;
    }
    return count;
}

int s10a_800C9DB4( int a0, int *buf )
{
    int   count;
    char *str;

    count = 0;
    while ( ( str = GCL_NextStr() ) != NULL )
    {
        *buf++ = GCL_StrToInt( str );
        count++;
    }
    return count;
}
