#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define maxPaises 20
#define maxPaisWordLimit 30
#define maxFatos 100
#define maxFatosTexto 100

// Larguras padrão das caixas
#define LARGURA_PADRAO 42
#define LARGURA_FATOS 106

// Definindo os vetores de paises e fatos de cada pais
char paises[maxPaises][maxPaisWordLimit] = {
    "Brazil", "China", "Japan", "United States of America",
    "Greece", "Mexico", "Nigeria", "Australia"
};
int tamanhoPaises = 8;

char fatos[maxPaises][maxFatos][maxFatosTexto] = {
    {"Colonizacao e forte imigracao fizeram a diversidade ser um ponto forte no pais",
     "Ma administracao no ultimo seculo fez o pais tomar uma posicao subalterna as grandes potencias"},
    {"e o pais mais antigo da historia ainda em funcionamento"},
    {"cometeu crimes de guerra foi o unico pais que sofreu um ataque nuclear"},
    {"e atualmente a maior economia do mundo"},
    {"o nascimento da democracia e o berco da filosofia e matematica"},
    {"e o berco de varios imperios pre hispanicos"},
    {"e a maior populacao negra do mundo"},
    {"e a maior ilha do mundo e uma das maiores biodversidades"}
};
int fatosTotais = 8;

// ==========================================
// FUNÇÕES DE CAIXA (COM "ARGUMENTO OPCIONAL")
// ==========================================

// 1. Bordas (+=--==--=+)
void imprimirBordaCustom(int largura) {
    printf("+");
    for (int i = 0; i < largura - 2; i++) {
        if (i % 4 == 0 || i % 4 == 3) {
            printf("=");
        } else {
            printf("-");
        }
    }
    printf("+\n");
}

void imprimirBorda() {
    imprimirBordaCustom(LARGURA_PADRAO);
}

// 2. Linha simples de texto (| Texto       |)
void imprimirLinhaCustom(const char *texto, int largura) {
    int tamanhoTexto = 0;
    while (texto[tamanhoTexto] != '\0') {
        tamanhoTexto++;
    }

    int espacos = (largura - 4) - tamanhoTexto;
    printf("| %s", texto);
    for (int i = 0; i < espacos; i++) {
        printf(" ");
    }
    printf(" |\n");
}

void imprimirLinha(const char *texto) {
    imprimirLinhaCustom(texto, LARGURA_PADRAO);
}

// 3. Linha numerada (|  0 - Texto  |)
void imprimirItemCustom(int indice, const char *texto, int largura) {
    int tamanhoTexto = 0;
    while (texto[tamanhoTexto] != '\0') {
        tamanhoTexto++;
    }

    // "%2d - " sempre ocupa exatamente 5 caracteres
    int espacos = (largura - 4) - (5 + tamanhoTexto);
    printf("| %2d - %s", indice, texto);
    for (int i = 0; i < espacos; i++) {
        printf(" ");
    }
    printf(" |\n");
}

void imprimirItem(int indice, const char *texto) {
    imprimirItemCustom(indice, texto, LARGURA_PADRAO);
}

// 4. Título / Mensagem destacada em caixa
void imprimirTituloCustom(const char *titulo, int largura) {
    printf("\n");
    imprimirBordaCustom(largura);
    imprimirLinhaCustom(titulo, largura);
    imprimirBordaCustom(largura);
}

void imprimirTitulo(const char *titulo) {
    imprimirTituloCustom(titulo, LARGURA_PADRAO);
}

// ==========================================
// FUNÇÕES DO CRUD
// ==========================================

void formattingTextPais(int pais) {
    // Usa a largura padrão (42) sem precisar passar o argumento!
    imprimirItem(pais, paises[pais]);
}

void getFatos(int pais) {
    // Aqui precisamos da caixa maior (106), então usamos a versão Custom
    printf("\n");
    imprimirBordaCustom(LARGURA_FATOS);

    // Monta "Fatos do(a) " direto com printf
    int tamPais = strlen(paises[pais]);
    int espacosTitulo = (LARGURA_FATOS - 4) - (12 + tamPais);
    printf("| Fatos do(a) %s", paises[pais]);
    for (int i = 0; i < espacosTitulo; i++) printf(" ");
    printf(" |\n");

    imprimirBordaCustom(LARGURA_FATOS);

    int encontrou = 0;
    for (int i = 0; i < maxFatos; i++) {
        if (strcmp(fatos[pais][i], "") != 0) {
            imprimirItemCustom(i, fatos[pais][i], LARGURA_FATOS);
            encontrou = 1;
        }
    }

    if (!encontrou) {
        imprimirLinhaCustom("Nenhum fato cadastrado para este pais.", LARGURA_FATOS);
    }
    imprimirBordaCustom(LARGURA_FATOS);
}

void createFatos(int pais) {
    imprimirTitulo("Criar Novo Fato");

    if (fatosTotais < maxFatos) {
        char novoFato[maxFatosTexto];
        imprimirLinha("Digite o fato abaixo:");
        imprimirBorda();
        printf("> ");

        getchar(); // Limpar o buffer
        fgets(novoFato, maxFatosTexto, stdin);
        novoFato[strcspn(novoFato, "\n")] = 0;

        for (int i = 0; i < maxFatos; i++) {
            if (strcmp(fatos[pais][i], "") == 0) {
                strcpy(fatos[pais][i], novoFato);
                break;
            }
        }
        fatosTotais++;
        imprimirTitulo("Fato adicionado com sucesso!");
    } else {
        imprimirTitulo("Limite de fatos atingido!");
    }
}

void updateFatos(int pais) {
    getFatos(pais);
    int updateEscolha = -1;

    imprimirTitulo("Atualizar Fato");
    imprimirLinha("Escolha um fato para alterar:");
    imprimirBorda();
    printf("> ");

    if (scanf("%d", &updateEscolha) != 1 || updateEscolha < 0 || updateEscolha >= maxFatos || strcmp(fatos[pais][updateEscolha], "") == 0) {
        while (getchar() != '\n');
        imprimirTitulo("Fato invalido ou inexistente!");
        return;
    }
    getchar(); // Limpar buffer

    char novoFato[maxFatosTexto];
    imprimirTitulo("Escreva o novo fato:");
    printf("> ");
    fgets(novoFato, maxFatosTexto, stdin);
    novoFato[strcspn(novoFato, "\n")] = 0;

    strcpy(fatos[pais][updateEscolha], novoFato);
    imprimirTitulo("Fato atualizado com sucesso!");
}

void deleteFatos(int pais) {
    getFatos(pais);
    int deleteEscolha = -1;

    imprimirTitulo("Deletar Fato");
    imprimirLinha("Escolha um fato para deletar:");
    imprimirBorda();
    printf("> ");

    if (scanf("%d", &deleteEscolha) != 1) {
        while (getchar() != '\n');
        imprimirTitulo("Entrada invalida!");
        return;
    }

    if (deleteEscolha < 0 || deleteEscolha >= maxFatos || strcmp(fatos[pais][deleteEscolha], "") == 0) {
        imprimirTitulo("Fato invalido ou inexistente!");
        return;
    }

    for (int i = deleteEscolha; i < maxFatos - 1; i++) {
        if (strcmp(fatos[pais][i], "") != 0) {
            strcpy(fatos[pais][i], fatos[pais][i + 1]);
        } else {
            break;
        }
    }
    strcpy(fatos[pais][maxFatos - 1], "");

    if (fatosTotais > 0) {
        fatosTotais--;
    }
    imprimirTitulo("Fato deletado com sucesso!");
}

void deleteAllFatosPais(int pais) {
    int fatosDeletados = 0;
    for (int i = 0; i < maxFatos; i++) {
        if (strcmp(fatos[pais][i], "") != 0) {
            strcpy(fatos[pais][i], "");
            fatosDeletados++;
        } else {
            break;
        }
    }
    fatosTotais -= fatosDeletados;
    imprimirTitulo("Todos os fatos foram removidos!");
}

void getPaises() {
    imprimirLinha("Paises:");
    imprimirBorda();
    for (int i = 0; i < tamanhoPaises; i++) {
        formattingTextPais(i);
    }
}

void createPais() {
    imprimirTitulo("Criar Novo Pais");

    if (tamanhoPaises < maxPaises) {
        char novoPais[maxPaisWordLimit];
        imprimirLinha("Digite o nome do novo pais:");
        imprimirBorda();
        printf("> ");

        getchar();
        fgets(novoPais, maxPaisWordLimit, stdin);
        novoPais[strcspn(novoPais, "\n")] = 0;

        for (int i = 0; i < maxPaises; i++) {
            if (strcmp(paises[i], "") == 0) {
                strcpy(paises[i], novoPais);
                break;
            }
        }
        tamanhoPaises++;
        imprimirTitulo("Pais adicionado com sucesso!");
    } else {
        imprimirTitulo("Limite de paises atingido!");
    }
}

void deletePais(int pais) {
    deleteAllFatosPais(pais);

    for (int i = pais; i < tamanhoPaises - 1; i++) {
        for (int j = 0; j < maxFatos; j++) {
            strcpy(fatos[i][j], fatos[i + 1][j]);
        }
        strcpy(paises[i], paises[i + 1]);
    }

    strcpy(paises[tamanhoPaises - 1], "");
    for (int j = 0; j < maxFatos; j++) {
        strcpy(fatos[tamanhoPaises - 1][j], "");
    }

    tamanhoPaises--;
    imprimirTitulo("Pais deletado com sucesso!");
}

int crudText(const char *pais) {
    int operacao = -1;

    printf("\n");
    imprimirBorda();
    imprimirLinha(pais);
    imprimirBorda();

    imprimirLinha("1 - Ler os Fatos");
    imprimirLinha("2 - Criar Fatos");
    imprimirLinha("3 - Atualizar Fatos");
    imprimirLinha("4 - Deletar Fatos");

    // Linha "5 - Deletar " com cálculo direto
    int tamPais = strlen(pais);
    int espacosDel = (LARGURA_PADRAO - 4) - (12 + tamPais);
    printf("| 5 - Deletar %s", pais);
    for (int i = 0; i < espacosDel; i++) printf(" ");
    printf(" |\n");

    imprimirLinha("6 - Voltar");
    imprimirBorda();
    printf("> ");

    scanf("%d", &operacao);
    return operacao;
}

void gerenciarPais(int pais) {
    int operacao = -1;
    while (1) {
        operacao = crudText(paises[pais]);
        if (operacao == 1) {
            getFatos(pais);
            sleep(1);
        } else if (operacao == 2) {
            createFatos(pais);
            sleep(1);
        } else if (operacao == 3) {
            updateFatos(pais);
            sleep(1);
        } else if (operacao == 4) {
            deleteFatos(pais);
            sleep(1);
        } else if (operacao == 5) {
            deletePais(pais);
            sleep(1);
            break;
        } else if (operacao == 6) {
            break;
        } else {
            imprimirTitulo("Operacao invalida!");
        }
    }
}

int main() {
    int loopCondition = 1, escolha = -1;

    while (loopCondition) {
        imprimirTitulo("Escolha um dos paises!");
        getPaises();
        imprimirBorda();

        imprimirLinha("Opcoes adicionais:");
        imprimirBorda();
        imprimirItem(tamanhoPaises, "Criar Paises");
        imprimirItem(tamanhoPaises + 1, "Sair");
        imprimirBorda();

        printf("> ");
        scanf("%d", &escolha);

        if (escolha == tamanhoPaises) {
            createPais();
            sleep(1);
        } else if (escolha == tamanhoPaises + 1) {
            loopCondition = 0;
        } else if (escolha >= 0 && escolha < tamanhoPaises) {
            gerenciarPais(escolha);
        } else {
            imprimirTitulo("Escolha invalida!");
        }
    }

    return 0;
}
