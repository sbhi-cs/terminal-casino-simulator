#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
// END OF HEADER FILES TO INCLUDE

// FUNCTION PROTOTYPES
char charinputparse(void);
uint64_t xorshiftrand(uint64_t num);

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

    if(iterationcount > 10000000)
    {
        printf("Any number of iterations past 100 Million are bound to take some time\n Are you sure you want to continue with this? (Y/N) ");
        char confirmation = charinputparse();
        if(confirmation == '\0')
        {
            printf("Input must be ONE character, nothing more, nothing less");
            return 3;
        }
        else if(confirmation == 'n' || confirmation == 'N')
        {
            printf("Ending Program: Please input a lower number of iterations next time");
            return 3;
        }
        else if(confirmation == 'y' || confirmation == 'Y')
        {
            ; 
            // literally just do nothing
            // this is simply a safety measure for the else statement thats right afterwards
        }
        else
        {
            printf("Input must be one character: Y or N (yes or no)"); // this can definetly be communicated better lmao
            return 3;
        }
    }

    // RANDOM NUMBER GENERATOR INITIALIZEATION
    // this starts by using rand() to get a random number, then uses that as the seed for an xorshift random thing
    srand((unsigned int)time(NULL));
    uint64_t randseed = rand(); // generates seed for xorshift real random
    uint64_t num = randseed;

    for(int i = 0; i < 25; i++) // run xorshift 25 times to make this truly random
    {
        num = xorshiftrand(num);
    }
    printf("%llu\n", num);

    // TODO: START WITH THE COIN FLIP SIMULATOR
    // MAYBE WRITE THIS IN A SEPARATE FUNCTION ?? OR MAYBE WRITE IN MAIN THEN ABSTRACT
    // ALTERNATIVELY JUST ABSTRACT THE ACTUAL FLIPPING FUNCTION AND KEEP THE COINFLIP PART IN A LOOP IN AN IF STATEMENT IN MAIN
    // LOOP OVER ITERATIONCOUNT TIMES
    // DONT FORGET TO FIND A WAY TO LIMIT THINGY TO AVOID MODULUS BIAS
}

char charinputparse(void)
{
    char *inputstr = malloc(3); // 2 chars and null terminator is 3 bytes
    if(scanf("%2s", inputstr) == 1)
    {
        if(inputstr[1])
        {
            free(inputstr);
            return '\0';
        }
        else
        {
            char a = inputstr[0];
            free(inputstr);
            return a;
        }
    }
    else
    {
        free(inputstr);
        return '\0';
    }
}

uint64_t xorshiftrand(uint64_t num)
{
    while(num == 0) 
    {
        // xorshift does nothing if the seed is 0
        // its such a small chance anyways but still better safe yknow especially since the seed comes with rand()
        num = (rand() * 4189897ULL) / 2984; // i just randomly came up with these numbers thru keyboard mashing lol
    }

    // the 64 bit xorshift triplet is: 12, 25, 27 (RLR)
    uint64_t placeholdernum;

    // FIRST OF THREE XORSHIFT OPERATORS
    placeholdernum = num;
    placeholdernum >>= 12;
    num ^= placeholdernum;

    // SECOND OF THREE XORSHIFT OPERATORS
    placeholdernum = num;
    placeholdernum <<= 25;
    num ^= placeholdernum;

    // FINAL OF THREE XORSHIFT OPERATORS
    placeholdernum = num;
    placeholdernum >>= 27;
    num ^= placeholdernum;

    return num;
}