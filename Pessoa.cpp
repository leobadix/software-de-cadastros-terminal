#include "Pessoa.hpp"

// Pessoa (base):
Pessoa::Pessoa(const std::string& nomePessoa, const std::string& loginPessoa, const std::string& senhaPessoa)
    : nome(nomePessoa), login(loginPessoa), senha(senhaPessoa) {}

const std::string& Pessoa::getNome() const { return nome; }
const std::string& Pessoa::getLogin() const { return login; }

bool Pessoa::autenticar(const std::string& loginDigitado, const std::string& senhaDigitada) const {
    return login == loginDigitado && senha == senhaDigitada;
}


// Cliente:
Cliente::Cliente(const std::string& nomeCliente, const std::string& telefoneCliente,
                 const std::string& loginCliente, const std::string& senhaCliente)
    : Pessoa(nomeCliente, loginCliente, senhaCliente), telefone(telefoneCliente) {}

const std::string& Cliente::getTelefone() const { return telefone; }

std::string Cliente::descricao() const {
    return getNome() + " - " + telefone;
}

std::string Cliente::getTipoPessoa() const {
    return "Cliente";
}


// Funcionário:
Funcionario::Funcionario(const std::string& nomeFuncionario, const std::string& cargoFuncionario,
                         const std::string& loginFuncionario, const std::string& senhaFuncionario)
    : Pessoa(nomeFuncionario, loginFuncionario, senhaFuncionario), cargo(cargoFuncionario) {}

const std::string& Funcionario::getCargo() const { return cargo; }

std::string Funcionario::descricao() const {
    return getNome() + " - " + cargo;
}

std::string Funcionario::getTipoPessoa() const {
    return "Funcionário";
}
