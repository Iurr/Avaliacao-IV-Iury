#include <iostream>

#include "Loja.h"
#include "Util.h"

int main() {
    Loja loja;

    try {
        loja.executar();
    } catch (const FimDeEntrada&) {
        std::cout << "\nEntrada encerrada. Ate logo!\n";
    }

    return 0;
}
