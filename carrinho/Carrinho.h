#pragma once

#include <string>
#include <vector>

#include "IOperacoesCarrinho.h"

class Carrinho : public IOperacoesCarrinho {
public:
    Carrinho(const std::string& codigo, const std::string& cliente);
    ~Carrinho() override = default;

    bool adicionarItem(const std::string& nome, double preco, int qtd) override = 0;
    bool removerItem(const std::string& nome) override;
    double consultarTotal() const override;

    virtual std::string getTipo() const = 0;
    const std::string& getCodigo() const;
    const std::string& getCliente() const;
    int quantidadeTotalItens() const;
    void exibirHistorico() const;

protected:
    bool inserirItem(const std::string& nome, double preco, int qtd);
    double calcularSubtotal() const;
    virtual double calcularTotal() const;
    void atualizarTotal();
    void registrar(const std::string& descricao);
    void exibirDadosBasicos() const;

private:
    struct Item {
        std::string nome;
        double preco;
        int quantidade;
    };

    std::string codigo;
    std::string cliente;
    double total;
    std::vector<Item> itens;
    std::vector<std::string> historico;
};
