#include <stdio.h>
#include <unistd.h>
#include <sys/syscall.h>

#define __NR_read_machine_misa 472

int main(void)
{
    unsigned long misa = syscall(__NR_read_machine_misa);

    if (misa == (unsigned long)-1) {
        perror("read_machine_misa");
        return 1;
    }

    printf("misa = 0x%016lx\n", misa);
    printf("Architecture: RV%lu\n", 16UL << ((misa >> 62) & 3));

    printf("Extensions: ");

    for (int i = 0; i < 26; i++)
        if (misa & (1UL << i))
            printf("%c ", 'A' + i);

    printf("\n");

    return 0;
}
