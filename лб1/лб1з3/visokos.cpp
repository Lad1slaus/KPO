#include "stdafx.h"
#include "visokos.h"

bool visokos(int god)
{
    return (god % 4 == 0 && god % 100 != 0) || (god % 400 == 0);
}