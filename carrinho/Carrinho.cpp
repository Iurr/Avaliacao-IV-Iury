#include "Carrinho.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iostream>

#include "Util.h"

namespace {

bool mesmoNome(const std::string& a, const std::string& b) {
    return a.size() == b.size() &&
           std::equal(a.begin(), a.end(), b.begin(), [](char x, char y) {
               return std::tolower(static_cast<unsigned char>(x)) ==
                      std::tolower(static_cast<unsigned char>(y));
           });
}

bool mesmoPreco(double a, double b) {
    return std::fabs(a - b) < 0.005;
}

}  // namespace

Carrinho::Carrinho(const std::string& codigo, const std::string& cliente)
    : codigo(codigo), cliente(cliente), total(0.0) {
    registrar("Carrinho criado para " + cliente);
}

bool Carrinho::removerItem(const std::string& nome) {
    auto item = std::find_if(itens.begin(), itens.end(),
                             [&](const Item& i) { return mesmoNome(i.nome, nome); });

    if (item == itens.end()) {
        registrar("Remocao recusada (" + nome + " nao esta no carrinho)");
        std::cout << "Produto nao encontrado no carrinho.\n";
        return false;
    }

    std::string removido = item->nome + " x" + std::to_string(item->quantidade);
    itens.erase(item);
    atualizarTotal();
    registrar("Removido: " + removido);
    std::cout << "Produto removido com sucesso.\n";
    return true;
}

double Carrinho::consultarTotal() const {
    return total;
}

const std::string& Carrinho::getCodigo() const {
    return codigo;
}

const std::string& Carrinho::getCliente() const {
    return cliente;
}

int Carrinho::quantidadeTotalItens() const {
    int soma = 0;
    for (const Item& item : itens) {
        soma += item.quantidade;
    }
    return soma;
}

void Carrinho::exibirHistorico() const {
    std::cout << "----- Historico do carrinho " << codigo << " -----\n";
    for (std::size_t i = 0; i < historico.size(); ++i) {
        std::cout << i + 1 << ") " << historico[i] << "\n";
    }
}

bool Carrinho::inserirItem(const std::string& nome, double preco, int qtd) {
    if (nome.empty() || preco <= 0.0 || qtd <= 0) {
        registrar("Adicao recusada (dados do item invalidos)");
        std::cout << "Dados do item invalidos.\n";
        return false;
    }

    auto existente = std::find_if(itens.begin(), itens.end(),
                                  [&](const Item& i) { return mesmoNome(i.nome, nome); });

    if (existente != itens.end()) {
        if (!mesmoPreco(existente->preco, preco)) {
            registrar("Adicao recusada (" + nome + " ja esta no carrinho com outro preco)");
            std::cout << "Esse produto ja esta no carrinho com outro preco. Remova-o antes de adicionar de novo.\n";
            return false;
        }
        existente->quantidade += qtd;
    } else {
        itens.push_back({nome, preco, qtd});
    }

    atualizarTotal();
    registrar("Adicionado: " + nome + " x" + std::to_string(qtd) + " (" + util::formatarMoeda(preco) +
              " cada)");
    std::cout << "Produto adicionado com sucesso.\n";
    return true;
}

double Carrinho::calcularSubtotal() const {
    double soma = 0.0;
    for (const Item& item : itens) {
        soma += item.preco * item.quantidade;
    }
    return soma;
}

double Carrinho::calcularTotal() const {
    return calcularSubtotal();
}

void Carrinho::atualizarTotal() {
    total = calcularTotal();
}

void Carrinho::registrar(const std::string& descricao) {
    historico.push_back(descricao + " | total: " + util::formatarMoeda(total));
}

void Carrinho::exibirDadosBasicos() const {
    std::cout << "Tipo: Carrinho " << getTipo() << "\n"
              << "Codigo: " << codigo << "\n"
              << "Cliente: " << cliente << "\n";

    if (itens.empty()) {
        std::cout << "Itens: carrinho vazio\n";
        return;
    }

    std::cout << "Itens:\n";
    for (std::size_t i = 0; i < itens.size(); ++i) {
        const Item& item = itens[i];
        std::cout << "  " << i + 1 << ". " << item.nome << " | " << item.quantidade << " x "
                  << util::formatarMoeda(item.preco) << " = "
                  << util::formatarMoeda(item.preco * item.quantidade) << "\n";
    }
}
