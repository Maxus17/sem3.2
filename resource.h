#ifndef RESOURCE_H
#define RESOURCE_H

#include <iostream>
#include <string>

/**
 * @namespace TableOfResources
 * @brief Namespace containing classes for managing resource data and tables
 */
namespace TableOfResources
{
    /**
     * @class Resource
     * @brief Represents a resource with consumption, production, and pricing data
     *
     * The Resource class encapsulates information about a resource including
     * its name, consumption rate, production rate, and price. It provides
     * various operations for resource management and calculations.
     */
    class Resource
    {
    private:
        std::string name;        ///< Name of the resource
        size_t consumption = 0;  ///< Consumption rate of the resource
        size_t production = 0;   ///< Production rate of the resource  
        size_t price = 0;        ///< Price per unit of the resource

    public:
        /**
         * @brief Default constructor
         */
        Resource() = default;

        /**
         * @brief Parameterized constructor with all properties
         * @param new_name Name of the resource
         * @param new_consumption Consumption rate
         * @param new_production Production rate
         * @param new_price Price per unit
         */
        Resource(const std::string& new_name, size_t new_consumption, size_t new_production, size_t new_price);

        /**
         * @brief Constructor with name and price only
         * @param new_name Name of the resource
         * @param new_price Price per unit
         */
        Resource(const std::string& new_name, size_t new_price);

        /**
         * @brief Addition operator for combining resources
         * @param other Another resource to add
         * @return New Resource object with combined values
         * @note Consumption and production are summed, price is the minimum of both
         */
        Resource operator+(const Resource& other) const;

        /**
         * @brief Assignment operator
         * @param other Resource to assign from
         * @return Reference to this object
         */
        Resource& operator=(const Resource& other) = default;

        /**
         * @brief Multiplication assignment operator
         * @param multiplier Multiplier value
         * @return Reference to this object
         * @note Multiplies both consumption and production by the multiplier
         */
        Resource& operator*=(size_t multiplier);

        /**
         * @brief Three-way comparison operator (spaceship operator)
         * @param other Another resource to compare with
         * @return std::weak_ordering comparison result based on resource names
         */
        std::weak_ordering operator<=>(const Resource& other) const noexcept;

        /**
         * @brief Equality comparison operator
         * @param other Another resource to compare with
         * @return true if resources have the same name, false otherwise
         * @note Uses the same comparison logic as the spaceship operator
         */
        bool operator==(const Resource& other) const noexcept;

        /**
         * @brief Calculates the weekly profit for this resource
         * @return Weekly profit calculated as (production - consumption) * price * 7
         */
        long long profit() const noexcept;

        /**
         * @brief Gets the resource name
         * @return Constant reference to the resource name
         */
        const std::string& getName() const noexcept;

        /**
         * @brief Gets the consumption rate
         * @return Consumption rate
         */
        size_t getConsumption() const noexcept;

        /**
         * @brief Gets the production rate
         * @return Production rate
         */
        size_t getProduction() const noexcept;

        /**
         * @brief Gets the price per unit
         * @return Price per unit
         */
        size_t getPrice() const noexcept;

        /**
         * @brief Sets the name of the resource
         * @param new_name New name for the resource
         * @throws std::invalid_argument if new_name is empty
         *
         * Validates that the new name is not empty before assigning it
         * to the resource. Ensures resource always has a non-empty name.
         */
        void setName(const std::string& new_name);

        /**
         * @brief Sets the consumption rate of the resource
         * @param new_consumption New consumption rate value
         */
        void setConsumption(size_t new_consumption);

        /**
         * @brief Sets the production rate of the resource
         * @param new_production New production rate value
         */
        void setProduction(size_t new_production);

        /**
         * @brief Sets the price per unit of the resource
         * @param new_price New price value
         */
        void setPrice(size_t new_price);
    };

    /**
     * @brief Stream extraction operator for Resource
     * @param in Input stream to read from
     * @param res Resource object to populate with read data
     * @return Reference to the input stream
     *
     * Reads resource data from input stream in the format:
     * name consumption production price
     *
     * Validates that name is not empty and all numeric values are non-negative.
     * Sets failbit on the stream if validation fails.
     * Uses the resource's setter methods to ensure proper validation.
     */
    std::istream& operator>>(std::istream& in, Resource& res);

    /**
     * @brief Stream insertion operator for Resource
     * @param out Output stream
     * @param res Resource object to output
     * @return Reference to the output stream
     * @note Output format: name consumption production price
     */
    std::ostream& operator<<(std::ostream& out, const Resource& res);

}
#endif