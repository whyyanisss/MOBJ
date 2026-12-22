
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
        Cell* cell =  new Cell("Cell") ;

        Term* termA = new Term(cell, "termA", Term::Direction::In);
        Term* termB = new Term(cell, "termB", Term::Direction::Out);
        Term* termC = new Term(cell, "termC", Term::Direction::In);
        Net* net = new Net(cell, "net", Term::Type::External);

        termA -> setNet("net");
        std::cout << "A: setNet()" << std::endl;
        std::cout << "TermA node id : " << termA -> getNode()-> getId() << std::endl;

        termB -> setNet("net");
        std::cout << "B: setNet()" << std::endl;
        std::cout << "TermB node id : " << termB -> getNode()->getId() << std::endl;

        termA -> setNet(nullptr);
        std::cout << "A: remove net" << std::endl;
        if( termA -> getNet() == nullptr)
            std::cout << "TermA node disconnected"<< std::endl;
        
        termC -> setNet("net");
        std::cout << "C: setNet()" << std::endl;
        std::cout << "TermC node id : " << termC -> getNode()->getId() << std::endl;

        termA -> setNet("net");
        std::cout << "A: setNet()" << std::endl;
        std::cout << "TermA node id : " << termA -> getNode()-> getId() << std::endl;

        delete cell;
        return 0;    
    }

