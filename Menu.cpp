#include <iostream>

#include "Menu.hpp"
#include "Util.hpp"

// primeira tela depois do login (cliente ou funcionário): é a raiz do caminho mostrado no topo das telas
static const std::string RAIZ = "Menu Inicial";

Menu::Menu() : cadastros(), vendas(cadastros), consultas(cadastros, vendas) {}

void Menu::executar() {

    std::cout << R"banner(

╔═══════════════════════════════════════════════════╗
║░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░║
║                                                   ║
║     P A D A R I A   &   C O N F E I T A R I A     ║
║                                                   ║
║         ~ doces, salgados e muito sabor ~         ║
║               sistema de atendimento              ║
║                                                   ║
║░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░║
╚═══════════════════════════════════════════════════╝

)banner";
    std::cout << "Bem-vindo à nossa loja virtual!\n";

    int opcao;
    do {
        std::cout << '\n'
                  << "Escolha uma das opções abaixo:\n"
                  << "  1. Sou cliente\n"
                  << "  2. Sou funcionário\n"
                  << "  3. Sair\n";

        opcao = lerInteiro("> ");

        switch (opcao) {
            case 1:
                acessoCliente();
                break;
            case 2:
                acessoColaborador();
                break;
            case 3: 
                std::cout << "\nAté logo!\n"; 
                break;
            
            default: 
                std::cout << "Opção inválida!\n";
        }
        
    } while (opcao != 3);
}

// Login:

// pede login e senha; devolve a pessoa encontrada, ou nullptr se o usuário desistir.
const Pessoa* Menu::fazerLogin(bool funcionario) {

    while (true) {
        std::cout << '\n';
        std::string login = lerTexto("Login: ");
        std::string senha = lerTexto("Senha: ");

        const Pessoa* pessoa;
        if (funcionario) {
            pessoa = cadastros.autenticarFuncionario(login, senha);
        } else {
            pessoa = cadastros.autenticarCliente(login, senha);
        }

        if (pessoa != nullptr) {
            return pessoa;
        }

        std::cout << "\nLogin e/ou senha incorretos. Tentar novamente?\n"
                  << "  1. Sim\n"
                  << "  2. Não (voltar)\n";

        int opcao;
        do {
            opcao = lerInteiro("> ");

            if (opcao == 2) {
                return nullptr;
            }
            if (opcao != 1) {
                std::cout << "Opção inválida!\n";
            }

        } while (opcao != 1);
    }
}

// Cliente:

// o cliente pode entrar com login, se cadastrar ou continuar sem cadastro (visitante)
void Menu::acessoCliente() {

    while (true) {
        std::cout << '\n'
                  << "1. Fazer login\n"
                  << "2. Cadastrar-se\n"
                  << "3. Continuar sem cadastro\n"
                  << "4. Voltar\n";

        int opcao = lerInteiro("> ");

        if (opcao == 1) {
            std::cout << "\n---- Área do cliente ----";
            const Pessoa* pessoa = fazerLogin(false);
            if (pessoa != nullptr) {
                telaCliente(pessoa->getNome());
                return;
            }

        } else if (opcao == 2) {
            std::string nome = cadastros.cadastrarCliente();
            telaCliente(nome);
            return;

        } else if (opcao == 3) {
            telaCliente("");
            return;

        } else if (opcao == 4) {
            return;

        } else {
            std::cout << "Opção inválida!\n";
        }
    }
}

// nome vazio = visitante
void Menu::telaCliente(const std::string& nome) {
    std::cout << "\nBem vindo(a), " << (nome.empty() ? "visitante" : nome) << "!\n";

    int opcao;
    do {
        std::cout << '\n';
        mostrarCaminho(RAIZ);
        std::cout << "1. Conhecer a loja\n"
                  << "2. Comprar\n"
                  << "3. Sugestão ou reclamação\n"
                  << "4. Sair\n";

        opcao = lerInteiro("> ");

        switch (opcao) {
            case 1: 
                consultas.menuProdutos(RAIZ + " > Conhecer a loja");
                break;
            case 2: 
                vendas.menu(RAIZ + " > Comprar", nome); 
                break;
            case 3:
                sugerirOuReclamar(nome.empty() ? "Anônimo" : nome, RAIZ + " > Sugestão ou reclamação");
                break;
            case 4: 
                vendas.descartarCarrinho();
                std::cout << "\nSessão encerrada. Volte sempre!\n"; 
                break;
            
            default: 
                std::cout << "Opção inválida!\n";
        }
        
    } while (opcao != 4);
}

void Menu::sugerirOuReclamar(const std::string& autor, const std::string& caminho) {
    std::cout << '\n';
    mostrarCaminho(caminho);
    std::cout << "Seu feedback é muito importante pra nós! Nos conte o que não gostou ou o que gostaria que melhorasse:\n"
              << "  1. Sugestão\n"
              << "  2. Reclamação\n"
              << "  3. Voltar\n";

    int opcao = lerInteiro("> ");

    if (opcao == 1 || opcao == 2) {
        std::string tipo = (opcao == 1) ? "Sugestão" : "Reclamação";
        std::string texto = lerTexto("\nDescrição: ");

        cadastros.registrarFeedback(tipo, autor, texto);
        std::cout << "\nObrigado pelo feedback!\n";

    } else if (opcao != 3) {
        std::cout << "Opção inválida!\n";
    }
}

// Funcionário:

// o login do funcionário é obrigatório
void Menu::acessoColaborador() {
    std::cout << "\n---- Área do funcionário ----";

    const Pessoa* pessoa = fazerLogin(true);
    if (pessoa != nullptr) {
        telaColaborador(pessoa->getNome());
    }
}

void Menu::telaColaborador(const std::string& nome) {
    std::cout << "\nBem vindo(a), " << nome << "!\n";

    int opcao;
    do {
        std::cout << '\n';
        mostrarCaminho(RAIZ);
        std::cout << "1. Cadastros\n"
                  << "2. Consultas\n"
                  << "3. Vendas realizadas\n"
                  << "4. Relatórios\n"
                  << "5. Estoque\n"
                  << "6. Sair\n";

        opcao = lerInteiro("> ");

        switch (opcao) {
            case 1: 
                cadastros.menu(RAIZ + " > Cadastros", nome); 
                break;
            case 2:
                consultas.menu(RAIZ + " > Consultas"); 
                break;
            case 3:
                consultas.vendasRealizadas(); 
                break;
            case 4: 
                consultas.relatorio(); 
                break;
            case 5: 
                consultas.estoque(); 
                break;
            case 6: 
                std::cout << "\nSessão encerrada. Até logo!\n"; 
                break;
            
            default: 
                std::cout << "Opção inválida!\n";
        }
        
    } while (opcao != 6);
}
