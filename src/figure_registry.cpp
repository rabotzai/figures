#include "figure_registry.hpp"

#include <stdexcept>
#include <utility>

FigureRegistry& FigureRegistry::instance()
{
    static FigureRegistry registry;

    return registry;
}

void FigureRegistry::add(
    std::string name,
    FigureDescriptor descriptor
)
{
    if (name.empty() ||
        !descriptor.create ||
        !descriptor.random)
    {
        throw std::invalid_argument(
            "Invalid figure descriptor"
        );
    }

    if (!entries_.emplace(
            std::move(name),
            std::move(descriptor)
        ).second)
    {
        throw std::logic_error(
            "Figure type already registered"
        );
    }
}

const FigureDescriptor& FigureRegistry::get(
    const std::string& name
) const
{
    auto it = entries_.find(name);

    if (it == entries_.end())
    {
        throw std::invalid_argument(
            "Unknown figure type: " + name
        );
    }

    return it->second;
}

const FigureRegistry::Entries&
FigureRegistry::entries() const noexcept
{
    return entries_;
}