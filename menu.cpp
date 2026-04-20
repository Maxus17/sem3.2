#include "menu.h"
#include "inp.h"

namespace Menu
{
    void menuHelp()
    {
        std::cout << "=== Resource Table Operations ===\n"
            "1) Add resource to table\n"
            "2) Delete resource from table\n"
            "3) Rename resource in table\n"
            "4) Check table status\n"
            "5) Calculate total profit\n"
            "6) Multiply all resources turnover\n"
            "7) Find resource by name\n"
            "\n=== Resource Operations ===\n"
            "8) Combine two resources\n"
            "9) Calculate resource profit\n"
            "10) Change resource consumption\n"
            "11) Change resource production\n"
            "12) Change resource price\n"
            "13) Exit\n" << std::endl;
    }

    bool resourceInput(Resource& resource)
    {
        std::cout << "Enter resource (name consumption production price): " << std::flush;
        std::cin >> resource;

        if (std::cin.eof())
        {
            throw std::runtime_error("EOF");
        }
        if (std::cin.bad())
        {
            throw std::runtime_error("CRITICAL_ERROR");
        }

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please try again." << std::endl;
            return false;
        }
        return true;
    }

    void addResourceToTable(TableRes& table)
    {
        if (table.getLength() == 0 && table.getFilled() == 0)
        {
            table = TableRes();
        }

        Resource new_resource;
        if (resourceInput(new_resource))
        {
            table += new_resource;
        }
    }

    bool checkEmptyTable(const TableRes& table)
    {
        if (table.TableStatus() == EMPTY)
        {
            std::cout << "Table is empty!\n" << std::endl;
            return true;
        }
        return false;
    }

    void deleteResourceFromTable(TableRes& table)
    {
        try
        {
            if (checkEmptyTable(table)) return;
            std::string name = readline(std::cin, "Enter resource name to delete: ", true);
            table.deleteResource(name);
        }
        catch (std::invalid_argument& e)
        {
            std::cout << e.what() << std::endl;
            return;
        }
    }

    void renameResourceInTable(TableRes& table)
    {
        try
        {
            if (checkEmptyTable(table)) return;
            std::string old_name = readline(std::cin, "Enter old resource name: ", true);
            std::string new_name = readline(std::cin, "Enter new resource name: ", false);
            table.renameResource(old_name, new_name);
        }
        catch (std::invalid_argument& e)
        {
            std::cout << e.what() << std::endl;
            return;
        }
    }

    void checkTableStatus(const TableRes& table)
    {
        Status status = table.TableStatus();
        switch (status) {
        case EMPTY:
            std::cout << "Table is empty" << std::endl;
            break;
        case PARTLY:
            std::cout << "Table is partially filled" << std::endl;
            break;
        case FULL:
            std::cout << "Table is full" << std::endl;
            break;
        }

        if (status != EMPTY)
        {
            std::cout << table << std::endl;
        }
    }

    void calculateTotalProfit(const TableRes& table)
    {
        if (checkEmptyTable(table)) return;
        long long profit = table.totalProfit();
        std::cout << "Total profitability: " << profit << " cu" << std::endl;
    }

    void multiplyResources(TableRes& table)
    {
        if (checkEmptyTable(table)) return;
        std::cout << "Enter multiplier: " << std::flush;
        long long multiplier = input();
        table* multiplier;
    }

    void findElementByName(const TableRes& table)
    {
        try
        {
            if (checkEmptyTable(table)) return;
            std::string name = readline(std::cin, "Enter resource name: ", true);
            const Resource& resource = table[name];
            std::cout << "Found resource: " << resource << std::endl;
        }
        catch (std::invalid_argument& e)
        {
            std::cout << e.what() << std::endl;
            return;
        }
    }

    void combineTwoResources(TableRes& table)
    {
        try
        {
            if (checkEmptyTable(table)) return;
            std::string name1 = readline(std::cin, "Enter first resource name: ", true);
            std::string name2 = readline(std::cin, "Enter second resource name: ", false);

            Resource& res1 = table[name1];
            Resource& res2 = table[name2];

            if (res1.getName() != res2.getName()) {
                throw std::invalid_argument("Resources must have the same name to be combined");
            }

            Resource combined = res1 + res2;

            table.deleteResource(name2);
            table.deleteResource(name1);
            table += combined;

            std::cout << "Resources combined successfully: " << combined << std::endl;
        }
        catch (std::invalid_argument& e)
        {
            std::cout << e.what() << std::endl;
            return;
        }
    }

    void calculateProfit(const TableRes& table)
    {
        try
        {
            if (checkEmptyTable(table)) return;
            std::string name = readline(std::cin, "Enter resource name: ", true);
            const Resource& resource = table[name];
            long long profit = resource.profit();
            std::cout << "Resource profitability per week: " << profit << " cu" << std::endl;
        }
        catch (std::invalid_argument& e)
        {
            std::cout << e.what() << std::endl;
            return;
        }
    }

    void changeConsumption(TableRes& table)
    {
        try
        {
            if (checkEmptyTable(table)) return;
            std::string name = readline(std::cin, "Enter resource name: ", true);
            Resource& resource = table[name];

            std::cout << "Enter new consumption: " << std::flush;
            long long new_consumption = input();

            resource.setConsumption(new_consumption);
        }
        catch (std::invalid_argument& e)
        {
            std::cout << e.what() << std::endl;
            return;
        }
    }

    void changeProduction(TableRes& table)
    {
        try
        {
            if (checkEmptyTable(table)) return;
            std::string name = readline(std::cin, "Enter resource name: ", true);
            Resource& resource = table[name];

            std::cout << "Enter new production: " << std::flush;
            long long new_production = input();

            resource.setProduction(new_production);
        }
        catch (std::invalid_argument& e)
        {
            std::cout << e.what() << std::endl;
            return;
        }
    }

    void changePrice(TableRes& table)
    {
        try
        {
            if (checkEmptyTable(table)) return;
            std::string name = readline(std::cin, "Enter resource name: ", true);
            Resource& resource = table[name];

            std::cout << "Enter new price: " << std::flush;
            long long new_price = input();

            resource.setPrice(new_price);
        }
        catch (std::invalid_argument& e)
        {
            std::cout << e.what() << std::endl;
            return;
        }
    }
}