extern void *s19a_dword_800C3664[];

int s10a_800CB370(char *work, int idx)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        if (((int *)(work + 0xB00))[i] == 0)
        {
            ((void **)(work + 0xB00))[i] = s19a_dword_800C3664[idx];
            return 1;
        }
    }
    return 0;
}
