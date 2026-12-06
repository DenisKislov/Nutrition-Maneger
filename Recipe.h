#pragma once
#include<list>
#include<string>
#include"Food.h"
#include"NutritionItem.h"

/// @file
/// @brief Рецепт.

/// @brief Ингредиенты рецепта.
class Recipe : public NutritionItem
{
    std::string name;
    std::string plan;
    std::list<Food> compound;
    double protein = 0.0;
    double fat = 0.0;
    double carbs = 0.0;
    void set_PFC();

    public:
    /// @brief change name.
    /// @param n new name.
    /// @throws std::invalid argument no name.
    void set_name(std::string n);
    /// @brief change recipe plan.
    /// @param p new recipe plan.
    /// @throws std::invalid_argument no recipe plan.
    void set_plan(std::string p);
    /// @brief add_food.
    /// @param new_food food.
    void add_to_compound(Food new_food);
    /// @brief delete food.
    /// @param pos position .
    /// @throws std::invalid_argument invalid position.
    void delete_from_compound(int pos);
    /// @return name.
    const std::string& get_name() const;
    /// @return recipe plan.
    const std::string& get_plan() const;
    /// @return recipe plan.
    const std::list<Food>& get_compound() const;
    /// @return protein, g.
    double get_all_protein() const override;
    /// @return fat, g.
    double get_all_fat() const override;
    /// @return carbs, g.
    double get_all_carbs() const override;
    /// @return calories.
    int get_cal() const;
    /// @brief create  recipe.
    /// @param name name.
    /// @param plan recipe plan.
    /// @param compound list food.
    /// @throws std::invalid_argument no name or no racipe plan.
    Recipe(std::string name, std::string plan, std::list<Food> compound);
};
