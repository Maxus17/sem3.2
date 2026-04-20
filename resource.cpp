#include "resource.h"

namespace TableOfResources
{
    Resource::Resource(const std::string& new_name, size_t new_consumption, size_t new_production, size_t new_price)
        : name(new_name), consumption(new_consumption), production(new_production), price(new_price) {
    }

    Resource::Resource(const std::string& new_name, size_t new_price)
        : name(new_name), price(new_price) {
    }

    Resource Resource::operator+(const Resource& other) const
    {
        Resource res(other.name, consumption + other.consumption, production + other.production, std::min(price, other.price));
        return res;
    }

    Resource& Resource::operator*=(size_t multiplier)
    {
        consumption *= multiplier;
        production *= multiplier;
        return *this;
    }

    std::weak_ordering Resource::operator<=>(const Resource& other) const noexcept
    {
        return name <=> other.name;
    }

    bool Resource::operator==(const Resource& other) const noexcept
    {
        return name == other.name;
    }

    long long Resource::profit() const noexcept
    {
        return (production - consumption) * price * 7;
    }

    const std::string& Resource::getName() const noexcept
    {
        return name;
    }

    size_t Resource::getConsumption() const noexcept
    {
        return consumption;
    }

    size_t Resource::getProduction() const noexcept
    {
        return production;
    }

    size_t Resource::getPrice() const noexcept
    {
        return price;
    }

    void Resource::setName(const std::string& new_name)
    {
        if (new_name.empty())
        {
            throw std::invalid_argument("Name can`t be empty!");
        }
        name = new_name;
    }

    void Resource::setConsumption(size_t new_consumption)
    {
        consumption = new_consumption;
    }

    void Resource::setProduction(size_t new_production)
    {
        production = new_production;
    }

    void Resource::setPrice(size_t new_price)
    {
        price = new_price;
    }

    std::istream& operator>>(std::istream& in, Resource& res)
    {
        std::string name;
        long long consumption, production, price;

        in >> name >> consumption >> production >> price;

        if (name.empty() || consumption < 0 || production < 0 || price < 0) {
            in.setstate(std::ios::failbit);
            return in;
        }

        res.setName(name);
        res.setConsumption(consumption);
        res.setProduction(production);
        res.setPrice(price);

        return in;
    }

    std::ostream& operator<<(std::ostream& out, const Resource& res) {
        out << res.getName() << "\t\t"
            << res.getConsumption() << "\t\t"
            << res.getProduction() << "\t\t"
            << res.getPrice();
        return out;
    }
}