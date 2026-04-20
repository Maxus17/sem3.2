#define _CRTDBG_MAP_ALLOC
#include "menu.h"
#include "inp.h"
#include <cstdlib> 
#include <crtdbg.h>

#ifdef _DEBUG
#define DBG_NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ )
#define new DBG_NEW
#endif

using namespace Menu;

int main()
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
    TableRes table;

    try
    {
        int ent = -1;

        while (ent != 13)
        {
            menuHelp();
            ent = input();

            switch (ent)
            {
            case 1:
                addResourceToTable(table);
                break;
            case 2:
                deleteResourceFromTable(table);
                break;
            case 3:
                renameResourceInTable(table);
                break;
            case 4:
                checkTableStatus(table);
                break;
            case 5:
                calculateTotalProfit(table);
                break;
            case 6:
                multiplyResources(table);
                break;
            case 7:
                findElementByName(table);
                break;
            case 8:
                combineTwoResources(table);
                break;
            case 9:
                calculateProfit(table);
                break;
            case 10:
                changeConsumption(table);
                break;
            case 11:
                changeProduction(table);
                break;
            case 12:
                changePrice(table);
                break;
            case 13:
                std::cout << "Exiting..." << std::endl;
                break;
            default:
                std::cout << "Unknown command\n" << std::endl;
                break;
            }
        }
    }
    catch (const std::exception& e)
    {
        std::cout << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}