int s12c_dog_800D295C(DogWork *work, int name, int map)
{
    char    *opt;
    int      i;
    int      j;
    CONTROL *control;
    CONTROL *body;
    int      rand_val;
    int      count;
    char    *opt_h;
    int      temp;
    int      loop_idx;
    short    entry_count;
    int      idx_counter;
    DG_PRIM *prim;
    void    *texture;
    int      *int_ptr;

    work->field_20 = map;
    GM_CurrentMap = map;
    GM_GetMap(map);
    work->field_24 = name;

    opt = GCL_GetOption('h');
    if (opt != NULL)
    {
        *(int *)((char *)work + 0x1794) = GCL_StrToInt(opt);
    }
    else
    {
        *(int *)((char *)work + 0x1794) = -1;
    }

    opt = GCL_GetOption('o');
    if (opt != NULL)
    {
        work->field_17B0 = GCL_StrToInt(opt);
    }
    else
    {
        work->field_17B0 = -1;
    }

    opt = GCL_GetOption('b');
    if (opt != NULL)
    {
        work->field_17B4 = GCL_StrToInt(opt);
    }
    else
    {
        work->field_17B4 = 0;
    }

    opt = GCL_GetOption('s');
    if (opt != NULL)
    {
        work->field_1604 = GCL_StrToInt(opt);
    }
    else
    {
        work->field_1604 = 0;
    }

    opt = GCL_GetOption('c');
    if (opt != NULL)
    {
        *(int *)((char *)work + 0x1784) = GCL_StrToInt(opt);
    }
    else
    {
        *(int *)((char *)work + 0x1784) = 0;
    }

    opt = GCL_GetOption('r');
    if (opt != NULL)
    {
        work->field_1278 = DogGetInts_800D2904(opt, (char *)work + 0x20);
    }

    count = work->field_1278;

    opt = GCL_GetOption('l');
    if (opt != NULL)
    {
        work->unk14B4 = GCL_StrToInt(opt);
    }
    else
    {
        work->unk14B4 = 256;
    }

    opt = GCL_GetOption('d');
    if (opt != NULL)
    {
        *(int *)((char *)work + 0x1780) = GCL_StrToInt(opt);
    }
    else
    {
        *(int *)((char *)work + 0x1780) = 2;
    }

    if (*(int *)((char *)work + 0x1780) >= 0)
    {
        if (work->field_1604 != 1)
        {
            if (*(int *)((char *)work + 0x1784) == 0)
            {
                opt = GCL_GetOption('r');
                if (opt != NULL)
                {
                    work->field_1278 = DogGetInts_800D2904(opt, (char *)work + 0x20);
                }
            }
        }
    }

    if (work->field_1278 > count)
    {
        count = work->field_1278;
    }

    opt = GCL_GetOption('p');
    if (opt != NULL)
    {
        *(int *)((char *)work + 0x1788) = DogGetSvec_800D28C4(opt, (char *)work + 0x178C);
    }
    else
    {
        *(int *)((char *)work + 0x1788) = 0;
    }

    if (count <= 0)
    {
        goto post_loop;
    }

    opt_h = GCL_GetOption('h');

    for (i = 0; i < count; i++)
    {
        control = &work->field_28[i];
        if (GM_InitControl(control, name, map) < 0)
        {
            return -1;
        }

        if (*(int *)((char *)work + 0x1784) != 0 && i != 2)
        {
            GM_ConfigControlAttribute(control, 0);
        }
        else
        {
            GM_ConfigControlAttribute(control, 5);
        }

        if (work->field_1604 == 1 || i != 2)
        {
            GM_ConfigControlHazard(control, -1, -2, 1000);
        }
        else
        {
            GM_ConfigControlHazard(control, -1, -2, -1);
        }

        if (work->field_1604 != 1 && i == 2)
        {
            *(char *)((char *)control + 0x59) = 2;
        }
        else
        {
            *(char *)((char *)control + 0x59) = 2;
        }

        GM_ConfigControlInterp(control, 4);

        if (i != 2)
        {
            if (work->field_1604 == 1 || *(int *)((char *)work + 0x1784) != 0)
            {
                int base_ptr;
                int offset_val;
                int k;

                base_ptr = *(int *)((char *)opt_h + 8);
                offset_val = *(int *)((char *)base_ptr);
                idx_counter = *(int *)((char *)opt_h + offset_val);
                entry_count = *(short *)((char *)base_ptr + offset_val + 14);
                idx_counter++;
                if (entry_count < (short)(idx_counter))
                {
                    *(int *)((char *)opt_h + offset_val) = 0;
                    idx_counter = 1;
                }

                entry_count = *(short *)((char *)base_ptr + *(int *)((char *)opt_h + 0) * 8 + 0x18);
                if (entry_count <= 0 || entry_count >= 0x20)
                {
                    return -1;
                }

                int_ptr = (int *)((char *)base_ptr + 4);
                loop_idx = 0;
                for (k = 0; k < entry_count; k++)
                {
                    short *dest;
                    dest = (short *)((char *)work + 0x1286 + *(int *)((char *)work + 0x50));
                    dest[0] = ((short *)int_ptr)[0];
                    int_ptr = (int *)((char *)int_ptr + 8);
                    dest[1] = ((short *)int_ptr)[-1];
                    int_ptr = (int *)((char *)int_ptr + 8);
                    dest[2] = ((short *)int_ptr)[-2];
                    *(int *)((char *)work + 0x50) += 8;
                }

                rand_val = GV_RandU(4096);
                temp = rand_val % entry_count;
                *(short *)((char *)work + 0x1282) = temp;
                temp = *(short *)((char *)work + 0x127E) + 1;
                *(short *)((char *)work + 0x127E) = temp;
                if ((short)temp >= entry_count)
                {
                    *(short *)((char *)work + 0x127E) = 0;
                }

                temp = *(short *)((char *)work + 0x127E);
                temp = temp * 8 + *(int *)((char *)work + 0x50);
                control->mov.vx = *(int *)((char *)work + 0x1286 + temp);
                control->mov.vz = *(int *)((char *)work + 0x128A + temp);
            }
            else
            {
                rand_val = GV_RandU(2);
                *(int *)((char *)work + 0x15DC) = rand_val;
                body = &work->field_28[rand_val];
                control->mov.vx = body->mov.vx;
                control->mov.vy = body->mov.vy;
                control->mov.vz = body->mov.vz;
            }
        }
        else
        {
            rand_val = GV_RandU(2);
            *(int *)((char *)work + 0x15DC) = rand_val;
            body = &work->field_28[rand_val];
            control->mov.vx = body->mov.vx;
            control->mov.vy = body->mov.vy;
            control->mov.vz = body->mov.vz;
        }

        s12c_dog_800CB114(work, i);

        body = &work->field_19C[i];

        if (work->field_1604 == 0)
        {
            int code1;
            int code2;

            code1 = GV_StrCode((char *)0x800DA0F0);
            code2 = GV_StrCode((char *)0x800DA0F0);
            GM_InitObject(body, code1, 0x229, code2);
            GM_ConfigObjectJoint(body);
            code2 = GV_StrCode((char *)0x800DA0F0);
            GM_ConfigMotionControl(body, (void *)((char *)work + 0x45C), code2,
                                   (void *)((char *)work + 0x54C), NULL, control,
                                   (void *)((char *)work + 0xD50));
        }
        else
        {
            int code1;
            int code2;
            int code3;

            if (work->field_1604 == 1)
            {
                code1 = GV_StrCode((char *)0x800DA0F0);
            }
            else
            {
                code1 = GV_StrCode((char *)0x800EA0F0);
            }
            code2 = GV_StrCode((char *)0x800EA0F8);
            GM_InitObject(body, code1, 0x229, code2);
            GM_ConfigObjectJoint(body);
            code3 = GV_StrCode((char *)0x800EA0F0);
            GM_ConfigMotionControl(body, (void *)((char *)work + 0x45C), code3,
                                   (void *)((char *)work + 0x54C), NULL, control,
                                   (void *)((char *)work + 0xD50));
        }

        GM_ConfigObjectLight(body, (void *)((char *)work + 0x10C8 + i * 64));

        work->field_1188[i] = GM_AllocTarget();
        if (work->field_1188[i] != NULL)
        {
            Dog_800CAFB0(work, i);
        }

        work->field_126C[i] = GM_AllocHomingTarget((char *)body + 0x214, control);

        prim = DG_MakePrim(0x12, 1, 0, (void *)((char *)work + 0x161C + i * 32), NULL);
        if (prim != NULL)
        {
            DG_QueuePrim(prim);
            *(short *)((char *)prim + 0x28) = (short)GM_CurrentMap;
        }

        work->field_167C[i] = prim;

        if (prim != NULL)
        {
            *(short *)((char *)prim + 0x2E) = 100;
            texture = DG_GetTexture(GV_StrCode((char *)0x800DA104));
            if (texture == NULL)
            {
                return -1;
            }
            Dog_800D2864((char *)prim + 0x40, texture);
            Dog_800D2864((char *)prim + 0x44, texture);
            s12c_dog_800CB714(work, i);

            if (*(int *)((char *)work + 0x1784) != 0)
            {
                if (i != 2)
                {
                    work->field_14F8[i] = 0;
                    work->field_1510[i] = 0;
                    *(int *)((char *)work + 0x1598 + i * 4) = 0;
                    *(int *)((char *)work + 0x15C8 + i * 4) = 0;
                }
                else
                {
                    *(int *)((char *)work + 0x1500) = 0;
                    *(int *)((char *)work + 0x1518) = 0;
                }
            }

            work->field_1188[i]->class &= 0xFFE2;
            work->field_1188[i]->class |= 1;
            work->field_126C[i]->flag = 0;
        }

        rand_val = GV_RandU(4096);
        *(int *)((char *)work + 0x1544 + i * 4) = rand_val;
        *(int *)((char *)work + 0x1488 + i * 4) = 0;
        *(short *)((char *)work + 0x14A0 + i * 2) = 0;
        work->field_1494[i] = 2;
        rand_val = GV_RandU(4096);
        work->field_1574[i] = rand_val;
        work->field_155C[i] = rand_val;
        work->field_158C[i] = 0;
        *(int *)((char *)work + 0x14E0 + i * 4) = 0;

        GM_ConfigMotionAdjust(body, (void *)((char *)work + 0xF00 + i * 0x90));

        if (i != 2)
        {
            int ref_idx;

            ref_idx = *(int *)((char *)work + 0x15DC);
            body = &work->field_28[ref_idx];
            *(int *)((char *)work + 0x15E8) = body->mov.vx;
            *(int *)((char *)work + 0x15EC) = body->mov.vz;

            HZD_GetAddress(body->map->hzd, &work->field_28[ref_idx].mov, -1);
            *(int *)((char *)work + 0x15E0) = HZD_GetAddress(body->map->hzd, control, -1);
            *(int *)((char *)work + 0x14B0) = HZD_GetAddress(body->map->hzd, control, -1);
        }

        if (work->field_1604 == 0)
        {
            NewWolfEye_800D3930((MATRIX *)((char *)body + 0x214), (int *)((char *)work + 0x15BC));
        }
        else
        {
            extern int GM_CurrentMap;
            GM_CurrentMap |= 0x100;
        }

        *(int *)((char *)work + 0x15B0 + i * 4) = 0;
        work->field_14B8[i] = 0;
        rand_val = GV_RandU(4096);
        *(int *)((char *)work + 0x14C8 + i * 4) = rand_val + 30;
        work->field_14EC[i] = -1;
        *(int *)((char *)work + 0x1580 + i * 4) = 0;
        *(int *)((char *)work + 0x448 + i * 4) = 1;
    }

post_loop:
    body = &work->field_19C[i > 0 ? i - 1 : 0];
    *(int *)((char *)work + 0x458) = *(int *)((char *)body + 0x24);
    *(int *)((char *)work + 0x454) = GV_GetCache(GV_CacheID(GV_StrCode((char *)0x800DA10C), 0x6B));

    work->field_14C4 = 0;
    *(int *)((char *)work + 0x15F4) = 0;
    *(int *)((char *)work + 0x15F8) = 0;
    *(int *)((char *)work + 0x1608) = 0;
    *(int *)((char *)work + 0x1748) = 0;
    work->field_1774 = 0;
    *(int *)((char *)work + 0x160C) = 0;
    *(int *)((char *)work + 0x177C) = 0;
    *(int *)((char *)work + 0x1740) = 0;
    *(int *)((char *)work + 0x1744) = 0;
    *(int *)((char *)work + 0x17A4) = 0;
    *(int *)((char *)work + 0x17A8) = 0;
    *(int *)((char *)work + 0x17AC) = 0;

    if (work->field_1604 == 0)
    {
        for (j = 0; j < 30; j++)
        {
            work->field_1698[j] = 29 - j;
        }
    }
    else
    {
        int val;
        if (work->field_1604 == 1)
        {
            val = 1;
        }
        else
        {
            val = -1;
        }
        for (j = 0; j < 30; j++)
        {
            work->field_1698[j] = val;
        }
        work->field_1698[1] = 1;
        work->field_1698[2] = 2;
        *(int *)((char *)work + 0x16BC) = 3;
        *(int *)((char *)work + 0x16D8) = 6;
        *(int *)((char *)work + 0x16F8) = 4;
        work->field_1698[0] = 0;
        *(int *)((char *)work + 0x1708) = 5;
    }

    return 0;
}
