Лабораторная asm4, вариант 10: bool + целочисленный литерал (2 байта).

Решение SE_Asm04 в Visual Studio, три проекта:
1. SE_Asm04_Serialize   (C++, консольное)  - main.cpp
2. SE_Asm04_Deserialize (C++, консольное)  - main.cpp
3. SE_Asm04_Asm         (MASM, платформа x86, Subsystem=Console, Entry Point=main) - asm4.asm
common.h лежит в корне решения, подключается как "../common.h".

Порядок: запустить Serialize (создаёт data.bin), затем Deserialize (читает data.bin, создаёт data.asm),
содержимое data.asm вставить в asm4.asm и запустить в отладке.
Формат файла: <тип><значение>, 03 = bool (1 байт), 04 = int16 (2 байта, little-endian).
