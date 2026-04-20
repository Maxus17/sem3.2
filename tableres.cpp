#include "tableres.h"
#include "inp.h"
#include <algorithm>
#include <numeric>

namespace TableOfResources
{
    size_t TableRes::findId(const std::string& name) const
    {
        auto pos = std::lower_bound(resources, resources + filled, name,
            [](const Resource& resource, const std::string& name) {
                return resource.getName() < name;
            });

        if (pos == resources + filled || pos->getName() != name)
        {
            throw std::invalid_argument("Resource not found in table: " + name);
        }

        return static_cast<size_t>(pos - resources);
    }

    void TableRes::recreateArray(const TableRes& table, size_t new_len)
    {
        if (new_len == 0) 
        {
            delete[] resources;
            resources = nullptr;
            len = 0;
            filled = 0;
            return;
        }

        Resource* new_resources = new Resource[new_len];
        try
        {
            std::copy(table.resources, table.resources + table.filled, new_resources);
        }
        catch (std::exception& e)
        {
            delete[] new_resources;
            throw;
        }
        delete[] resources;
        resources = new_resources;
        len = new_len;
    }

    TableRes::TableRes(const TableRes& other) : len(other.len), filled(other.filled)
    {
        if (other.len == 0)
        {
            delete[] resources;
            resources = nullptr;
            len = 0;
            filled = 0;
            return;
        }

        resources = new Resource[len];
        try
        {
            std::copy(other.resources, other.resources + filled, resources);
        }
        catch (std::exception& e)
        {
            delete[] resources;
            throw;
        }
    }

    TableRes::TableRes(TableRes&& other) noexcept : len(std::exchange(other.len, 0)), filled(std::exchange(other.filled, 0)),
        resources(std::exchange(other.resources, nullptr)) {
    }

    TableRes::~TableRes()
    {
        delete[] resources;
    }

    TableRes& TableRes::operator+=(const Resource& new_resource)
    {
        if (filled == len)
        {
            Resource* new_resources = new Resource[len + 1];
            std::move(resources, resources + filled, new_resources);
            delete[] resources;
            resources = new_resources;
            len++;
        }

        auto position = std::lower_bound(resources, resources + filled, new_resource,
            [](const Resource& a, const Resource& b) {
                return a.getName() < b.getName();
            });

        std::rotate(position, resources + filled, resources + filled + 1);

        *position = new_resource;
        filled++;

        return *this;
    }

    TableRes& TableRes::operator=(const TableRes& other)
    {
        if (this == &other) return *this;

        recreateArray(other, other.len);
        filled = other.filled;

        return *this;
    }

    TableRes& TableRes::operator=(TableRes&& other) noexcept
    {
        if (this == &other) return *this;

        delete[] resources;
        len = std::exchange(other.len, 0);
        filled = std::exchange(other.filled, 0);
        resources = std::exchange(other.resources, nullptr);

        return *this;
    }

    Resource& TableRes::operator[](const std::string& name)
    {
        int id = findId(name);
        return resources[id];
    }

    const Resource& TableRes::operator[](const std::string& name) const
    {
        int id = findId(name);
        return resources[id];
    }

    TableRes TableRes::operator*(size_t multiplier) const
    {
        TableRes res(*this);

        for (int i = 0; i < filled; i++)
        {
            res.resources[i] *= multiplier;
        }
        return res;
    }

    Status TableRes::TableStatus() const noexcept {
        if (filled == 0 || len == 0)
        {
            return EMPTY;
        }
        else if (filled < len)
        {
            return PARTLY;
        }
        else
        {
            return FULL;
        }
    }


    void TableRes::deleteResource(const std::string& name)
    {
        int id = findId(name);

        filled--;

        for (int i = id; i < filled; i++) {
            resources[i] = resources[i + 1];
        }

    }

    long long TableRes::totalProfit() const noexcept {
        return std::accumulate(resources, resources + filled, 0LL, [](long long sum, const Resource& res)
            {
                return sum + res.profit();
            });
    }

    void TableRes::renameResource(const std::string& old_name, const std::string& new_name)
    {
        int id = findId(old_name);

        resources[id].setName(new_name);

        auto position = std::lower_bound(resources, resources + filled, resources[id],
            [](const Resource& a, const Resource& b)
            {
                return a.getName() < b.getName();
            });

        if (position == resources + id)
        {
            return;
        }

        std::rotate(position, resources + id, resources + id + 1);
    }

    Resource* TableRes::getResources() const noexcept {
        return resources;
    }

    size_t TableRes::getFilled() const noexcept {
        return filled;
    }

    size_t TableRes::getLength() const noexcept {
        return len;
    }

    void TableRes::setLength(int new_len)
    {
        if (new_len < 0)
        {
            throw std::invalid_argument("Length must be >= 0");
        }
        else if (filled > new_len)
        {
            throw std::invalid_argument("New length must be > count of elements");
        }

        recreateArray(*this, new_len);
    }

    std::istream& operator>>(std::istream& in, TableRes& table)
    {
        int len;
        in >> len;

        if (len < 0) 
        {
            in.setstate(std::ios::failbit);
            return in;
        }

        table = TableRes();

        for (int i = 0; i < len; i++)
        {
            Resource resource;
            in >> resource;

            if (in.fail())
            {
                in.setstate(std::ios::failbit);
                return in;
            }

            try
            {
                table += resource;
            }
            catch (const std::exception& e)
            {
                in.setstate(std::ios::failbit);
                return in;
            }
        }
    }

    std::ostream& operator<<(std::ostream& out, const TableRes& table)
    {
        out << "Table Resources (length: " << table.getLength() << ", filled: " << table.getFilled() << ")\n";

        out << "Name\t\tconsumption\tProduction\tPrice\n";


        for (int i = 0; i < table.getFilled(); i++) {
            out << table.getResources()[i] << "\n";
        }

        return out;
    }
}