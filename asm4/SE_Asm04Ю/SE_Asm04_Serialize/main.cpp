// Проект 1: данные варианта 10 -> план памяти с метаинформацией -> сериализация в файл.
// Запуск: SE_Asm04_Serialize [bool 0/1] [short -32768..32767] [файл]
#include <cstdio>
#include <cstdlib>
#include <vector>
#include "../common.h"

int main(int argc, char** argv)
{
    // a) данные фундаментальных типов по варианту
    bool  flag    = (argc > 1) ? (atoi(argv[1]) != 0) : true;       // переменная bool
    short literal = (argc > 2) ? (short)atoi(argv[2])  : (short)1234; // целочисленный литерал, 2 байта
    const char* path = (argc > 3) ? argv[3] : "data.bin";

    // b) план памяти данных: <тип><значение> для каждой сущности
    std::vector<uint8_t> plan;

    plan.push_back(TYPE_BOOL);
    plan.push_back(flag ? 1 : 0);

    plan.push_back(TYPE_INT16);
    plan.push_back((uint8_t)(literal & 0xFF));         // младший байт первым (little-endian)
    plan.push_back((uint8_t)((literal >> 8) & 0xFF));

    // вывод плана для проверки
    printf("Plan (%zu bytes):", plan.size());
    for (uint8_t b : plan) printf(" %02X", b);
    printf("\n");

    // c) сериализация в файл
    FILE* f = fopen(path, "wb");
    if (!f) { printf("Cannot open %s\n", path); return 1; }
    fwrite(plan.data(), 1, plan.size(), f);
    fclose(f);
    printf("Serialized to %s: bool=%d, short=%d\n", path, flag, literal);
    return 0;
}
