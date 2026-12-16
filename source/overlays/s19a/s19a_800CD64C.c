#include "libgcl/libgcl.h"

int s10a_800C9D5C(int unused, short *out)
{
    int   count;
    char *str;

    count = 0;
    while ((str = GCL_NextStr()) != 0)
    {
        *out++ = GCL_StrToInt(str);
        count++;
    }
    return count;
}

int s10a_800C9DB4(int unused, int *out)
{
    int   count;
    char *str;

    count = 0;
    while ((str = GCL_NextStr()) != 0)
    {
        *out++ = GCL_StrToInt(str);
        count++;
    }
    return count;
}
