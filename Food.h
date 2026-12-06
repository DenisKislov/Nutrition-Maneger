#pragma once
#include<string>
#include "NutritionItem.h"

/// @file
/// @brief food.

/// @brief weight and PFC.
class Food : public NutritionItem
{
    std::string name;
    int weight;
    double protein_on_100g;
    double fat_on_100g;
    double carbs_on_100g;
    double all_protein = 0;
    double all_fat = 0;
    double all_carbs = 0;
    void set_all_PFC();

    public:
    /// @return protein g.
    double get_all_protein() const override;
    /// @return fat, g.
    double get_all_fat() const override;
    /// @return carbs, g.
    double get_all_carbs() const override;
    /// @return name.
    std::string get_name() const;
    /// @return weight, g.
    int get_weight() const;
    /// @brief change weight.
    /// @param new_weight weight, g.
    /// @throws std::invalid_argument weight ≤ 0.
    void set_weight(int new_weight);
    /// @brief change weight.
    /// @param new_name new name.
    /// @throws std::invalid_argument no name.
    void set_name(std::string new_name);
    /// @brief change PFC on 100 g.
    /// @param p prtein, g/100 g.
    /// @param f fat, g/100 g.
    /// @param c сarb, g/100 g.
    /// @throws std::invalid_argument negative PFC.
    void set_PFC(double p, double f, double c);
    /// @brief new produkt.
    /// @param n name.
    /// @param w weight, g.
    /// @param p protein, g/100 g.
    /// @param f fat, g/100 g.
    /// @param c carbs, g/100 g.
    /// @throws std::invalid_argument no name, weight ≤ 0 or invalid PFC.
    Food(std::string n, int w, double p, double f, double c);
};
