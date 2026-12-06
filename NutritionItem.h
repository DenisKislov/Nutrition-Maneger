#pragma once

/// @file
/// @brief interface PFC.

/// @brief final PFC.
class NutritionItem
{
public:
    /// @brief virtual destructor.
    virtual ~NutritionItem() = default;

    /// @return proteis, g.
    virtual double get_all_protein() const = 0;
    /// @return fat, g.
    virtual double get_all_fat() const = 0;
    /// @return carbs, g.
    virtual double get_all_carbs() const = 0;
};
