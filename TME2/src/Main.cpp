
#include "Box.h"
#include <iostream>

namespace tme2
{

    Box testFunction(Box ab)
    {
        std::cerr << "  + testFunction() called." << std::endl;

        Box area("area", 0, 0, 15, 50);

        if (area.intersect(ab))
        {
            std::cerr << "  | Intersection between:" << std::endl;
            std::cerr << "  |     " << area << std::endl;
            std::cerr << "  |     " << ab << std::endl;
            std::cerr << "  | Gives:" << std::endl;
            std::cerr << "  |     " << (area && ab) << std::endl; // simplification inutile grace a la surcharge de l'operateur
        }
        else
        {
            std::cout << "   No Intersection" << std::endl;
        }

        return ab;
    }

} // namespace tme2

int main()
{
    using namespace tme2;

    {
        Box b0;
        Box b1("b1", 15, 10, 30, 20);

        // Test 1
        std::cerr << "\nTest 1: ";
        b1.print(std::cerr);
        std::cerr << std::endl;

        testFunction(b1);

        // Test 2
        b1.inflate(5, 5, 5, 5);

        std::cerr << "\nTest 2: ";
        b1.print(std::cerr);
        std::cerr << std::endl;

        testFunction(b1);

        // Test 3
        std::cerr << "\nTest 3" << std::endl;

        std::cerr << "+ Box \"" << b1.getName() << "\" empty: "
                  << std::boolalpha << b1.isEmpty() << std::endl;

        std::cerr << "| Box \"" << b1.getName() << "\" width: "
                  << b1.getWidth() << std::endl;

        std::cerr << "| Box \"" << b1.getName() << "\" height: "
                  << b1.getHeight() << std::endl;

        b1.inflate(-11);

        std::cerr << "+ Box \"" << b1.getName() << "\" empty: "
                  << std::boolalpha << b1.isEmpty()
                  << " (inflated -11)" << std::endl;

        std::cerr << "| Box \"" << b1.getName() << "\" width: "
                  << b1.getWidth() << std::endl;

        std::cerr << "| Box \"" << b1.getName() << "\" height: "
                  << b1.getHeight() << std::endl;

        std::cerr << "Allocateds : " << Box::getAllocateds() << std::endl;
    }

    return 0;
}
