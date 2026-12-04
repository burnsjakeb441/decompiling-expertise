#include <stdlib.h>
#include <stdio.h>

void auto_increment(void) 
{
    int auto_count = 0;
    auto_count++;
    printf("automatic count: %d\n", auto_count);
}

void static_increment(void) 
{
    static int static_count = 0;
    static_count++;
    printf("static count: %d\n", static_count);
}

int main(void)
{
    //prediction: it will print 1,1,1, 1,2,3 because the automatic object with every call is created fresh starting at 0, adds 1, prints 1, and the object is then destroyed when the function returns. The static object remains for the 
    //whole program, it starts at 0 once. Each call counts and adds 1 to the same object, so the value then accumulates.
    //result: 1,1,1, and 1,2,3
    void (*x[2])(void) = {auto_increment, static_increment};
    for (int j = 0; j < 2; j++) 
    {
        for (int i = 0 ; i < 3; i++)
        {
            x[j]();
        }
    }
return EXIT_SUCCESS;
}    
