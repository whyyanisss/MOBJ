
#include <iostream>
#include  "Cell.h"
#include  "Term.h"
#include  "Net.h"
#include  "Instance.h"

using namespace Netlist ;
    int main()
    {
        std::cout << "Compiled succesefully !" << std::endl;

        //Crée une Cell + 2 Term + 1 Net
        Cell cell = Cell("Cell") ;
        Cell* cell_ptr = &cell;

        Term termA = Term(cell_ptr, "termA", Term::Direction::In);
        Term termB = Term(cell_ptr, "termB", Term::Direction::Out);
        Net net = Net(cell_ptr, "net", Term::Type::External);

        termA.setNet("net");
        std::cout << "A: setNet()" << std::endl;
        std::cout << "TermA node id : " << termA.getNode()->getId() << std::endl;

        termB.setNet("net");
        std::cout << "B: setNet()" << std::endl;
        std::cout << "TermB node id : " << termB.getNode()->getId() << std::endl;

        termA.setNet(nullptr);
        std::cout << "A: remove net" << std::endl;
        if( termA.getNet() == nullptr)
            std::cout << "TermA node disconnected"<< std::endl;
        
        termA.setNet("net");
        std::cout << "A: setNet()" << std::endl;
        std::cout << "TermA node id : " << termA.getNode()->getId() << std::endl;

        return 0;    
    }

