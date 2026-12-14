#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

enum
{
    DECK_SIZE = 52,
    INPUT_SIZE = 64
};

typedef struct
{
    int rank;
    int suit;
} Card;

typedef enum
{
    ROUND_PLAYER_WIN,
    ROUND_DEALER_WIN,
    ROUND_PUSH,
    ROUND_QUIT
} RoundResult;

static const char *RANK_NAMES[] = {
    "", "Ace", "2", "3", "4", "5", "6", "7",
    "8", "9", "10", "Jack", "Queen", "King"
};

static const char *SUIT_NAMES[] = {
    "Hearts", "Diamonds", "Clubs", "Spades"
};

static void initializeDeck(Card deck[]);
static void shuffleDeck(Card deck[]);
static Card drawCard(Card deck[], int *nextCardIndex);
static int calculateHandValue(const Card hand[], int cardCount);
static void displayCard(Card card);
static void displayHand(const char *owner, const Card hand[], int cardCount, bool hideSecondCard);
static bool readLine(char buffer[], size_t bufferSize);
static char getPlayerChoice(void);
static bool askToPlayAgain(void);
static RoundResult playRound(void);

static void initializeDeck(Card deck[])
{
    int cardIndex = 0;

    for (int suit = 0; suit < 4; suit++)
    {
        for (int rank = 1; rank <= 13; rank++)
        {
            deck[cardIndex].rank = rank;
            deck[cardIndex].suit = suit;
            cardIndex++;
        }
    }
}

static void shuffleDeck(Card deck[])
{
    for (int i = DECK_SIZE - 1; i > 0; i--)
    {
        int otherIndex = rand() % (i + 1);
        Card temporaryCard = deck[i];
        deck[i] = deck[otherIndex];
        deck[otherIndex] = temporaryCard;
    }
}

static Card drawCard(Card deck[], int *nextCardIndex)
{
    Card drawnCard = deck[*nextCardIndex];
    (*nextCardIndex)++;
    return drawnCard;
}

static int calculateHandValue(const Card hand[], int cardCount)
{
    int total = 0;
    int aceCount = 0;

    for (int i = 0; i < cardCount; i++)
    {
        if (hand[i].rank == 1)
        {
            total += 11;
            aceCount++;
        }
        else if (hand[i].rank >= 10)
        {
            total += 10;
        }
        else
        {
            total += hand[i].rank;
        }
    }

    while (total > 21 && aceCount > 0)
    {
        total -= 10;
        aceCount--;
    }

    return total;
}

static void displayCard(Card card)
{
    printf("%s of %s", RANK_NAMES[card.rank], SUIT_NAMES[card.suit]);
}

static void displayHand(const char *owner, const Card hand[], int cardCount, bool hideSecondCard)
{
    printf("\n%s' hand:\n", owner);

    for (int i = 0; i < cardCount; i++)
    {
        if (hideSecondCard && i == 1)
        {
            puts("  [Hidden card]");
        }
        else
        {
            printf("  ");
            displayCard(hand[i]);
            putchar('\n');
        }
    }

    if (hideSecondCard)
    {
        printf("  Visible total: %d\n", calculateHandValue(hand, 1));
    }
    else
    {
        printf("  Total: %d\n", calculateHandValue(hand, cardCount));
    }
}

static bool readLine(char buffer[], size_t bufferSize)
{
    if (fgets(buffer, (int)bufferSize, stdin) == NULL)
    {
        return false;
    }

    size_t length = strlen(buffer);

    if (length > 0 && buffer[length - 1] == '\n')
    {
        buffer[length - 1] = '\0';
    }
    else
    {
        int character;

        while ((character = getchar()) != '\n' && character != EOF)
        {
        }
    }

    return true;
}

static char getPlayerChoice(void)
{
    char input[INPUT_SIZE];

    while (true)
    {
        printf("\nChoose: [H]it, [S]tand, or [Q]uit: ");

        if (!readLine(input, sizeof(input)))
        {
            return 'q';
        }

        if (input[0] != '\0' && input[1] == '\0')
        {
            char choice = (char)tolower((unsigned char)input[0]);

            if (choice == 'h' || choice == 's' || choice == 'q')
            {
                return choice;
            }
        }

        puts("Please enter H, S, or Q.");
    }
}

static bool askToPlayAgain(void)
{
    char input[INPUT_SIZE];

    while (true)
    {
        printf("\nPlay another round? [Y/N]: ");

        if (!readLine(input, sizeof(input)))
        {
            return false;
        }

        if (input[0] != '\0' && input[1] == '\0')
        {
            char answer = (char)tolower((unsigned char)input[0]);

            if (answer == 'y')
            {
                return true;
            }
            else if (answer == 'n')
            {
                return false;
            }
        }

        puts("Please enter Y or N.");
    }
}

static RoundResult playRound(void)
{
    Card deck[DECK_SIZE];
    Card playerHand[DECK_SIZE];
    Card dealerHand[DECK_SIZE];
    int nextCardIndex = 0;
    int playerCardCount = 0;
    int dealerCardCount = 0;

    initializeDeck(deck);
    shuffleDeck(deck);

    playerHand[playerCardCount++] = drawCard(deck, &nextCardIndex);
    dealerHand[dealerCardCount++] = drawCard(deck, &nextCardIndex);
    playerHand[playerCardCount++] = drawCard(deck, &nextCardIndex);
    dealerHand[dealerCardCount++] = drawCard(deck, &nextCardIndex);

    puts("\n==============================");
    puts("          NEW ROUND");
    puts("==============================");

    displayHand("Dealer", dealerHand, dealerCardCount, true);
    displayHand("Player", playerHand, playerCardCount, false);

    bool playerHasBlackjack =
        playerCardCount == 2 && calculateHandValue(playerHand, playerCardCount) == 21;
    bool dealerHasBlackjack =
        dealerCardCount == 2 && calculateHandValue(dealerHand, dealerCardCount) == 21;

    if (playerHasBlackjack || dealerHasBlackjack)
    {
        displayHand("Dealer", dealerHand, dealerCardCount, false);

        if (playerHasBlackjack && dealerHasBlackjack)
        {
            puts("\nBoth have Blackjack. This round is a push.");
            return ROUND_PUSH;
        }
        else if (playerHasBlackjack)
        {
            puts("\nBlackjack! You win.");
            return ROUND_PLAYER_WIN;
        }
        else
        {
            puts("\nThe dealer has Blackjack.");
            return ROUND_DEALER_WIN;
        }
    }

    int playerTotal = calculateHandValue(playerHand, playerCardCount);

    while (playerTotal < 21)
    {
        char choice = getPlayerChoice();

        if (choice == 'q')
        {
            return ROUND_QUIT;
        }
        else if (choice == 's')
        {
            break;
        }
        else
        {
            playerHand[playerCardCount++] = drawCard(deck, &nextCardIndex);
            playerTotal = calculateHandValue(playerHand, playerCardCount);
            displayHand("Dealer", dealerHand, dealerCardCount, true);
            displayHand("Player", playerHand, playerCardCount, false);

            if (playerTotal > 21)
            {
                puts("\nYou went over 21 and busted.");
                return ROUND_DEALER_WIN;
            }
        }
    }

    puts("\nThe dealer reveals the hidden card.");
    displayHand("Dealer", dealerHand, dealerCardCount, false);

    while (calculateHandValue(dealerHand, dealerCardCount) < 17)
    {
        puts("\nThe dealer draws a card.");
        dealerHand[dealerCardCount++] = drawCard(deck, &nextCardIndex);
        displayHand("Dealer", dealerHand, dealerCardCount, false);
    }

    int dealerTotal = calculateHandValue(dealerHand, dealerCardCount);
    playerTotal = calculateHandValue(playerHand, playerCardCount);

    if (dealerTotal > 21)
    {
        puts("\nThe dealer busted. You win.");
        return ROUND_PLAYER_WIN;
    }
    else if (playerTotal > dealerTotal)
    {
        puts("\nYour hand is closer to 21. You win.");
        return ROUND_PLAYER_WIN;
    }
    else if (playerTotal < dealerTotal)
    {
        puts("\nThe dealer's hand is closer to 21. The dealer wins.");
        return ROUND_DEALER_WIN;
    }
    else
    {
        puts("\nYou and the dealer tied. This round is a push.");
        return ROUND_PUSH;
    }
}

int main(void)
{
    int wins = 0;
    int losses = 0;
    int pushes = 0;
    bool keepPlaying = true;

    srand((unsigned int)time(NULL));

    puts("Welcome to Terminal Blackjack.");
    puts("The dealer stands on 17. There is no betting.");

    while (keepPlaying)
    {
        RoundResult result = playRound();

        if (result == ROUND_QUIT)
        {
            keepPlaying = false;
        }
        else if (result == ROUND_PLAYER_WIN)
        {
            wins++;
            printf("\nRecord: %d win(s), %d loss(es), %d push(es).\n", wins, losses, pushes);
            keepPlaying = askToPlayAgain();
        }
        else if (result == ROUND_DEALER_WIN)
        {
            losses++;
            printf("\nRecord: %d win(s), %d loss(es), %d push(es).\n", wins, losses, pushes);
            keepPlaying = askToPlayAgain();
        }
        else
        {
            pushes++;
            printf("\nRecord: %d win(s), %d loss(es), %d push(es).\n", wins, losses, pushes);
            keepPlaying = askToPlayAgain();
        }
    }

    puts("\nThanks for playing.");
    printf("Final record: %d win(s), %d loss(es), %d push(es).\n", wins, losses, pushes);

    return EXIT_SUCCESS;
}

