#include <gtest/gtest.h>

#include "factory.hpp"
#include "figure_registry.hpp"

#include <cmath>
#include <set>
#include <sstream>
#include <stdexcept>

namespace
{
    class Square final : public Figure
    {
    private:
        const double side_;

    public:
        explicit Square(double side) : side_(side)
        {
            if (!std::isfinite(side) || side <= 0)
            {
                throw std::invalid_argument(
                    "Invalid side");
            }

            if (!std::isfinite(4 * side))
            {
                throw std::overflow_error(
                    "Perimeter overflow");
            }
        }

        double perimeter() const override
        {
            return 4 * side_;
        }

        std::string toString() const override
        {
            std::ostringstream oss;

            oss << "square " << side_;

            return oss.str();
        }

        std::unique_ptr<Figure> clone() const override
        {
            return std::make_unique<Square>(*this);
        }
    };

    const bool registered = []
    {
        FigureRegistry::instance().add("square", {1,

                                                  [](const std::vector<double> &p)
                                                  {
                                                      return std::make_unique<Square>(p.at(0));
                                                  },

                                                  [](std::mt19937 &rng)
                                                  {
                                                      std::uniform_real_distribution<double>
                                                          d(1.0, 100.0);

                                                      return std::make_unique<Square>(d(rng));
                                                  }});

        return true;
    }();
}

TEST(RegistryExtensionTest, ParsesNewType)
{
    StringToFigure factory;

    auto figure = factory.createFrom("square 5");

    ASSERT_NE(
        dynamic_cast<Square *>(figure.get()),
        nullptr);

    EXPECT_DOUBLE_EQ(
        figure->perimeter(),
        20.0);

    EXPECT_EQ(
        figure->toString(),
        "square 5");

    EXPECT_THROW(
        factory.createFrom("square 5 6"),
        std::invalid_argument);
}

TEST(RegistryExtensionTest, RandomFactoryIncludesNewType)
{
    RandomFigureFactory factory(42);

    std::set<std::string> names;

    for (int i = 0; i < 1000; ++i)
    {
        auto figure = factory.create();

        ASSERT_NE(figure, nullptr);

        EXPECT_GT(figure->perimeter(), 0.0);

        auto representation = figure->toString();

        names.insert(
            representation.substr(
                0,
                representation.find(' ')));
    }

    EXPECT_EQ(
        names,
        (std::set<std::string>{
            "circle",
            "rectangle",
            "square",
            "triangle"}));
}