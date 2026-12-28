#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Chinese Astrology

// TODO add stem names, including pinyin and hanzi
char* heavenly_stems[] = {
    "Wood Yang 甲 (jiǎ)",
    "Wood Yin 乙 (yǐ)",
    "Fire Yang 丙 (bǐng)",
    "Fire Yin 丁 (dīng)",
    "Earth Yang 戊 (wù)",
    "Earth Yin 己 (jǐ)",
    "Metal Yang 庚 (gēng)",
    "Metal Yin 辛 (xīn)",
    "Water Yang 壬 (rén)",
    "Water Yin 癸 (guǐ)",
};

char* earthly_branches[] = {
    "Rat 子 (zǐ)",
    "Ox 丑 (chǒu)",
    "Tiger 寅 (yín)",
    "Rabbit 卯 (mǎo)",
    "Dragon 辰 (chén)",
    "Snake 巳 (sì)",
    "Horse 午 (wǔ)",
    "Goat 未 (wèi)",
    "Monkey 申 (shēn)",
    "Rooster 酉 (yǒu)",
    "Dog 戌 (xū)",
    "Pig 亥 (hài)",
};

char* get_stem(int stem) {
    return heavenly_stems[stem - 1];
}

char* get_branch(int branch) {
    return earthly_branches[branch - 1];
}

int main(int argc, char** argv) {
    time_t current_time;
    long int seconds = time(&current_time);
    long int future = seconds + 5000000000;

    printf("Current time: %s", ctime(&current_time));
    printf("Time in seconds: %ld\n", seconds);
    printf("Time bytes: %d\n", sizeof(time_t));
    printf("Future time: %ld %s", future, ctime(&future));
    printf("\n");

    printf("Unix Epoch Time (Sexagenary Cycle)\n");
    int year_stem = 6;      // Earth (Yin)
    int year_branch = 10;   // Rooster
    int month_stem = 3;     // Fire (Yang)
    int month_branch = 11;  // Rat
    int day_stem = 8;       // Metal (Yin)
    int day_branch = 6;     // Snake
    int hour_stem = 5;      // Earth (Yang)
    int hour_branch = 11;   // Rat
    printf("Year: %s - %s\n", get_branch(year_branch), get_stem(year_stem));
    printf("Month: %s - %s\n", get_branch(month_branch), get_stem(month_stem));
    printf("Day: %s - %s\n", get_branch(day_branch), get_stem(day_stem));
    printf("Year: %s - %s\n", get_branch(hour_branch), get_stem(hour_stem));
}

