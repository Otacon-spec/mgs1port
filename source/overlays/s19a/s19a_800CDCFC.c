int s19a_800CDCFC(char *work)
{
    if ((*(unsigned short **)(work + 0x900))[3] & 0x20)
    {
        return 1;
    }
    return 0;
}
