#pragma once

#include <string>

class IOperacoesCarrinho {
public:
    virtual ~IOperacoesCarrinho() = default;

    virtual bool adicionarItem(const std::string& nome, double preco, int qtd) = 0;
    virtual bool removerItem(const std::string& nome) = 0;
    virtual double consultarTotal() const = 0;
    virtual void exibirCarrinho() const = 0;
};
