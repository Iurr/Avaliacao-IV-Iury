#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Carrinho.h"

class Loja {
public:
    void executar();

private:
    std::vector<std::unique_ptr<Carrinho>> carrinhos;
    std::vector<std::string> historicoGeral;

    Carrinho* buscarCarrinho(const std::string& codigo) const;
    Carrinho* selecionarCarrinho(const std::string& operacao);
    void registrar(const std::string& descricao);

    void exibirMenu() const;
    void cadastrarCarrinho();
    void adicionarItem();
    void removerItem();
    void consultarTotal();
    void aplicarDesconto();
    void exibirCarrinho();
    void listarCarrinhos();
    void exibirHistoricoCarrinho();
    void exibirHistoricoGeral() const;
};
