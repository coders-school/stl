#include <cstdio>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

#include "appendNewRecipe.hpp"
#include "gtest/gtest.h"

namespace {
const std::string kSeparator = "___________________________________\n";

const std::vector<std::string> kSteps{
    "Wsypać do miski 20 gramów cukru",
    "Dorzucić 1 szklankę mąki",
    "Dokładnie wymieszać",
    "Nalać 40 mililitrów rumu do kieliszka",
    "Wypić zawartość kieliszka",
    "Zawartość miski wyrzucić do kosza"};

const std::vector<Ingredient> kIngredients{
    {20, Unit::Gram, "cukru"},
    {1, Unit::Glass, "mąki"},
    {40, Unit::Milliliter, "rumu"}};

const std::string kExpected =
    "Składniki:\n"
    "20 gramów cukru\n"
    "1 szklanka mąki\n"
    "40 mililitrów rumu\n"
    "\n"
    "Kroki:\n"
    "1) Wsypać do miski 20 gramów cukru.\n"
    "2) Dorzucić 1 szklankę mąki.\n"
    "3) Dokładnie wymieszać.\n"
    "4) Nalać 40 mililitrów rumu do kieliszka.\n"
    "5) Wypić zawartość kieliszka.\n"
    "6) Zawartość miski wyrzucić do kosza.\n" +
    kSeparator;

std::string readFile(const std::string& fileName) {
    std::ifstream file(fileName);
    return {std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};
}
}  // namespace

class appendNewRecipeTests : public testing::Test {
protected:
    const std::string fileName = "recipes.txt";

    void SetUp() override { std::remove(fileName.c_str()); }
    void TearDown() override { std::remove(fileName.c_str()); }
};

TEST_F(appendNewRecipeTests, ShouldFormatEveryUnit) {
    const std::vector<std::pair<Unit, std::vector<std::string>>> forms{
        {Unit::Milligram, {"miligram", "miligramy", "miligramów"}},
        {Unit::Gram, {"gram", "gramy", "gramów"}},
        {Unit::Kilogram, {"kilogram", "kilogramy", "kilogramów"}},
        {Unit::Milliliter, {"mililitr", "mililitry", "mililitrów"}},
        {Unit::Liter, {"litr", "litry", "litrów"}},
        {Unit::Teaspoon, {"łyżeczka", "łyżeczki", "łyżeczek"}},
        {Unit::Spoon, {"łyżka", "łyżki", "łyżek"}},
        {Unit::Glass, {"szklanka", "szklanki", "szklanek"}},
        {Unit::Piece, {"sztuka", "sztuki", "sztuk"}}};

    for (const auto& [unit, names] : forms) {
        EXPECT_EQ(formatIngredient({1, unit, "mąki"}), "1 " + names[0] + " mąki");
        EXPECT_EQ(formatIngredient({3, unit, "mąki"}), "3 " + names[1] + " mąki");
        EXPECT_EQ(formatIngredient({7, unit, "mąki"}), "7 " + names[2] + " mąki");
    }
}

TEST_F(appendNewRecipeTests, ShouldFollowPolishPluralRules) {
    const std::vector<std::pair<size_t, std::string>> cases{
        {0, "0 szklanek mąki"},
        {1, "1 szklanka mąki"},
        {2, "2 szklanki mąki"},
        {4, "4 szklanki mąki"},
        {5, "5 szklanek mąki"},
        {11, "11 szklanek mąki"},
        {12, "12 szklanek mąki"},
        {14, "14 szklanek mąki"},
        {21, "21 szklanek mąki"},
        {22, "22 szklanki mąki"},
        {25, "25 szklanek mąki"},
        {101, "101 szklanek mąki"},
        {112, "112 szklanek mąki"},
        {124, "124 szklanki mąki"}};

    for (const auto& [amount, expected] : cases) {
        EXPECT_EQ(formatIngredient({amount, Unit::Glass, "mąki"}), expected);
    }
}

TEST_F(appendNewRecipeTests, ShouldFormatWholeRecipe) {
    EXPECT_EQ(formatRecipe(kSteps, kIngredients), kExpected);
}

TEST_F(appendNewRecipeTests, ShouldNumberStepsAboveNine) {
    const std::vector<std::string> steps{"a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k"};
    const std::string recipe = formatRecipe(steps, {{2, Unit::Piece, "jajek"}});

    EXPECT_NE(recipe.find("\n9) i.\n10) j.\n11) k.\n"), std::string::npos);
}

TEST_F(appendNewRecipeTests, ShouldFormatEmptyRecipe) {
    EXPECT_EQ(formatRecipe({}, {}), "Składniki:\n\nKroki:\n" + kSeparator);
}

TEST_F(appendNewRecipeTests, ShouldCreateFileAndReturnTrue) {
    EXPECT_TRUE(appendNewRecipe(fileName, kSteps, kIngredients));
    EXPECT_EQ(readFile(fileName), kExpected);
}

TEST_F(appendNewRecipeTests, ShouldAppendToExistingFile) {
    std::ofstream(fileName) << "Stary przepis\n";

    ASSERT_TRUE(appendNewRecipe(fileName, kSteps, kIngredients));
    ASSERT_TRUE(appendNewRecipe(fileName, kSteps, kIngredients));

    EXPECT_EQ(readFile(fileName), "Stary przepis\n" + kExpected + kExpected);
}

TEST_F(appendNewRecipeTests, ShouldReturnFalseWhenFileCannotBeOpened) {
    EXPECT_FALSE(appendNewRecipe("no-such-directory/recipes.txt", kSteps, kIngredients));
}
