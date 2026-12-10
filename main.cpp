// Alex Donahue

#include "drink.h"

#include <cctype>
#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

bool readChoice(const std::string& prompt, const std::string& validChoices,
                char& choice)
{
    while (true)
    {
        std::cout << prompt;
        std::string input;
        if (!std::getline(std::cin, input))
        {
            return false;
        }

        for (char character : input)
        {
            if (!std::isspace(static_cast<unsigned char>(character)))
            {
                choice = static_cast<char>(
                    std::tolower(static_cast<unsigned char>(character)));
                if (validChoices.find(choice) != std::string::npos)
                {
                    return true;
                }
                break;
            }
        }
        std::cout << "Please enter one of the listed choices.\n\n";
    }
}

int main()
{
    char choice;
    if (!readChoice(
            "Welcome to Coffee Shack, can I get you [l]arge, [m]edium, or "
            "[s]mall coffee? ",
            "lms", choice))
    {
        return 0;
    }

    DrinkType type;
    switch (choice)
    {
    case 'l':
        type = DrinkType::Large;
        break;
    case 'm':
        type = DrinkType::Medium;
        break;
    default:
        type = DrinkType::Small;
        break;
    }

    std::unique_ptr<Drink> drink(new Coffee(type));
    const std::string toppingPrompt =
        "Would you like to add [s]prinkles, [c]aramel, milk [f]oam, "
        "[i]ce or [n]ot? ";

    while (true)
    {
        if (!readChoice(toppingPrompt, "scfin", choice))
        {
            return 0;
        }

        switch (choice)
        {
        case 's':
            drink.reset(new Sprinkles(std::move(drink)));
            break;
        case 'c':
            drink.reset(new Caramel(std::move(drink)));
            break;
        case 'f':
            drink.reset(new Foam(std::move(drink)));
            break;
        case 'i':
            drink.reset(new Ice(std::move(drink)));
            break;
        case 'n':
            break;
        }

        if (choice == 'n')
        {
            break;
        }
    }

    std::cout << "\nCan I get your name? ";
    std::string customerName;
    while (customerName.empty())
    {
        if (!std::getline(std::cin, customerName))
        {
            return 0;
        }
        if (customerName.empty())
        {
            std::cout << "Please enter your name: ";
        }
    }

    std::cout << "\n"
              << customerName << ", your " << drink->getName();
    const std::string ingredients = drink->getIngredients();
    if (!ingredients.empty())
    {
        std::cout << " with " << ingredients;
    }
    std::cout << " is ready. It will be $" << std::fixed
              << std::setprecision(2) << drink->getPrice() << ", please.\n";

    return 0;
}
