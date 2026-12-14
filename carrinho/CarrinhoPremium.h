#pragma once

#include <string>

#include "Carrinho.h"
#include "IDesconto.h"

class CarrinhoPremium : public Carrinho, public IDesconto {
public:
    CarrinhoPremium(const std::string& codigo, const std::string& cliente, double taxaDesconto);

    bool adicionarItem(const std::string& nome, double preco, int qtd) override;
    void aplicarDesconto() override;
    void exibirCarrinho() const override;
    std::string getTipo() const override;

protected:
    double calcularTotal() const override;

private:
    double taxaDesconto;
    bool descontoAplicado;
};
