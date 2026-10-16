#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string>
#include <unordered_map>
#include <vector>

enum class Face {
    TWO = 2,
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
    KING,
    ACE
};

enum class Suit {
    CLUBS,
    DIAMONDS,
    HEARTS,
    SPADES
};

class Card {
public:
    Card(Face face, Suit suit) : face_(face), suit_(suit) {}

    Face getFace() const {
        return face_;
    }

    Suit getSuit() const {
        return suit_;
    }

    int getFaceValue() const {
        return static_cast<int>(face_);
    }

    std::string toString() const {
        return faceToString(face_) + " of " + suitToString(suit_);
    }

private:
    Face face_;
    Suit suit_;

    static std::string faceToString(Face face) {
        switch (face) {
            case Face::TWO:
                return "Two";
            case Face::THREE:
                return "Three";
            case Face::FOUR:
                return "Four";
            case Face::FIVE:
                return "Five";
            case Face::SIX:
                return "Six";
            case Face::SEVEN:
                return "Seven";
            case Face::EIGHT:
                return "Eight";
            case Face::NINE:
                return "Nine";
            case Face::TEN:
                return "Ten";
            case Face::JACK:
                return "Jack";
            case Face::QUEEN:
                return "Queen";
            case Face::KING:
                return "King";
            case Face::ACE:
                return "Ace";
        }

        return "Unknown";
    }

    static std::string suitToString(Suit suit) {
        switch (suit) {
            case Suit::CLUBS:
                return "Clubs";
            case Suit::DIAMONDS:
                return "Diamonds";
            case Suit::HEARTS:
                return "Hearts";
            case Suit::SPADES:
                return "Spades";
        }

        return "Unknown";
    }
};

class DeckOfCards {
public:
    DeckOfCards() : currentCard_(0) {
        createDeck();
    }

    void shuffle() {
        std::random_device randomDevice;
        std::mt19937 randomGenerator(randomDevice());

        std::shuffle(deck_.begin(), deck_.end(), randomGenerator);
        currentCard_ = 0;
    }

    Card dealCard() {
        if (!moreCards()) {
            std::cerr << "No more cards are available in the deck.\n";
            std::exit(EXIT_FAILURE);
        }

        return deck_[currentCard_++];
    }

    bool moreCards() const {
        return currentCard_ < deck_.size();
    }

    std::size_t remainingCards() const {
        return deck_.size() - currentCard_;
    }

private:
    std::vector<Card> deck_;
    std::size_t currentCard_;

    void createDeck() {
        const std::array<Suit, 4> suits = {
            Suit::CLUBS,
            Suit::DIAMONDS,
            Suit::HEARTS,
            Suit::SPADES
        };

        const std::array<Face, 13> faces = {
            Face::TWO,
            Face::THREE,
            Face::FOUR,
            Face::FIVE,
            Face::SIX,
            Face::SEVEN,
            Face::EIGHT,
            Face::NINE,
            Face::TEN,
            Face::JACK,
            Face::QUEEN,
            Face::KING,
            Face::ACE
        };

        for (Suit suit : suits) {
            for (Face face : faces) {
                deck_.emplace_back(face, suit);
            }
        }
    }
};

std::unordered_map<int, int> createFaceFrequencyMap(
    const std::vector<Card>& hand
) {
    std::unordered_map<int, int> frequencies;

    for (const Card& card : hand) {
        frequencies[card.getFaceValue()]++;
    }

    return frequencies;
}

bool containsPair(const std::vector<Card>& hand) {
    const auto frequencies = createFaceFrequencyMap(hand);

    for (const auto& entry : frequencies) {
        if (entry.second == 2) {
            return true;
        }
    }

    return false;
}

bool containsTwoPairs(const std::vector<Card>& hand) {
    const auto frequencies = createFaceFrequencyMap(hand);
    int pairCount = 0;

    for (const auto& entry : frequencies) {
        if (entry.second == 2) {
            pairCount++;
        }
    }

    return pairCount == 2;
}

bool containsThreeOfAKind(const std::vector<Card>& hand) {
    const auto frequencies = createFaceFrequencyMap(hand);

    for (const auto& entry : frequencies) {
        if (entry.second == 3) {
            return true;
        }
    }

    return false;
}

bool containsFourOfAKind(const std::vector<Card>& hand) {
    const auto frequencies = createFaceFrequencyMap(hand);

    for (const auto& entry : frequencies) {
        if (entry.second == 4) {
            return true;
        }
    }

    return false;
}

bool containsFullHouse(const std::vector<Card>& hand) {
    const auto frequencies = createFaceFrequencyMap(hand);

    bool hasThreeOfAKind = false;
    bool hasPair = false;

    for (const auto& entry : frequencies) {
        if (entry.second == 3) {
            hasThreeOfAKind = true;
        } else if (entry.second == 2) {
            hasPair = true;
        }
    }

    return hasThreeOfAKind && hasPair;
}

bool containsFlush(const std::vector<Card>& hand) {
    if (hand.empty()) {
        return false;
    }

    const Suit firstSuit = hand.front().getSuit();

    for (const Card& card : hand) {
        if (card.getSuit() != firstSuit) {
            return false;
        }
    }

    return true;
}

bool containsStraight(const std::vector<Card>& hand) {
    if (hand.size() != 5) {
        return false;
    }

    std::vector<int> values;

    for (const Card& card : hand) {
        values.push_back(card.getFaceValue());
    }

    std::sort(values.begin(), values.end());
    values.erase(std::unique(values.begin(), values.end()), values.end());

    if (values.size() != 5) {
        return false;
    }

    bool regularStraight = true;

    for (std::size_t i = 0; i < values.size() - 1; ++i) {
        if (values[i + 1] - values[i] != 1) {
            regularStraight = false;
            break;
        }
    }

    if (regularStraight) {
        return true;
    }

    const std::vector<int> aceLowStraight = {2, 3, 4, 5, 14};

    return values == aceLowStraight;
}

bool containsStraightFlush(const std::vector<Card>& hand) {
    return containsStraight(hand) && containsFlush(hand);
}

bool containsRoyalFlush(const std::vector<Card>& hand) {
    if (!containsFlush(hand)) {
        return false;
    }

    std::vector<int> values;

    for (const Card& card : hand) {
        values.push_back(card.getFaceValue());
    }

    std::sort(values.begin(), values.end());

    const std::vector<int> royalFlushValues = {10, 11, 12, 13, 14};

    return values == royalFlushValues;
}

std::string determineHandType(const std::vector<Card>& hand) {
    if (containsRoyalFlush(hand)) {
        return "Royal Flush";
    }

    if (containsStraightFlush(hand)) {
        return "Straight Flush";
    }

    if (containsFourOfAKind(hand)) {
        return "Four of a Kind";
    }

    if (containsFullHouse(hand)) {
        return "Full House";
    }

    if (containsFlush(hand)) {
        return "Flush";
    }

    if (containsStraight(hand)) {
        return "Straight";
    }

    if (containsThreeOfAKind(hand)) {
        return "Three of a Kind";
    }

    if (containsTwoPairs(hand)) {
        return "Two Pairs";
    }

    if (containsPair(hand)) {
        return "Pair";
    }

    return "High Card";
}

void printHand(const std::vector<Card>& hand) {
    for (const Card& card : hand) {
        std::cout << card.toString() << '\n';
    }
}

int main() {
    DeckOfCards deck;
    deck.shuffle();

    constexpr int cardsPerHand = 5;
    constexpr int numberOfHands = 10;

    for (int handNumber = 1; handNumber <= numberOfHands; ++handNumber) {
        if (deck.remainingCards() < cardsPerHand) {
            std::cout << "Not enough cards remain to deal another hand.\n";
            break;
        }

        std::vector<Card> hand;
        hand.reserve(cardsPerHand);

        for (int i = 0; i < cardsPerHand; ++i) {
            hand.push_back(deck.dealCard());
        }

        std::cout << "Deal " << handNumber << ":\n";
        printHand(hand);
        std::cout << "Hand Type: " << determineHandType(hand) << "\n\n";
    }

    return 0;
}
