#include "factory.hpp"
#include "figure_registry.hpp"

#include <iterator>
#include <string>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <random>

// StringToFigure

std::unique_ptr<Figure> StringToFigure::createFrom(
    const std::string &representation) const
{
    std::istringstream iss(representation);

    std::string type;

    if (!(iss >> type))
    {
        throw std::invalid_argument(
            "Empty or invalid representation");
    }

    const auto &descriptor =
        FigureRegistry::instance().get(type);

    std::vector<double> parameters(
        descriptor.parameterCount);

    for (double &value : parameters)
    {
        if (!(iss >> value))
        {
            throw std::invalid_argument(
                "Invalid parameters for " + type);
        }
    }

    std::string extra;

    if (iss >> extra)
    {
        throw std::invalid_argument(
            "Too many arguments in representation");
    }

    return descriptor.create(parameters);
}

// StreamFigureFactory

StreamFigureFactory::StreamFigureFactory(
    std::istream &input) : input_(input) {}

std::unique_ptr<Figure> StreamFigureFactory::create()
{
    std::string representation;

    if (!std::getline(input_, representation))
    {
        if (input_.eof() && !input_.bad())
            return nullptr;

        throw std::ios_base::failure(
            "Critical error occurred while reading stream");
    }

    if (representation.empty())
    {
        throw std::invalid_argument(
            "Empty line in figure stream");
    }

    return stringToFigure.createFrom(representation);
}

// RandomFigureFactory

RandomFigureFactory::RandomFigureFactory(
    std::mt19937::result_type seed) : generator_(seed) {}

std::unique_ptr<Figure> RandomFigureFactory::create()
{
    const auto &entries =
        FigureRegistry::instance().entries();

    if (entries.empty())
    {
        throw std::logic_error(
            "No registered figures");
    }

    std::uniform_int_distribution<std::size_t>
        distribution(0, entries.size() - 1);

    auto it = entries.begin();

    std::advance(
        it,
        distribution(generator_));

    return it->second.random(generator_);
}