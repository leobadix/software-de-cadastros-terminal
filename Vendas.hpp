#pragma once

#include <string>
#include <vector>

#include "Cadastros.hpp"
#include "Venda.hpp"

// diz aos menus de cima o que fazer quando o menu de baixo termina
enum AcaoVenda {
    CONTINUAR_CATEGORIA,  // voltar às subcategorias (Bolos, Sonhos...)
    CONTINUAR_VENDA,      // voltar ao menu inicial da venda (Doces, Salgados...)
    VENDA_FECHADA,        // compra finalizada: sair da tela de compra
    COMPRA_CANCELADA,     // compra cancelada: sair da tela de compra
    PERMANECER            // continuar no menu atual (ex.: o pagamento foi interrompido)
};

class Vendas 
{
private:
    Cadastros& cadastros;  
    Venda vendaAtual;
    std::vector<Venda> historico;
    std::string caminhoBase;  // caminho da tela de compra

    AcaoVenda escolherProduto(const std::string& categoria, const std::string& subcategoria, const std::string& caminho);
    AcaoVenda escolherSubcategoria(const std::string& categoria, const std::string& caminho);
    
    AcaoVenda menuPosInclusao(const std::string& categoria, const std::string& caminho);

    void mostrarCarrinho(const std::string& rotuloTotal) const;
    void removerItem();
    void limparCarrinho();

    AcaoVenda fecharVenda();
    AcaoVenda cancelarCompra();
    
    int pedirAvaliacao();

public:
    Vendas(Cadastros& cadastro);

    // nomeCliente vazio = visitante (venda "Sem cadastro")
    void menu(const std::string& caminho, const std::string& nomeCliente = "");

    // descarta o carrinho de uma compra que não foi finalizada (ao encerrar a sessão do cliente)
    void descartarCarrinho();

    const std::vector<Venda>& getHistorico() const;
};
