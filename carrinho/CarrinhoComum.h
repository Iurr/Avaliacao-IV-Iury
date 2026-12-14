#pragma once

#include <string>

#include "Carrinho.h"

class CarrinhoComum : public Carrinho {
public:
    CarrinhoComum(const std::string& codigo, const std::string& cliente, int limiteItens);

    bool adicionarItem(const std::string& nome, double preco, int qtd) override;
    void exibirCarrinho() const override;
    std::string getTipo() const override;

private:
    int limiteItens;
};
