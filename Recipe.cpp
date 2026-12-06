#include<string>
#include<list>
#include<iterator>
#include<stdexcept>
#include"Recipe.h"

//сеттеры

void Recipe::set_PFC()
{

    protein = 0.0; fat = 0.0; carbs = 0.0;
    for (const Food &x : compound)
    {
        protein = protein + x.get_all_protein();
        fat = fat + x.get_all_fat();
        carbs = carbs + x.get_all_carbs();
    }
}
void Recipe::set_name(std::string n)
{
    if(n.empty())
    {
        throw std::invalid_argument("invalid value");
    }
    name = n;
}
void Recipe::set_plan(std::string p)
{
    if(p.empty())
    {
        throw std::invalid_argument("invalid value");
    }
    plan = p;
}
void Recipe::add_to_compound(Food new_food)
{
    compound.push_back(new_food);
    set_PFC();
}
void Recipe::delete_from_compound(int pos)
{
    int count_compound = static_cast<int>(compound.size());
    if(pos > count_compound || pos<1)
    {
       throw std::invalid_argument("invalid value");
    }
    std::list<Food>::iterator it  = std::next(compound.begin(), pos-1);
    compound.erase(it);
    set_PFC();
}

//геттеры
const std::list<Food>& Recipe::get_compound() const
{
    return compound;
}
double Recipe::get_all_protein() const
{
    return protein;
}
double Recipe::get_all_fat() const
{
    return fat;
}
double Recipe::get_all_carbs() const
{
    return carbs;
}
const std::string& Recipe::get_name() const
{
    return name;
}
const std::string& Recipe::get_plan() const
{
    return plan;
}
int Recipe::get_cal() const
{
    return static_cast<int>(protein * 4 + fat * 9 + carbs * 4);
}

//конструкторы
Recipe::Recipe(std::string name, std::string plan, std::list<Food> compound)
            {
                if(name.empty()||plan.empty())
                {
                    throw std::invalid_argument("invalid value");
                }
                this->name = name;
                this->plan = plan;
                this->compound = compound;
                set_PFC();
            }
