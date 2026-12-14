#pragma once

#include <stdexcept>
#include <string>

class FimDeEntrada : public std::runtime_error {
public:
    FimDeEntrada() : std::runtime_error("fim da entrada") {}
};

namespace util {

std::string formatarMoeda(double valor);
std::string formatarPercentual(double valor);

std::string lerTexto(const std::string& mensagem);
int lerInteiro(const std::string& mensagem, int minimo, int maximo);
double lerReal(const std::string& mensagem, double minimo, double maximo);

}  // namespace util
