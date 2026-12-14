#include "Loja.h"

#include <iostream>

#include "CarrinhoComum.h"
#include "CarrinhoPremium.h"
#include "IDesconto.h"
#include "Util.h"

namespace {

constexpr double precoMaximo = 1000000.0;
constexpr int quantidadeMaxima = 1000;
constexpr int limiteMaximoItens = 1000;

}  // namespace

void Loja::executar() {
    int opcao = 0;
    do {
        exibirMenu();
        opcao = util::lerInteiro("Opcao: ", 0, 9);

        switch (opcao) {
            case 1: cadastrarCarrinho(); break;
            case 2: adicionarItem(); break;
            case 3: removerItem(); break;
            case 4: consultarTotal(); break;
            case 5: aplicarDesconto(); break;
            case 6: exibirCarrinho(); break;
            case 7: listarCarrinhos(); break;
            case 8: exibirHistoricoCarrinho(); break;
            case 9: exibirHistoricoGeral(); break;
            case 0: std::cout << "Encerrando o programa...\n"; break;
        }
    } while (opcao != 0);
}

Carrinho* Loja::buscarCarrinho(const std::string& codigo) const {
    for (const auto& carrinho : carrinhos) {
        if (carrinho->getCodigo() == codigo) {
            return carrinho.get();
        }
    }
    return nullptr;
}

Carrinho* Loja::selecionarCarrinho(const std::string& operacao) {
    if (carrinhos.empty()) {
        std::cout << "Nenhum carrinho cadastrado.\n";
        registrar(operacao + ": recusada (nenhum carrinho cadastrado)");
        return nullptr;
    }

    std::string codigo = util::lerTexto("Codigo do carrinho: ");
    Carrinho* carrinho = buscarCarrinho(codigo);
    if (carrinho == nullptr) {
        std::cout << "Carrinho nao encontrado.\n";
        registrar(operacao + ": carrinho " + codigo + " inexistente");
    }
    return carrinho;
}

void Loja::registrar(const std::string& descricao) {
    historicoGeral.push_back(descricao);
}

void Loja::exibirMenu() const {
    std::cout << "\n===== CARRINHO DE COMPRAS =====\n"
              << "1 - Cadastrar carrinho\n"
              << "2 - Adicionar produto\n"
              << "3 - Remover produto\n"
              << "4 - Consultar total\n"
              << "5 - Aplicar desconto (premium)\n"
              << "6 - Exibir carrinho\n"
              << "7 - Listar carrinhos\n"
              << "8 - Historico do carrinho\n"
              << "9 - Historico geral\n"
              << "0 - Sair\n";
}

void Loja::cadastrarCarrinho() {
    int tipo = util::lerInteiro("Tipo de carrinho (1 - Comum, 2 - Premium): ", 1, 2);
    std::string codigo = util::lerTexto("Codigo do carrinho: ");

    if (buscarCarrinho(codigo) != nullptr) {
        std::cout << "Ja existe um carrinho com esse codigo.\n";
        registrar("Cadastro recusado: codigo " + codigo + " ja existe");
        return;
    }

    std::string cliente = util::lerTexto("Cliente: ");

    if (tipo == 1) {
        int limite = util::lerInteiro("Limite de itens: ", 1, limiteMaximoItens);
        carrinhos.push_back(std::make_unique<CarrinhoComum>(codigo, cliente, limite));
    } else {
        double taxa = util::lerReal("Taxa de desconto (%): ", 0.01, 100.0);
        carrinhos.push_back(std::make_unique<CarrinhoPremium>(codigo, cliente, taxa));
    }

    registrar("Carrinho " + codigo + " (" + carrinhos.back()->getTipo() + ") cadastrado para " + cliente);
    std::cout << "Carrinho cadastrado com sucesso.\n";
}

void Loja::adicionarItem() {
    Carrinho* carrinho = selecionarCarrinho("Adicionar produto");
    if (carrinho == nullptr) {
        return;
    }

    std::string nome = util::lerTexto("Nome do produto: ");
    double preco = util::lerReal("Preco unitario (R$): ", 0.01, precoMaximo);
    int qtd = util::lerInteiro("Quantidade: ", 1, quantidadeMaxima);

    bool adicionado = carrinho->adicionarItem(nome, preco, qtd);
    registrar("Carrinho " + carrinho->getCodigo() + ": adicionar " + nome + " x" + std::to_string(qtd) +
              (adicionado ? " realizado" : " recusado"));
}

void Loja::removerItem() {
    Carrinho* carrinho = selecionarCarrinho("Remover produto");
    if (carrinho == nullptr) {
        return;
    }

    std::string nome = util::lerTexto("Nome do produto a remover: ");

    bool removido = carrinho->removerItem(nome);
    registrar("Carrinho " + carrinho->getCodigo() + ": remover " + nome +
              (removido ? " realizado" : " recusado"));
}

void Loja::consultarTotal() {
    Carrinho* carrinho = selecionarCarrinho("Consultar total");
    if (carrinho == nullptr) {
        return;
    }

    double total = carrinho->consultarTotal();
    std::cout << "Total atual: " << util::formatarMoeda(total) << "\n";
    registrar("Carrinho " + carrinho->getCodigo() + ": total consultado (" + util::formatarMoeda(total) + ")");
}

void Loja::aplicarDesconto() {
    Carrinho* carrinho = selecionarCarrinho("Aplicar desconto");
    if (carrinho == nullptr) {
        return;
    }

    IDesconto* desconto = dynamic_cast<IDesconto*>(carrinho);
    if (desconto == nullptr) {
        std::cout << "Desconto so pode ser aplicado em carrinho Premium.\n";
        registrar("Carrinho " + carrinho->getCodigo() + ": desconto recusado (carrinho " +
                  carrinho->getTipo() + ")");
        return;
    }

    double antes = carrinho->consultarTotal();
    desconto->aplicarDesconto();
    double depois = carrinho->consultarTotal();

    if (depois < antes) {
        registrar("Carrinho " + carrinho->getCodigo() + ": desconto aplicado (de " +
                  util::formatarMoeda(antes) + " para " + util::formatarMoeda(depois) + ")");
    } else {
        registrar("Carrinho " + carrinho->getCodigo() + ": desconto sem efeito");
    }
}

void Loja::exibirCarrinho() {
    Carrinho* carrinho = selecionarCarrinho("Exibir carrinho");
    if (carrinho == nullptr) {
        return;
    }

    carrinho->exibirCarrinho();
    registrar("Carrinho " + carrinho->getCodigo() + ": exibido");
}

void Loja::listarCarrinhos() {
    if (carrinhos.empty()) {
        std::cout << "Nenhum carrinho cadastrado.\n";
        registrar("Listar carrinhos: nenhum carrinho cadastrado");
        return;
    }

    for (const auto& carrinho : carrinhos) {
        std::cout << "------------------------\n";
        carrinho->exibirCarrinho();
    }
    std::cout << "------------------------\n";
    registrar("Listar carrinhos: " + std::to_string(carrinhos.size()) + " carrinho(s) exibido(s)");
}

void Loja::exibirHistoricoCarrinho() {
    Carrinho* carrinho = selecionarCarrinho("Historico do carrinho");
    if (carrinho == nullptr) {
        return;
    }

    carrinho->exibirHistorico();
}

void Loja::exibirHistoricoGeral() const {
    std::cout << "----- Historico geral -----\n";
    if (historicoGeral.empty()) {
        std::cout << "Nenhuma operacao registrada.\n";
        return;
    }
    for (std::size_t i = 0; i < historicoGeral.size(); ++i) {
        std::cout << i + 1 << ") " << historicoGeral[i] << "\n";
    }
}
