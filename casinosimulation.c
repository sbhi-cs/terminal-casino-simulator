#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

int main(int argc, char* argv[]) // 2 args: which simulation and # of iterations
{
    // SIMULATION STATE VARIABLES
    bool coinmode = false;
    bool dicemode = false;

    // ITERATION COUNT VARIABLE
    uint64_t iterationcount;

    if(argc == 2 && strcmp(argv[1], "--help") == 0)
    {
        // WRITE HELP MENU LATER ON
        printf("Help Menu hasn't been added yet");
        return 0;
    }
    else if(argc != 3)
    {
        printf("There must be two CLI Arguments: The Probability Simulation and the Number of Iterations");
        return 1;
    }

    // ARG1 PARSING: WHICH SIMULATION
    // ADD MORE WHEN ADDING MORE MODES
    if(strcmp(argv[1], "-c") == 0)
    {
        coinmode = true;
    }
    else if(strcmp(argv[1], "-d") == 0)
    {
        dicemode = true;
    }
    else
    {
        printf("You must give a proper CLI Argument for the simulator choose\n Run the program with '--help' for more information");
        return 2;
    }

    // ARG2 PARSING: HOW MANY ITERATIONS
    // UPDATE LATER TO BECOME NON CASE SENSITIVE
    if(strcmp(argv[2], "-1") == 0)
    {
        iterationcount = 1;
    }
    else if(strcmp(argv[2], "-10") == 0)
    {
        iterationcount = 10;
    }
    else if(strcmp(argv[2], "-100") == 0)
    {
        iterationcount = 100;
    }
    else if(strcmp(argv[2], "-1K") == 0)
    {
        iterationcount = 1000;
    }
    else if(strcmp(argv[2], "-10K") == 0)
    {
        iterationcount = 10000;
    }
    else if(strcmp(argv[2], "-100K") == 0)
    {
        iterationcount = 100000;
    }
    else if(strcmp(argv[2], "-1M") == 0)
    {
        iterationcount = 1000000;
    }
    else if(strcmp(argv[2], "-10M") == 0)
    {
        iterationcount = 10000000;
    }
    else if(strcmp(argv[2], "-100M") == 0)
    {
        iterationcount = 100000000;
    }
    else if(strcmp(argv[2], "-1B") == 0)
    {
        iterationcount = 1000000000;
    }
    else if(strcmp(argv[2], "-10B") == 0)
    {
        iterationcount = 10000000000;
    }
    else if(strcmp(argv[2], "-100B") == 0)
    {
        iterationcount = 100000000000;
    }
    else if(strcmp(argv[2], "-1T") == 0)
    {
        iterationcount = 1000000000000;
    }
    else
    {
        printf("You must give a proper command line argument for the iteration count\n Run the program with '--help' for more information");
        return 2;
    }

    if(coinmode)
    {
        printf("coinmode\n");
    }
    else if(dicemode)
    {
        printf("dicemode\n");
    }
    printf("%llu", iterationcount);

}