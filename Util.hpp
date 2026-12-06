#pragma once

#include <string>

// funções auxiliares de leitura de teclado; tratar entradas inválidas
int lerInteiro(const std::string& mensagem);
double lerDecimal(const std::string& mensagem);
std::string lerTexto(const std::string& mensagem);

// mostra "1. Sim / 2. Não" e repete até receber uma resposta válida
bool confirmar(const std::string& pergunta);

// mostra o caminho da tela atual no topo, ex.: (Menu Inicial > Comprar > Doces)
void mostrarCaminho(const std::string& caminho);

// usada para buscas
std::string minusculas(std::string texto);

// usadas para formatar a tabela da lista
int tamanhoUtf8(const std::string& texto);
std::string preencher(const std::string& texto, int largura);

std::string comZeros(int valor, int largura);
std::string formatarPreco(double valor);
std::string formatarQuantidade(double quantidade, bool porPeso);

// arredonda para centavos, evitando erros de ponto flutuante
double arredondar(double valor);