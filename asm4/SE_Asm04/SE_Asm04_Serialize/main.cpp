#include <fstream>
#include <cstring>

int main()
{
    bool var = false;
    short lit = 4231;

    unsigned char mem[5];
    mem[0] = 0x03;
    mem[1] = var;
    mem[2] = 0x04;
    memcpy(mem + 3, &lit, sizeof(lit));

    std::ofstream out("data.bin", std::ios::binary);
    out.write(reinterpret_cast<char*>(mem), sizeof(mem));
    out.close();
    return 0;
}