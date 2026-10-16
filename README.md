# Poker Hand Evaluator

A C++ console application that creates a deck of playing cards, shuffles the deck, deals five-card poker hands, and evaluates the type of each hand.

The project demonstrates object-oriented programming, enumerations, vectors, sorting, randomization, and basic poker-hand evaluation algorithms.

## Features

- Creates a standard deck of playing cards
- Represents card faces and suits using enums
- Shuffles the deck randomly
- Deals five-card poker hands
- Displays every card in each hand
- Evaluates the poker hand category
- Repeats the dealing process for multiple hands
- Uses object-oriented class design

## Supported Hand Types

The program can identify the following poker hands:

- Royal Flush
- Straight Flush
- Four of a Kind
- Full House
- Flush
- Straight
- Three of a Kind
- Two Pairs
- Pair
- High Card

## Project Structure

The project is organized around two main classes.

### Card

Represents a single playing card.

Each card contains:

- A face value
- A suit
- A text representation

Example card output:

```text
Ace of Spades
Ten of Hearts
King of Clubs
```

### DeckOfCards

Represents the deck and manages card operations.

Its responsibilities include:

- Creating the cards
- Storing cards in a vector
- Shuffling the deck
- Dealing cards
- Checking whether more cards are available

## Card Representation

Card faces are represented using the `Face` enumeration:

```cpp
enum class Face {
    ACE,
    TWO,
    THREE,
    FOUR,
    FIVE,
    SIX,
    SEVEN,
    EIGHT,
    NINE,
    TEN,
    JACK,
    QUEEN,
    KING
};
```

Card suits are represented using the `Suit` enumeration:

```cpp
enum class Suit {
    CLUBS,
    DIAMONDS,
    HEARTS,
    SPADES
};
```

## Hand Evaluation Functions

The program uses separate functions to check each hand category:

```cpp
containsPair()
containsTwoPairs()
containsThreeOfAKind()
containsFourOfAKind()
containsFlush()
containsStraight()
determineHandType()
```

The `determineHandType()` function evaluates the hand and returns the highest supported category.

## Evaluation Order

Hands are checked in the following order:

```text
Four of a Kind
Flush
Straight
Three of a Kind
Two Pairs
Pair
High Card
```

## Example Usage

The program creates and shuffles a deck:

```cpp
DeckOfCards deck;
deck.shuffle();
```

It then deals five cards:

```cpp
std::vector<Card> hand;

for (int i = 0; i < 5; ++i) {
    hand.push_back(deck.dealCard());
}
```

Finally, it evaluates the hand:

```cpp
std::cout << determineHandType(hand);
```

## Example Output

```text
Deal 1:
Seven of Hearts
Seven of Clubs
King of Diamonds
Two of Spades
Ace of Hearts
Hand Type: Pair
```

Because the deck is shuffled randomly, the output changes each time the application runs.

## Project File

```text
poker-hand-evaluator/
├── poker_hand_evaluator.cpp
└── README.md
```

## Build Instructions

Compile the project using a C++ compiler:

```bash
g++ -std=c++11 poker_hand_evaluator.cpp -o poker_evaluator
```

Run the application:

```bash
./poker_evaluator
```

On Windows:

```bash
poker_evaluator.exe
```

## Requirements

- A compiler supporting C++11 or later
- No external libraries are required

## Technologies and Concepts

- C++
- Object-Oriented Programming
- Classes and objects
- Enumerations
- Vectors
- Nested loops
- Sorting algorithms
- Random number generation
- Poker-hand evaluation
- Console input and output

## Current Limitations

- Full House is not evaluated
- Straight Flush is not evaluated
- Royal Flush is not evaluated
- The Ace-low straight is not handled
- Hands are not sorted before checking consecutive duplicate cards
- Poker hands are evaluated only by category, without comparing their strength
- The program does not allow manual card input
- The program deals multiple hands from the same deck

## Possible Improvements

- Add Full House detection
- Add Straight Flush and Royal Flush detection
- Support Ace-low straights
- Sort hands before checking repeated card values
- Add complete poker-hand rankings
- Compare two poker hands
- Add tie-breaking rules
- Allow users to enter cards manually
- Add automated unit tests
- Improve the deck-generation logic
- Separate classes and functions into header and source files

## Author

Developed by **Ezgi Erdoğan**

GitHub: [ezgerdog](https://github.com/ezgerdog)
