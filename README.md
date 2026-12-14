# Terminal Blackjack in C

A small terminal Blackjack game. The player chooses Hit or Stand against the dealer. Aces count as 1 or 11, the dealer draws until 17, and you can play multiple rounds. There is no betting.

## Build and run

Open this folder in VS Code. In Terminal > New Terminal, run:

~~~powershell
gcc -std=c11 -Wall -Wextra -pedantic blackjack.c -o blackjack.exe
.\blackjack.exe
~~~

## C concepts used

- Variables and types: integers, characters, arrays, and the Card struct.
- Arrays: a 52-card deck and the player's and dealer's hands.
- Loops: create and shuffle cards, calculate hand values, and repeat turns.
- Functions: makeDeck, shuffleDeck, handValue, showHand, getChoice, and playRound.
- If / else: validate choices, handle aces, and decide the round's winner.
- Operations: add card values and compare player and dealer totals.

