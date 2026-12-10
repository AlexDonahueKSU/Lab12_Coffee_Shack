// Alex Donahue

#include "drink.h"
#include <utility>

std::string Drink::getIngredients() const
{
    return "";
}

Coffee::Coffee(DrinkType type) : type_(type)
{
}

double Coffee::getPrice() const
{
    switch (type_)
    {
    case DrinkType::Small:
        return 1.00;
    case DrinkType::Medium:
        return 2.00;
    case DrinkType::Large:
        return 3.00;
    }

    return 0.00;
}

std::string Coffee::getName() const
{
    switch (type_)
    {
    case DrinkType::Small:
        return "small coffee";
    case DrinkType::Medium:
        return "medium coffee";
    case DrinkType::Large:
        return "large coffee";
    }

    return "coffee";
}

IngredientDecorator::IngredientDecorator(std::unique_ptr<Drink> drink,
                                         double price,
                                         std::string ingredient)
    : drink_(std::move(drink)), price_(price),
      ingredient_(std::move(ingredient))
{
}

double IngredientDecorator::getPrice() const
{
    return drink_->getPrice() + price_;
}

std::string IngredientDecorator::getName() const
{
    return drink_->getName();
}

std::string IngredientDecorator::getIngredients() const
{
    const std::string existingIngredients = drink_->getIngredients();
    if (existingIngredients.empty())
    {
        return ingredient_;
    }
    return existingIngredients + ", " + ingredient_;
}

Sprinkles::Sprinkles(std::unique_ptr<Drink> drink): IngredientDecorator(std::move(drink), 0.50, "sprinkles")
{
}

Caramel::Caramel(std::unique_ptr<Drink> drink): IngredientDecorator(std::move(drink), 0.20, "caramel")
{
}

Foam::Foam(std::unique_ptr<Drink> drink): IngredientDecorator(std::move(drink), 0.40, "foam")
{
}

Ice::Ice(std::unique_ptr<Drink> drink): IngredientDecorator(std::move(drink), 0.10, "ice")
{
}
