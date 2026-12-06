#include "Venda.hpp"
#include "Util.hpp"

// Item Venda:
ItemVenda::ItemVenda(const std::string& nomeProduto, const std::string& nomeItem, double preco,
                     double qtd, bool peso, double consumo)
    : produto(nomeProduto), nome(nomeItem), precoUnitario(preco), quantidade(qtd), porPeso(peso), consumoEstoque(consumo) {}

const std::string& ItemVenda::getProduto() const { return produto; }
const std::string& ItemVenda::getNome() const { return nome; }
double ItemVenda::getPrecoUnitario() const { return precoUnitario; }
double ItemVenda::getConsumoEstoque() const { return consumoEstoque; }

double ItemVenda::subtotal() const {
    return arredondar(precoUnitario * quantidade);
}

std::string ItemVenda::quantidadeFormatada() const {
    return formatarQuantidade(quantidade, porPeso);
}

// Venda:
Venda::Venda() : cliente("Sem cadastro"), avaliacao(0) {}

void Venda::adicionarItem(const ItemVenda& item) {
    itens.push_back(item);
}

void Venda::removerItem(int posicao) {
    if (posicao >= 1 && posicao <= static_cast<int>(itens.size())) {
        itens.erase(itens.begin() + (posicao - 1));
    }
}

void Venda::limpar() {
    itens.clear();
}

bool Venda::vazia() const {
    return itens.empty();
}

double Venda::total() const {
    double soma = 0;
    for (const ItemVenda& item : itens) {
        soma += item.subtotal();
    }
    return arredondar(soma);
}

void Venda::setCliente(const std::string& nomeCliente) { 
    cliente = nomeCliente; 
}

void Venda::setAvaliacao(int nota) { 
    avaliacao = nota; 
}

const std::string& Venda::getCliente() const { return cliente; }
int Venda::getAvaliacao() const { return avaliacao; }
const std::vector<ItemVenda>& Venda::getItens() const { return itens; }
