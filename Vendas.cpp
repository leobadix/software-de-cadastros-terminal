#include <iostream>

#include "Vendas.hpp"
#include "Util.hpp"

Vendas::Vendas(Cadastros& cadastro) : cadastros(cadastro) {}

// Tabela:
static std::string linhaTabela(const std::string& id, const std::string& item, const std::string& quantidade,
                               const std::string& valor, int larguraItem) {
    
    // monta uma linha da tabela, já com a largura de cada coluna
    return "| " + preencher(id, 2) + " | " + preencher(item, larguraItem) + " | " +
           preencher(quantidade, 5) + " | " + preencher(valor, 7) + " |";
}

// desenha a tabela do carrinho na tela; a última linha mostra o total.
static void desenharTabela(const Venda& venda, const std::string& rotuloTotal) {
    const std::vector<ItemVenda>& itens = venda.getItens();

    // a coluna "Item" se ajusta ao maior nome do carrinho
    int larguraItem = tamanhoUtf8(rotuloTotal);
    for (const ItemVenda& item : itens) {
        if (tamanhoUtf8(item.getNome()) > larguraItem) {
            larguraItem = tamanhoUtf8(item.getNome());
        }
    }

    const std::string separador = "+" + std::string(4, '-') + "+" + std::string(larguraItem + 2, '-') + "+" +
                                  std::string(7, '-') + "+" + std::string(9, '-') + "+";

    std::cout << separador << '\n';
    std::cout << linhaTabela("ID", "Item", "Qntd", "Valor", larguraItem) << '\n';
    std::cout << separador << '\n';

    for (std::size_t i = 0; i < itens.size(); i++) {
        const ItemVenda& item = itens[i];
        std::cout << linhaTabela(comZeros(static_cast<int>(i) + 1, 2), item.getNome(),
                                 item.quantidadeFormatada(),
                                 formatarPreco(item.getPrecoUnitario()), larguraItem) << '\n';
    }

    std::cout << separador << '\n';
    std::cout << linhaTabela("", rotuloTotal, "", formatarPreco(venda.total()), larguraItem) << '\n';
    std::cout << separador << '\n';
}

// soma o que já está na lista para um produto, para não vender mais do que existe no estoque
static double reservadoNoCarrinho(const Venda& venda, const std::string& nomeProduto) {
    double total = 0;
    for (const ItemVenda& item : venda.getItens()) {
        if (item.getProduto() == nomeProduto) {
            total += item.getConsumoEstoque();
        }
    }
    return total;
}

void Vendas::menu(const std::string& caminho, const std::string& nomeCliente) {

    caminhoBase = caminho;

    // visitante: a venda continua como "Sem cadastro"
    if (!nomeCliente.empty()) {
        vendaAtual.setCliente(nomeCliente);
    }

    const std::vector<std::string>& categorias = cadastros.getCategorias();
    int n = static_cast<int>(categorias.size());
    int opcao;

    do {
        std::cout << '\n';
        mostrarCaminho(caminho);
        for (int i = 0; i < n; i++) {
            std::cout << i + 1 << ". " << categorias[i] << '\n';
        }
        std::cout << n + 1 << ". Finalizar compra\n";
        std::cout << n + 2 << ". Cancelar compra\n";
        std::cout << n + 3 << ". Retornar\n";

        opcao = lerInteiro("> ");

        AcaoVenda acao = PERMANECER;

        if (opcao >= 1 && opcao <= n) {
            acao = escolherSubcategoria(categorias[opcao - 1], caminho + " > " + categorias[opcao - 1]);

        } else if (opcao == n + 1) {
            acao = fecharVenda();

        } else if (opcao == n + 2) {
            acao = cancelarCompra();

        } else if (opcao != n + 3) {
            std::cout << "Opção inválida!\n";
        }

        if (acao == VENDA_FECHADA || acao == COMPRA_CANCELADA) {
            return;
        }

    } while (opcao != n + 3);
}


AcaoVenda Vendas::escolherSubcategoria(const std::string& categoria, const std::string& caminho) {

    std::vector<std::string> subcategorias = cadastros.subcategoriasDe(categoria);
    int n = static_cast<int>(subcategorias.size());

    if (n == 0) {
        std::cout << "\nNenhum produto cadastrado em " << categoria << ".\n";
        return CONTINUAR_VENDA;
    }

    int opcao;
    do {
        std::cout << '\n';
        mostrarCaminho(caminho);
        for (int i = 0; i < n; i++) {
            std::cout << i + 1 << ". " << subcategorias[i] << '\n';
        }
        std::cout << n + 1 << ". Retornar\n";

        opcao = lerInteiro("> ");

        if (opcao >= 1 && opcao <= n) {
            AcaoVenda acao = escolherProduto(categoria, subcategorias[opcao - 1], caminho + " > " + subcategorias[opcao - 1]);
            if (acao != CONTINUAR_CATEGORIA) {
                return acao;
            }
            
        } else if (opcao != n + 1) {
            std::cout << "Opção inválida!\n";
        }

    } while (opcao != n + 1);

    return CONTINUAR_VENDA;
}

AcaoVenda Vendas::escolherProduto(const std::string& categoria, const std::string& subcategoria, const std::string& caminho) {

    std::vector<const Produto*> lista = cadastros.produtosDe(categoria, subcategoria);
    int n = static_cast<int>(lista.size());

    int opcao;
    do {
        std::cout << '\n';
        mostrarCaminho(caminho);
        for (int i = 0; i < n; i++) {
            std::cout << i + 1 << ". " << lista[i]->getNome() << '\n';
        }
        std::cout << n + 1 << ". Retornar\n";

        opcao = lerInteiro("> ");

        if (opcao >= 1 && opcao <= n) {
            const Produto* produto = lista[opcao - 1];
            double disponivel = produto->getEstoque() - reservadoNoCarrinho(vendaAtual, produto->getNome());

            if (produto->getEstoque() < 0.001) {
                std::cout << "\nProduto esgotado!\n";

            } else if (disponivel < 0.001) {
                std::cout << "\nTodo o estoque deste produto já está no seu carrinho!\n";

            } else {
                vendaAtual.adicionarItem(produto->vender(disponivel));
                return menuPosInclusao(categoria, caminho + " > Carrinho");
            }

        } else if (opcao != n + 1) {
            std::cout << "Opção inválida!\n";
        }

    } while (opcao != n + 1);

    return CONTINUAR_CATEGORIA;
}

// menu que aparece depois de cada item incluído
AcaoVenda Vendas::menuPosInclusao(const std::string& categoria, const std::string& caminho) {

    while (true) {
        if (!vendaAtual.vazia()) {
            std::cout << '\n';
            mostrarCaminho(caminho);
            mostrarCarrinho("SUBTOTAL");
        }

        std::cout << '\n';
        std::cout << "1. Voltar para Categorias > " << categoria << '\n'
                  << "2. Voltar para Categorias\n"
                  << "3. Remover Item\n"
                  << "4. Limpar Carrinho\n"
                  << "5. Finalizar compra\n"
                  << "6. Cancelar compra\n";

        int opcao = lerInteiro("> ");
        AcaoVenda acao = PERMANECER;

        switch (opcao) {
            case 1:
                return CONTINUAR_CATEGORIA;
            case 2:
                return CONTINUAR_VENDA;
            case 3:
                removerItem();
                break;
            case 4:
                limparCarrinho();
                break;
            case 5:
                acao = fecharVenda();
                break;
            case 6:
                acao = cancelarCompra();
                break;

            default:
                std::cout << "Opção inválida!\n";
        }

        if (acao != PERMANECER) {
            return acao;
        }
    }
}

void Vendas::mostrarCarrinho(const std::string& rotuloTotal) const {
    std::cout << "Carrinho:\n";
    if (vendaAtual.vazia()) {
        std::cout << "(vazio)\n";
        return;
    }
    desenharTabela(vendaAtual, rotuloTotal);
}

void Vendas::removerItem() {
    if (vendaAtual.vazia()) {
        std::cout << "\nO carrinho está vazio.\n";
        return;
    }

    const std::vector<ItemVenda>& itens = vendaAtual.getItens();
    int n = static_cast<int>(itens.size());
    int id = lerInteiro("\nID do item a remover (0 para cancelar): ");

    if (id >= 1 && id <= n) {
        std::cout << "\nRemovido: " << itens[id - 1].getNome() << '\n';
        vendaAtual.removerItem(id);

    } else if (id != 0) {
        std::cout << "ID inválido!\n";
    }
}

void Vendas::limparCarrinho() {
    if (confirmar("\nTem certeza de que deseja limpar o carrinho? Todos os itens serão perdidos.")) {
        vendaAtual.limpar();
        std::cout << "\nCarrinho limpo.\n";
    }
}

AcaoVenda Vendas::fecharVenda() {
    if (vendaAtual.vazia()) {
        std::cout << "\nO carrinho está vazio. Adicione produtos antes de finalizar a compra.\n";
        return PERMANECER;
    }

    std::cout << '\n';
    mostrarCaminho(caminhoBase + " > Finalizar compra");
    
    mostrarCarrinho("TOTAL");
    double total = vendaAtual.total();

    // soma tudo o que o cliente entregou no momento do pagamento
    double pago = 0;

    while (pago < total) {
        double valor;

        if (pago == 0) {
            valor = lerDecimal("\nPagamento (0 para voltar): R$");
        } else {
            valor = lerDecimal("\nValor a acrescentar: R$");
        }

        if (valor == 0) {
            if (pago == 0) {
                std::cout << "\nVoltando para a compra.\n";
                return PERMANECER;
            }
            std::cout << "Informe um valor maior que zero.\n";
            continue;
        }

        pago = arredondar(pago + valor);
        if (pago >= total) {
            break;
        }

        // valor insuficiente: o cliente acrescenta o que falta ou cancela a compra
        std::cout << "\nValor insuficiente! Pago: R$" << pago << " | Faltam: R$" << total - pago << '\n';

        int opcao = 0;
        while (opcao != 1) {
            std::cout << "  1. Acrescentar o valor restante\n"
                      << "  2. Cancelar a compra\n";
            opcao = lerInteiro("> ");

            if (opcao == 2) {
                if (cancelarCompra() == COMPRA_CANCELADA) {
                    return COMPRA_CANCELADA;
                }
            } else if (opcao != 1) {
                std::cout << "Opção inválida!\n";
            }
        }
    }

    double troco = arredondar(pago - total);
    std::cout << "Troco R$" << troco << '\n';

    // dá baixa no estoque dos produtos vendidos
    for (const ItemVenda& item : vendaAtual.getItens()) {
        cadastros.baixarEstoque(item.getProduto(), item.getConsumoEstoque());
    }

    std::cout << "\nVenda finalizada!\n";
    vendaAtual.setAvaliacao(pedirAvaliacao());

    historico.push_back(vendaAtual);
    vendaAtual = Venda();
    return VENDA_FECHADA;
}

AcaoVenda Vendas::cancelarCompra() {
    if (vendaAtual.vazia()) {
        std::cout << "\nNão há itens no carrinho para cancelar.\n";
        return PERMANECER;
    }

    if (confirmar("\nTem certeza que deseja cancelar a compra? Todos os itens do carrinho serão removidos.")) {
        vendaAtual = Venda();
        std::cout << "\nCompra cancelada.\n";
        return COMPRA_CANCELADA;
    }
    return PERMANECER;
}

// nota de 1 a 5 para o app; 0 = não avaliar
int Vendas::pedirAvaliacao() {
    std::cout << "\nComo você avalia o nosso app? Dê uma nota de 1 a 5 (0 para pular).\n";

    while (true) {
        int nota = lerInteiro("> ");

        if (nota >= 0 && nota <= 5) {
            if (nota > 0) {
                std::cout << "\nObrigado pela avaliação!\n";
            }
            return nota;
        }
        std::cout << "\nNota inválida! Digite um número de 0 a 5.\n";
    }
}

void Vendas::descartarCarrinho() {
    if (!vendaAtual.vazia()) {
        std::cout << "\nSua compra não foi finalizada e o carrinho foi descartado.\n";
    }
    vendaAtual = Venda();
}

const std::vector<Venda>& Vendas::getHistorico() const { return historico; }