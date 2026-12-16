int s14e_800CD4A8(char *work)
{
    int time;

    time = *(int *)(work + 0xB28);
    *(int *)(work + 0xB38) |= 0x10000;
    *(short *)(work + 0xB48) = *(short *)(work + 0xC2C);
    if (time < 10)
    {
        if ((time & 1) == 0)
        {
            *(int *)(work + 0xB38) |= 0x40000;
        }
    }
    else if (time >= 20)
    {
        return 1;
    }

    (*(int *)(work + 0xB28))++;
    return 0;
}
