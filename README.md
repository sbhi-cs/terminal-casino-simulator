# Welcome to the Terminal Casino!!!
* But this isn't just any regular casino
* Rather than gambling, we run probability simulations **THOUSANDS** to **MILLIONS** to even **BILLIONS** of times to see how it evens out to its theoretical probability!

## So what does this program do?
* This program runs different probability/gambling/casino simulations a bunch of different times, and outputs the calculated probability every order of magnitude (10^x: this means after 1, 10, 100, 1000 etc..)
* This way you can see how the numbers sort of even out into their theoretical probabilities after more and more simulated iterations (what is known as the law of large numbers)
* Currently, this program has **four** different probability simulators:
    * **Coin Flip**
        * Theoretical Probability: 50% for each of the two sides of a coin
    * **Dice Roll**
        * Theoretical Probability: 16.(6)% for each of the six sides of a dice
    * **12 Layer/13 Bucket Plinko**
        * Theoretical Probability: 
            * 0.50X Multiplier: ~22.559% (Center Bucket)
            * 0.75X Multiplier: ~38.672%
            * 1.00X Multiplier: ~24.170%
            * 1.50X Multiplier: ~10.742%
            * 5.00X Multiplier: ~3.223%
            * 10.00X Multiplier: ~0.586%
            * 100.00X Multiplier: ~0.0488% (Edge Buckets)
        * The multipliers are just a lil fun thing I added, these really represent pairs of buckets where 0.50X is the center and each pair is going outwards from there till the edges (center is one bucket, everything else is a pair)
    * **Poker** (only with pair, two pair, three of a kind, full house, and four of a kind so far)
        * Theoretical Probability: 
            * Four of a Kind: 0.024%
            * Full House: 0.144%
            * Three of a Kind: 2.11%
            * Two Pair: 4.75%
            * Pair: 42.26%
            * Whatever's left: 100-everything else% (I'm too lazy for the math)
        * This is just an MVP, a more finished and optimized poker simulation will come soon!!

## How to run this program?
* First, download the file for your OS at the release link: <https://github.com/sbhi-cs/terminal-casino-simulator/releases/tag/V0.9>
    * Remember to **save the file in a folder you will remember**
* Then, open your computers terminal window and navigate to the folder you saved the file in
    * Use "cd" plus the path to that folder (this works on powershell and bash, not sure about mac tho)
    * For example: "cd downloads/casinosim" (if you saved it in folder "casinosim")
    * If you still don't understand, google it, that'll explain much better than I ever can
* Finally, run the program **WITH CLI ARGUMENTS** using ./filename -arg1 -arg2 (which works on bash and powershell)
    * ex: "./casinosimulator-linux"
### This Program Takes EXACTLY TWO Command Line Arguments
* The first is for which simulation to run:
    * "-c" is for the coin simulation
    * "-d" is for the dice simulation
    * "-pl" is for the plinko simulation
    * "-po" is for the poker simulation
* The second is for how many iterations to run it:
    * "-1" - 1 iteration
    * "-10" - 10 iterations
    * "-100" - 100 iterations
    * "-1K" - 1 000 iterations
    * "-10K" - 10 000 iterations
    * "-100K" - 100 000 iterations
    * "-1M" - 1 000 000 iterations
    * "-10M" - 10 000 000 iterations
        * Past this point is where things start to slow down on an average CPU
    * "-100M" - 100 000 000 iterations
    * "-1B" - 1 000 000 000 iterations
    * "-10B" - 10 000 000 000 iterations
    * "-100B" - 100 000 000 000 iterations
    * "-1T" - 1 000 000 000 000 iterations **MAX**
* YOU MUST RUN IT WITH TWO COMMAND LINE ARGUMENTS!!
* They are also case-sensitive, so the first must be all lowercase, and the second must be all uppercase (when not a number)
* For example: "./casinosimulator-linux -d -1B" tells the program to run the dice simulator (-d) a billion times (-1B)

## Optimization Notes:
* This program is pretty optimized (other than poker)
* I ran some tests, and on an **Intel Core i7-10870H CPU @ 2.2GHz**, this program ran:
    * Coin flip - ~21.5 seconds over 10 Billion Iterations
    * Dice Roll - ~43 seconds over 10 Billion Iterations
    * Plinko (array mode) - ~20.5sec over 1 Billion Iterations
    * Plinko (bit packing mode) - ~27sec over 1 Billion Iterations
        * I left in both modes in case you wanted to test
        * When doing plinko and when prompted, enter 'A' for array mode and 'B' for bit mode (not case sensitive)
    * Poker - ~68.12sec over 1 Billion Iterations
        * Keep in mind that the current state of poker is just a MVP, not the final product

## Why'd I make this?
* I heard that if you flip a coin enough, it'll even out to roughly 50/50, even though if you only flip it 5-10 times it'll be quite off
* This is known as the "Law of Large Numbers" and I wanted to test if that was true with coin flips, dice rolls, and later on plinko and poker!
* I think it's a cool experiment, and I hope you like it :D

* Images

* Output of a Hundred Billion Iterations of the Coin Flip Simulation
<img width="1470" height="321" alt="image_4ff35f57a536132f" src="https://github.com/user-attachments/assets/4e913904-8241-43d5-b368-fc7c4f4aaf7a" />


# Hope you enjoy in the Terminal Casino!
