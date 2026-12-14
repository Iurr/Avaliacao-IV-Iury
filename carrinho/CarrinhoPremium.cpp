#include "CarrinhoPremium.h"

#include <iostream>

#include "Util.h"

CarrinhoPremium::CarrinhoPremium(const std::string& codigo, const std::string& cliente,
                                 double taxaDesconto)
    : Carrinho(codigo, cliente), taxaDesconto(taxaDesconto), descontoAplicado(false) {}

bool CarrinhoPremium::adicionarItem(const std::string& nome, double preco, int qtd) {
    return inserirItem(nome, preco, qtd);
}

void CarrinhoPremium::aplicarDesconto() {
    if (descontoAplicado) {
        registrar("Desconto ignorado (ja aplicado)");
        std::cout << "O desconto ja foi aplicado neste carrinho.\n";
        return;
    }
    if (calcularSubtotal() <= 0.0) {
        registrar("Desconto sem efeito (carrinho vazio)");
        std::cout << "Carrinho vazio: nao ha o que descontar.\n";
        return;
    }

    descontoAplicado = true;
    atualizarTotal();
    registrar("Desconto de " + util::formatarPercentual(taxaDesconto) + " aplicado");
    std::cout << "Desconto aplicado! Novo total: " << util::formatarMoeda(consultarTotal()) << "\n";
}

void CarrinhoPremium::exibirCarrinho() const {
    exibirDadosBasicos();
    std::cout << "Desconto premium: " << util::formatarPercentual(taxaDesconto)
              << (descontoAplicado ? " (aplicado)" : " (ainda nao aplicado)") << "\n";
    if (descontoAplicado) {
        std::cout << "Subtotal: " << util::formatarMoeda(calcularSubtotal()) << "\n";
    }
    std::cout << "Total: " << util::formatarMoeda(consultarTotal()) << "\n";
}

std::string CarrinhoPremium::getTipo() const {
    return "Premium";
}

double CarrinhoPremium::calcularTotal() const {
    double subtotal = calcularSubtotal();
    if (descontoAplicado) {
        return subtotal * (1.0 - taxaDesconto / 100.0);
    }
    return subtotal;
}
