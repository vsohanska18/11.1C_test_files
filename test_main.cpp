#include <gtest/gtest.h>
#include <cstring>
#include "main.cpp"

// Допоміжна функція для створення тимчасового файлу
bool FindInText(const char* text){
    FILE* file = tmpfile();

    fwrite(text, sizeof(char), strlen(text), file);
    rewind(file);

    bool result = Find(file);

    fclose(file);

    return result;
}

// Тест 1: підрядок "***" є в рядку
TEST(FindTest, FindsThreeStars){
    EXPECT_TRUE(FindInText("Hello *** world"));
}

// Тест 2: підрядка "***" немає
TEST(FindTest, NoThreeStars){
    EXPECT_FALSE(FindInText("Hello ** world"));
}

// Тест 3: підрядок на початку рядка
TEST(FindTest, StarsAtBeginning){
    EXPECT_TRUE(FindInText("*** Hello world"));
}

// Тест 4: підрядок у кінці рядка
TEST(FindTest, StarsAtEnd){
    EXPECT_TRUE(FindInText("Hello world ***"));
}

// Тест 5: декілька підрядків "***"
TEST(FindTest, MultipleStars){
    EXPECT_TRUE(FindInText("** *** ****"));
}

// Тест 6: порожній файл
TEST(FindTest, EmptyFile){
    EXPECT_FALSE(FindInText(""));
}

// Тест 7: рядок коротший за три символи
TEST(FindTest, ShortString){
    EXPECT_FALSE(FindInText("**"));
}