extern short s03d_800D2DBC(char *work);

int s03d_800D3184(char *work)
{
    short dir;

    if ((*(int *)(work + 0xB28) & 0x1F) == 0)
    {
        *(int *)(work + 0xC08) = -1;
        *(int *)(work + 0xBEC) = -1;
        s03d_800D2DBC(work);
    }

    dir = s03d_800D2DBC(work);
    *(short *)(work + 0xB48) = dir;
    if (dir < 0)
    {
        return 1;
    }

    (*(int *)(work + 0xB28))++;
    return 0;
}
