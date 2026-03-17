#include <sys/types.h>
#include "ram.cpp"
#include <iostream>
#include <cstdio>


class cpu{
public:
    u_int8_t current_instruction;
    u_int16_t pc = 0;
    u_int8_t ar = 0;
    u_int8_t xr = 0;
    u_int8_t yr = 0;
    u_int8_t sp = 0;
    u_int8_t pr;
    bool cflag = 0;
    bool zflag = 1;
    bool iflag;
    bool dflag;
    bool vflag;
    bool nflag;
    bool bflag;
    ram memory;
    int cycles = 0;
    bool isbreak = false;


    void reset(){
        ar = 0;
        xr = 0;
        yr = 0;
        pc = 0xFFFC;
        sp = 0xFC;
        cflag = 0;
        zflag = 1;
        iflag = 1;
        dflag = 0;
        vflag = 0;
        nflag = 0;
    }


    cpu(){
        memory.init();
        reset();
    }


    u_int8_t read8(u_int16_t addr){

        return *memory.addrs[addr];
    }
    u_int8_t read_zero(u_int8_t addr){

        return *memory.addrs[addr];
    }
    void write8(u_int16_t addr, u_int8_t val){
        *memory.addrs[addr] = val;
    }
    void write88(u_int8_t addr, u_int8_t val){
        *memory.addrs[addr] = val;
    }
    u_int16_t read16(u_int16_t addr){

        return u_int16_t(read8(addr) << 8 | read8(addr - 1));
    }



    u_int8_t get_argument(char type, bool indexed, bool reg, bool cycle=false){
        switch(type){
            int real;
            //implict
            case 'I':
                return 0;
            //Accumulator
            case 'A':
                return ar;
            //immediate
            case 'M':
                return read8(pc+1);
            //Zero page
            case 'Z':
                if(indexed){
                    if(reg){
                        real = read8(pc+1) + yr;
                        if(u_int8_t(real) > 0xFF && cycle){
                            cycle += 1;
                        }
                        return read_zero(read8(pc+1) + yr);
                    }
                    else{
                        real = read8(pc+1) + xr;
                        if(u_int8_t(real) > 0xFF && cycle){
                            cycle += 1;
                        }
                        return read_zero(read8(pc+1) + xr);
                    }
                }
                return read_zero(read8(pc+1));
            //Absolute
            case 'a':
                if(indexed){
                    if(reg){
                        real = read16(pc+2) + yr;
                        if(u_int8_t(real) > 0xFF && cycle){
                            cycle += 1;
                        }
                        return read8(read16(pc+2) + yr);
                    }
                    else{
                        real = read16(pc+2) + xr;
                        if(u_int8_t(real) > 0xFF && cycle){
                            cycle += 1;
                        }
                        return read8(read16(pc+2) + xr);
                    }
                }
                return read8(read16(pc+2));
            //relative
            case 'r':
                real = read8(pc + 1) + pc;
                if(u_int8_t(real) > 0xFF && cycle){
                    cycle += 1;
                }
                return read8(read8(pc + 1) + pc);
            //inderect;
            case 'd':
                if(indexed){
                    if(reg){
                        real = read16(read8(pc + 1) + 1) + yr;
                        if(u_int8_t(real) > 0xFF && cycle){
                            cycle += 1;
                        }
                        return read8(read16(read8(pc + 1) + 1) + yr);
                    }
                    else{
                        real = read16(read8(pc + 1) + xr + 1);
                        if(u_int8_t(real) > 0xFF && cycle){
                            cycle += 1;
                        }
                        printf("address for inderect(x) is %X\n", read16(read8(pc + 1) + xr + 1));
                        return read8(read16(read8(pc + 1) + xr + 1));
                    }
                }

                return read8(read16(read16(pc+2)));

        }

        return 0;
    }








    u_int16_t get_argument_addr(char type, bool indexed, bool reg, bool cycle=false){
        switch(type){
            int real;
            //implict
            case 'I':
                return 0;
                //Accumulator
            case 'A':
                return ar;
                //immediate
            case 'M':
                return read8(pc+1);
                //Zero page
            case 'Z':
                if(indexed){
                    if(reg){
                        real = (read8(pc+1) + yr);
                        if(u_int8_t(real) > 0xFF && cycle){
                            cycle += 1;
                        }
                        return (read8(pc+1) + yr);
                    }
                    else{
                        real = (read8(pc+1) + xr);
                        if(u_int8_t(real) > 0xFF && cycle){
                            cycle += 1;
                        }
                        return (read8(pc+1) + xr);
                    }
                }
                return (read8(pc+1));
                //Absolute
            case 'a':
                if(indexed){
                    if(reg){
                        real = (read16(pc+2) + yr);
                        if(u_int16_t(real) > 0xFF && cycle){
                            cycle += 1;
                        }
                        return (read16(pc+2) + yr);
                    }
                    else{
                        real = (read16(pc+2) + xr);
                        if(u_int16_t(real) > 0xFF && cycle){
                            cycle += 1;
                        }
                        return (read16(pc+2) + xr);
                    }
                }
                return (read16(pc+2));
                //relative
            case 'r':
                real = (read8(pc + 1) + pc);
                if(u_int8_t(real) > 0xFF && cycle){
                    cycle += 1;
                }
                return (read8(pc + 1) + pc);
                //inderect;
            case 'd':
                if(indexed){
                    if(reg){
                        real = (read16(read8(pc + 1) + 1) + yr);
                        if(u_int16_t(real) > 0xFF && cycle){
                            cycle += 1;
                        }
                        return (read16(read8(pc + 1) + 1) + yr);
                    }
                    else{
                        real = (read16(read8(pc + 1) + xr + 1));
                        if(u_int16_t(real) > 0xFF && cycle){
                            cycle += 1;
                        }
                        return (read16(read8(pc + 1) + xr + 1));
                    }
                }

                return (read16(read16(pc+2)));

        }

        return 0;
    }






    u_int8_t get_status(){
        return (128 * nflag)  | (64 *vflag) | (32) | (16) | (8 *dflag) | (4 *iflag) | (2 *zflag) * (1 *cflag);
    }


    //instructions
    // primer konstruktora (shablona) void adc(u_int8_t arg, u_int8_t pcp, int cyclesp){

    //}
    //adc
    void adc(u_int8_t arg, u_int8_t pcp, int cyclesp){
        int result_integer = ar + arg + cflag;
        u_int8_t result = u_int8_t(result_integer);
        cycles += cyclesp;
        zflag = result == 0;
        vflag = (result ^ ar) & (result ^ arg) & 0x80;
        nflag = result >> 7;
        ar = ar + arg + cflag;
        cflag = result_integer > 0xFF;
        pc += pcp;
    }
    //sbc
    void sbc(u_int8_t arg, u_int8_t pcp, int cyclesp){
        int result_int = ar - arg - !cflag;
        u_int8_t result = ar - arg - !cflag;
        zflag = result == 0;
        vflag = (result ^ ar) & (result^~arg) & 0x80;
        nflag = result >> 7;
        ar = ar + ~arg + cflag;
        cflag = !(result_int < 0x00);
        pc += pcp;
        cycles += cyclesp;
    }
    //inc
    void inc(u_int16_t arg, u_int8_t pcp, int cyclesp){
        zflag = read8(arg) + 1 == 0;
        nflag = (read8(arg) + 1) >> 7;
        write8(arg, read8(arg) + 1);
        pc += pcp;
        cycles += cyclesp;
    }
    //dec
    void dec(u_int16_t arg, u_int8_t pcp, int cyclesp){
        zflag = read8(arg) - 1 == 0;
        nflag = (read8(arg) - 1) >> 7;
        write8(arg, read8(arg) - 1);
        pc += pcp;
        cycles += cyclesp;
    }
    //inx
    void inx(){
        xr = xr + 1;
        zflag = xr ==  0;
        nflag = xr >> 7;
        pc += 1;
        cycles += 2;
    }
    //dex
    void dex(){
        xr = xr - 1;
        zflag = xr == 0;
        nflag = xr >> 7;
        pc += 1;
        cycles += 2;
    }
    //iny
    void iny(){
        yr = yr + 1;
        zflag = yr == 0;
        nflag = yr >> 7;
        pc += 1;
        cycles += 2;
    }
    //dey
    void dey(){
        yr = yr - 1;
        zflag = yr == 0;
        nflag = yr >> 7;
        pc += 1;
        cycles += 2;
    }



    //lda
    void lda(u_int8_t arg, u_int8_t pcp, int cyclesp){
        ar = arg;
        zflag = arg == 0;
        nflag = arg >> 7;
        cycles += cyclesp;
        pc += pcp;
    }
    //ldx
    void ldx(u_int8_t arg, u_int8_t pcp, int cyclesp){
        xr = arg;
        zflag = arg == 0;
        nflag = arg >> 7;
        cycles += cyclesp;
        pc += pcp;
    }
    //ldy
    void ldy(u_int8_t arg, u_int8_t pcp, int cyclesp){
        yr = arg;
        zflag = arg == 0;
        nflag = arg >> 7;
        cycles += cyclesp;
        pc += pcp;
    }
    //sta
    void sta(u_int16_t arg, u_int8_t pcp, int cyclesp){
        write8(arg, ar);
        cycles += cyclesp;
        pc += pcp;
    }
    //stx
    void stx(u_int16_t arg, u_int8_t pcp, int cyclesp){
        write8(arg, xr);
        cycles += cyclesp;
        pc += pcp;
    }
    //sty
    void sty(u_int16_t arg, u_int8_t pcp, int cyclesp){
        write8(arg, yr);
        cycles += cyclesp;
        pc += pcp;
    }

    //nop
    void nop(){
        pc += 1;
        cycles += 2;
    }
    //tax
    void tax(){
        xr = ar;
        zflag = xr == 0;
        nflag = xr >> 7;
        cycles += 2;
        pc+=1;
    }
    //tay
    void tay(){
        yr = ar;
        zflag = yr == 0;
        nflag = yr >> 7;
        cycles += 2;
        pc+=1;
    }
    //tsx
    void tsx(){
        xr = sp;
        zflag = xr == 0;
        nflag = xr >> 7;
        pc += 1;
        cycles += 2;
    }
    //txa
    void txa(){
        ar = xr;
        nflag = ar >> 7;
        zflag = ar == 0;
        pc += 1;
        cycles += 2;
    }
    //txs
    void txs(){
        sp = xr;
        pc += 1;
        cycles += 2;
    }
    //tya
    void tya(){
        ar = yr;
        zflag = ar == 0;
        nflag = ar >> 7;
        pc += 1;
        cycles += 2;
    }
    //clc
    void clc(){
        cflag = 0;
        pc += 1;
        cycles += 2;
    }
    //sec
    void sec(){
        cflag = 1;
        pc += 1;
        cycles += 2;
    }
    //cli
    void cli(){
        iflag = 0;
        pc += 1;
        cycles += 2;
    }
    //sei
    void sei(){
        iflag = 1;
        pc+=1;
        cycles += 2;
    }
    //cld
    void cld(){
        dflag = 0;
        pc += 1;
        cycles += 2;
    }
    //sed
    void sed(){
        dflag = 1;
        pc += 1;
        cycles += 2;
    }
    //clv
    void clv(){
        vflag = 0;
        pc += 1;
        cycles += 2;
    }

    //asl
    void asl(u_int16_t arg, u_int8_t pcp, int cyclesp){
        cflag = read8(arg) >> 7;
        write8(arg, read8(arg) << 1);
        zflag = read8(arg) == 0;
        nflag = read8(arg) >> 7;
        pc += pcp;
        cycles += cyclesp;
    }
    void asl_a(u_int8_t pcp, int cyclesp){
        cflag = ar >> 7;
        ar = ar << 1;
        zflag = ar == 0;
        nflag = ar >> 7;
        pc += pcp;
        cycles += cyclesp;
    }
    //lsr
    void lsr(u_int16_t arg, u_int8_t pcp, int cyclesp){
        cflag = (read8(arg)) & 0b00000001;
        write8(arg, read8(arg) >> 1);
        zflag = read8(arg) == 0;
        nflag = 0;
        pc += pcp;
        cycles += cyclesp;
    }
    void lsr_a(u_int8_t pcp, int cyclesp){
        cflag = ar & 0b00000001;
        ar = ar >> 1;
        zflag = ar == 0;
        nflag = 0;
        pc += pcp;
        cycles += cyclesp;
    }
    //rol
    void rol(u_int16_t arg, u_int8_t pcp, int cyclesp){
        u_int8_t val = read8(arg);
        write8(arg, read8(arg) << 1);
        write8(arg, read8(arg) | cflag);
        cflag = val >> 7;
        zflag = read8(arg) == 0;
        nflag = read8(arg) >> 7;
        pc += pcp;
        cycles += cyclesp;
    }
    void rol_a(u_int8_t pcp, int cyclesp){
        u_int8_t val = ar;
        ar = ar << 1;
        ar = ar | cflag;
        cflag = val >> 7;
        zflag = ar == 0;
        nflag = ar >> 7;
        pc += pcp;
        cycles += cyclesp;
    }
    //ror
    void ror(u_int16_t arg, u_int8_t pcp, int cyclesp){
        u_int8_t val = read8(arg);
        write8(arg, read8(arg) >> 1);
        write8(arg, read8(arg) | (cflag << 7));
        cflag = val & 0b00000001;
        zflag = read8(arg) == 0;
        nflag = read8(arg) >> 7;
        pc += pcp;
        cycles += cyclesp;
    }
    void ror_a(u_int8_t pcp, int cyclesp){
        u_int8_t val = ar;
        ar = ar >> 1;
        ar = ar | (cflag << 7);
        cflag = val & 0b00000001;
        zflag = ar == 0;
        nflag = ar >> 7;
        pc += pcp;
        cycles += cyclesp;
    }
    //and
    void AND(u_int8_t arg, u_int8_t pcp, int cyclesp){
        ar = ar & arg;
        zflag = ar == 0;
        nflag = ar >> 7;
        pc += pcp;
        cycles += cyclesp;
    }
    //ora
    void ora(u_int8_t arg, u_int8_t pcp, int cyclesp){
        ar = ar | arg;
        zflag = ar == 0;
        nflag = ar >> 7;
        pc += pcp;
        cycles += cyclesp;
    }
    //eor
    void eor(u_int8_t arg, u_int8_t pcp, int cyclesp){
        ar = ar ^ arg;
        zflag = ar == 0;
        nflag = ar >> 7;
        pc += pcp;
        cycles += cyclesp;
    }
    //bit
    void bit(u_int8_t arg, u_int8_t pcp, int cyclesp){
        zflag = (ar & arg) == 0;
        vflag = (arg >> 6) & 0b00000001;
        nflag = arg >> 7;
        pc += pcp;
        cycles += cyclesp;
    }
    //cmp
    void cmp(u_int8_t arg, u_int8_t pcp, int cyclesp){
        cflag = ar >= arg;
        zflag = ar == arg;
        nflag = (ar - arg) >> 7;
        pc += pcp;
        cycles += cyclesp;
    }
    //cpx
    void cpx(u_int8_t arg, u_int8_t pcp, int cyclesp){
        cflag = xr >= arg;
        zflag = xr == arg;
        nflag = (xr - arg) >> 7;
        pc += pcp;
        cycles += cyclesp;
    }
    //cpy
    void cpy(u_int8_t arg, u_int8_t pcp, int cyclesp){
        cflag = yr >= arg;
        zflag = yr == arg;
        nflag = (yr - arg) >> 7;
        pc += pcp;
        cycles += cyclesp;
    }
    //pha
    void pha(){
        write8(0x0100 + sp, ar);
        sp -= 1;
        bflag = true;
        pc += 1;
        cycles += 3;
    }
    //pla
    void pla(){
        sp = sp + 1;
        ar = read8(0x0100 + sp);
        zflag = ar == 0;
        nflag = ar >> 7;
        cycles += 4;
        pc += 1;

    }
    //php
    void php(){
        write8(0x0100 + sp, get_status());
        sp = sp - 1;
        bflag = 1;
        pc += 1;
        cycles += 3;
    }
    //plp
    void plp(){
        sp -= 1;
        u_int8_t arg = read8(0x0100 + sp);
        cflag = arg  & 0b00000001;
        zflag = (arg >> 1) & 0b00000001;
        iflag = (arg >> 2) & 0b00000001;
        dflag = (arg >> 3) & 0b00000001;
        vflag = (arg >> 6) & 0b00000001;
        nflag = arg >> 7;
        pc += 1;
        cycles += 4;
    }
    //jmp
    void jmp(u_int16_t arg, u_int8_t pcp, int cyclesp){
        pc = arg;
        cycles += cyclesp;
    }
    //jsr
    void jsr(u_int16_t arg, u_int8_t pcp, int cyclesp){
        write8(sp + 0x0100, (pc + 2) >> 8);
        sp -= 1;
        write8(sp + 0x0100, (pc + 2) & 0b0000000011111111);
        sp -= 1;
        pc = arg;
        cycles += cyclesp;
    }

    //rts
    void rts(){
        sp += 1;
        pc = read8(sp + 0x0100);
        sp += 1;
        pc = (pc >> 8) | u_int16_t(read8(sp + 0x0100)) << 8;
        pc += 1;
        cycles += 1;
    }
    //brk
    void brk(){
        write8(sp + 0x0100, (pc + 2) >> 8);
        sp -= 1;
        write8(sp + 0x0100, (pc + 2) & 0b0000000011111111);
        sp -= 1;
        write8(sp + 0x0100, get_status());
        sp -= 1;
        pc = 0xFFFE;
        iflag = 1;
        bflag = 1;
        pc += 1;
        cycles += 7;
    }
    //rti
    void rti(){
        sp += 1;
        u_int8_t arg = read8(sp + 0x0100);
        cflag = arg & 0b00000001;
        zflag = (arg >> 1) & 0b00000001;
        iflag = (arg >> 2) & 0b00000001;
        dflag = (arg >> 3) & 0b00000001;
        vflag = (arg >> 6) & 0b00000001;
        nflag = arg >> 7;
        pc += 1;
        cycles += 7;
    }










    int exec_instruction(){
        switch(current_instruction){
            u_int8_t arg;
            u_int16_t arg16;
            //ADC (ADD WITH CARRY)
            //immediate
            case(0x69):
                arg = get_argument('M', false, false);
                adc(arg, 2,2);
                return 0;
            case(0x65):
                arg = get_argument('Z', false, false);
                adc(arg, 2,3);
                return 0;
            case(0x75):
                arg = get_argument('Z', true, false);
                adc(arg, 2,4);
                return 0;
            case(0x6D):
                arg = get_argument('a', false, false);
                adc(arg, 3,4);
                return 0;
            case(0x7D):
                arg = get_argument('a', true, false, true);
                adc(arg, 3,4);
                return 0;
            case(0x79):
                arg = get_argument('a', true, true, true);
                adc(arg, 3,4);
                return 0;
            case(0x61):
                arg = get_argument('d', true, false);
                adc(arg, 2, 6);
                return 0;
            case(0x71):
                arg = get_argument('d', true, true, true);
                adc(arg, 2, 5);
                return 0;
            //lda
            case(0xA9):
                arg = get_argument('M', false, false);
                lda(arg, 2, 2);
                return 0;
            case(0xA5):
                arg = get_argument('Z', false, false);
                lda(arg, 2,3);
                return 0;
            case(0xB5):
                arg = get_argument('Z', true, false);
                lda(arg, 2,4);
                return 0;
            case(0xAD):
                arg = get_argument('a', false, false);
                lda(arg, 3, 4);
                return 0;
            case(0xBD):
                arg = get_argument('a', true, false, true);
                lda(arg, 3,4);
                return 0;
            case(0xB9):
                arg = get_argument('a', true, true, true);
                lda(arg, 3,4);
                return 0;
            case(0xA1):
                arg = get_argument('d', true, false);
                lda(arg, 2, 6);
                printf("argument for 0xA1 is %X\n", arg);
                return 0;
            case(0xB1):
                arg = get_argument('d', true, true, true);
                lda(arg, 2, 5);
                return 0;
            //ldx
            case(0xA2):
                arg = get_argument('M', false, false);
                ldx(arg, 2,2);
                return 0;
            case(0xA6):
                arg = get_argument('Z', false, false);
                ldx(arg, 2,3);
                return 0;
            case(0xB6):
                arg = get_argument('Z', true, true);
                ldx(arg, 2,4);
                return 0;
            case(0xAE):
                arg = get_argument('a', false, false);
                ldx(arg, 3,4);
                return 0;
            case(0xBE):
                arg = get_argument('a', true, true, true);
                ldx(arg, 3,4);
                return 0;
            //ldy
            case(0xA0):
                arg = get_argument('M', false, false);
                ldy(arg, 2,2);
                return 0;
            case(0xA4):
                arg = get_argument('Z', false, false);
                ldy(arg, 2,3);
                return 0;
            case(0xB4):
                arg = get_argument('Z', true, false);
                ldy(arg, 2,4);
                return 0;
            case(0xAC):
                arg = get_argument('a', false, false);
                ldy(arg, 3,4);
                return 0;
            case(0xBC):
                arg = get_argument('a', true, false, true);
                ldy(arg, 3,4);
                return 0;
            //sta
            case(0x85):
                arg = get_argument_addr('Z', false, false);
                sta(arg, 2,3);
                return 0;
            case(0x95):
                arg = get_argument_addr('Z', true, false);
                sta(arg,2,4);
                return 0;
            case(0x8D):
                arg16 = get_argument_addr('a', false, false);
                sta(arg16, 3, 4);
                return 0;
            case(0x9D):
                arg16 = get_argument_addr('a', true, false);
                sta(arg16, 3, 5);
                return 0;
            case(0x99):
                arg16 = get_argument_addr('a', true, true);
                sta(arg16, 3, 5);
                return 0;
            case(0x81):
                arg16 = get_argument_addr('d', true, false);
                sta(arg16, 2, 6);
                return 0;
            case(0x91):
                arg16 = get_argument_addr('d', true, true);
                sta(arg16, 2, 6);
                return 0;
            //stx
            case(0x86):
                arg = get_argument_addr('Z', false, false);
                stx(arg, 2, 3);
                return 0;
            case(0x96):
                arg = get_argument_addr('Z', true, true);
                stx(arg,2,4);
                return 0;
            case(0x8E):
                arg16 = get_argument_addr('a', false, false);
                stx(arg16, 3, 4);
                return 0;
            //sty
            case(0x84):
                arg = get_argument_addr('Z', false, false);
                sty(arg, 2, 3);
                return 0;
            case(0x94):
                arg = get_argument_addr('Z', true, false);
                sty(arg,2,4);
                return 0;
            case(0x8C):
                arg16 = get_argument_addr('a', false, false);
                sty(arg16, 3, 4);
                return 0;
            //nop
            case(0xEA):
                nop();
                return 0;
            //tax
            case(0xAA):
                tax();
                return 0;
            //tay
            case(0xA8):
                tay();
                return 0;
            //tsx
            case(0xBA):
                tsx();
                return 0;
            //txa
            case(0x8A):
                txa();
                return 0;
            //txs
            case(0x9A):
                txs();
                return 0;
            //tya
            case(0x98):
                tya();
                return 0;
            //clc
            case(0x18):
                clc();
                return 0;
            //sec
            case(0x38):
                sec();
                return 0;
            //cli
            case(0x58):
                cli();
                return 0;
            //sei
            case(0x78):
                sei();
                return 0;
            //cld
            case(0xD8):
                cld();
                return 0;
            //sed
            case(0xF8):
                sed();
                return 0;
            //clv
            case(0xB8):
                clv();
                return 0;
            //brk
            case(0x00):
                brk();
                isbreak = true;
                return 0;
            //rts
            case(0x60):
                rts();
                return 0;
            //sbc
            case(0xE9):
                arg = get_argument('M', false, false);
                sbc(arg, 2,2);
                return 0;
            case(0xE5):
                arg = get_argument('Z', false, false);
                sbc(arg, 2, 3);
                return 0;
            case(0xF5):
                arg = get_argument('Z', true, false);
                sbc(arg, 2,4);
                return 0;
            case(0xED):
                arg = get_argument('a', false, false);
                sbc(arg, 3, 4);
                return 0;
            case(0xFD):
                arg = get_argument('a', true, false, true);
                sbc(arg, 3, 4);
                return 0;
            case(0xF9):
                arg = get_argument('a', true, true, true);
                sbc(arg, 3,4);
                return 0;
            case(0xE1):
                arg = get_argument('d', true, false);
                sbc(arg, 2, 6);
                return 0;
            case(0xF1):
                arg = get_argument('d', true, true, true);
                sbc(arg, 2, 5);
                return 0;
            //inc
            case(0xE6):
                arg = get_argument_addr('Z', false, false);
                inc(arg, 2, 5);
                return 0;
            case(0xF6):
                arg = get_argument_addr('Z', true, false);
                inc(arg, 2, 6);
                return 0;
            case(0xEE):
                arg16 = get_argument_addr('a', false, false);
                inc(arg16, 3, 6);
                return 0;
            case(0xFE):
                arg16 = get_argument_addr('a', true, false);
                inc(arg16, 3, 7);
                return 0;
            //dec
            case(0xC6):
                arg = get_argument_addr('Z', false, false);
                dec(arg, 2, 5);
                return 0;
            case(0xD6):
                arg = get_argument_addr('Z', true, false);
                dec(arg, 2, 6);
                return 0;
            case(0xCE):
                arg16 = get_argument_addr('a', false, false);
                dec(arg16, 3, 6);
                return 0;
            case(0xDE):
                arg16 = get_argument_addr('a', true, false);
                dec(arg16, 3, 7);
                return 0;
            //inx
            case(0xE8):
                inx();
                return 0;
            //dex
            case(0xCA):
                dex();
                return 0;
            //iny
            case(0xC8):
                iny();
                return 0;
            //dey
            case(0x88):
                dey();
                return 0;
            //asl
            case(0x0A):
                asl_a(1, 2);
                return 0;
            case(0x06):
                arg = get_argument_addr('Z', false, false);
                asl(arg, 2, 5);
                return 0;
            case(0x16):
                arg = get_argument_addr('Z', true, false);
                asl(arg, 2, 6);
                return 0;
            case(0x0E):
                arg16 = get_argument_addr('a', false, false);
                asl(arg16, 3, 6);
                return 0;
            case(0x1E):
                arg16 = get_argument_addr('a', true, false);
                asl(arg16, 3, 7);
                return 0;
            //lsr
            case(0x4A):
                lsr_a(1, 2);
                return 0;
            case(0x46):
                arg = get_argument_addr('Z', false, false);
                lsr(arg, 2, 5);
                return 0;
            case(0x56):
                arg = get_argument_addr('Z', true, false);
                lsr(arg, 2, 6);
                return 0;
            case(0x4E):
                arg16 = get_argument_addr('a', false, false);
                lsr(arg16, 3, 6);
                return 0;
            case(0x5E):
                arg16 = get_argument_addr('a', true, false);
                lsr(arg16, 3, 7);
                return 0;
            //rol
            case(0x2A):
                rol_a(1, 2);
                return 0;
            case(0x26):
                arg = get_argument_addr('Z', false, false);
                rol(arg, 2, 5);
                return 0;
            case(0x36):
                arg = get_argument_addr('Z', true, false);
                rol(arg, 2, 6);
                return 0;
            case(0x2E):
                arg16 = get_argument_addr('a', false, false);
                rol(arg16, 3, 6);
                return 0;
            case(0x3E):
                arg16 = get_argument_addr('a', true, false);
                rol(arg16, 3, 7);
                return 0;
            //ror
            case(0x6A):
                ror_a(1, 2);
                return 0;
            case(0x66):
                arg = get_argument_addr('Z', false, false);
                ror(arg, 2, 5);
                return 0;
            case(0x76):
                arg = get_argument_addr('Z', true, false);
                ror(arg, 2, 6);
                return 0;
            case(0x6E):
                arg16 = get_argument_addr('a', false, false);
                ror(arg16, 3, 6);
                return 0;
            case(0x7E):
                arg16 = get_argument_addr('a', true, false);
                ror(arg16, 3, 7);
                return 0;
            //and
            case(0x29):
                arg = get_argument('M', false, false);
                AND(arg, 2, 2);
                return 0;
            case(0x25):
                arg = get_argument('Z', false, false);
                AND(arg, 2, 3);
                return 0;
            case(0x35):
                arg = get_argument('Z', true, false);
                AND(arg, 2, 4);
                return 0;
            case(0x2D):
                arg = get_argument('a', false, false);
                AND(arg, 3, 4);
                return 0;
            case(0x3D):
                arg = get_argument('a', true, false, true);
                AND(arg, 3, 4);
                return 0;
            case(0x39):
                arg = get_argument('a', true, true, true);
                AND(arg, 3, 4);
                return 0;
            case(0x21):
                arg = get_argument('d', true, false);
                AND(arg, 2, 6);
                return 0;
            case(0x31):
                arg = get_argument('d', true, true, true);
                AND(arg, 2, 5);
                return 0;
            //ora
            case(0x09):
                arg = get_argument('M', false, false);
                ora(arg, 2, 2);
                return 0;
            case(0x05):
                arg = get_argument('Z', false, false);
                ora(arg, 2, 3);
                return 0;
            case(0x15):
                arg = get_argument('Z', true, false);
                ora(arg, 2, 4);
                return 0;
            case(0x0D):
                arg = get_argument('a', false, false);
                ora(arg, 3, 4);
                return 0;
            case(0x1D):
                arg = get_argument('a', true, false, true);
                ora(arg, 3, 4);
                return 0;
            case(0x19):
                arg = get_argument('a', true, true, true);
                ora(arg, 3, 4);
                return 0;
            case(0x01):
                arg = get_argument('d', true, false);
                ora(arg, 2, 6);
                return 0;
            case(0x11):
                arg = get_argument('d', true, true, true);
                ora(arg, 2, 5);
                return 0;
            //eor
            case(0x49):
                arg = get_argument('M', false, false);
                eor(arg, 2, 2);
                return 0;
            case(0x45):
                arg = get_argument('Z', false, false);
                eor(arg, 2, 3);
                return 0;
            case(0x55):
                arg = get_argument('Z', true, false);
                eor(arg, 2, 4);
                return 0;
            case(0x4D):
                arg = get_argument('a', false, false);
                eor(arg, 3, 4);
                return 0;
            case(0x5D):
                arg = get_argument('a', true, false, true);
                eor(arg, 3, 4);
                return 0;
            case(0x59):
                arg = get_argument('a', true, true, true);
                eor(arg, 3, 4);
                return 0;
            case(0x41):
                arg = get_argument('d', true, false);
                eor(arg, 2, 6);
                return 0;
            case(0x51):
                arg = get_argument('d', true, true, true);
                eor(arg, 2, 5);
                return 0;
            //bit
            case(0x24):
                arg = get_argument('Z', false, false);
                bit(arg, 2, 3);
                return 0;
            case(0x2C):
                arg = get_argument('a', false, false);
                bit(arg, 3, 4);
                return 0;
            //cmp
            case(0xC9):
                arg = get_argument('M', false, false);
                cmp(arg, 2, 2);
                return 0;
            case(0xC5):
                arg = get_argument('Z', false, false);
                cmp(arg, 2, 3);
                return 0;
            case(0xD5):
                arg = get_argument('Z', true, false);
                cmp(arg, 2, 4);
                return 0;
            case(0xCD):
                arg = get_argument('a', false, false);
                cmp(arg, 3, 4);
                return 0;
            case(0xDD):
                arg = get_argument('a', true, false, true);
                cmp(arg, 3, 4);
                return 0;
            case(0xD9):
                arg = get_argument('a', true, true, true);
                cmp(arg, 3, 4);
                return 0;
            case(0xC1):
                arg = get_argument('d', true, false);
                cmp(arg, 2, 6);
                return 0;
            case(0xD1):
                arg = get_argument('d', true, true, true);
                cmp(arg, 2, 5);
                return 0;
            //cpx
            case(0xE0):
                arg = get_argument('M', false, false);
                cpx(arg, 2, 2);
                return 0;
            case(0xE4):
                arg = get_argument('Z', false, false);
                cpx(arg, 2, 3);
                return 0;
            case(0xEC):
                arg = get_argument('a', false, false);
                cpx(arg, 3, 4);
                return 0;
            //cpy
            case(0xC0):
                arg = get_argument('M', false, false);
                cpy(arg, 2, 2);
                return 0;
            case(0xC4):
                arg = get_argument('Z', false, false);
                cpy(arg, 2, 3);
                return 0;
            case(0xCC):
                arg = get_argument('a', false, false);
                cpy(arg, 3, 4);
                return 0;
            //pha
            case(0x48):
                pha();
                return 0;
            //pla
            case(0x68):
                pla();
                return 0;
            //php
            case(0x08):
                php();
                return 0;
            //plp
            case(0x28):
                plp();
                return 0;
            //rti
            case(0x40):
                rti();
                return 0;
            //jmp
            case(0x4C):
                arg16 = get_argument_addr('a', false, false);
                jmp(arg16, 3, 3);
                return 0;
            case(0x6C):
                arg16 = get_argument_addr('d', false, false);
                jmp(arg16, 3, 5);
                return 0;
            //jsr
            case(0x20):
                arg16 = get_argument_addr('a', false, false);
                jsr(arg16, 3, 6);
                return 0;















            default:
                pc += 1;
                std::cout << "incorrect command \n";
                cycles += 6;
                printf("code : %X\n", current_instruction);






        }
        return 1;
    }

    void execute(){
        if(!isbreak){
            current_instruction = read8(pc);
            exec_instruction();
        }

    }

};
