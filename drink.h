// Alex Donahue

#ifndef DRINK_H
#define DRINK_H

#include <memory>
#include <string>

enum class DrinkType
{
    Small,
    Medium,
    Large
};

class Drink
{
public:
    virtual ~Drink() = default;

    virtual double getPrice() const = 0;
    virtual std::string getName() const = 0;
    virtual std::string getIngredients() const;
};

class Coffee : public Drink
{
public:
    explicit Coffee(DrinkType type);

    double getPrice() const override;
    std::string getName() const override;

private:
    DrinkType type_;
};

class IngredientDecorator : public Drink
{
public:
    double getPrice() const override;
    std::string getName() const override;
    std::string getIngredients() const override;

protected:
    IngredientDecorator(std::unique_ptr<Drink> drink, double price,
                        std::string ingredient);

private:
    std::unique_ptr<Drink> drink_;
    double price_;
    std::string ingredient_;
};

class Sprinkles : public IngredientDecorator
{
public:
    explicit Sprinkles(std::unique_ptr<Drink> drink);
};

class Caramel : public IngredientDecorator
{
public:
    explicit Caramel(std::unique_ptr<Drink> drink);
};

class Foam : public IngredientDecorator
{
public:
    explicit Foam(std::unique_ptr<Drink> drink);
};

class Ice : public IngredientDecorator
{
public:
    explicit Ice(std::unique_ptr<Drink> drink);
};

#endif
