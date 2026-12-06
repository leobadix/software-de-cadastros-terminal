#pragma once

#include <string>

// classe base: o que é comum a clientes e funcionários
class Pessoa
{
private:
    std::string nome;
    std::string login;
    std::string senha;

public:
    Pessoa(const std::string& nomePessoa, const std::string& loginPessoa, const std::string& senhaPessoa);
    virtual ~Pessoa() {}

    const std::string& getNome() const;
    const std::string& getLogin() const;
    virtual std::string descricao() const=0;
    virtual std::string getTipoPessoa() const=0;

    // confere se o login e a senha digitados são os desta pessoa
    bool autenticar(const std::string& loginDigitado, const std::string& senhaDigitada) const;
};

class Cliente : public Pessoa
{
private:
    std::string telefone;

public:
    Cliente(const std::string& nomeCliente, const std::string& telefoneCliente,
            const std::string& loginCliente, const std::string& senhaCliente);

    const std::string& getTelefone() const;
    std::string descricao() const override;

    std::string getTipoPessoa() const override;
};

class Funcionario : public Pessoa
{
private:
    std::string cargo;

public:
    Funcionario(const std::string& nomeFuncionario, const std::string& cargoFuncionario,
                const std::string& loginFuncionario, const std::string& senhaFuncionario);

    const std::string& getCargo() const;
    std::string descricao() const override;

    std::string getTipoPessoa() const override;
};
