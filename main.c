#include <unistd.h>
#include "arithmos.h"
#define ARITHMOS_H_

#include "pinax.h"
#define PINAX_H_

void color_mix_check(void)
{
    uint32_t c1 = 0xAF000000;
    uint32_t c2 = 0xBF000000;
    
    uint32_t nc = mix_colors(c1, c2);

    printf("%#x\n", nc);
}

int main()
{
    color_mix_check();
    return 0;
}
