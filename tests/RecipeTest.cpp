#include "Recipe.h"
#include <gtest/gtest.h>
#include <stdexcept>

TEST(RecipeTest, CalculatesInitialTotals)
{
    const Recipe recipe("Завтрак", "Смешать",
                        {Food("Овсянка", 150, 10.0, 4.0, 8.0),
                         Food("Добавка", 50, 20.0, 0.0, 4.0)});

    EXPECT_EQ(recipe.get_name(), "Завтрак");
    EXPECT_EQ(recipe.get_plan(), "Смешать");
    EXPECT_EQ(recipe.get_compound().size(), 2u);
    EXPECT_DOUBLE_EQ(recipe.get_all_protein(), 25.0);
    EXPECT_DOUBLE_EQ(recipe.get_all_fat(), 6.0);
    EXPECT_DOUBLE_EQ(recipe.get_all_carbs(), 14.0);
    EXPECT_EQ(recipe.get_cal(), 210);
}

TEST(RecipeTest, EmptyRecipeHasZeroTotals)
{
    const Recipe recipe("Завтрак", "Смешать", {});

    EXPECT_TRUE(recipe.get_compound().empty());
    EXPECT_DOUBLE_EQ(recipe.get_all_protein(), 0.0);
    EXPECT_DOUBLE_EQ(recipe.get_all_fat(), 0.0);
    EXPECT_DOUBLE_EQ(recipe.get_all_carbs(), 0.0);
    EXPECT_EQ(recipe.get_cal(), 0);
}

TEST(RecipeTest, UpdatesCaloriesAndPfcAfterAddingAndRemovingFood)
{
    Recipe recipe("Завтрак", "Смешать", {Food("Овсянка", 150, 10.0, 4.0, 8.0)});
    recipe.add_to_compound(Food("Добавка", 50, 20.0, 0.0, 4.0));
    EXPECT_DOUBLE_EQ(recipe.get_all_protein(), 25.0);
    EXPECT_EQ(recipe.get_cal(), 210);

    recipe.delete_from_compound(1);
    ASSERT_EQ(recipe.get_compound().size(), 1u);
    EXPECT_EQ(recipe.get_compound().front().get_name(), "Добавка");
    EXPECT_DOUBLE_EQ(recipe.get_all_protein(), 10.0);
    EXPECT_DOUBLE_EQ(recipe.get_all_fat(), 0.0);
    EXPECT_DOUBLE_EQ(recipe.get_all_carbs(), 2.0);
    EXPECT_EQ(recipe.get_cal(), 48);
}

TEST(RecipeTest, RejectsPositionsOutsideIngredientList)
{
    Recipe recipe("Завтрак", "Смешать", {Food("Овсянка", 100, 10.0, 4.0, 8.0)});
    EXPECT_THROW(recipe.delete_from_compound(0), std::invalid_argument);
    EXPECT_THROW(recipe.delete_from_compound(2), std::invalid_argument);
    EXPECT_EQ(recipe.get_compound().size(), 1u);
    EXPECT_EQ(recipe.get_cal(), 108);
}

TEST(RecipeTest, RemovesIngredientAtRequestedPosition)
{
    Recipe recipe("Каша", "Сварить",
                  {Food("Овсянка", 100, 10.0, 4.0, 8.0),
                   Food("Добавка", 100, 20.0, 0.0, 0.0)});

    recipe.delete_from_compound(2);

    ASSERT_EQ(recipe.get_compound().size(), 1u);
    EXPECT_EQ(recipe.get_compound().front().get_name(), "Овсянка");
    EXPECT_DOUBLE_EQ(recipe.get_all_protein(), 10.0);
    EXPECT_EQ(recipe.get_cal(), 108);
}

TEST(RecipeTest, ResetsTotalsAfterRemovingLastIngredient)
{
    Recipe recipe("Каша", "Сварить", {Food("Овсянка", 100, 10.0, 4.0, 8.0)});
    recipe.delete_from_compound(1);

    EXPECT_TRUE(recipe.get_compound().empty());
    EXPECT_DOUBLE_EQ(recipe.get_all_protein(), 0.0);
    EXPECT_DOUBLE_EQ(recipe.get_all_fat(), 0.0);
    EXPECT_DOUBLE_EQ(recipe.get_all_carbs(), 0.0);
    EXPECT_EQ(recipe.get_cal(), 0);
    EXPECT_THROW(recipe.delete_from_compound(1), std::invalid_argument);
}

TEST(RecipeTest, UpdatesNameAndInstructions)
{
    Recipe recipe("Завтрак", "Смешать", {});
    recipe.set_name("Каша");
    recipe.set_plan("Сварить");
    EXPECT_EQ(recipe.get_name(), "Каша");
    EXPECT_EQ(recipe.get_plan(), "Сварить");
}

TEST(RecipeTest, RejectsEmptyNameAndInstructions)
{
    EXPECT_THROW(Recipe("", "Смешать", {}), std::invalid_argument);
    EXPECT_THROW(Recipe("Каша", "", {}), std::invalid_argument);

    Recipe recipe("Каша", "Сварить", {});
    EXPECT_THROW(recipe.set_name(""), std::invalid_argument);
    EXPECT_THROW(recipe.set_plan(""), std::invalid_argument);
    EXPECT_EQ(recipe.get_name(), "Каша");
    EXPECT_EQ(recipe.get_plan(), "Сварить");
}
