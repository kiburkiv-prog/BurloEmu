#include "cpu.cpp"
#include <sys/types.h>
#include <cstdio>

using namespace std;

int main(){
    cpu cp6502;
    u_int8_t program[76] = {
        0xA9, 0x80,       // LDA #$80       ; Загружаем 1000 0000 в аккумулятор
        0xA2, 0x05,       // LDX #$05       ; Инициализируем регистр X значением 5
        0x85, 0x20,       // STA $20        ; Записываем $80 в Zero Page по адресу $20
        0x85, 0x25,       // STA $25        ; Записываем $80 в Zero Page по адресу $25 (для Zero Page,X: $20 + 5)
        0x8D, 0x00, 0x03, // STA $0300      ; Записываем $80 в Absolute адрес $0300
        0x8D, 0x05, 0x03, // STA $0305      ; Записываем $80 в Absolute,X адрес ($0300 + 5)
        // Также установим Carry флаг, чтобы увидеть, как работают ROL/ROR
        0x38,             // SEC            ; Set Carry (C = 1)
        // --- ASL (Arithmetic Shift Left) ---
        0x0A,             // ASL A          ; Сдвиг влево аккумулятора
        0x06, 0x20,       // ASL $20        ; Сдвиг влево ячейки $20
        0x16, 0x20,       // ASL $20,X      ; Сдвиг влево ячейки $25
        0x0E, 0x00, 0x03, // ASL $0300      ; Сдвиг влево ячейки $0300
        0x1E, 0x00, 0x03, // ASL $0300,X    ; Сдвиг влево ячейки $0305
        // Снова подготовим данные для LSR (так как после ASL там могли остаться нули)
        0xA9, 0x01,       // LDA #$01       ; Загружаем 0000 0001
        0x85, 0x20,       // STA $20
        0x85, 0x25,       // STA $25
        0x8D, 0x00, 0x03, // STA $0300
        0x8D, 0x05, 0x03, // STA $0305
        // --- LSR (Logical Shift Right) ---
        0x4A,             // LSR A
        0x46, 0x20,       // LSR $20
        0x56, 0x20,       // LSR $20,X
        0x4E, 0x00, 0x03, // LSR $0300
        0x5E, 0x00, 0x03, // LSR $0300,
        0xA9, 0x55,       // LDA #$55
        0x85, 0x20,       // STA $20
        0x2A,             // ROL A
        0x26, 0x20,       // ROL $20
        0x36, 0x20,       // ROL $20,X
        0x2E, 0x00, 0x03, // ROL $0300
        0x3E, 0x00, 0x03, 0x6A,0x66, 0x20,0x76, 0x20,    0x6E, 0x00, 0x03,0x7E, 0x00, 0x03,

        0x00
    };












    for(u_int16_t i=0; i < 76; i++){
        cp6502.write8(i + 10000, program[i]);
    }



    cp6502.pc = 10000;
    for(int i = 0; i < 100; i++){
        cp6502.execute();
        printf("cycles : %d %X\n", cp6502.cycles, cp6502.current_instruction);

    }

    printf("A : %X\n", cp6502.ar);
    printf("n FLAG : %X\n", cp6502.nflag);
    printf("c FLAG : %X\n", cp6502.cflag);
    printf("v FLAG : %X\n", cp6502.vflag);
    printf("z FLAG : %X\n", cp6502.zflag);
    printf("i FLAG : %X\n", cp6502.iflag);
    printf("d FLAG : %X\n", cp6502.dflag);
    printf("X : %X\n", cp6502.xr);
    printf("Y : %X\n", cp6502.yr);
    printf("cycles : %d\n", cp6502.cycles);
    printf("memory 0300 : %x\n", *cp6502.memory.addrs[0x0021]);
}
