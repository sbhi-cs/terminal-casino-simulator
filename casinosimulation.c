#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <inttypes.h>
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

    for(int i = 0; i < 25; i++) // run xorshift 25 times to calibrate the xorshift random number guy
    {
        num = xorshiftrand(num);
    }

    // START TO RUN SIMULATIONS

    printf("\033[2J\033[H");
    fflush(stdout);
    // clears terminal screen to give the full immersive experience of probability checking or sumthing

    if(coinmode) // coin flip simulator
    {
        // variable initialization
        uint64_t oomcheck = 1; // oom stands for order of magnitude it represents powers of 10 starting from 10^0 (1)
        uint64_t headscount = 0; // if the value that comes back is 0, increment heads
        uint64_t tailscount = 0; // if the value taht comes back is 1, increment tails
        int headstreak = 0;
        int tailstreak = 0;
        int highestheadstreak = 0;
        int highesttailstreak = 0;

        // start the coin flip simulation ! !!!!!
        for(uint64_t i = 0; i < iterationcount; i++) // im not abstracting the code in the loop since itll be too much work with malloc() and allat, jst deal with it being in main ig
        {
            num = xorshiftrand(num); // get a random number
            if(num % 2 == 0) // even maps to heads
            {
                // increment count and streak
                headscount++;
                headstreak++;
                
                if(headstreak > highestheadstreak) // update highest streak if necessary
                {
                    highestheadstreak = headstreak;
                }
                tailstreak = 0; // reset opposite (tails) streak
            }
            else // odd maps to tails
            {
                // only other option is it being 1 (odd) which maps to tails
                // increment count and streak
                tailscount++;
                tailstreak++;

                if(tailstreak > highesttailstreak) // update highest streak if necessary
                {
                    highesttailstreak = tailstreak;
                }
                headstreak = 0; // reset opposite (heads) streak if necessary
            }

            if(i == oomcheck-1) // minus 1 cuz the 10th iteration is when i is 9, 100th is when i is 99, etc..
            { 
                float headspercent = ((float)headscount / oomcheck) * 100;
                float tailspercent = ((float)tailscount / oomcheck) * 100;
                if(oomcheck < 100000) // if its less than a hundred thousand iterations so far
                {
                    // trails up to 3 decimal places
                    printf("Percent of Flips that are Heads: %.3f%% | Percent of Flips that are Tails: %.3f%% | Number of Flips: %" PRIu64 "\n", headspercent, tailspercent, oomcheck);
                }
                else // from a million to max (a trillion)
                {
                    // trails up to 6 decimal places since bigger numbers/samples
                    printf("Percent of Flips that are Heads: %.6f%% | Percent of Flips that are Tails: %.6f%% | Number of Flips: %" PRIu64 "\n", headspercent, tailspercent, oomcheck);
                }
                // REMINDER!!! CHANGE LLU TO SOMETHING MORE PLATFORM CROSS COMPATIBLE THINGY YEA
                oomcheck *= 10; // so oomcheck becomes 10 times bigger to work with the next power of 10 (oom)
            }
        }
        printf("Highest Streak of Heads: %i | Highest Streak of Tails: %i", highestheadstreak, highesttailstreak);
    }
    else if(dicemode)
    {
        uint64_t oomcheck = 1;
        uint64_t dicevalcounts[6] = {0}; // off by one: dicevalcounts[0] means they rolled a one, [1] means roll 2, etc..
        uint64_t dicevalstreak[6] = {0}; // same as above
        uint64_t dicetotalstreak[6] = {0}; // same as above

        for(uint64_t i = 0; i < iterationcount; i++)
        {
            num = xorshiftrand(num);
            int num1 = num % 6;
            if(num1 == 0)
            {
                dicevalcounts[0]++;
            }
            else if(num1 == 1)
            {
                dicevalcounts[1]++;
            }
            else if(num1 == 2)
            {
                dicevalcounts[2]++;
            }
            else if(num1 == 3)
            {
                dicevalcounts[3]++;
            }
            else if(num1 == 4)
            {
                dicevalcounts[4]++;
            }
            else // 5 is the only option left
            {
                dicevalcounts[5]++;
            }
            // theres gotta be a better way to write this..
            // ts unoptimized as hell like 6 if statements? thats poor writing AND poor optimization
        }
        for(int i = 0; i < 6; i++)
        {
            printf("%" PRIu64 " was rolled %" PRIu64 " times after %" PRIu64 " iterations\n", i+1, dicevalcounts[i], iterationcount);
            // just a test to see if the framework works rn
        }
    }
    // TODO: IDK MAYBE START DICE SIMULATOR

    // MAYBE WRITE THIS IN A SEPARATE FUNCTION ?? OR MAYBE WRITE IN MAIN THEN ABSTRACT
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