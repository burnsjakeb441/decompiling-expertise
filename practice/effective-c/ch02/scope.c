#include <stdlib.h>
#include <stdio.h>

int x = 10;

void print_x(void) 
{
printf("print_x: %d\n", x);
}

int main(void) 
{
    //prediction: 1: it sees the global so prints x = 10
    //result: x = 10;
    print_x();
    {   
        //prediction: 2: 2 will print 10 because it sees the function's code at global level, 3: 3 will print 20 because the direct printf is written inside the block, 4: 4 will print 10 because the block's x no longer exists after the }
        //result: x = 10, 20, 10;
        int x = 20;
        print_x();
        printf("inside block: %d\n", x);
    }
    printf("after block: %d\n", x);

    //prediction the i inside scope will print 0, 1, 2 because its declared in the loop and has scope, outside will cause compiler error because the i is undeclared 
    //result: 0, 1, 2, the outside print doesn't compile 
    for (int i = 0; i < 3; ++i) 
    {
        printf("inside loop: %d\n", i);
    }    
    //printf("outside loop: %d\n", i);

    //prediction both print 50 because it searches from the inside out, the inner blocks don't have their own y, so it has to step out one layer at a time until it finds int y = 50;, no shadowing so all will be reading from same variable in memory
    //prediction for the test of y = 99, it will overwrite main's y and print 99, and since its overwritten, outside nested block will print 99 as well
    //result: 50, 50, 99, 99
    int y = 50; 
    {
        printf("inside nested block: %d\n", y);
        {
            printf("inside inside nested block: %d\n", y);
            {
                y = 99;
                printf("inside inside inside nested block: %d\n", y);
            }
        }
    }
    printf("outside nested block: %d\n", y);

    //prediction it would print 9 lines in total with each i and j pair on its own line, starting at i = 0, which starts the inner loop which starts at j = 0 and counts to 2, the inner loop finishes and the outer loop adds 1 to i
    //which resets the inner loop from 0 again, the best analogy I can think of is a recipe card that says for each of 3 bowls, i = 0, 1, 2, count 3 scoops of flour j = 0, 1, 2, when moving onto bowl #2 which is i = 1, you don't start the count 
    //at scoop #4, you start from scoop #1, which in this case is j=0, because you are doing the inner instruction from the beginning for the new bowl
    //result 9 lines starting from i: 0, j: 0 and progressing all the way to i: 2, j: 2,
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            printf("i: %d, j: %d\n", i, j);
        }
    }
return EXIT_SUCCESS;
}


