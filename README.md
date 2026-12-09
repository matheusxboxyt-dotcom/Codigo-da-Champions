# Champions League - Sistema de Gerenciamento

## Integrantes
- Nome do integrante 1
- Nome do integrante 2

## Descricao do sistema
Sistema em linguagem C para cadastrar e gerenciar times e partidas de um campeonato inspirado na Champions League. O programa permite consultar os registros, alterar e excluir dados, exibir partidas e calcular a classificacao.

## Como compilar e executar
O projeto utiliza a linguagem C e pode ser compilado com GCC.

No terminal, dentro da pasta do projeto, execute:

```bash
gcc main.c equipes.c jogos.c arquivos.c -o champions
```

No Windows:

```bash
champions.exe
```

No Linux/macOS:

```bash
./champions
```

No Code::Blocks ou VS Code, adicione todos os arquivos `.c` ao projeto. Os arquivos `times.txt` e `jogos.txt` devem ficar na mesma pasta em que o programa sera executado.

## Modulos do projeto

| Arquivo | Responsabilidade |
|---|---|
| `main.c` | Menu principal, controle do fluxo e chamada das funcoes |
| `equipes.h` | Definicao da struct Time e declaracao das funcoes de times |
| `equipes.c` | Cadastro, listagem, busca, alteracao, exclusao e classificacao dos times |
| `jogos.h` | Definicao da struct Jogo e declaracao das funcoes de partidas |
| `jogos.c` | Cadastro, listagem, busca, alteracao, exclusao e processamento das partidas |
| `arquivos.h` | Declaracao das funcoes de leitura e gravacao |
| `arquivos.c` | Leitura e gravacao dos dados em arquivos de texto |

## Principais structs utilizadas

### Time
- `nome`: nome do time;
- `vitorias`: quantidade de vitorias;
- `empates`: quantidade de empates;
- `derrotas`: quantidade de derrotas;
- `pontos`: pontuacao acumulada.

### Jogo
- `timeCasa`: nome do primeiro time;
- `timeVisitante`: nome do segundo time;
- `golsCasa`: gols do primeiro time;
- `golsVisitante`: gols do segundo time.

## Principais funcoes
- `cadastrarTime()`: cadastra um novo time;
- `buscarTime()`: localiza um time pelo nome;
- `alterarTime()`: altera o nome de um time e atualiza as partidas relacionadas;
- `excluirTime()`: exclui um time que nao possua partidas registradas;
- `mostrarTabela()`: apresenta a classificacao;
- `cadastrarJogo()`: registra uma partida e seu placar;
- `listarJogos()`: exibe as partidas;
- `buscarJogo()`: procura partidas relacionadas a um time;
- `alterarJogo()` e `excluirJogo()`: modificam os registros de partidas;
- `recalcularEstatisticas()`: atualiza vitorias, empates, derrotas e pontos;
- `carregarDados()` e `salvarDados()`: fazem a leitura e a gravacao dos arquivos.

## Arquivos utilizados para armazenamento
- `times.txt`: armazena nome, vitorias, empates, derrotas e pontos de cada time;
- `jogos.txt`: armazena os nomes dos dois times e o placar de cada partida.

Os arquivos sao carregados quando o programa inicia e atualizados depois das operacoes realizadas.

## Regras de negocio implementadas
- Vitoria: 3 pontos para o vencedor;
- Empate: 1 ponto para cada time;
- Derrota: 0 pontos;
- A classificacao considera primeiro a pontuacao e depois o numero de vitorias;
- As estatisticas sao recalculadas com base nas partidas cadastradas;
- Um time nao pode ser excluido enquanto possuir partidas registradas;
- Uma partida nao pode colocar o mesmo time nos dois lados;
- Nao sao aceitos placares negativos.

## Principais decisoes tomadas durante o desenvolvimento
- O sistema foi dividido em modulos para facilitar a organizacao e a manutencao;
- Os dados sao armazenados em arquivos de texto para permanecerem disponiveis depois que o programa for fechado;
- As partidas sao utilizadas como base para recalcular a classificacao, evitando divergencias entre placares e pontuacao;
- A exclusao de um time com partidas vinculadas e bloqueada para preservar a consistencia dos registros.

## Registro do uso de ferramentas de IA
Foi utilizado o ChatGPT (OpenAI) como apoio para organizar a estrutura do projeto, sugerir a divisao em modulos, revisar a logica de cadastro e processamento e elaborar a documentacao inicial. O codigo deve ser revisado, testado e compreendido pelos integrantes do grupo, que devem adaptar o projeto conforme as decisoes e os requisitos definidos durante o desenvolvimento.
