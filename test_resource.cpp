#define _CRTDBG_MAP_ALLOC
#include <cstdlib>
#include <crtdbg.h>

#ifdef _DEBUG
#define DBG_NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ )
#define new DBG_NEW
#endif

#include "resource.h"
#include <catch2/catch_test_macros.hpp>
#include <sstream>

using namespace TableOfResources;

TEST_CASE("Resource constructors")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    SECTION("Default Constructor")
    {
        Resource resource;
        REQUIRE(resource.getName() == "");
        REQUIRE(resource.getConsumption() == 0);
        REQUIRE(resource.getProduction() == 0);
        REQUIRE(resource.getPrice() == 0);
    }

    SECTION("Full initialization constructor")
    {
        Resource resource("Wood", 100, 50, 10);
        REQUIRE(resource.getName() == "Wood");
        REQUIRE(resource.getConsumption() == 100);
        REQUIRE(resource.getProduction() == 50);
        REQUIRE(resource.getPrice() == 10);
    }

    SECTION("Partial initialization constructor")
    {
        Resource resource("Steel", 25);
        REQUIRE(resource.getName() == "Steel");
        REQUIRE(resource.getConsumption() == 0);
        REQUIRE(resource.getProduction() == 0);
        REQUIRE(resource.getPrice() == 25);
    }
}

TEST_CASE("Resource operators")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    Resource wood_resource_1("Wood", 100, 50, 10);
    Resource wood_resource_2("Wood", 200, 100, 8);
    Resource steel_resource("Steel", 300, 200, 15);

    SECTION("Summation operator")
    {
        Resource result_resource = wood_resource_1 + wood_resource_2;

        REQUIRE(result_resource.getName() == "Wood");
        REQUIRE(result_resource.getConsumption() == 300);
        REQUIRE(result_resource.getProduction() == 150);
        REQUIRE(result_resource.getPrice() == 8);
    }

    SECTION("Assignment operator")
    {
        Resource resource;
        resource = wood_resource_1;

        REQUIRE(resource.getName() == "Wood");
        REQUIRE(resource.getConsumption() == 100);
        REQUIRE(resource.getProduction() == 50);
        REQUIRE(resource.getPrice() == 10);
    }

    SECTION("Multiplying assignment operator")
    {
        Resource resource = wood_resource_1;
        resource *= 3;

        REQUIRE(resource.getConsumption() == 300);
        REQUIRE(resource.getProduction() == 150);
        REQUIRE(resource.getName() == "Wood");
        REQUIRE(resource.getPrice() == 10);
    }

    SECTION("Comparison operators")
    {
        REQUIRE(steel_resource < wood_resource_1);
        REQUIRE(wood_resource_1 > steel_resource);
        REQUIRE((wood_resource_1 <=> wood_resource_2) == std::weak_ordering::equivalent);
        REQUIRE(wood_resource_1 == wood_resource_2);
        REQUIRE_FALSE(wood_resource_1 == steel_resource);
    }
}

TEST_CASE("Resource getters and setters")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    Resource resource;

    SECTION("Setters and getters")
    {
        resource.setName("Coal");
        resource.setConsumption(400);
        resource.setProduction(300);
        resource.setPrice(20);

        REQUIRE(resource.getName() == "Coal");
        REQUIRE(resource.getConsumption() == 400);
        REQUIRE(resource.getProduction() == 300);
        REQUIRE(resource.getPrice() == 20);
    }

    SECTION("Set empty name throws exception")
    {
        REQUIRE_THROWS_AS(resource.setName(""), std::invalid_argument);
    }

    SECTION("Set zero values")
    {
        REQUIRE_NOTHROW(resource.setConsumption(0));
        REQUIRE_NOTHROW(resource.setProduction(0));
        REQUIRE_NOTHROW(resource.setPrice(0));

        resource.setConsumption(0);
        resource.setProduction(0);
        resource.setPrice(0);

        REQUIRE(resource.getConsumption() == 0);
        REQUIRE(resource.getProduction() == 0);
        REQUIRE(resource.getPrice() == 0);
    }

    SECTION("Set large values")
    {
        REQUIRE_NOTHROW(resource.setConsumption(1000000));
        REQUIRE_NOTHROW(resource.setProduction(1000000));
        REQUIRE_NOTHROW(resource.setPrice(1000000));
    }
}

TEST_CASE("Resource profit calculation")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    SECTION("Negative profit")
    {
        Resource resource("Wood", 100, 50, 10);
        REQUIRE(resource.profit() == -3500);
        REQUIRE(std::is_same_v<decltype(resource.profit()), long long>);
    }

    SECTION("Positive profit")
    {
        Resource resource("Gold", 10, 100, 5);
        REQUIRE(resource.profit() == 3150);
    }

    SECTION("Zero profit")
    {
        Resource resource("Zero", 50, 50, 10);
        REQUIRE(resource.profit() == 0);
    }

    SECTION("Large values profit")
    {
        Resource resource("Large", 1000000, 2000000, 1000);
        long long expected = (2000000LL - 1000000LL) * 1000LL * 7LL;
        REQUIRE(resource.profit() == expected);
    }
}

TEST_CASE("Resource stream operators")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    SECTION("Input stream operator")
    {
        std::istringstream input("Coal 500 400 12");
        Resource resource;

        input >> resource;

        REQUIRE(resource.getName() == "Coal");
        REQUIRE(resource.getConsumption() == 500);
        REQUIRE(resource.getProduction() == 400);
        REQUIRE(resource.getPrice() == 12);
    }

    SECTION("Input stream with invalid data")
    {
        std::istringstream input("  -100 200 5");
        Resource resource;

        input >> resource;
        REQUIRE(input.fail());
    }

    SECTION("Input stream with negative values")
    {
        std::istringstream input("Test -100 200 5");
        Resource resource;

        input >> resource;
        REQUIRE(input.fail());
    }

    SECTION("Input stream with empty name")
    {
        std::istringstream input(" 100 200 5");
        Resource resource;

        input >> resource;
        REQUIRE(input.fail());
    }

    SECTION("Output stream operator")
    {
        Resource resource("Iron", 150, 120, 8);
        std::ostringstream output;

        output << resource;

        std::string result = output.str();
        REQUIRE(result.find("Iron") != std::string::npos);
        REQUIRE(result.find("150") != std::string::npos);
        REQUIRE(result.find("120") != std::string::npos);
        REQUIRE(result.find("8") != std::string::npos);
    }
}

TEST_CASE("Resource edge cases")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    SECTION("Zero values")
    {
        Resource zero_resource("Zero", 0, 0, 0);
        REQUIRE(zero_resource.profit() == 0);

        std::istringstream input("Zero 0 0 0");
        Resource resource_from_stream;
        input >> resource_from_stream;

        REQUIRE_FALSE(input.fail());
        REQUIRE(resource_from_stream.getName() == "Zero");
        REQUIRE(resource_from_stream.getConsumption() == 0);
        REQUIRE(resource_from_stream.getProduction() == 0);
        REQUIRE(resource_from_stream.getPrice() == 0);
    }

    SECTION("Very long name")
    {
        std::string long_name(100, 'A');
        Resource resource(long_name, 100, 50, 10);
        REQUIRE(resource.getName() == long_name);
    }

    SECTION("Maximum size_t values")
    {
        Resource resource;
        size_t max_val = std::numeric_limits<size_t>::max();

        REQUIRE_NOTHROW(resource.setConsumption(max_val));
        REQUIRE_NOTHROW(resource.setProduction(max_val));
        REQUIRE_NOTHROW(resource.setPrice(max_val));

        REQUIRE(resource.getConsumption() == max_val);
        REQUIRE(resource.getProduction() == max_val);
        REQUIRE(resource.getPrice() == max_val);
    }
}

