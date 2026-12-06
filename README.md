# Confeitaria no Terminal (C++)

Sistema de padaria e confeitaria para o terminal, com duas telas separadas: a do **cliente**, que compra, e a do **funcionário**, que cadastra e acompanha o negócio. Escrito em C++14 ou superior, sem bibliotecas externas.

## Sumário

- [Funcionalidades](#funcionalidades)
- [Como compilar e executar](#como-compilar-e-executar)
- [Contas de exemplo](#contas-de-exemplo)
- [Estrutura do projeto](#estrutura-do-projeto)
- [Por que existem `Venda` e `Vendas`?](#por-que-existem-venda-e-vendas)
- [Como o programa funciona](#como-o-programa-funciona)
- [Exemplo de execução](#exemplo-de-execução)
- [Dados de exemplo](#dados-de-exemplo)
- [Limitações conhecidas](#limitações-conhecidas)
- [Ideias para evoluir](#ideias-para-evoluir)

## Funcionalidades

**Cliente** (com login, recém-cadastrado ou visitante):

- Ver produtos e preços, com busca por nome.
- Comprar por unidade, por peso (kg) ou por fatia, com carrinho de itens, pagamento e troco; cancelar a compra.
- Enviar sugestões e reclamações e avaliar o app ao final da compra.

**Funcionário** (login obrigatório):

- Cadastrar clientes, funcionários e produtos (uma categoria nova nasce junto com o produto) e remover cadastros.
- Consultar produtos, clientes e funcionários, as vendas realizadas, o relatório geral (faturamento, ticket médio, avaliação média e mensagens recebidas) e o estoque.

O caminho da tela atual aparece no topo de cada menu.

## Como compilar e executar

Requisito: compilador C++ com suporte a C++14 ou superior.

```
g++ -std=c++17 -Wall -Wextra *.cpp -o confeitaria
```

- Todos os arquivos `.cpp` precisam entrar na compilação (em uma IDE, adicione-os ao projeto).
- O `main.cpp` usa `<windows.h>` para o terminal exibir UTF-8, então compila no **Windows**. Em Linux ou macOS, apague esse `#include` e as duas linhas `SetConsole...`; o resto funciona igual.
- O `main.cpp` também configura `std::cout << std::fixed << std::setprecision(2)`, de que várias mensagens dependem para mostrar valores com duas casas decimais.
- Os arquivos devem ser salvos em **UTF-8** (há acentos e o banner usa símbolos de moldura).

## Contas de exemplo

| Perfil | Nome | Login | Senha |
|---|---|---|---|
| Cliente | Ana Souza | `ana` | `ana123` |
| Cliente | Bruno Lima | `bruno` | `bruno123` |
| Cliente | Guilherme Costa | `guilherme` | `gui123` |
| Funcionário | Carla Mendes (Atendente) | `carla` | `carla123` |
| Funcionário | Julia Akita (Confeiteira) | `julia` | `julia123` |
| Funcionário | Marcos Silva (Padeiro) | `marcos` | `marcos123` |

Um cliente também pode se cadastrar sozinho ou comprar como **visitante**, sem login. Contas de cliente não abrem a área do funcionário, e os logins são únicos em todo o sistema.

## Estrutura do projeto

O código é dividido em camadas. Cada uma só depende das anteriores, e todas podem usar o `Util`. Cada item é um par `.hpp` / `.cpp`, exceto o `main.cpp`.

| Camada | Arquivos | O que guardam |
|---|---|---|
| **Entidades** | `Pessoa`, `Produto`, `Venda` | Os dados do negócio e suas regras, sem menus. `Pessoa`: `Cliente` e `Funcionario`. `Produto`: `ProdutoUnitario` e `ProdutoPesavel`. `Venda`: `ItemVenda` (uma linha do carrinho) e `Venda` (o carrinho, o cliente e a avaliação). |
| **Módulos** | `Cadastros`, `Vendas`, `Consultas` | As funcionalidades, que conversam com o usuário. `Cadastros` é o **dono dos dados** (produtos, categorias, clientes, funcionários e mensagens), cria e remove registros, confere logins e baixa o estoque. `Vendas` conduz a compra e guarda o histórico. `Consultas` só lê: listagens, busca, vendas realizadas, relatório e estoque. |
| **Controle** | `Menu`, `main.cpp` | `Menu` cria os módulos, liga uns aos outros, faz o login e controla a tela inicial e as telas de cliente e de funcionário. |
| **Apoio** | `Util` | Leitura segura do teclado, confirmação "Sim/Não", caminho da tela e formatação de textos e números. |

Cada seta do diagrama significa "inclui":

```mermaid
flowchart LR
    Venda["Venda.hpp<br/>ItemVenda, Venda"]
    Pessoa["Pessoa.hpp<br/>Pessoa, Cliente, Funcionario"]
    Produto["Produto.hpp<br/>Produto e tipos"]
    Cadastros["Cadastros.hpp"]
    Vendas["Vendas.hpp"]
    Consultas["Consultas.hpp"]
    Menu["Menu.hpp"]

    Produto --> Venda
    Cadastros --> Pessoa
    Cadastros --> Produto
    Vendas --> Cadastros
    Vendas --> Venda
    Consultas --> Cadastros
    Consultas --> Vendas
    Menu --> Cadastros
    Menu --> Vendas
    Menu --> Consultas
```

## Por que existem `Venda` e `Vendas`?

Os nomes são parecidos, mas são coisas diferentes: uma é **a venda em si**, e a outra é **o setor que realiza as vendas**.

| | `Venda.hpp / Venda.cpp` | `Vendas.hpp / Vendas.cpp` |
|---|---|---|
| **O que é** | Os dados e as regras de **uma** venda | O **módulo de vendas**: o fluxo de atendimento |
| **Faz** | Guarda itens, cliente e nota; soma o total; remove itens | Mostra os menus, desenha a tabela, pede o pagamento, confere e baixa o estoque, guarda o histórico |
| **Fala com o usuário?** | Não | Sim |

`Vendas` **usa** `Venda`: guarda uma `vendaAtual` (o carrinho que o cliente monta) e um `historico` de vendas fechadas, que `Consultas` lê para o relatório.

A separação tem também uma razão técnica. `Produto::vender()` devolve um `ItemVenda`, então `Produto.hpp` precisa conhecê-lo; já `Vendas.hpp` precisa de `Cadastros.hpp`, que inclui `Produto.hpp`. Se `ItemVenda` ficasse em `Vendas.hpp`, os arquivos se incluiriam em círculo e o projeto não compilaria:

```
Produto.hpp → Vendas.hpp → Cadastros.hpp → Produto.hpp → ...
```

`Venda.hpp` não depende de nenhum outro arquivo do projeto, e isso quebra o ciclo (veja o diagrama acima).

## Como o programa funciona

### Inicialização

O `main` cria um `Menu`, cujo construtor cria os três módulos e os liga:

```cpp
Menu::Menu() : cadastros(), vendas(cadastros), consultas(cadastros, vendas) {}
```

`Vendas` e `Consultas` guardam **referências** ao mesmo `Cadastros`, então todos enxergam os mesmos dados (o `Vendas` baixa o estoque que o `Consultas` lê). Em `Menu.hpp`, `cadastros` é declarado antes dos outros, pois os membros são criados na ordem de declaração. Depois, `Menu::executar()` mostra o banner e repete a tela inicial até o usuário escolher **Sair**.

### Gráfico de execução

```mermaid
flowchart TD
    INICIO([main]) --> EXEC["Menu::executar()<br/>mostra o banner"]
    EXEC --> TELA{"Tela inicial"}

    TELA -->|1 Sou cliente| ACC{"Cliente:<br/>login, cadastro<br/>ou sem cadastro"}
    TELA -->|2 Sou funcionário| ACF{"Funcionário:<br/>login obrigatório"}
    TELA -->|3 Sair| FIM([Fim do programa])

    ACC -->|acesso liberado, cadastro feito ou visitante| TCLI["Tela do cliente"]
    ACC -->|Voltar| TELA
    ACF -->|acesso liberado| TCOL["Tela do funcionário"]
    ACF -->|desistiu do login| TELA

    TCLI -->|Sair| TELA
    TCOL -->|Sair| TELA
```

### Telas

| Tela do cliente | Quem executa |
|---|---|
| 1. Conhecer a loja: ver produtos e preços ou buscar por nome | `Consultas::menuProdutos()` |
| 2. Comprar | `Vendas::menu()` |
| 3. Sugestão ou reclamação: fica guardada para o funcionário ler | `Menu::sugerirOuReclamar()` |
| 4. Sair: encerra a sessão e descarta um carrinho não finalizado | `Vendas::descartarCarrinho()` |

| Tela do funcionário | Quem executa |
|---|---|
| 1. Cadastros: clientes, produtos, funcionários e **Remover Cadastro** | `Cadastros::menu()` |
| 2. Consultas: produtos, clientes, funcionários e busca | `Consultas::menu()` |
| 3. Vendas realizadas: cliente, itens, total e avaliação de cada venda | `Consultas::vendasRealizadas()` |
| 4. Relatórios: faturamento, ticket médio, avaliação média e mensagens | `Consultas::relatorio()` |
| 5. Estoque: quantidade de cada produto, com os esgotados indicados | `Consultas::estoque()` |
| 6. Sair | |

### Caminho da tela

O topo de cada menu mostra onde o usuário está, como em `(Menu Inicial > Comprar > Doces)`. O **Menu Inicial** é a primeira tela depois do login (cliente, visitante ou funcionário); as telas anteriores não mostram caminho. O `Menu` passa o caminho de cada opção ao módulo que ela abre, como em `vendas.menu("Menu Inicial > Comprar", nome)`, e cada módulo acrescenta o seu nível.

### Login e cadastro

- `Menu::fazerLogin()` pergunta login e senha e consulta o `Cadastros`. A área do cliente procura só entre os clientes, e a do funcionário, só entre os funcionários. Se algo estiver errado, o programa oferece tentar de novo ou voltar.
- `Cadastros::cadastrarCliente()` serve ao autocadastro e ao funcionário que cadastra um cliente. Ele recusa logins já usados e, no autocadastro, o cliente já entra logado.
- O nome de quem entrou acompanha a sessão: a venda sai em nome do cliente (ou "Sem cadastro", no caso do visitante), e as mensagens levam o nome do autor (ou "Anônimo").

### Cadastro e remoção de produtos e pessoas

- Ao cadastrar um produto, a categoria e a subcategoria podem ser **existentes ou novas**. Os nomes de produtos são únicos. Informar **preço por kg maior que zero** cria um produto pesável; informar `0` cria um unitário.
- **Remover Cadastro** pede o nome exato e sempre confirma. As regras: um funcionário não remove a si mesmo; uma categoria só sai se não tiver produtos; um produto só sai com o estoque zerado.

### A compra

**Navegação.** `Vendas::menu()` lista as categorias e, depois delas, **Finalizar compra**, **Cancelar compra** e **Retornar**; os números dessas três opções dependem de quantas categorias existem. Escolher uma categoria abre as suas subcategorias, e escolher uma subcategoria abre os seus produtos. Os três níveis são montados a partir do cadastro (`getCategorias`, `subcategoriasDe` e `produtosDe`), então um produto novo já aparece no menu.

**Quantidade.** Ao escolher um produto, `Vendas` chama `produto->vender()` e cada tipo conduz a sua pergunta: o unitário pergunta a quantidade, e o pesável pergunta se a venda é **por peso** ou **por fatia**. Em ambos, `0` faz uma consulta rápida do preço. O produto confere o **estoque disponível** (o estoque menos o que já está no carrinho) e devolve um `ItemVenda`. Produtos sem estoque aparecem como esgotados.

**Menu depois de cada item.** Mostra o carrinho com o subtotal e seis opções:

| Opção | O que faz |
|---|---|
| 1. Voltar para Categorias > *Doces* | Volta às subcategorias da categoria atual |
| 2. Voltar para Categorias | Volta ao menu inicial da compra |
| 3. Remover Item | Remove um item pelo ID do carrinho |
| 4. Limpar Carrinho | Esvazia o carrinho, com confirmação |
| 5. Finalizar compra | Vai ao pagamento |
| 6. Cancelar compra | Cancela, com confirmação |

**Para onde voltar.** Esses menus são funções aninhadas (`escolherSubcategoria`, `escolherProduto`, `menuPosInclusao`, `fecharVenda`), e cada uma devolve um valor `AcaoVenda` que diz ao menu de cima o que fazer:

| Valor | Significado |
|---|---|
| `CONTINUAR_CATEGORIA` | Voltar à lista de subcategorias |
| `CONTINUAR_VENDA` | Voltar ao menu inicial da compra |
| `VENDA_FECHADA` / `COMPRA_CANCELADA` | A compra terminou: sair direto para a tela do cliente, atravessando os três níveis |
| `PERMANECER` | Continuar no menu atual (por exemplo, o pagamento foi interrompido) |

**Pagamento.** **Finalizar compra** mostra o carrinho com o **TOTAL** e pede o pagamento (`0` volta para a compra). O valor entregue é somado em uma **variável acumuladora**: se não cobrir o total, o programa mostra quanto falta e oferece **acrescentar o valor restante** (somado ao que já foi pago) ou **cancelar a compra**. Quando o acumulado cobre o total, o programa mostra o troco, baixa o estoque, pede a **avaliação do app** (nota de 1 a 5, ou `0` para pular) e guarda a venda no histórico.

**Cancelamento e estoque.** **Cancelar compra** exige confirmação, limpa o carrinho e devolve o cliente à sua tela. O estoque só baixa quando a compra é **finalizada**, então cancelar ou abandonar um carrinho não o altera. Produtos pesáveis têm estoque em **kg**, e cada fatia baixa **150 g**.

### Tipos de produto

| Tipo | Preços | Estoque | Ao vender |
|---|---|---|---|
| `ProdutoUnitario` | um preço por unidade | unidades | Pergunta a quantidade |
| `ProdutoPesavel` | preço da fatia e do kg | kg | Pergunta se é por peso ou por fatia |

`Vendas` não precisa saber o tipo: ela só chama `vender()`. Como os tipos convivem no mesmo carrinho, `Cadastros` guarda os produtos como `std::unique_ptr<Produto>`, e os outros módulos recebem ponteiros somente leitura (`const Produto*`).

### Carrinho e histórico

O carrinho é uma tabela com a coluna `Item` ajustada ao maior nome e alinhada mesmo com acentos. A coluna `Valor` mostra o **preço unitário** (da unidade, da fatia ou do kg), e a última linha mostra o subtotal ou o total. Quantidades aparecem como `02` (unidades) ou `0.5` (kg), e itens de peso e de fatia ganham o sufixo `(Kgs)` ou `(fatia)`. Valores são arredondados para centavos e pesos, para gramas.

## Exemplo de execução

Uma compra da cliente Ana, com 2 brownies e 1 cappuccino (os menus repetidos foram resumidos em `[...]`):

```
Escolha uma das opções abaixo:
  1. Sou cliente
  2. Sou funcionário
  3. Sair
> 1

1. Fazer login
2. Cadastrar-se
3. Continuar sem cadastro
4. Voltar
> 1

---- Área do cliente ----
Login: ana
Senha: ana123

Bem vindo(a), Ana Souza!

(Menu Inicial)

1. Conhecer a loja
2. Comprar
3. Sugestão ou reclamação
4. Sair
> 2

(Menu Inicial > Comprar)

1. Doces
2. Salgados
3. Pães
4. Bebidas
5. Finalizar compra
6. Cancelar compra
7. Retornar
> 1

[...Doces > Densos > Brownie, 2 unidades...]

(Menu Inicial > Comprar > Doces > Densos > Carrinho)

[...o carrinho aparece com o subtotal e o menu de 6 opções...]
> 2

[...Bebidas > Quentes > Cappuccino, 1 unidade...]
> 5

(Menu Inicial > Comprar > Finalizar compra)

Carrinho:
+----+------------+-------+---------+
| ID | Item       | Qntd  | Valor   |
+----+------------+-------+---------+
| 01 | Brownie    | 02    | 2.00    |
| 02 | Cappuccino | 01    | 8.00    |
+----+------------+-------+---------+
|    | TOTAL      |       | 12.00   |
+----+------------+-------+---------+

Pagamento (0 para voltar): R$10

Valor insuficiente! Pago: R$10.00 | Faltam: R$2.00
  1. Acrescentar o valor restante
  2. Cancelar a compra
> 1

Valor a acrescentar: R$5
Troco R$3.00

Venda finalizada!

Como você avalia o nosso app? Dê uma nota de 1 a 5 (0 para pular).
> 5
Obrigado pela avaliação!
```

Na tela do funcionário, **Vendas realizadas** e **Relatórios** mostram:

```
// Vendas realizadas:

Venda 1 | Cliente: Ana Souza | Total: R$12.00 | Avaliação: 5/5
    02x Brownie
    01x Cappuccino
```
```
// Relatório geral:

  - Vendas realizadas: 1
  - Faturamento total: R$12.00
  - Ticket médio: R$12.00
  - Avaliação média do app: 5.00 de 5, com 1 avaliação(ões)
```

## Dados de exemplo

Ao iniciar, o construtor de `Cadastros` carrega os dados abaixo (para começar vazio, apague essas linhas em `Cadastros.cpp`). Itens com "fatia / kg" são pesáveis; os demais são unitários. Cada produto tem um estoque inicial, em unidades ou kg.

| Categoria | Subcategoria | Produtos |
|---|---|---|
| Doces | Pão doce | Pão doce de coco R$4.00 |
| Doces | Sonhos | Sonho de creme R$4.50 |
| Doces | Bolos | Bolo de cenoura R$5.00 fatia / R$25.00 kg |
| Doces | Tortas | Torta de limão R$7.00 fatia / R$45.00 kg · Torta de morango R$8.00 fatia / R$55.00 kg |
| Doces | Densos | Brigadeiro R$3.00 · Beijinho R$3.00 · Brownie R$2.00 |
| Salgados | Assados | Empada de frango R$6.00 · Torta de frango R$9.00 |
| Salgados | Fritos | Coxinha R$6.50 · Bolinha de queijo R$4.00 |
| Salgados | Lanches | Misto quente R$9.00 · Sanduíche natural R$11.00 |
| Pães | Tradicionais | Pão francês R$0.80 · Pão de queijo R$3.50 |
| Pães | Integrais | Pão multigrãos R$2.50 fatia / R$22.00 kg |
| Bebidas | Quentes | Café expresso R$5.00 · Cappuccino R$8.00 |
| Bebidas | Frias | Suco de laranja R$7.00 · Refrigerante lata R$6.00 |

```cpp
// nome, categoria, subcategoria, preço, estoque (em unidades)
std::make_unique<ProdutoUnitario>("Brownie", "Doces", "Densos", 2.00, 25)

// nome, categoria, subcategoria, preço da fatia, preço do kg, estoque (em kg)
std::make_unique<ProdutoPesavel>("Bolo de cenoura", "Doces", "Bolos", 5.00, 25.00, 5.0)
```

## Limitações conhecidas

- Os dados ficam **apenas na memória**: ao fechar o programa, tudo que foi cadastrado ou vendido é perdido.
- As **senhas são guardadas em texto puro** e aparecem na tela ao serem digitadas.
- O sistema atende **uma pessoa por vez**, no mesmo terminal.
- Categorias e subcategorias diferenciam maiúsculas e minúsculas: `doces` e `Doces` viram categorias diferentes.
- A remoção usa o **nome exato**; com nomes repetidos, só o primeiro cliente ou funcionário é removido.
- Um produto só pode ser removido com o estoque zerado, e não há reposição de estoque nem edição de cadastros.
- O peso de cada fatia (150 g) é uma estimativa fixa, usada só para baixar o estoque.
- A leitura de números inteiros aceita texto depois do número: `2abc` é lido como `2`.
- A busca por nome ignora maiúsculas e minúsculas apenas em letras sem acento (`pao` não encontra `Pão`).
- O `main.cpp` depende do Windows (veja [Como compilar e executar](#como-compilar-e-executar)).

## Ideias para evoluir

- Salvar e carregar cadastros, estoque e histórico de vendas em arquivo de texto
- Guardar as senhas com *hash* e esconder a digitação
- Editar cadastros e repor o estoque de produtos existentes
- Normalizar maiúsculas e minúsculas em categorias e subcategorias
- Formas de pagamento (dinheiro, cartão, Pix) e desconto
- Emitir um recibo da venda
- Tornar o `main.cpp` portável com `#ifdef _WIN32`
- Separar a interação com o usuário da lógica das classes, para facilitar testes automatizados