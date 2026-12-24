extern "C" int __stdcall getmin(const int* pArray, int count)
{
    int nMin = pArray[0];
    for (int i = 1; i < count; ++i)
    {
        if (pArray[i] < nMin)
        {
            nMin = pArray[i];
        }
    }
    return nMin;
}

extern "C" int __stdcall getmax(const int* pArray, int count)
{
    int nMax = pArray[0];
    for (int i = 1; i < count; ++i)
    {
        if (pArray[i] > nMax)
        {
            nMax = pArray[i];
        }
    }
    return nMax;
}
