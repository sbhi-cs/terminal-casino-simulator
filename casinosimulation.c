#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <inttypes.h>
// END OF HEADER FILES TO INCLUDE

// STRUCT DEFINITIONS
typedef struct
{
    int val; // this is the cards value (1=a 2-10, 11=j 12=q 13=k)
    char suit; // 'c' 'h' 's' 'd' for clubs hearts spades diamonds
} card;

// FUNCTION PROTOTYPES
char charinputparse(void);
uint64_t xorshiftrand(uint64_t num);
void shufflecards(card arr[], int n);
int gethandrarity(card hand[5]);

// START OF MAIN PROGRAM
int main(int argc, char* argv[]) // 2 args: which simulation and # of iterations
{
    // SIMULATION STATE VARIABLES
    bool coinmode = false;
    bool dicemode = false;
    bool plinkomode = false;
    bool pokermode = false;

    // ITERATION COUNT VARIABLE
    uint64_t iterationcount;

    if(argc == 2 && strcmp(argv[1], "--help") == 0)
    {
        // WRITE HELP MENU LATER ON
        printf("Help Menu hasn't been added yet\n Read the README for More Details");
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
    else if(strcmp(argv[1], "-pl") == 0)
    {
        plinkomode = true;
    }
    else if(strcmp(argv[1], "-po") == 0)
    {
        pokermode = true;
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

    printf("Press CTRL+C to reset simulation before all iterations are completed\n");
    // just for user experience or smth idk

    if(coinmode) // coin flip simulator
    {
        // variable initialization
        uint64_t oomcheck = 1; // oom stands for order of magnitude it represents powers of 10 starting from 10^0 (1)
        uint64_t sidevals[2] = {0}; // [0] is heads, [1] is tails - this is also one for total count
        int streakvals[2] = {0};
        int totalstreakvals[2] = {0};

        // start the coin flip simulation ! !!!!!
        for(uint64_t i = 0; i < iterationcount; i++) // im not abstracting the code in the loop since itll be too much work with malloc() and allat, jst deal with it being in main ig
        {
            num = xorshiftrand(num); // get a random number
            int num1 = num % 2; // get its modulus

            sidevals[num1]++; // increment respective variable
            streakvals[num1]++; // increment streak for current
            streakvals[(num1+1) % 2] = 0; // reset streak for opposite

            if(streakvals[num1] > totalstreakvals[num1])
            {
                totalstreakvals[num1]++;
            }

            if(i == oomcheck-1) // minus 1 cuz the 10th iteration is when i is 9, 100th is when i is 99, etc..
            { 
                float headspercent = ((float)sidevals[0] / oomcheck) * 100;
                float tailspercent = ((float)sidevals[1] / oomcheck) * 100;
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
        printf("Highest Streak of Heads: %i | Highest Streak of Tails: %i", totalstreakvals[0], totalstreakvals[1]);
    }
    else if(dicemode) // somehow currently more optimized than coin flip pre-streak
    {
        uint64_t oomcheck = 1;
        uint64_t dicevalcounts[6] = {0}; // off by one: dicevalcounts[0] means they rolled a one, [1] means roll 2, etc..
        int dicevalstreak[6] = {0}; // same as above
        int dicetotalstreak[6] = {0}; // same as above
        int prevdice = 0;

        for(uint64_t i = 0; i < iterationcount; i++)
        {
            // get the random number
            num = xorshiftrand(num);
            int num1 = num % 6;
            
            dicevalcounts[num1]++; 
            // wait this also works and its just one iteration
            // no stupid if chain
            
            dicevalstreak[num1]++;
            if(prevdice != num1)
            {
                dicevalstreak[prevdice] = 0;
            }
            if(dicevalstreak[num1] > dicetotalstreak[num1])
            {
                dicetotalstreak[num1] = dicevalstreak[num1];
            }

            if(i == oomcheck-1)
            {
                float percentages[6] = {0};
                for(int j = 0; j < 6; j++)
                {
                    percentages[j] = ((float)dicevalcounts[j] / oomcheck) * 100;
                    printf("Percent of rolls that are value %i: %.6f%% | ", j+1, percentages[j]);
                    if (j == 2)
                    {
                        printf("\n");
                    }
                }

                printf("\nNumber of iterations: %" PRIu64 "\n", oomcheck);
                oomcheck *= 10;
            }
            prevdice = num1;
        }
        for(int i = 0; i < 6; i++)
        {
            printf("Longest Streak of Value %i: %i | ", i+1, dicetotalstreak[i]);
            if(i == 2 || i == 5) // i dont feel like doing modulus math rn
            {
                printf("\n");
            }
        }
    }
    else if(plinkomode) // plinko will be 12 layer
    {
        // these are literally just for optimization testing so i can use both at the same time
        // also im gonna keep this in the final ship, but maybe delete one later on if i wanna worry bout pure optimization and reship
        bool bitmode = false;
        bool arrmode = false;
        
        printf("Do you want simulation to run via arrays or bit packing? (A/B) ");
        char mode = charinputparse();
        if(mode == 'a' || mode == 'A')
        {
            arrmode = true;
        }
        else if(mode == 'b' || mode == 'B')
        {
            bitmode = true;
        }
        else
        {
            printf("Input must be either 'A' or 'B', just ONE character");
            return 3;
        }

        float bucketbmultvals[7] = {0.5, 0.75, 1, 1.5, 5, 10, 100}; // from center to edge

        uint64_t plinkobucketcount[7] = {0}; // 7 buckets because 6 for each pair and one for the center (listen below)
        // plinko table of values: (edges) 0/12->100x 1/11->10x 2/10->5x 3/9->1.5x 4/8->1x 5/7->0.75x 6->0.5x (center)
        uint64_t oomcheck = 1;
        if(arrmode) // array indexing mode
        {
            for(int i = 0; i < iterationcount; i++)
            {
                int directioncount[2] = {0}; // [0] is left, [1] is right
                for(int j = 0; j < 12; j++) // to get the plinko bit code for current iteration
                {
                    num = xorshiftrand(num);
                    int num1 = (num % 2);
                    directioncount[num1]++;
                }
                int index = abs(directioncount[0] - directioncount[1]) / 2; 
                // gets the index to increment on bucketcount
                // 0 is the center and 6 is the edge (because (6-6)/2=0 thats the center case and (12-0)/2=6 thats the edge case)
                plinkobucketcount[index]++;

                if(i == oomcheck-1)
                {
                    float percentages[7];
                    printf("\n\nAfter %" PRIu64 " iterations\n", oomcheck);
                    for(int i = 0; i < 7; i++)
                    {
                        percentages[i] = ((float)plinkobucketcount[i] / oomcheck) * 100;
                        printf("%.6f%% of balls went in the bucket with the %.2fX multiplier | ", percentages[i], bucketbmultvals[i]);
                        if(i == 1 || i == 3 || i == 5)
                        {
                            printf("\n");
                        }
                    }
                    oomcheck *= 10;
                }
            }
        }
        else if(bitmode) // this one uses bit packing and you can access the path it took if you want
        {
            for(int i = 0; i < iterationcount; i++)
            {
                int bitcode = 0;
                int directioncount[2] = {0}; // 

                for(int j = 0; j < 12; j++) // for 12 layers
                {
                    bitcode <<= 1; // make space for new digit
                    num = xorshiftrand(num); // get new random number
                    bitcode |= (num % 2);  // save path (l/r) into bitcode (0=left 1=right)
                }
                for(int j = 0; j < 12; j++) // index these into arrays
                {
                    directioncount[abs(((bitcode << 31) >> 31))]++; // get the last bit of the bitcode and increment that index of dircount array
                    bitcode >>= 1;
                }
                int index = abs(directioncount[0] - directioncount[1]) / 2; 
                // gets the index to increment on bucketcount
                // 0 is the center and 6 is the edge (because (6-6)/2=0 thats the center case and (12-0)/2=6 thats the edge case)
                plinkobucketcount[index]++;

                if(i == oomcheck-1)
                {
                    float percentages[7];
                    printf("\n\nAfter %" PRIu64 " iterations\n", oomcheck);
                    for(int i = 0; i < 7; i++)
                    {
                        percentages[i] = ((float)plinkobucketcount[i] / oomcheck) * 100;
                        printf("%.6f%% of balls went in the bucket with the %.2fX multiplier | ", percentages[i], bucketbmultvals[i]);
                        if(i == 1 || i == 3 || i == 5)
                        {
                            printf("\n");
                        }
                    }
                    oomcheck *= 10;
                }
            }
        }
    }
    else if(pokermode)
    {
        uint64_t handbuckets[10] = {0}; // mmm hashmap buckets same logic i feel so genius naming it that
        // 0->highcard 1->pair 2->twopair ... 9->royalflush

        // NOTE: WHEN PRINTING CARDS, MAKE A SEPARATE ARRAY WITH THE ACTUAL CHAR DISPLAY VALUES FROM A,2,3,...,Q,K SO I DONT HAVE TO USE 1-13
        card deck[52]; // 2-10, 11=j 12=q 13=k 14=a (since ace is highest in poker)
        for(int i = 0; i < 4; i++)
        {
            char suits[4] = {'c', 'h', 's', 'd'};
            for(int j = 1; j < 14; j++)
            {
                deck[(i*13)+j-1].val = j+1; // (i*13)+j is the index 0-51
                deck[(i*13)+j-1].suit = suits[i];
            }
        }
        for(int i = 0; i < 10; i++) // shuffle 10 times to "calibrate" the deck
        {
            shufflecards(deck, 52); // args: deck to shuffle (arr of cards), # of cards in deck to shuffle (52)
        }
        // FROM HERE RUN THE ITERATIONS: SHUFFLE->CHECK FOR POKER PATTERNS->INCREMENT VARIABLE/ARRAY INDEX->REPEAT
        // when shuffling the top 5: reach index from the end not beginning thats how it shuffles
        for(int i = 0; i < iterationcount; i++)
        {
            card hand[5];
            shufflecards(deck, 5); // deck shuffle
            for(int j = 0; j < 5; j++)
            {
                hand[j] = deck[51-j]; // 51 since 52nd card is index 51 since arrays start at 0
            }
            // check poker patterns below
            handbuckets[gethandrarity(hand)]++;
        }
        char* rarities[6] = {"Four of a kind", "Full house", "Three of a kind", "Two Pair", "Pair", "Other/High Card"};
        for(int i = 0; i < 6; i++)
        {
            printf("The hand with pattern: %s was drawn %" PRIu64 " times!\n", rarities[i], handbuckets[i]);
        }
        printf("Sorry, I didn't have the time or motivation to finish poker right now..\n I'll try to get it done in the future :D\n Also note that other includes straights and flushes ant literally everything else so just know that");
    }

    // TODO: CONTINUE WITH POKER SIMULATOR AND FINISH IT...
    // ...WRITE --help MENU, MULTITHREAD FOR FASTER RUNNING TIMES, ADD A TIMER MAYBE??

    // MAYBE WRITE THIS IN A SEPARATE FUNCTION ?? OR MAYBE WRITE IN MAIN THEN ABSTRACT
    // LOOP OVER ITERATIONCOUNT TIMES
    // DONT FORGET TO FIND A WAY TO LIMIT THINGY TO AVOID MODULUS BIAS
    // NEVERMIND MODULUS BIAS DOESNT EVEN MATTER ANYWAYS SO FAR (COIN AND DICE) SINCE THERES SO MANY NUMBERS IN A UINT64_T IT MAKES NO DIFFERENCE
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

void shufflecards(card arr[], int n) 
{
    for (int i = 51; i > 52-n; i--) {
        // Pick a random index from 0 to i (inclusive)
        int j = rand() % (i + 1);

        // Swap arr[i] and arr[j]
        card temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int gethandrarity(card hand[5])
{
    int vals[5];
    char suits[5]; // this will be used in the final finished version
    for(int i = 0; i < 5; i++) // initialize all the cards values into separate arrays
    {
        vals[i] = hand[i].val;
        suits[i] = hand[i].suit;
    } // MAYBE DELETE THIS LATER THERES LIKE NO POINT I THINK I CAN JUST ACCCESS WITH hand.val[x]

    int values[13] = {0}; // each value is shifted down by 2 (to compensate for ace being 14)

    // check how many of same cards there are
    for(int i = 0; i < 5; i++)
    {
        values[vals[i]-2]++;
    }
    // HERE CHECK FOR PATTERNS OF 4/3 OF A KIND, FULL HOUSE PAIR AND 2 PAIR
    int valcount = 0;
    int valcount2 = 0; // in case of a full house/two pair
    for(int i = 0; i < 13; i++) // for each value
    {
        if(values[i] > valcount) // in case of a new highest value
        {
            valcount2 = valcount; // set highest to 2nd highest
            valcount = values[i]; // and curr to highest
        }
        else if(values[i] > valcount2) // in case of a new second highest (NOT HIGHEST)
        {
            valcount2 = values[i]; // set curr to 2nd highest
        }
    }

    if(valcount == 2)
    {
        if(valcount2 == 2) // two pair case
        {
            return 3;
        }
        return 4; // pair case
    }
    else if(valcount == 3)
    {
        if(valcount2 == 2) // full house case
        {
            return 1;
        }
        return 2; // 3 of a kind case
    }
    else if(valcount == 4) // 4 of a kind case
    {
        return 0;
    }

    // FOR CURRENT VERSION:
    // 0->4ofakind, 1->fullhouse, 2->3ofakind, 3->twopair, 4->pair

    return 5; // just gonna save this as like "other"

    // god this could be optimized so much better
    // return 0 if high card, 1->pair, 2->twopair, 3->threeofakind, etc.. to 9->royalflush
}