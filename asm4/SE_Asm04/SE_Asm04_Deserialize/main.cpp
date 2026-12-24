#include <fstream>
#include <cstring>

int main()
{
    unsigned char mem[5];
    std::ifstream in("data.bin", std::ios::binary);
    in.read(reinterpret_cast<char*>(mem), sizeof(mem));
    in.close();

    bool var = false;
    short lit = 0;
    for (int i = 0; i < 5; i += mem[i] == 0x03 ? 2 : 3)
    {
        if (mem[i] == 0x03)
            var = mem[i + 1];
        if (mem[i] == 0x04)
            memcpy(&lit, mem + i + 1, sizeof(lit));
    }

    std::ofstream out("data.asm");
    out << ".586P\n";
    out << ".MODEL FLAT, STDCALL\n";
    out << "includelib kernel32.lib\n\n";
    out << "ExitProcess PROTO : DWORD\n\n";
    out << ".STACK 4096\n\n";
    out << ".CONST\n\n";
    out << ".DATA\n";
    out << "BOOL_T      BYTE    03h\n";
    out << "BOOL_V      BYTE    " << var << "\n";
    out << "SHORT_T     BYTE    04h\n";
    out << "SHORT_V     SWORD   " << lit << "\n\n";
    out << ".CODE\n\n";
    out << "main PROC\n";
    out << "START:\n";
    out << "        push 0\n";
    out << "        call ExitProcess\n";
    out << "main ENDP\n\n";
    out << "end main\n";
    out.close();
    return 0;
}