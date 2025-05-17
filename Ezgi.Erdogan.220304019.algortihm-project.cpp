#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include <ctime>

enum class Face { ACE, TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING };
enum class Suit { CLUBS, DIAMONDS, HEARTS, SPADES };

class Card {
public:
    Card(Face f, Suit s) : face(f), suit(s) {}
    std::string toString() const {
        return faceNames[static_cast<int>(face)] + " of " + suitNames[static_cast<int>(suit)];
    }
    Face getFace() const { return face; }
    Suit getSuit() const { return suit; }
private:
    Face face;
    Suit suit;
    static const std::vector<std::string> faceNames;
    static const std::vector<std::string> suitNames;
};

const std::vector<std::string> Card::faceNames = {
    "Ace", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten", "Jack", "Queen", "King"
};

const std::vector<std::string> Card::suitNames = {
    "Clubs", "Diamonds", "Hearts", "Spades"
};

class DeckOfCards {
public:
    DeckOfCards() {
        for (int s = 0; s < static_cast<int>(Suit::SPADES); ++s) {
            for (int f = 0; f < static_cast<int>(Face::KING); ++f) {
                deck.push_back(Card(static_cast<Face>(f), static_cast<Suit>(s)));
            }
        }
        currentCard = 0;
    }

    void shuffle() {
        std::mt19937 rng(std::time(nullptr));
        std::shuffle(deck.begin(), deck.end(), rng);
    }

    Card dealCard() {
        if (moreCards())
            return deck[currentCard++];
        else {
            std::cerr << "No more cards in the deck.\n";
            exit(EXIT_FAILURE);
        }
    }

    bool moreCards() const {
        return currentCard < deck.size();
    }

private:
    std::vector<Card> deck;
    size_t currentCard;
};

bool containsPair(const std::vector<Card>& hand) {
    for (size_t i = 0; i < hand.size(); ++i) {
        for (size_t j = i + 1; j < hand.size(); ++j) {
            if (static_cast<int>(hand[i].getFace()) == static_cast<int>(hand[j].getFace()))
                return true;
        }
    }
    return false;
}

bool containsTwoPairs(const std::vector<Card>& hand) {
    int pairCount = 0;
    for (size_t i = 0; i < hand.size(); ++i) {
        for (size_t j = i + 1; j < hand.size(); ++j) {
            if (static_cast<int>(hand[i].getFace()) == static_cast<int>(hand[j].getFace())) {
                pairCount++;
                if (pairCount == 2)
                    return true;
            }
        }
    }
    return false;
}

bool containsThreeOfAKind(const std::vector<Card>& hand) {
    for (size_t i = 0; i < hand.size() - 2; ++i) {
        if (static_cast<int>(hand[i].getFace()) == static_cast<int>(hand[i + 1].getFace()) &&
            static_cast<int>(hand[i].getFace()) == static_cast<int>(hand[i + 2].getFace()))
            return true;
    }
    return false;
}

bool containsFourOfAKind(const std::vector<Card>& hand) {
    for (size_t i = 0; i < hand.size() - 3; ++i) {
        if (static_cast<int>(hand[i].getFace()) == static_cast<int>(hand[i + 1].getFace()) &&
            static_cast<int>(hand[i].getFace()) == static_cast<int>(hand[i + 2].getFace()) &&
            static_cast<int>(hand[i].getFace()) == static_cast<int>(hand[i + 3].getFace()))
            return true;
    }
    return false;
}

bool containsFlush(const std::vector<Card>& hand) {
    for (size_t i = 0; i < hand.size() - 1; ++i) {
        if (hand[i].getSuit() != hand[i + 1].getSuit())
            return false;
    }
    return true;
}

bool containsStraight(const std::vector<Card>& hand) {
    std::vector<int> values;
    for (const auto& card : hand) {
        values.push_back(static_cast<int>(card.getFace()));
    }
    std::sort(values.begin(), values.end());
    for (size_t i = 0; i < values.size() - 1; ++i) {
        if (values[i + 1] - values[i] != 1)
            return false;
    }
    return true;
}

std::string determineHandType(const std::vector<Card>& hand) {
    if (containsFourOfAKind(hand))
        return "Four of a Kind";
    else if (containsFlush(hand))
        return "Flush";
    else if (containsStraight(hand))
        return "Straight";
    else if (containsThreeOfAKind(hand))
        return "Three of a Kind";
    else if (containsTwoPairs(hand))
        return "Two Pairs";
    else if (containsPair(hand))
        return "Pair";
    else
        return "High Card";
}

int main() {
    DeckOfCards deck;
    deck.shuffle();

    for (int i = 0; i < 10; ++i) {
        std::cout << "Deal " << i + 1 << ":\n";
        std::vector<Card> hand;
        for (int j = 0; j < 5; ++j) {
            hand.push_back(deck.dealCard());
            std::cout << hand.back().toString() << std::endl;
        }
        std::cout << "Hand Type: " << determineHandType(hand) << "\n\n";
    }

    return 0;
}
