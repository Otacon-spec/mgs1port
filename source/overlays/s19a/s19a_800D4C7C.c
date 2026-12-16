int s19a_800D4C7C(char *work)
{
    int time;

    *(int *)(work + 0xB38) |= 0x20000;
    *(short *)(work + 0xB48) = *(short *)(work + 0xC2C);
    time = *(int *)(work + 0xB28);
    if (time == 0)
    {
        *(int *)(work + 0xB38) |= 0x80000;
    }
    else if (time == 8)
    {
        return 1;
    }

    (*(int *)(work + 0xB28))++;
    return 0;
}

int s19a_800D4CD8(char *work)
{
    int time;

    *(int *)(work + 0xB38) |= 0x10000;
    *(short *)(work + 0xB48) = *(short *)(work + 0xC2C);
    time = *(int *)(work + 0xB28);
    if (time == 30)
    {
        *(int *)(work + 0xB38) |= 0x100000;
    }
    else if (*(short *)(work + 0xB6) != 0)
    {
        return 1;
    }

    (*(int *)(work + 0xB28))++;
    return 0;
}

int s19a_800D4D3C(char *work)
{
    int time;

    *(int *)(work + 0xB38) |= 0x10000;
    time = *(int *)(work + 0xB28);
    if (time == 0)
    {
        *(int *)(work + 0xB38) |= 0x200000;
    }
    else if (*(short *)(work + 0xB6) != 0)
    {
        return 1;
    }

    *(short *)(work + 0xB48) = *(short *)(work + 0xC2C);
    (*(int *)(work + 0xB28))++;
    return 0;
}
