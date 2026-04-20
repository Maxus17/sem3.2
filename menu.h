#ifndef MENU_H
#define MENU_H

#include "tableres.h"

using namespace TableOfResources;

/**
 * @namespace Menu
 * @brief Namespace containing menu functions for resource table management
 *
 * Provides a comprehensive set of menu operations for interacting with
 * resource tables including adding, deleting, modifying, and querying resources.
 */
namespace Menu
{
    /**
     * @brief Displays available menu options and operations
     *
     * Shows all available commands categorized into table operations
     * and resource-specific operations.
     */
    void menuHelp();

    /**
     * @brief Inputs resource data from user via standard input
     * @param resource Reference to Resource object to populate with input data
     * @return bool true if input successful and valid, false if invalid input
     * @throws std::runtime_error on EOF or critical stream error
     *
     * Reads resource data in format: name consumption production price
     * Validates input and handles stream errors appropriately.
     */
    bool resourceInput(Resource& resource);

    /**
     * @brief Adds new resource to table with user input
     * @param table Reference to TableRes object to modify
     *
     * Prompts user for resource data and adds it to the table.
     * Initializes table if empty. Maintains sorted order by resource name.
     */
    void addResourceToTable(TableRes& table);

    /**
     * @brief Checks if table is empty and displays message
     * @param table Reference to TableRes object to check
     * @return bool true if table is empty, false otherwise
     */
    bool checkEmptyTable(const TableRes& table);

    /**
     * @brief Deletes resource from table by name
     * @param table Reference to TableRes object to modify
     *
     * Prompts user for resource name and removes it from the table.
     * Uses binary search (findId) for efficient resource lookup.
     */
    void deleteResourceFromTable(TableRes& table);

    /**
     * @brief Renames existing resource in table
     * @param table Reference to TableRes object to modify
     *
     * Prompts user for old and new resource names, then updates the resource.
     * Maintains sorted order of the table after renaming.
     * Uses binary search for efficient resource location.
     */
    void renameResourceInTable(TableRes& table);

    /**
     * @brief Displays table status and contents
     * @param table Reference to TableRes object to display
     *
     * Shows table fill status (EMPTY/PARTLY/FULL) and prints all resources
     * if table is not empty. Uses formatted output with headers.
     */
    void checkTableStatus(const TableRes& table);

    /**
     * @brief Calculates and displays total profitability of all resources
     * @param table Reference to TableRes object to calculate
     *
     * Computes sum of weekly profits for all resources in the table.
     * Profit is calculated as (production - consumption) * price * 7 days.
     * Returns result as long long to handle large values.
     */
    void calculateTotalProfit(const TableRes& table);

    /**
     * @brief Multiplies turnover of all resources by given multiplier
     * @param table Reference to TableRes object to modify
     *
     * Applies multiplier to consumption and production of all resources.
     * Prompts user for multiplier value (long long). Price remains unchanged.
     */
    void multiplyResources(TableRes& table);

    /**
     * @brief Finds and displays resource by name
     * @param table Reference to TableRes object to search
     *
     * Searches for resource by name and displays its details if found.
     * Uses binary search (findId) for efficient lookup in sorted table.
     */
    void findElementByName(const TableRes& table);

    /**
     * @brief Combines two resources with the same name into one resource
     * @param table Reference to TableRes object to modify
     *
     * Prompts user for two resource names, verifies both exist and have identical names,
     * then combines them by summing consumption and production while keeping
     * the minimum price. Deletes original resources and adds combined resource.
     * Uses efficient binary search for resource lookup.
     *
     * @throws std::invalid_argument if resources not found or have different names
     */
    void combineTwoResources(TableRes& table);

    /**
     * @brief Calculates and displays profitability for specific resource
     * @param table Reference to TableRes object containing the resource
     *
     * Prompts for resource name and calculates its weekly profit as long long.
     * Profit formula: (production - consumption) * price * 7
     * Uses binary search for efficient resource location.
     */
    void calculateProfit(const TableRes& table);

    /**
     * @brief Changes consumption value for specific resource
     * @param table Reference to TableRes object containing the resource
     *
     * Prompts for resource name and new consumption value (long long),
     * then updates the resource. Validates non-negative input.
     * Uses binary search for efficient resource location.
     */
    void changeConsumption(TableRes& table);

    /**
     * @brief Changes production value for specific resource
     * @param table Reference to TableRes object containing the resource
     *
     * Prompts for resource name and new production value (long long),
     * then updates the resource. Validates non-negative input.
     * Uses binary search for efficient resource location.
     */
    void changeProduction(TableRes& table);

    /**
     * @brief Changes price value for specific resource
     * @param table Reference to TableRes object containing the resource
     *
     * Prompts for resource name and new price value (long long),
     * then updates the resource. Validates non-negative input.
     * Uses binary search for efficient resource location.
     */
    void changePrice(TableRes& table);
}

#endif