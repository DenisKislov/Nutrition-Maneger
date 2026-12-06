#pragma once
#include"Recipe.h"
#include<list>
#include"NutritionItem.h"

/// @file
/// @brief plan nutrition.

/// @brief recipe on day.
class MealPlan : public NutritionItem
{
private:
    std::list<Recipe> recipes;
    double protein = 0.0;
    double fat = 0.0;
    double carbs = 0.0;
    void recalculate_pfc();

public:
    /// @return calories.
    int get_cal();
    /// @return protein, g.
    double get_all_protein() const override;
    /// @return fat, g.
    double get_all_fat() const override;
    /// @return carbs, g.
    double get_all_carbs() const override;
    /// @brief add copy recipe.
    /// @param recipe recipe.
    void add_recipe(const Recipe& recipe);
    /// @brief delete recipe.
    /// @param pos number from 1.
    /// @throws std::invalid_argument invalid number.
    void delete_from_recipes(int pos);
    /// @return list of recipes.
    const std::list<Recipe>& get_recipes() const;
};
