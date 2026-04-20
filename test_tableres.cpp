#define _CRTDBG_MAP_ALLOC
#include <cstdlib>
#include <crtdbg.h>

#ifdef _DEBUG
#define DBG_NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ )
#define new DBG_NEW
#endif

#include "tableres.h"
#include <catch2/catch_test_macros.hpp>
#include <sstream>

using namespace TableOfResources;

TEST_CASE("TableRes constructors")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    SECTION("Default Constructor")
    {
        TableRes table;
        REQUIRE(table.getLength() == 0);
        REQUIRE(table.getFilled() == 0);
        REQUIRE(table.getResources() == nullptr);
        REQUIRE(table.TableStatus() == EMPTY);
    }

    SECTION("Copy constructor")
    {
        TableRes table;
        table += Resource("Wood", 100, 50, 10);
        table += Resource("Steel", 200, 150, 5);

        TableRes new_table(table);

        REQUIRE(new_table.getLength() == table.getLength());
        REQUIRE(new_table.getFilled() == table.getFilled());
        REQUIRE(new_table.getResources() != table.getResources());
        REQUIRE(new_table.getResources()[0].getName() == "Steel");
        REQUIRE(new_table.getResources()[1].getName() == "Wood");
    }

    SECTION("Move constructor")
    {
        TableRes table;
        table += Resource("Wood", 100, 50, 10);
        table += Resource("Steel", 200, 150, 5);
        size_t len = table.getLength();
        size_t filled = table.getFilled();
        Resource* resource = table.getResources();

        TableRes new_table(std::move(table));

        REQUIRE(new_table.getLength() == len);
        REQUIRE(new_table.getFilled() == filled);
        REQUIRE(new_table.getResources() == resource);
        REQUIRE(new_table.getResources()[0].getName() == "Steel");
        REQUIRE(new_table.getResources()[1].getName() == "Wood");

        REQUIRE(table.getLength() == 0);
        REQUIRE(table.getFilled() == 0);
        REQUIRE(table.getResources() == nullptr);
    }
}

TEST_CASE("TableRes operators")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    SECTION("Addition operator +=")
    {
        TableRes table;

        table += Resource("Wood", 100, 50, 10);
        REQUIRE(table.getFilled() == 1);
        REQUIRE(table.getLength() == 1);
        REQUIRE(table.TableStatus() == FULL);

        table += Resource("Steel", 200, 150, 5);
        REQUIRE(table.getFilled() == 2);
        REQUIRE(table.getLength() == 2);

        Resource* resource = table.getResources();
        REQUIRE(resource[0].getName() == "Steel");
        REQUIRE(resource[1].getName() == "Wood");
    }

    SECTION("Assignment operator")
    {
        TableRes table;
        table += Resource("Wood", 100, 50, 10);
        table += Resource("Steel", 200, 150, 5);

        TableRes new_table;
        new_table = table;

        REQUIRE(new_table.getLength() == table.getLength());
        REQUIRE(new_table.getFilled() == table.getFilled());
        REQUIRE(new_table.getResources() != table.getResources());
        REQUIRE(new_table.getResources()[0].getName() == "Steel");
        REQUIRE(new_table.getResources()[1].getName() == "Wood");
    }

    SECTION("Move assignment operator")
    {
        TableRes table;
        table += Resource("Wood", 100, 50, 10);
        table += Resource("Steel", 200, 150, 5);
        size_t len = table.getLength();
        size_t filled = table.getFilled();
        Resource* resource = table.getResources();

        TableRes new_table;
        new_table = std::move(table);

        REQUIRE(new_table.getLength() == len);
        REQUIRE(new_table.getFilled() == filled);
        REQUIRE(new_table.getResources() == resource);
        REQUIRE(new_table.getResources()[0].getName() == "Steel");
        REQUIRE(new_table.getResources()[1].getName() == "Wood");

        REQUIRE(table.getLength() == 0);
        REQUIRE(table.getFilled() == 0);
        REQUIRE(table.getResources() == nullptr);
    }

    SECTION("Access operator []")
    {
        TableRes table;
        table += Resource("Wood", 100, 50, 10);
        table += Resource("Steel", 200, 150, 5);

        Resource& wood = table["Wood"];
        REQUIRE(wood.getName() == "Wood");
        REQUIRE(wood.getConsumption() == 100);

        REQUIRE_THROWS_AS(table["Gold"], std::invalid_argument);
    }

    SECTION("Const operator[] explicit test")
    {
        TableRes table;
        table += Resource("Wood", 100, 50, 10);

        const TableRes& const_table = table;

        const Resource& wood = const_table["Wood"];
        REQUIRE(wood.getName() == "Wood");

        REQUIRE_NOTHROW(const_table["Wood"]);
    }

    SECTION("Multiplication operator *")
    {
        TableRes table;
        table += Resource("Wood", 100, 50, 10);
        table += Resource("Steel", 200, 150, 5);

        TableRes multiplied_table = table * 2;

        REQUIRE(multiplied_table["Wood"].getConsumption() == 200);
        REQUIRE(multiplied_table["Wood"].getProduction() == 100);
        REQUIRE(multiplied_table["Steel"].getConsumption() == 400);
        REQUIRE(multiplied_table["Steel"].getProduction() == 300);
        REQUIRE(multiplied_table["Wood"].getPrice() == 10);
        REQUIRE(multiplied_table["Steel"].getPrice() == 5);

        REQUIRE(table["Wood"].getConsumption() == 100);
        REQUIRE(table["Steel"].getConsumption() == 200);
    }
}

TEST_CASE("TableRes methods")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    SECTION("TableStatus")
    {
        TableRes table;
        REQUIRE(table.TableStatus() == EMPTY);

        table += Resource("Wood", 100, 50, 10);
        REQUIRE(table.TableStatus() == FULL);

        table.setLength(3);
        REQUIRE(table.TableStatus() == PARTLY);

        table += Resource("Steel", 200, 150, 5);
        table += Resource("Coal", 50, 100, 8);
        REQUIRE(table.TableStatus() == FULL);
    }

    SECTION("deleteResource")
    {
        TableRes table;
        table += Resource("Coal", 50, 100, 8);
        table += Resource("Steel", 200, 150, 5);
        table += Resource("Wood", 100, 50, 10);

        table.deleteResource("Steel");
        REQUIRE(table.getFilled() == 2);
        REQUIRE(table.getLength() == 3);

        Resource* resource = table.getResources();
        REQUIRE(resource[0].getName() == "Coal");
        REQUIRE(resource[1].getName() == "Wood");

        REQUIRE_THROWS_AS(table.deleteResource("Gold"), std::invalid_argument);
    }

    SECTION("totalProfit with random elements")
    {
        TableRes table;

        srand(static_cast<unsigned int>(time(nullptr)));
        int element_count = rand() % 100 + 1;
        long long expected_total_profit = 0;

        for (int i = 0; i < element_count; ++i) {
            std::string name = "R" + std::to_string(i);
            size_t consumption = rand() % 100 + 1;
            size_t production = rand() % 100 + 1;
            size_t price = rand() % 50 + 1;

            Resource resource(name, consumption, production, price);
            table += resource;
            expected_total_profit += resource.profit();
        }

        long long profit = table.totalProfit();

        REQUIRE(table.getFilled() == element_count);
        REQUIRE(profit == expected_total_profit);
    }

    SECTION("renameResource")
    {
        TableRes table;
        table += Resource("Wood", 100, 50, 10);
        table += Resource("Steel", 200, 150, 5);

        table.renameResource("Wood", "Metall");
        REQUIRE(table.getFilled() == 2);

        Resource* resource = table.getResources();
        REQUIRE(resource[0].getName() == "Metall");
        REQUIRE(resource[1].getName() == "Steel");

        REQUIRE_THROWS_AS(table.renameResource("Pine", "Spruce"), std::invalid_argument);
    }

    SECTION("setLength")
    {
        TableRes table;
        table += Resource("Wood", 100, 50, 10);
        table += Resource("Steel", 200, 150, 5);

        table.setLength(4);
        REQUIRE(table.getLength() == 4);
        REQUIRE(table.getFilled() == 2);
        REQUIRE(table.TableStatus() == PARTLY);

        REQUIRE_THROWS_AS(table.setLength(-1), std::invalid_argument);
        REQUIRE_THROWS_AS(table.setLength(1), std::invalid_argument);
    }

    SECTION("findId with binary search")
    {
        TableRes table;
        table += Resource("Wood", 10, 20, 5);
        table += Resource("Steal", 15, 25, 8);
        table += Resource("Metall", 20, 30, 10);

        REQUIRE_NOTHROW(table["Wood"]);
        REQUIRE_NOTHROW(table["Steal"]);
        REQUIRE_NOTHROW(table["Metall"]);
        REQUIRE_THROWS_AS(table["Date"], std::invalid_argument);
    }
}

TEST_CASE("TableRes stream operators")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    SECTION("Input stream operator")
    {
        std::istringstream input("2\nWood 100 50 10\nSteel 200 150 5");
        TableRes table;

        input >> table;

        REQUIRE(table.getLength() == 2);
        REQUIRE(table.getFilled() == 2);
        REQUIRE(table["Wood"].getConsumption() == 100);
        REQUIRE(table["Steel"].getConsumption() == 200);
    }

    SECTION("Input stream with invalid length")
    {
        std::istringstream input("-1\nWood 100 50 10");
        TableRes table;

        input >> table;
        REQUIRE(input.fail());
    }

    SECTION("Input stream with invalid resource data")
    {
        std::istringstream input("1\nWood -100 50 10");
        TableRes table;

        input >> table;
        REQUIRE(input.fail());
    }

    SECTION("Output stream operator")
    {
        TableRes table;
        table += Resource("Wood", 100, 50, 10);
        table += Resource("Steel", 200, 150, 5);

        std::ostringstream output;
        output << table;

        std::string result = output.str();
        REQUIRE(result.find("Table Resources") != std::string::npos);
        REQUIRE(result.find("Wood") != std::string::npos);
        REQUIRE(result.find("Steel") != std::string::npos);
        REQUIRE(result.find("100") != std::string::npos);
        REQUIRE(result.find("200") != std::string::npos);
        REQUIRE(result.find("length:") != std::string::npos);
        REQUIRE(result.find("filled:") != std::string::npos);
    }
}

TEST_CASE("TableRes memory management")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    SECTION("Copy constructor with empty table")
    {
        TableRes empty_table;
        TableRes copy(empty_table);

        REQUIRE(copy.getFilled() == 0);
        REQUIRE(copy.getLength() == 0);
        REQUIRE(copy.getResources() == nullptr);
        REQUIRE(copy.TableStatus() == EMPTY);
    }

    SECTION("Move constructor with empty table")
    {
        TableRes empty_table;
        TableRes moved(std::move(empty_table));

        REQUIRE(moved.getFilled() == 0);
        REQUIRE(moved.getLength() == 0);
        REQUIRE(moved.getResources() == nullptr);
        REQUIRE(empty_table.getResources() == nullptr);
    }

    SECTION("Assignment from empty table")
    {
        TableRes empty_table;
        TableRes target;
        target += Resource("Temp", 10, 20, 5);

        target = empty_table;

        REQUIRE(target.getFilled() == 0);
        REQUIRE(target.getLength() == 0);
        REQUIRE(target.getResources() == nullptr);
    }

    SECTION("Self assignment with non-empty table")
    {
        TableRes table;
        table += Resource("A", 10, 20, 5);
        table += Resource("B", 30, 40, 8);

        size_t old_length = table.getLength();
        size_t old_filled = table.getFilled();
        Resource* old_resources = table.getResources();

        table = table;

        REQUIRE(table.getLength() == old_length);
        REQUIRE(table.getFilled() == old_filled);
        REQUIRE(table.getResources() == old_resources);
    }
}
