#include "Util.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {

const char* const caracteresNumericos = "0123456789.+-";

std::string aparar(const std::string& texto) {
    const char* espacos = " \t\r\n";
    std::size_t inicio = texto.find_first_not_of(espacos);
    if (inicio == std::string::npos) {
        return "";
    }
    std::size_t fim = texto.find_last_not_of(espacos);
    return texto.substr(inicio, fim - inicio + 1);
}

std::string lerLinha(const std::string& mensagem) {
    std::cout << mensagem;
    std::string linha;
    if (!std::getline(std::cin, linha)) {
        throw FimDeEntrada();
    }
    return aparar(linha);
}

std::string formatar(double valor, int casas) {
    std::ostringstream saida;
    saida << std::fixed << std::setprecision(casas) << valor;
    std::string texto = saida.str();
    std::replace(texto.begin(), texto.end(), '.', ',');
    return texto;
}

bool converterInteiro(const std::string& texto, int& valor) {
    if (texto.empty() || texto.find_first_not_of(caracteresNumericos) != std::string::npos) {
        return false;
    }
    try {
        std::size_t posicao = 0;
        valor = std::stoi(texto, &posicao);
        return posicao == texto.size();
    } catch (const std::exception&) {
        return false;
    }
}

bool converterReal(std::string texto, double& valor) {
    std::replace(texto.begin(), texto.end(), ',', '.');
    if (texto.empty() || texto.find_first_not_of(caracteresNumericos) != std::string::npos) {
        return false;
    }
    try {
        std::size_t posicao = 0;
        valor = std::stod(texto, &posicao);
        return posicao == texto.size() && std::isfinite(valor);
    } catch (const std::exception&) {
        return false;
    }
}

}  // namespace

namespace util {

std::string formatarMoeda(double valor) {
    return "R$ " + formatar(valor, 2);
}

std::string formatarPercentual(double valor) {
    return formatar(valor, 2) + "%";
}

std::string lerTexto(const std::string& mensagem) {
    while (true) {
        std::string texto = lerLinha(mensagem);
        if (!texto.empty()) {
            return texto;
        }
        std::cout << "Este campo nao pode ficar vazio.\n";
    }
}

int lerInteiro(const std::string& mensagem, int minimo, int maximo) {
    while (true) {
        int valor = 0;
        if (converterInteiro(lerLinha(mensagem), valor) && valor >= minimo && valor <= maximo) {
            return valor;
        }
        std::cout << "Valor invalido. Digite um numero inteiro entre " << minimo << " e " << maximo << ".\n";
    }
}

double lerReal(const std::string& mensagem, double minimo, double maximo) {
    while (true) {
        double valor = 0.0;
        if (converterReal(lerLinha(mensagem), valor) && valor >= minimo && valor <= maximo) {
            return valor;
        }
        std::cout << "Valor invalido. Digite um numero entre " << formatar(minimo, 2) << " e "
                  << formatar(maximo, 2) << ".\n";
    }
}

}  // namespace util
