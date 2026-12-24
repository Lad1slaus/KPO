
#include <cstdio>

extern "C" int __stdcall getmin(const int* pArray, int count);
extern "C" int __stdcall getmax(const int* pArray, int count);

int main()
{
    int massiv[10] = { 15, -3, 42, 7, -20, 0, 99, 8, -17, 56 };

    const int nMin = getmin(massiv, 10);
    const int nMax = getmax(massiv, 10);

    std::printf("getmax + getmin = %d\n", nMax + nMin);

    return 0;
}
  