#include <sys/types.h>


class ram{
public:
    u_int8_t* addrs [65536];
    u_int8_t mem [65536];

    int init(){

        for(int i = 0; i < 65536; i++){
            mem[i] = 0;
            addrs[i] = &mem[i];
        }



        short pivot = 2048;



        return 0;
    }
};
