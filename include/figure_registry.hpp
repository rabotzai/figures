#pragma once

#include "figures.hpp"

#include <cstddef>
#include <functional>
#include <map>
#include <random>
#include <string>
#include <vector>

struct FigureDescriptor
{
    std::size_t parameterCount;

    std::function<
        std::unique_ptr<Figure>(
            const std::vector<double> &)>
        create;

    std::function<
        std::unique_ptr<Figure>(std::mt19937 &)>
        random;
};

class FigureRegistry
{
public:
    using Entries =
        std::map<std::string, FigureDescriptor>;

    static FigureRegistry &instance();

    void add(
        std::string name,
        FigureDescriptor descriptor);

    const FigureDescriptor &get(
        const std::string &name) const;

    const Entries &entries() const noexcept;

private:
    FigureRegistry() = default;

    FigureRegistry(const FigureRegistry &) = delete;

    FigureRegistry &operator=(
        const FigureRegistry &) = delete;

    Entries entries_;
};