typedef void (*Fn)(void *);

void ZAKO11E_ExecPutChar_800D8080(char *work)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if (((Fn *)(work + 0xB00))[i] != 0)
        {
            ((Fn *)(work + 0xB00))[i](work);
        }
    }
}
