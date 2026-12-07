#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef char byte;

#define MAJOR_COUNT 22
#define SUIT_COUNT 4
#define RANK_COUNT 14

// 78 for tarot
const byte DECK_COUNT = MAJOR_COUNT + SUIT_COUNT * RANK_COUNT;

const char MAJOR_TEXT[MAJOR_COUNT][20] = {
    "The Fool",
    "The Magician", "The High Priestess",
    "The Empress", "The Emperor", "The Hierophant",
    "The Lovers", "The Chariot",
    "Strength", "The Hermit", "Wheel of Fortune", 
    "Justice","The Hanged Man", "Death",
    "Temperance", "The Devil", "The Tower",
    "The Star", "The Moon", "The Sun",
    "Judgement", "The World"
};

const char RANK_TEXT[RANK_COUNT][10] = {
    "Ace", "Two", "Three", "Four", "Five", 
    "Six", "Seven", "Eight", "Nine", "Ten",
    "Page", "Knight", "Queen", "King"
};

// Currently unused but helpful to keep in mind
const byte SUITS[] = {
    22, // CUPS
    36, // PENTACLES
    50, // WANDS
    64  // SWORDS
};

const char SUIT_TEXT[SUIT_COUNT][10] = {
    "Cups",
    "Pentacles",
    "Wands",
    "Swords"
};

byte draw_tarot() {
    return rand() % DECK_COUNT;
}

byte draw_tarot_no_duplicates(byte* removed_cards, byte len) {
    int done = 0;
    byte card;
    do {
        done = 1;
        card = rand() % DECK_COUNT;
        for (int i = 0; i < len; i++) {
            if (removed_cards[i] == card) {
                done = 0;
                break;
            }
        }
    } while (!done);
    return card;
}

void get_tarot_description(byte card, char* description) {
    if (card < MAJOR_COUNT) {
        strcpy(description, MAJOR_TEXT[card]);
    } else {
        byte suit = (card - MAJOR_COUNT) / RANK_COUNT;
        const char* suit_text = SUIT_TEXT[suit];
        byte rank = (card - MAJOR_COUNT) % RANK_COUNT;
        sprintf(description, "%s of %s", RANK_TEXT[rank], suit_text);
    }
}

void get_roman_numeral(byte num, char* text) {
    int c = 0;
    if (num / 50) {
        text[c++] = 'L';
        num -= 50;
    } else if (num / 40) {
        text[c++] = 'X';
        text[c++] = 'L';
        num -= 40;
    }
    if (num / 10) {
        while (num >= 10) {
            text[c++] = 'X';
            num -= 10;
        }
    }
    if (num == 9) {
        text[c++] = 'I';
        text[c++] = 'X';
        num -= 9;
    }
    if (num / 5) {
        text[c++] = 'V';
        num -= 5;
    } else if (num == 4) {
        text[c++] = 'I';
        text[c++] = 'V';
        num -= 4;
    }
    while (num > 0) {
        text[c++] = 'I';
        num--;
    }
    if (num == 0 && c == 0) {
        text[c++] = '0';
    }
    text[c] = 0;
}

void print_roman_numerals() {
    char text[10];
    for (int i = 0; i < DECK_COUNT; i++) {
        for (int c = 0; c < 10; c++) {
            text[c] = 0;
        }
        get_roman_numeral(i, text);
        printf("%s ", text);
        if (i % 10 == 0) {
            printf("\n");
        }
    }
    printf("\n");
}

void print_card(byte card) {
    char numerals[10];
    get_roman_numeral(card, numerals);
    char str[100];
    get_tarot_description(card, str);

    printf("%s - %s\n", numerals, str);
}

void print_all_cards() {
    for (int i = 0; i < DECK_COUNT; i++) {
        print_card(i);
    }
}

int main(int argc, char** argv) {
    srand(time(NULL));

    if (argc > 1) {
        if (strcmp(argv[1], "--roman-numerals") == 0) {
            print_roman_numerals();
            return 0;
        } else if (strcmp(argv[1], "--print-all") == 0) {
            print_all_cards();
            return 0;
        } else if (strcmp(argv[1], "-spread") == 0) {
            int n = 3;
            if (argc > 2) {
                n = atoi(argv[2]);
            }
            byte prev_cards[n];
            for (byte i = 1; i <= n; i++) {
                printf("Card %d:\n", i);
                byte card = draw_tarot_no_duplicates(prev_cards, i - 1);
                print_card(card);
                prev_cards[i - 1] = card;
            }
        }else {
            fprintf(stderr, "Unknown argument %s\n", argv[1]);
        }
    } else {
        byte card = draw_tarot();
        print_card(card);
    }
}

