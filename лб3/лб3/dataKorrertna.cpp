#include "dataKorrektna.h"
#include "visokos.h"

bool dataKorrektna(int den, int mes, int god) {
    if (god < 1900 || god > 2100) return false;
    if (mes < 1 || mes > 12) return false;

    int dniVMesyace[] = {
        31,
        visokos(god) ? 29 : 28,
        31,30,31,30,
        31,31,30,31,30,31
    };

    return (den >= 1 && den <= dniVMesyace[mes - 1]);
}