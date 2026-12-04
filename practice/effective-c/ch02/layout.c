#include <stdlib.h>
#include <stdio.h>
/*
Predictions:
Grouping - The furthest addresses will be the address of auto_count, and closest wil be those in .rodata and those in .bss
Order - Function will be lowest as it's .text (code), string literal will be after in .rodata, the format string will be after "hello" in .rodata, initalized global will be after in .data, uninitialized global will be in .bss, 
address of static count will be in .bss as it's treated as uninitialized, and auto_count in the stack far above everything else.
Size - Id imagine the stack will be the furthest away and largest discrepancy in size.
Repetition - For the three calls, id imagine the addresses stay the same for both.
Across runs - Due to ASLR all of the addresses will change, but I tihnk the gaps between them will stay the same.
Results from runs 1 & 2:
1 - 
initialized global: 0x566e14a09010
uninitialized global: 0x566e14a09024
string literal: 0x566e14a07076
format string: 0x566e14a0709e
function: 0x566e14a06220
address of auto: 0x7ffc2377fa14, value of auto: 1
address of auto: 0x7ffc2377fa14, value of auto: 1
address of auto: 0x7ffc2377fa14, value of auto: 1
address of static: 0x566e14a09028, value of static: 1
address of static: 0x566e14a09028, value of static: 2
address of static: 0x566e14a09028, value of static: 3
2 -
initialized global: 0x5bb0c0c6d010
uninitialized global: 0x5bb0c0c6d024
string literal: 0x5bb0c0c6b076
format string: 0x5bb0c0c6b09e
function: 0x5bb0c0c6a220
address of auto: 0x7ffd933d0e64, value of auto: 1
address of auto: 0x7ffd933d0e64, value of auto: 1
address of auto: 0x7ffd933d0e64, value of auto: 1
address of static: 0x5bb0c0c6d028, value of static: 1
address of static: 0x5bb0c0c6d028, value of static: 2
address of static: 0x5bb0c0c6d028, value of static: 3
Conclusion: the order matches .text -> .rodata -> .data -> .bss; the stack is randomized separately 
*/
 
int x = 8;
int g2;
const char *fmt = "format string: %p\n";

void auto_increment(void)
{
    int auto_count = 0;
    auto_count++;
    printf("address of auto: %p, value of auto: %d\n", (void *)&auto_count, auto_count);
}

void static_increment(void)
{
    static int static_count = 0;
    static_count++;
    printf("address of static: %p, value of static: %d\n", (void *)&static_count, static_count);
}

int main(void)
{
    printf("initialized global: %p\n", (void *)&x);
    printf("uninitialized global: %p\n", (void *)&g2);
    printf("string literal: %p\n", (void *)"hello");
    printf(fmt, (void *)fmt);
    printf("function: %p\n", (void *)auto_increment);

    void (*b[2])(void) = {auto_increment, static_increment};
    for (int j = 0; j < 2; j++)
    {
        for (int i = 0 ; i < 3; i++)
        {
            b[j]();
        }
    }

return EXIT_SUCCESS;
}
