#include <stdio.h>
#include <stdlib.h>

int main(void) {
    const int i = 1;
    // int *ip = &i; result: warning initiliazation discards 'const' qualifier from pointer target type
    // prediction -O0: i: 2, *ip: 2, because i reads directly from the stack, which was overwritten with 2.
    // prediction -O2: i: 1, *ip: 2, because the i is const, it moves the 1 directly into printf instead of reading memory.
    // result -O0: i: 2, *ip: 2
    // result -O2: i: 1, *ip: 2

    int *ip = (int *)&i;
    *ip = 2;
    printf("i: %d\n", i);
    printf("*ip: %d\n", *ip);
    // At -O0 (literal) const int i = 1 gets real stack memory, int *ip = (int *)&i; for the cast, ip holds i's address, printf("i: %d\n", i); reads i back from the stack -> 2, printf("*ip: %d\n", *ip); 
    // follows ip to the stack -> 2, return EXIT_SUCCESS; becomes mov eax, 0.
    // At -O2 (optimized) const int i = 1; is gone, the compiler remembers i is 1, int *ip = (int *)&i; is also gone, as nothing needs the address, *ip =2; is also gone as its a dead store because nothing reads that memory,
    // printf("i: %d\n", i); becomes mov edx, 1 which uses the remembered constant of 1, printf("*ip: %d\n", *ip); becomes mov edx, 2 the compilers knows what it just wrote which is 2, and return EXIT_SUCCESS; becomes xor eax, eax

return EXIT_SUCCESS;
}
