// Проект 2: чтение файла -> десериализация -> генерация .asm с директивами данных.
// Запуск: SE_Asm04_Deserialize [входной файл] [выходной .asm]
#include <cstdio>
#include <vector>
#include "../common.h"

int main(int argc, char** argv)
{
    const char* in  = (argc > 1) ? argv[1] : "data.bin";
    const char* out = (argc > 2) ? argv[2] : "data.asm";

    // a) чтение файла
    FILE* f = fopen(in, "rb");
    if (!f) { printf("Cannot open %s\n", in); return 1; }
    std::vector<uint8_t> buf;
    int c;
    while ((c = fgetc(f)) != EOF) buf.push_back((uint8_t)c);
    fclose(f);

    // b) десериализация
    bool  flag = false, haveBool = false;
    short lit  = 0,     haveLit  = 0;
    size_t i = 0;
    while (i < buf.size()) {
        uint8_t type = buf[i++];
        if (type == TYPE_BOOL && i + 1 <= buf.size()) {
            flag = buf[i] != 0; i += 1; haveBool = true;
        } else if (type == TYPE_INT16 && i + 2 <= buf.size()) {
            lit = (short)(buf[i] | (buf[i + 1] << 8)); i += 2; haveLit = 1;
        } else {
            printf("Unknown type or truncated data at offset %zu\n", i - 1);
            return 2;
        }
    }
    if (!haveBool || !haveLit) { printf("Incomplete data\n"); return 3; }
    printf("Deserialized: bool=%d, short=%d\n", flag, lit);

    // c) генерация исходного кода на ассемблере
    FILE* a = fopen(out, "w");
    if (!a) { printf("Cannot open %s\n", out); return 1; }
    fprintf(a,
        ".586P\n"
        ".MODEL FLAT, STDCALL\n"
        "includelib kernel32.lib\n\n"
        "ExitProcess PROTO : DWORD\n\n"
        ".STACK 4096\n\n"
        ".DATA\n"
        "; план памяти с метаинформацией: <тип><значение>\n"
        "boolType  BYTE  %02Xh          ; тип: bool\n"
        "boolVal   BYTE  %d            ; значение bool\n"
        "int16Type BYTE  %02Xh          ; тип: целочисленный литерал, 2 байта\n"
        "int16Val  SWORD %d          ; значение литерала\n\n"
        ".CODE\n\n"
        "main PROC\n"
        "START:\n"
        "    movzx EAX, boolType     ; EAX = тип bool\n"
        "    movzx EBX, boolVal      ; EBX = значение bool\n"
        "    movzx ECX, int16Type    ; ECX = тип литерала\n"
        "    movsx EDX, int16Val     ; EDX = значение литерала (со знаком)\n\n"
        "    push 0\n"
        "    call ExitProcess\n"
        "main ENDP\n\n"
        "END main\n",
        TYPE_BOOL, flag ? 1 : 0, TYPE_INT16, (int)lit);
    fclose(a);
    printf("Generated %s\n", out);
    return 0;
}
