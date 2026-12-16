void d18a_snake18_800CCB50(char *work)
{
    int temp;
    char *obj;
    short s3_val;
    unsigned short flags;

    obj = *(char **)(work + 0x7E8);
    
    if (*(int *)0x800B45B0 & 0x80)
    {
        func_800CC90C();
        goto end;
    }

    flags = *(unsigned short *)(obj + 0x6);
    s3_val = *(short *)(obj + 0x3E);

    if ((flags & 0x6) == 0)
    {
        if (flags & 0x80)
        {
            d18a_snake18_800CC8B0(work, 0x20);
            d18a_snake18_800CCB0C(obj);
            *(char *)(work + 0x90E) = 0xFF;
            *(char *)(work + 0x90D) = 0x8;
        }
        goto end;
    }

    temp = *(int *)(work + 0x7E4) & 0x2;
    if (temp != 0)
        goto path_e04;
    
    temp = *(int *)0x800B45B0 & 0x1002;
    if (temp != 0)
        goto path_e04;
    
    temp = *(int *)(work + 0x868) & 0x200;
    if (temp != 0)
        goto path_e04;
    
    if (*(int *)(work + 0x89C) != 1)
        goto path_e04;

    temp = 0;
    goto check_v0;

path_e04:
    temp = 1;

check_v0:
    if (temp == 0)
    {
        d18a_snake18_800CC8B0(work, 0x20);
        func_800CB7D0(work, 0x6);
        GM_SeSet(work + 0x20, 0x26);

        if (*(int *)0x800B43CC & 0x2)
        {
            if (s3_val == 1 || s3_val == 3)
            {
                NewPadVibration((void *)0x800C3800, 1);
                NewPadVibration((void *)0x800C3804, 2);
            }
            else
            {
                NewPadVibration((void *)0x800C380C, 1);
                NewPadVibration((void *)0x800C3810, 2);
            }
        }

        GM_ConfigObjectAction(obj, 0, 0, 0, 0);

        if (*(short *)(obj + 0x26) > 0)
        {
            *(int *)(work + 0x8AC) = 0x800D039C;
            *(int *)(work + 0x8B0) = 0;
            *(short *)(work + 0x912) = 0;
            *(short *)(work + 0x910) = 0;
            *(short *)(work + 0x70) = 0;
            *(short *)(work + 0x6C) = 0;
        }
        goto set_900;
    }

    *(int *)0x800B45B0 |= 0x100;

    if (*(int *)(work + 0x834) != 0)
    {
        temp = *(int *)(work + 0x834);
        *(unsigned short *)(temp + 0x6) &= 0xFFFD;
        *(int *)(work + 0x834) = 0;
        *(short *)(work + 0x924) = 0;
    }

    func_800CB838(work);

    temp = *(int *)(work + 0x874);
    *(int *)(temp + 0x24) |= 0x100;
    GM_ConfigMotionAdjust(temp, 0);
    GM_ExitBehindCamera();

    if (*(int *)0x800B45B0 & 0x4)
    {
        *(int *)(work + 0x8AC) = 0x800DEF0;
    }
    else if (flags & 0x2)
    {
        *(int *)(work + 0x8AC) = 0x800DEF0;
    }
    else
    {
        if (s3_val == 1 || s3_val == 3)
        {
            *(int *)(work + 0x8AC) = 0x800D003C;
            GM_SeSet(work + 0x20, 0x26);

            if (*(int *)0x800B43CC & 0x2)
            {
                NewPadVibration((void *)0x800C3800, 1);
                NewPadVibration((void *)0x800C3804, 2);
            }

            *(int *)(work + 0x7E4) &= 0xFFFB;
        }
        else
        {
            *(int *)(work + 0x8AC) = 0x800D0198;
            *(int *)(work + 0x904) = *(int *)(obj + 0x2C);
            *(int *)(work + 0x908) = *(int *)(obj + 0x30);
            func_800CB378(work + 0x20);
            *(int *)(work + 0x7E4) |= 0x4;
            GM_SeSet(work + 0x20, 0x19);

            if (*(int *)0x800B43CC & 0x2)
            {
                NewPadVibration((void *)0x800C380C, 1);
                NewPadVibration((void *)0x800C3810, 2);
            }
        }
    }

    *(int *)(work + 0x8B0) = 0;
    *(short *)(work + 0x912) = 0;
    *(short *)(work + 0x910) = 0;
    *(short *)(work + 0x70) = 0;
    *(short *)(work + 0x6C) = 0;

set_900:
    *(short *)(work + 0x900) = 0x1C2;
    *(int *)0x800B45B0 &= 0x77CF;

    if (*(short *)(work + 0xAC) != 0)
    {
        *(int *)(work + 0x10) = 0;
        GM_ConfigObjectOverride(work + 0x9C, 0, 0, 4, 0);
    }

end:
    *(char *)(work + 0x90E) = 0xFF;
    *(char *)(work + 0x90D) = 0x8;
    d18a_snake18_800CCB0C(obj);
}
