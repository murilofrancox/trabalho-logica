#include "funcoes.h"


void registrar(Time *t, int pro, int contra) {
    t->jogos++;
    t->gp += pro;
    t->gc += contra;
    if (pro > contra) { t->pontos += 3; t->vitorias++; }
    else if (pro == contra) { t->pontos++; t->empates++; }
    else t->derrotas++;
}


int melhor(Time a, Time b) {
    if (a.pontos != b.pontos) return a.pontos > b.pontos;
    if (a.vitorias != b.vitorias) return a.vitorias > b.vitorias;
    if (a.gp - a.gc != b.gp - b.gc) return a.gp - a.gc > b.gp - b.gc;
    return a.gp > b.gp;
}


void tabela(FILE *f) {
    Time t[MAX];

    
    for (int i = 0; i < qtd; i++)
        t[i] = times[i];

    
    for (int i = 0; i < qtd - 1; i++) {
        for (int j = 0; j < qtd - 1 - i; j++) {
            if (melhor(t[j + 1], t[j])) {
                Time aux = t[j];
                t[j] = t[j + 1];
                t[j + 1] = aux;
            }
        }
    }

    fprintf(f, "=====================================\n");
    fprintf(f, "POS | TIME                 | PONTOS |\n");
    fprintf(f, "=====================================\n");
    for (int i = 0; i < qtd; i++)
        fprintf(f, "%2dº | %-20s | %6d |\n", i + 1, t[i].nome, t[i].pontos);
    fprintf(f, "=====================================\n");
}


void nomeArquivo(const char *nome, char *arq) {
    strcpy(arq, "time_");
    int n = 5;
    for (int i = 0; nome[i] != '\0'; i++) {
        char c = nome[i];
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))
            arq[n] = c;
        else
            arq[n] = '_';
        n++;
    }
    arq[n] = '\0';
    strcat(arq, ".txt");
}


void salvar() {
    FILE *f = fopen(ARQ_TABELA, "w");
    if (f) { tabela(f); fclose(f); }

    for (int i = 0; i < qtd; i++) {
        Time t = times[i];
        char arq[80];
        nomeArquivo(t.nome, arq);

        f = fopen(arq, "w");
        if (f) {
            fprintf(f, "Time: %s\nPontos: %d\nJogos: %d\nVitorias: %d\nEmpates: %d\n"
                       "Derrotas: %d\nGols pro: %d\nGols contra: %d\nSaldo de gols: %d\n",
                    t.nome, t.pontos, t.jogos, t.vitorias, t.empates,
                    t.derrotas, t.gp, t.gc, t.gp - t.gc);
            fclose(f);
        }
    }
}


int indice(const char *nome) {
    for (int i = 0; i < qtd; i++)
        if (strcmp(times[i].nome, nome) == 0) return i;
    return -1;
}


void tirarEnter(char *texto) {
    for (int i = 0; texto[i] != '\0'; i++) {
        if (texto[i] == '\n') {
            texto[i] = '\0';
            return;
        }
    }
}


void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}


void carregar() {
    char linha[200];

    FILE *f = fopen(ARQ_JOGOS, "r");
    if (!f) return;

    while (fgets(linha, sizeof(linha), f)) {
        tirarEnter(linha);

        
        char *tipo = strtok(linha, ";");
        if (tipo == NULL) continue;

        if (strcmp(tipo, "TIME") == 0) {
            char *nome = strtok(NULL, ";");
            if (nome != NULL && qtd < MAX && indice(nome) < 0) {
                Time t = {0};
                strcpy(t.nome, nome);
                times[qtd] = t;
                qtd++;
            }
        }
        else if (strcmp(tipo, "JOGO") == 0) {
            char *n1 = strtok(NULL, ";");
            char *n2 = strtok(NULL, ";");
            char *g1 = strtok(NULL, ";");
            char *g2 = strtok(NULL, ";");

            if (n1 && n2 && g1 && g2) {
                int a = indice(n1), b = indice(n2);
                int ga = atoi(g1), gb = atoi(g2);  
                if (a >= 0 && b >= 0 && a != b && !jogou[a][b]) {
                    jogou[a][b] = 1;
                    registrar(&times[a], ga, gb);
                    registrar(&times[b], gb, ga);
                }
            }
        }
    }
    fclose(f);
}

void cadastrar() {
    if (qtd >= MAX) {
        printf("\nLimite maximo de %d times atingido!\n", MAX);
        return;
    }

    Time novo = {0};
    printf("\nNome do time: ");
    fgets(novo.nome, sizeof(novo.nome), stdin);
    tirarEnter(novo.nome);


    for (int i = 0; novo.nome[i] != '\0'; i++)
        if (novo.nome[i] == ';') novo.nome[i] = ' ';

    if (novo.nome[0] == '\0') {
        printf("Nome invalido!\n");
        return;
    }
    if (indice(novo.nome) >= 0) {
        printf("Ja existe um time com esse nome!\n");
        return;
    }

    times[qtd] = novo;
    qtd++;

    FILE *f = fopen(ARQ_JOGOS, "a");
    if (f) { fprintf(f, "TIME;%s\n", novo.nome); fclose(f); }

    salvar();
    printf("Time cadastrado e salvo com sucesso!\n");
}


int lerInt(const char *msg, int min, int max) {
    char buf[50];
    int v;
    while (1) {
        printf("%s", msg);
        if (!fgets(buf, sizeof(buf), stdin)) return -1;
        if (sscanf(buf, "%d", &v) == 1 && v >= min && v <= max) return v;
        printf("Valor invalido! Digite um numero entre %d e %d.\n", min, max);
    }
}

void registrarPartida() {
    if (qtd < 2) {
        printf("\nCadastre pelo menos 2 times para registrar uma partida!\n");
        return;
    }

    printf("\n--- TIMES CADASTRADOS ---\n");
    for (int i = 0; i < qtd; i++)
        printf("%2d. %s\n", i + 1, times[i].nome);

    int a = lerInt("\nNumero do time mandante (0 para cancelar): ", 0, qtd);
    if (a <= 0) { printf("Operacao cancelada.\n"); return; }
    int b = lerInt("Numero do time visitante (0 para cancelar): ", 0, qtd);
    if (b <= 0) { printf("Operacao cancelada.\n"); return; }
    a--; b--; 

    if (a == b) {
        printf("Um time nao pode jogar contra ele mesmo!\n");
        return;
    }
    if (jogou[a][b]) {
        printf("Essa partida (%s X %s) ja foi registrada!\n", times[a].nome, times[b].nome);
        return;
    }

    printf("Gols de %s", times[a].nome);
    int ga = lerInt(": ", 0, 99);
    if (ga < 0) return;
    printf("Gols de %s", times[b].nome);
    int gb = lerInt(": ", 0, 99);
    if (gb < 0) return;

    printf("\n--- RESULTADO REGISTRADO ---\n");
    printf("%s %d x %d %s\n", times[a].nome, ga, gb, times[b].nome);

    jogou[a][b] = 1;
    registrar(&times[a], ga, gb);
    registrar(&times[b], gb, ga);

    FILE *f = fopen(ARQ_JOGOS, "a");
    if (f) { fprintf(f, "JOGO;%s;%s;%d;%d\n", times[a].nome, times[b].nome, ga, gb); fclose(f); }

    salvar();
    printf("Tabela atualizada e salva!\n");
}


int mencionaTime(const char *linha, const char *nome) {
    char copia[200];
    strcpy(copia, linha);  

    char *tipo = strtok(copia, ";");
    if (tipo == NULL) return 0;

    if (strcmp(tipo, "TIME") == 0) {
        char *n = strtok(NULL, ";");
        return n != NULL && strcmp(n, nome) == 0;
    }
    if (strcmp(tipo, "JOGO") == 0) {
        char *n1 = strtok(NULL, ";");
        char *n2 = strtok(NULL, ";");
        return (n1 != NULL && strcmp(n1, nome) == 0) ||
               (n2 != NULL && strcmp(n2, nome) == 0);
    }
    return 0;
}

void excluir() {
    if (qtd == 0) {
        printf("\nNenhum time cadastrado para excluir.\n");
        return;
    }

    printf("\n--- TIMES CADASTRADOS ---\n");
    for (int i = 0; i < qtd; i++)
        printf("%2d. %s\n", i + 1, times[i].nome);

    int a = lerInt("\nNumero do time a excluir (0 para cancelar): ", 0, qtd);
    if (a <= 0) { printf("Operacao cancelada.\n"); return; }
    a--;

    char nome[50], resp[10];
    strcpy(nome, times[a].nome);

    printf("\nATENCAO: excluir \"%s\" tambem apaga todas as partidas dele.\n", nome);
    printf("Confirmar exclusao? (s/n): ");
    if (!fgets(resp, sizeof(resp), stdin) || (resp[0] != 's' && resp[0] != 'S')) {
        printf("Operacao cancelada.\n");
        return;
    }

    
    FILE *in = fopen(ARQ_JOGOS, "r");
    FILE *out = fopen(ARQ_TMP, "w");
    if (!in || !out) {
        if (in) fclose(in);
        if (out) fclose(out);
        printf("Erro ao acessar os arquivos. Exclusao cancelada.\n");
        return;
    }

    char linha[200];
    while (fgets(linha, sizeof(linha), in)) {
        tirarEnter(linha);
        if (!mencionaTime(linha, nome))
            fprintf(out, "%s\n", linha);
    }
    fclose(in);
    fclose(out);

   
    remove(ARQ_JOGOS);
    rename(ARQ_TMP, ARQ_JOGOS);

  
    char arq[80];
    nomeArquivo(nome, arq);
    remove(arq);

    
    qtd = 0;
    for (int i = 0; i < MAX; i++)
        for (int j = 0; j < MAX; j++)
            jogou[i][j] = 0;
    carregar();

    salvar();
    printf("\nTime \"%s\" excluido e tabela atualizada!\n", nome);
}
