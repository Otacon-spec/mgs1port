void func_800CCC3C(DogWork *work, int index)
{
    char    *base;
    char    *slot;
    char    *saved;
    char    *route_vec;
    CONTROL *control;
    OBJECT  *object;
    HZD_HDL *hzd;
    SVECTOR  sp18;
    SVECTOR  sp10;
    int      state;
    int      route;
    int      rand;
    int      value;
    HZD_ZON *zone;

    base = (char *)work;
    control = &work->field_28[index];
    object = &work->field_19C[index];
    slot = base + (index * 4);
    saved = base + (index * 8) + 0x10B0;
    route_vec = base + (index * 8) + 0x152C;
    hzd = control->map->hzd;
    state = work->field_1510[index];

    if ((unsigned int)state >= 0x21)
    {
        return;
    }

    switch (state)
    {
    case 0:
        work->field_1510[index] = 1;
        *(int *)(saved + 0x0) = *(int *)((char *)control + 0x0);
        *(int *)(saved + 0x4) = *(int *)((char *)control + 0x4);
        s12c_dog_800CA458(work, 0x12, index);
        value = index * 0x24 + 0x14;
        *(int *)(slot + 0x1550) = value;
        *(short *)((char *)control + 0x4E) = *(short *)(route_vec + 0x2);
        if (*(int *)(slot + 0x151C) < 0xBB8)
        {
            *(int *)(slot + 0x1550) = index * 0x24 + 0x14;
            work->field_1510[index] = 6;
            *(int *)(saved + 0x0) = *(int *)((char *)control + 0x0);
            *(int *)(saved + 0x4) = *(int *)((char *)control + 0x4);
            break;
        }

        if (*(int *)(slot + 0x1550) > 0)
        {
            *(int *)(saved + 0x0) = *(int *)((char *)control + 0x0);
            *(int *)(saved + 0x4) = *(int *)((char *)control + 0x4);
            if ((work->field_155C[index] & 0x1F) == 0)
            {
                GM_SeSet(control, 0x81);
            }
            Dog_800CB23C(work, 2, 1, index);
            break;
        }

        work->field_1510[index] = 2;
        GM_SeSetMode(control, 0x85, 0);
        break;

    case 1:
        if (work->field_1604 == 0)
        {
            if ((work->field_155C[index] & 0x1F) == 0)
            {
                GM_SeSetMode(control, 0xBE, 0);
            }
        }
        else if ((work->field_155C[index] & 0x1F) == 0)
        {
            GM_SeSetMode(control, 0xBC, 0);
        }

        *(int *)(slot + 0x14A8) = HZD_GetAddress(hzd, (SVECTOR *)control, *(int *)(slot + 0x14A8));
        *(int *)(base + 0x15E0) = HZD_GetAddress(hzd, (SVECTOR *)(base + 0x15E8), -1);
        route = HZD_LinkRoute(hzd, *(int *)(slot + 0x14A8), *(int *)(base + 0x15E0), (SVECTOR *)control);
        zone = &hzd->header->zones[route];
        sp18.vx = zone->x;
        sp18.vy = zone->z;
        sp18.vz = zone->y;
        Dog_800CABF4((SVECTOR *)control, &sp18, &sp10);
        s12c_dog_800CB97C((SVECTOR *)((char *)control + 0x4C), &sp10, 8);
        Dog_800C9F48(work, index);
        Dog_800CB23C(work, 0, 4, index);
        break;

    case 2:
        rand = GV_RandU(2);
        if (rand == 0)
        {
            func_800C40E8((char *)object->objs + 0x270);
        }
        Dog_800CB23C(work, 0x19, 0x20, index);
        break;

    case 3:
        if ((work->field_155C[index] & 0x7) == 0)
        {
            if (index == 0)
            {
                GM_SeSetMode((CONTROL *)(base + 0x28), 0xA4, 0);
            }
            else if (index == 1)
            {
                GM_SeSetMode((CONTROL *)(base + 0xA4), 0xA5, 0);
            }
            else
            {
                GM_SeSetMode(control, 0xB7, 0);
            }
        }
        s12c_dog_800CA96C(work, index, 0x60);
        Dog_800CB23C(work, 4, 0x11, index);
        if (*(int *)(slot + 0x151C) < 0x190 && Dog_800CAB34(work, index) != 0)
        {
            if ((*(int *)0x800B4CD0 & 3) == 0)
            {
                work->field_1510[index] = 0x14;
            }
            else
            {
                work->field_1510[index] = 0x1B;
            }
        }
        break;

    case 4:
        if ((work->field_155C[index] & 0xF) == 0)
        {
            Dog_800CBBE8(work, index);
        }
        if (work->field_1600 < 2 && *(int *)(slot + 0x151C) < 0xC9)
        {
            work->field_1510[index] = 4;
        }
        if (work->field_1604 != 0)
        {
            Dog_800CAB68(work, index, 0x10);
        }
        break;

    case 5:
        if ((work->field_155C[index] & 0x64) == 0)
        {
            work->field_1510[index] = 6;
            *(int *)(saved + 0x0) = *(int *)((char *)control + 0x0);
            *(int *)(saved + 0x4) = *(int *)((char *)control + 0x4);
        }
        if ((work->field_155C[index] & 0x1F) == 0)
        {
            GM_SeSet(control, 0x81);
        }
        Dog_800CB23C(work, 2, 6, index);
        break;

    case 6:
        if ((work->field_155C[index] & 0x10) == 0)
        {
            GM_SeSetMode(control, 0x85, 0);
        }
        s12c_dog_800CA96C(work, index, 0x60);
        Dog_800CB23C(work, 0x11, 0x11, index);
        break;

    case 7:
        Dog_800CB23C(work, 0x13, 0x14, index);
        if (work->field_1600 < 2)
        {
            Dog_800CBBE8(work, index);
        }
        if (*(int *)(slot + 0x151C) < 0x385)
        {
            work->field_1510[index] = 4;
        }
        break;

    case 8:
        rand = GV_RandU(2);
        if (rand == 0)
        {
            work->field_1510[index] = 0x0B;
        }
        else if (rand == 1)
        {
            work->field_1510[index] = 0x0D;
        }
        else
        {
            work->field_1510[index] = 0x0B;
        }
        break;

    case 0x0B:
        s12c_dog_800CA96C(work, index, 0x60);
        Dog_800CB23C(work, 4, 0x11, index);
        if (*(int *)(slot + 0x151C) < 0x190)
        {
            if (Dog_800CAB34(work, index) != 0)
            {
                work->field_1510[index] = 0x14;
            }
        }
        break;

    case 0x0D:
        s12c_dog_800CA96C(work, index, 0x60);
        Dog_800CB23C(work, 0x11, 0x11, index);
        if (*(int *)(slot + 0x151C) < 0x190)
        {
            if (Dog_800CAB34(work, index) != 0)
            {
                work->field_1510[index] = 0x1B;
            }
        }
        break;

    case 0x13:
        Dog_800CB23C(work, 0x13, 0x14, index);
        if (work->field_1600 < 2)
        {
            Dog_800CBBE8(work, index);
        }
        Dog_800CAB68(work, index, 0x10);
        break;

    case 0x14:
        Dog_800CB23C(work, 0, 4, index);
        break;

    case 0x19:
        Dog_800CB23C(work, 0x19, 0x20, index);
        break;

    case 0x1B:
        Dog_800CB23C(work, 0x1B, 0x1B, index);
        break;

    case 0x20:
        Dog_800CB23C(work, 0x10, 0, index);
        break;

    default:
        break;
    }

    if (work->field_1510[index] == 5 || work->field_1510[index] == 6 || work->field_1510[index] == 0x14 || work->field_1510[index] == 0x1B)
    {
        *(int *)(slot + 0x14A8) = HZD_GetAddress(hzd, (SVECTOR *)control, *(int *)(slot + 0x14A8));
        *(int *)(base + 0x15E0) = HZD_GetAddress(hzd, (SVECTOR *)(base + 0x15E8), -1);
        route = HZD_LinkRoute(hzd, *(int *)(slot + 0x14A8), *(int *)(base + 0x15E0), (SVECTOR *)control);
        zone = &hzd->header->zones[route];
        sp18.vx = zone->x;
        sp18.vy = zone->z;
        sp18.vz = zone->y;
        Dog_800CABF4((SVECTOR *)control, &sp18, &sp10);
        s12c_dog_800CB97C((SVECTOR *)((char *)control + 0x4C), &sp10, 8);
    }
}
