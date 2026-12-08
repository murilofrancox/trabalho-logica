# trabalho-logica
Sistema de Gestão de Campeonato de Futsal
Integrantes:

Murilo Franco
César Schenkel


Descrição do sistema

Sistema em linguagem C, executado no terminal, para gerenciar um campeonato de futsal no formato de pontos corridos. Com ele é possível:
1-cadastrar times (até 20)

2-registrar o resultado de partidas 

3-exibir a tabela de classificação ordenada

4-excluir um time, removendo também todas as partidas dele e recalculando a pontuação dos demais

Os dados são gravados em arquivos de texto, então o campeonato continua salvo mesmo depois de fechar o programa


Como compilar e executar:

Ambiente usado: OnlineGdb com o compilador GCC.

Passo a passo pelo terminal:
1-Coloque os cinco arquivos (main.c, funcoes.c, funcoes.h, bibliotecas.c, bibliotecas.h) na mesma pasta.

2-Abra o terminal nessa pasta e compile:
gcc main.c funcoes.c bibliotecas.c -o sistema

3-Execute


Módulos do projeto:
1-main.c:	Menu principal e fluxo do programa 

2-funcoes.c:	Implementação de todas as funções: cadastro, partidas, classificação, exclusão, leitura e gravação de arquivos

3-funcoes.h:	Protótipos (declarações) das funções

4-bibliotecas.c:	Criação (definição) das variáveis globais "times", "qtd" e "jogou"

5-bibliotecas.h: Bibliotecas padrão, constantes (#define), struct "Time" e declaração "extern" das variáveis globais


Principais structs utilizadas:
O sistema usa uma única struct, a Time, que guarda os dados de cada equipe:

typedef struct {
    char nome[50];
    int pontos, jogos, vitorias, empates, derrotas, gp, gc;
} Time;


Principais funções:
1-cadastrar(): Cadastra um novo time e grava no arquivo de partidas

2-registrarPartida():	Registra o resultado de um jogo e atualiza os dois times

3-tabela(FILE *f):	Ordena e exibe a classificação, na tela (stdout) ou em arquivo

4-excluir():	Remove um time e todas as partidas dele, recalculando a tabela


Arquivos utilizados para armazenamento:
1-partidas_futsal.txt: Arquivo principal (fonte de verdade). Guarda os times e os jogos

2-campeonato_futsal.txt: Tabela de classificação pronta para leitura	

3-time_NomeDoTime.txt:	Um arquivo por time, com estatísticas completas (pontos, jogos, vitórias, empates, derrotas, gols pró, gols contra e saldo)	

4-partidas_futsal.tmp:	Arquivo temporário usado só ao excluir um time	


Regras de negócio implementadas:
1-Limite de times: no máximo 20 times cadastrados.

2-Nome do time: não pode ser vazio nem repetido. O caractere ; é trocado por espaço, pois é o separador do arquivo.

3-Registro de partida:
*exige pelo menos 2 times cadastrados;
*um time não pode jogar contra ele mesmo;
*a mesma partida (mesmo mandante e visitante) não pode ser registrada duas vezes;
*"A x B" e "B x A" são jogos diferentes (ida e volta);
*os gols de cada time devem estar entre 0 e 99.

4-Pontuação: vitória = 3 pontos, empate = 1 ponto, derrota = 0.

5-Critérios de classificação (em ordem):
maior número de pontos;
mais vitórias;
melhor saldo de gols (gp - gc);
mais gols pró.

6-Exclusão de time: pede confirmação (s/n), apaga o time e todas as partidas em que ele jogou, e recalcula a pontuação dos demais times.

7-Cancelamento: nas telas de escolha de times, digitar 0 cancela a operação.

8-Validação de entrada: letras ou valores fora da faixa não travam o programa; o usuário é avisado e pode tentar de novo.


Principais decisões tomadas durante o desenvolvimento:
1-Arquivo de partidas como única fonte de verdade: em vez de salvar as estatísticas diretamente, o sistema guarda só os times e os jogos, e recalcula tudo ao iniciar (carregar()). Isso evita inconsistências entre os dados.

2-Recarregar após excluir: ao excluir um time, o estado é zerado e reconstruído a partir do arquivo já filtrado, garantindo que a pontuação dos outros times seja refeita sem os jogos do time removido.

3-Arquivo temporário na exclusão: o arquivo de partidas é copiado para um .tmp sem as linhas do time e depois substitui o original, evitando perder dados se algo der errado no meio do processo.

4-Matriz jogou[a][b]: permite verificar em tempo constante se uma partida já foi registrada.

5-Separador ; no arquivo: formato simples de ler com strtok, por isso o ; é proibido nos nomes.

6-fgets + sscanf em vez de scanf: evita travamentos com entradas inválidas e permite nomes com espaços. Em lerInt, a conversão é feita por sscanf sobre o texto lido.

7-tabela(FILE *f) com parâmetro de destino: a mesma função exibe a tabela na tela (stdout) e grava no arquivo, sem repetir código.

8-Ordenação em cópia: a tabela é ordenada num vetor auxiliar (bubble sort), mantendo a ordem original de cadastro.

9-Código dividido em módulos: separação em main, funcoes e bibliotecas para organizar o projeto (menu, lógica e dados globais).


Registro do uso de ferramentas de IA:
1-Ferramenta utilizada: Claude (Anthropic).

Para que foi usada:

1-Elaboração do código
2-Elaboração do Readme
O conteúdo gerado foi revisado pelo grupo e comparado com o código-fonte do projeto.
