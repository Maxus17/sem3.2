#ifndef TABLERES_H
#define TABLERES_H

#include "resource.h"

namespace TableOfResources
{
    /**
     * @enum Status
     * @brief Represents the fill status of a resource table
     */
    enum Status
    {
        EMPTY,  ///< Table is completely empty
        PARTLY, ///< Table is partially filled
        FULL    ///< Table is completely filled
    };

    /**
     * @class TableRes
     * @brief Manages a collection of Resource objects in a sorted table
     *
     * The TableRes class provides functionality to store, manage, and manipulate
     * a collection of Resource objects. The table maintains resources sorted by name
     * and supports various operations including addition, deletion, and modification.
     */
    class TableRes
    {
    private:
        size_t len = 0;         ///< Total length (capacity) of the table
        size_t filled = 0;      ///< Number of currently filled slots
        Resource* resources = nullptr; ///< Dynamic array of resources

        /**
         * @brief Finds the index of a resource by name in the sorted table
         * @param name Name of the resource to find
         * @return size_t Index of the resource in the resources array
         * @throws std::invalid_argument if resource with given name is not found
         *
         * Uses binary search (std::lower_bound) for efficient lookup in the sorted array.
         * The table must be sorted by resource name for correct operation.
         * Comparison is case-sensitive and requires exact name match.
         */
        size_t findId(const std::string& name) const;

        /**
         * @brief Resizes the resource array to new length
         * @param table Source table to copy from
         * @param new_len New length for the array
         * @throws std::exception if memory allocation or copy fails
         */
        void recreateArray(const TableRes& table, size_t new_len);

    public:
        /**
         * @brief Default constructor
         */
        TableRes() = default;

        /**
         * @brief Copy constructor
         * @param other Table to copy from
         */
        TableRes(const TableRes& other);

        /**
         * @brief Move constructor
         * @param other Table to move from
         */
        TableRes(TableRes&& other) noexcept;

        /**
         * @brief Destructor
         */
        ~TableRes();

        /**
         * @brief Adds a resource to the table
         * @param new_resource Resource to add
         * @return Reference to this table
         * @note Maintains sorted order by resource name
         */
        TableRes& operator+=(const Resource& new_resource);

        /**
         * @brief Copy assignment operator
         * @param other Table to assign from
         * @return Reference to this table
         */
        TableRes& operator=(const TableRes& other);

        /**
         * @brief Move assignment operator
         * @param other Table to move from
         * @return Reference to this table
         */
        TableRes& operator=(TableRes&& other) noexcept;

        /**
         * @brief Access resource by name
         * @param name Name of the resource to access
         * @return Reference to the resource
         * @throws std::invalid_argument if resource not found
         */
        Resource& operator[](const std::string& name);

        /**
          * @brief Access resource by name (const version)
          * @param name Name of the resource to access
          * @return Constant reference to the resource
          * @throws std::invalid_argument if resource not found
          * @note Returns const reference to prevent modification of the resource
          */
        const Resource& operator[](const std::string& name) const;

        /**
         * @brief Multiplies all resources in the table by a factor
         * @param multiplier Multiplication factor
         * @return Reference to this table
         */
        TableRes operator*(size_t multiplier) const;

        /**
         * @brief Gets the fill status of the table
         * @return Status indicating if table is empty, partly filled, or full
         */
        Status TableStatus() const noexcept;

        /**
         * @brief Deletes a resource from the table by name
         * @param name Name of the resource to delete
         * @return Reference to this table
         * @throws std::invalid_argument if resource not found
         */
        void deleteResource(const std::string& name);

        /**
         * @brief Calculates total weekly profit for all resources
         * @return Sum of weekly profits for all resources
         */
        long long totalProfit() const noexcept;

        /**
         * @brief Renames a resource and maintains sorted order
         * @param old_name Current name of the resource
         * @param new_name New name for the resource
         * @return Reference to this table
         * @throws std::invalid_argument if resource not found
         */
        void renameResource(const std::string& old_name, const std::string& new_name);

        /**
         * @brief Gets the array of resources
         * @return Pointer to the resource array
         */
        Resource* getResources() const noexcept;

        /**
         * @brief Gets the number of filled slots
         * @return Number of resources currently in the table
         */
        size_t getFilled() const noexcept;

        /**
         * @brief Gets the total table capacity
         * @return Total length (capacity) of the table
         */
        size_t getLength() const noexcept;

        /**
         * @brief Sets the table length (resizes the array)
         * @param new_len New length for the table
         * @throws std::invalid_argument if new length is invalid
         */
        void setLength(int new_len);
    };

    /**
     * @brief Stream extraction operator for TableRes
     * @param in Input stream
     * @param table Table object to read into
     * @return Reference to the input stream
     * @note Expected format: length followed by resource data
     */
    std::istream& operator>>(std::istream& in, TableRes& table);

    /**
     * @brief Stream insertion operator for TableRes
     * @param out Output stream
     * @param table Table object to output
     * @return Reference to the output stream
     * @note Outputs table header and all resources in formatted manner
     */
    std::ostream& operator<<(std::ostream& out, const TableRes& table);
}
#endif