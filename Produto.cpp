#include <cmath>
#include <iostream>

#include "Produto.hpp"
#include "Util.hpp"

// cada fatia vendida dá baixa de 150 g no estoque (medido em Kg)
static const double PESO_FATIA_KG = 0.15;

// margem para evitar erros de ponto flutuante ao comparar pesos
static const double TOLERANCIA = 1e-9;

// Produto (base)
Produto::Produto(const std::string& nomeProduto, const std::string& categoriaProduto,
                 const std::string& subcategoriaProduto, double estoqueInicial)
    : nome(nomeProduto), categoria(categoriaProduto), subcategoria(subcategoriaProduto), estoque(estoqueInicial) {}

const std::string& Produto::getNome() const { return nome; }
const std::string& Produto::getCategoria() const { return categoria; }
const std::string& Produto::getSubcategoria() const { return subcategoria; }
double Produto::getEstoque() const { return estoque; }

void Produto::baixarEstoque(double quantidade) {
    estoque -= quantidade;
    if (estoque < TOLERANCIA) {
        estoque = 0;
    }
}


// Preço Unitário
ProdutoUnitario::ProdutoUnitario(const std::string& nomeProduto, const std::string& categoriaProduto,
                                 const std::string& subcategoriaProduto, double precoUnidade, double estoqueInicial)
    : Produto(nomeProduto, categoriaProduto, subcategoriaProduto, estoqueInicial), preco(precoUnidade) {}

double ProdutoUnitario::getPreco() const { return preco; }

std::string ProdutoUnitario::descricaoPreco() const {
    return "R$" + formatarPreco(preco);
}

std::string ProdutoUnitario::textoEstoque(double quantidade) const {
    return std::to_string(static_cast<int>(std::round(quantidade))) + " un.";
}

ItemVenda ProdutoUnitario::vender(double disponivel) const {

    while (true) {
        int quantidade = lerInteiro("\nQual a quantidade (em unidades)? - 0 para uma consulta rápida: ");

        if (quantidade == 0) {
            std::cout << getNome() << " custa R$" << preco << " a unidade\n";

        } else if (quantidade > 0) {

            if (quantidade > disponivel + TOLERANCIA) {
                std::cout << "Estoque insuficiente! Disponível: " << textoEstoque(disponivel) << '\n';

            } else {
                std::cout << "\nAdicionado: " << quantidade << "x " << getNome() << " (R$" << quantidade * preco << ")\n";
                return ItemVenda(getNome(), getNome(), preco, quantidade, false, quantidade);
            }

        } else {
            std::cout << "Quantidade inválida!\n";
        }
    }
}


// Produto Pesável
ProdutoPesavel::ProdutoPesavel(const std::string& nomeProduto, const std::string& categoriaProduto,
                               const std::string& subcategoriaProduto, double precoDaFatia, double precoDoKg,
                               double estoqueInicialKg)
    : Produto(nomeProduto, categoriaProduto, subcategoriaProduto, estoqueInicialKg),
      precoFatia(precoDaFatia), precoKg(precoDoKg) {}

double ProdutoPesavel::getPrecoFatia() const { return precoFatia; }
double ProdutoPesavel::getPrecoKg() const { return precoKg; }

std::string ProdutoPesavel::descricaoPreco() const {
    return "R$" + formatarPreco(precoFatia) + " a fatia / R$" + formatarPreco(precoKg) + " o kg";
}

std::string ProdutoPesavel::textoEstoque(double quantidade) const {
    return formatarQuantidade(quantidade, true) + " kg";
}

ItemVenda ProdutoPesavel::vender(double disponivel) const {

    while (true) {
        std::cout << "\nDigite zero para consulta rápida:\n"
                  << "1. Por peso\n"
                  << "2. Por fatia\n";

        int modo = lerInteiro("> ");

        if (modo == 0) {
            std::cout << '\n' << getNome() << ": R$" << precoKg << " o kg | R$" << precoFatia << " a fatia\n";

        } else if (modo == 1) {
            double peso = lerDecimal("\nQual o peso desejado (em Kgs)? ");
            peso = std::round(peso * 1000.0) / 1000.0;  // precisão de gramas

            if (peso > 0) {
                
                if (peso > disponivel + TOLERANCIA) {
                    std::cout << "\nEstoque insuficiente! Disponível: " << textoEstoque(disponivel) << '\n';
                } else {
                    std::cout << "\nAdicionado: " << formatarQuantidade(peso, true) << " kg de " << getNome() << " (R$" << formatarPreco(peso * precoKg) << ")\n";
                    return ItemVenda(getNome(), getNome() + " (Kgs)", precoKg, peso, true, peso);
                }

            } else {
                std::cout << "Peso inválido!\n";
            }

        } else if (modo == 2) {
            int fatias = lerInteiro("\nQuantas fatias? ");

            if (fatias > 0) {
                double consumo = fatias * PESO_FATIA_KG;

                if (consumo > disponivel + TOLERANCIA) {
                    int fatiasDisponiveis = static_cast<int>((disponivel + TOLERANCIA) / PESO_FATIA_KG);
                    std::cout << "\nEstoque insuficiente! Disponível: " << fatiasDisponiveis << " fatia(s).\n";

                } else {
                    std::cout << "\nAdicionado: " << fatias << "x " << getNome() << " - fatia (R$" << fatias * precoFatia << ")\n";
                    return ItemVenda(getNome(), getNome() + " (fatia)", precoFatia, fatias, false, consumo);
                }

            } else {
                std::cout << "Quantidade inválida!\n";
            }

        } else {
            std::cout << "Opção inválida!\n";
        }
    }
}
