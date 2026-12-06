#pragma once

#include <string>

#include "Cadastros.hpp"
#include "Consultas.hpp"
#include "Vendas.hpp"
#include "Pessoa.hpp"

class Menu 
{
private:
    Cadastros cadastros;
    Vendas vendas;
    Consultas consultas;

    void acessoCliente();
    void acessoColaborador();
    void telaCliente(const std::string& nome);
    void telaColaborador(const std::string& nome);

    const Pessoa* fazerLogin(bool funcionario);
    void sugerirOuReclamar(const std::string& autor, const std::string& caminho);

public:
    Menu();

    void executar();
};
