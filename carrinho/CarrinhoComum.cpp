#include "CarrinhoComum.h"

#include <iostream>

#include "Util.h"

CarrinhoComum::CarrinhoComum(const std::string& codigo, const std::string& cliente, int limiteItens)
    : Carrinho(codigo, cliente), limiteItens(limiteItens) {}

bool CarrinhoComum::adicionarItem(const std::string& nome, double preco, int qtd) {
    if (qtd > 0 && quantidadeTotalItens() + qtd > limiteItens) {
        registrar("Adicao recusada (limite de " + std::to_string(limiteItens) + " itens): " + nome);
        std::cout << "Limite de itens do carrinho comum atingido.\n";
        return false;
    }
    return inserirItem(nome, preco, qtd);
}

void CarrinhoComum::exibirCarrinho() const {
    exibirDadosBasicos();
    std::cout << "Itens no carrinho: " << quantidadeTotalItens() << " de " << limiteItens << "\n"
              << "Total: " << util::formatarMoeda(consultarTotal()) << "\n";
}

std::string CarrinhoComum::getTipo() const {
    return "Comum";
}
