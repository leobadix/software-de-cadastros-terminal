#include "Util.hpp"

#include <cctype>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>

// Funções de teclado:
static std::string lerLinha(const std::string& mensagem) {
    std::string linha;
    std::cout << mensagem;

    if (!std::getline(std::cin, linha)) {
        // teclado fechado encerra o programa
        std::cout << "\n\nEntrada encerrada. Saindo...\n";
        std::exit(0);
    }
    return linha;
}

std::string lerTexto(const std::string& mensagem) {
    std::string texto = lerLinha(mensagem);
    while (texto.empty()) {
        std::cout << "\nO texto não pode ficar vazio.\n";
        texto = lerLinha(mensagem);
    }
    return texto;
}

int lerInteiro(const std::string& mensagem) {

    while (true) {
        std::string linha = lerLinha(mensagem);
        try {
            int valor = std::stoi(linha);   // tenta converter para inteiro
            return valor;

        } catch (...) {}
        std::cout << "Entrada inválida. Digite um número inteiro.\n";
    }
}

double lerDecimal(const std::string& mensagem) {
    
    while (true) {
        std::string linha = lerLinha(mensagem);
        for (char& c : linha) {  // aceita "2,50" e "2.50"
            if (c == ',') {
                c = '.';
            }
        }
        try {
            double valor = std::stod(linha);
            if (valor >= 0) {
                return valor;
            }

        } catch (...) {}
        std::cout << "Valor inválido.\n";
    }
}

bool confirmar(const std::string& pergunta) {
    std::cout << pergunta << '\n'
              << "  1. Sim\n"
              << "  2. Não\n";

    while (true) {
        int opcao = lerInteiro("> ");

        if (opcao == 1) {
            return true;
        }
        if (opcao == 2) {
            return false;
        }
        std::cout << "Opção inválida!\n";
    }
}

void mostrarCaminho(const std::string& caminho) {
    std::cout << "(" << caminho << ")\n\n";
}

// Função para buscas:
std::string minusculas(std::string texto) {
    for (char& c : texto) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return texto;
}

// Funções para a tabela:
int tamanhoUtf8(const std::string& texto) {
    int total = 0;
    for (char c : texto) {
        if ((static_cast<unsigned char>(c) & 0xC0) != 0x80) {   // colunas da tabela ficam alinhadas mesmo com acentos.
            total++;
        }
    }
    return total;
}

std::string preencher(const std::string& texto, int largura) {
    int faltam = largura - tamanhoUtf8(texto);
    if (faltam > 0) {
        return texto + std::string(faltam, ' ');
    }
    return texto;
}

std::string comZeros(int valor, int largura) {
    std::ostringstream saida;
    saida << std::setw(largura) << std::setfill('0') << valor;
    return saida.str();
}

std::string formatarPreco(double valor) {
    std::ostringstream saida;
    saida << std::fixed << std::setprecision(2) << valor;
    return saida.str();
}

std::string formatarQuantidade(double quantidade, bool porPeso) {
    if (!porPeso) {
        return comZeros(static_cast<int>(quantidade), 2);
    }

    // peso: até 3 casas decimais, sem zeros sobrando (0.500 -> 0.5, 2.000 -> 2)
    std::ostringstream saida;
    saida << std::fixed << std::setprecision(3) << quantidade;
    std::string texto = saida.str();

    while (texto.back() == '0') {
        texto.pop_back();
    }
    if (texto.back() == '.') {
        texto.pop_back();
    }
    return texto;
}

// Função para evitar erro de ponto flutuante:
double arredondar(double valor) {
    return std::round(valor * 100.0) / 100.0;
}
