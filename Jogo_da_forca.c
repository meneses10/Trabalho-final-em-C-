#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <locale.h>
//alteracao 
//segunda alteracao 
//Olá, mundo
typedef struct {
    char palavra[30];
    char dica[100];        
    char explicacao[150];  
} BancoDePalavras;

void desenharForca(int erros) {
    printf("\n");
    if (erros == 0)      printf("|---------\n|\n|\n|\n|\n");
    else if (erros == 1) printf("|---------\n|        O\n|\n|\n|\n");
    else if (erros == 2) printf("|---------\n|        O\n|        |\n|\n|\n");
    else if (erros == 3) printf("|---------\n|        O\n|       /|\n|\n|\n");
    else if (erros == 4) printf("|---------\n|        O\n|       /|\\\n|\n|\n");
    else if (erros == 5) printf("|---------\n|        O\n|       /|\\\n|       /\n|\n");
    else if (erros == 6) printf("|---------\n|        O\n|       /|\\\n|       / \\\n|\nFim de jogo!\n");
    printf("\n");
}

int main(void) {
    srand(time(NULL));

    BancoDePalavras bancoDePalavras[] = {
        {"PRINTF", "Funcao de saida padrao", "Funcao utilizada para exibir dados formatados na tela/terminal de linha."},
        {"SCANF", "Funcao de entrada padrao", "Funcao utilizada para ler dados formatados digitados pelo teclado."},
        {"WHILE", "Laco baseado em uma condicao", "Uma estrutura de controle de fluxo que repete um bloco de codigo enquanto a condicao for verdadeira."},
        {"IF", "Estrutura de controle de fluxo", "Uma estrutura que permite executar um bloco de codigo apenas se uma condicao for verdadeira."},
        {"DO", "Laco de repeticao com iteracao definida", "Uma estrutura de controle de fluxo que repete um bloco de codigo um numero definido de vezes."},
        {"INCLUDE", "Diretiva de pre-processamento", "Usada para incluir bibliotecas ou arquivos de cabecalho no codigo fonte."},
        {"ARRAY", "Estrutura de dados para armazenar multiplos valores", "Uma estrutura de dados que armazena uma colecao de elementos do mesmo tipo, acessados por um indice."},
        {"STRUCT", "Estrutura de dados composta por varios tipos", "Uma estrutura que permite agrupar diferentes tipos de dados em um unico tipo definido pelo usuario."},
        {"FUNCTION", "Bloco de codigo reutilizavel", "Um bloco de codigo que realiza uma tarefa especifica e pode ser chamado em diferentes partes do programa."},
        {"CONSTANT", "Valor fixo que nao muda", "Um valor que, uma vez definido, nao pode ser alterado durante a execucao do programa."},
        {"LOOP", "Estrutura de repeticao", "Uma estrutura de controle de fluxo que permite repetir um bloco de codigo enquanto uma condicao for verdadeira."},
        {"SWITCH", "Estrutura de selecao multipla", "Uma estrutura que permite selecionar entre varias opcoes com base no valor de uma expressao."},
        {"BREAK", "Interrompe a execucao de um laco ou switch", "Uma instrução que termina imediatamente a execução do laço ou switch em que se encontra."},
        {"RETURN", "Sai de uma funcao e retorna um valor", "Uma instrução que termina a execução de uma função e opcionalmente retorna um valor ao chamador."},        
        {"CHAR", "Tipo de dado para caracteres", "Um tipo de dado que representa um único caractere, geralmente armazenado como um valor inteiro."},
        {"INT", "Tipo de dado para numeros inteiros", "Um tipo de dado que representa números inteiros, positivos ou negativos, sem casas decimais."},
        {"FLOAT", "Tipo de dado para numeros com ponto flutuante", "Um tipo de dado que representa números reais, permitindo a representação de valores com casas decimais."},
        {"DOUBLE", "Tipo de dado para numeros com maior precisao", "Um tipo de dado que representa números reais com maior precisão e alcance do que o tipo float."},
       
    };

    int totalPalavras = sizeof(bancoDePalavras) / sizeof(bancoDePalavras[0]);
    char continuar; // Variável que vai controlar se o jogador quer repetir

    // ==========================================
    // INÍCIO DO LAÇO DE REPETIÇÃO DO JOGO INTEIRO
    // ==========================================
    do {
        int indiceSorteado = rand() % totalPalavras;
        
        char palavraSecreta[30];
        char dicaConceito[100];
        char explicacaoConceito[150];
        
        strcpy(palavraSecreta, bancoDePalavras[indiceSorteado].palavra);
        strcpy(dicaConceito, bancoDePalavras[indiceSorteado].dica);
        strcpy(explicacaoConceito, bancoDePalavras[indiceSorteado].explicacao);

        int tamanho = strlen(palavraSecreta);
        char palavraTela[30];
        
        for (int i = 0; i < tamanho; i++) {
            palavraTela[i] = '_';
        }
        palavraTela[tamanho] = '\0';

        int erros = 0;
        char palpite;
        int usouDica = 0; 

        printf("\n=========================================\n");
        printf("--- JOGO DA FORCA: APRENDA LINGUAGEM C ---\n");
        printf("Adivinhe o termo tecnico da linguagem para vencer!\n");
        printf("=========================================\n");

        while (erros < 6 && strcmp(palavraTela, palavraSecreta) != 0) {
            desenharForca(erros);

            printf("Palavra atual: ");
            for (int i = 0; i < tamanho; i++) {
                printf("%c ", palavraTela[i]);
            }
            printf("\n\n");

            if (!usouDica) {
                printf("[ Opcao: Digite '1' para ver uma dica ]\n");
            } else {
                printf("[ 💡 Dica activa: %s ]\n", dicaConceito);
            }

            printf("Digite uma letra: ");
            scanf(" %c", &palpite);
            palpite = toupper(palpite);

            if (palpite == '1' && !usouDica) {
                usouDica = 1;
                printf("\n----------------------------------------");
                printf("\n💡 DICA: %s", dicaConceito);
                printf("\n----------------------------------------\n");
                continue; 
            }

            int acertou = 0;
            for (int i = 0; i < tamanho; i++) {
                if (palavraSecreta[i] == palpite) {
                    palavraTela[i] = palpite;
                    acertou = 1;
                }
            }

            if (acertou == 0) {
                printf("Errou! A letra '%c' nao esta na palavra.\n", palpite);
                erros++;
            } else {
                printf("Boa! Letra encontrada.\n");
            }
        }

        desenharForca(erros);

        if (strcmp(palavraTela, palavraSecreta) == 0) {
            printf("Parabens! Voce acertou a palavra: %s 🎉\n", palavraSecreta);
        } else {
            printf("Que pena! O boneco rodou. A palavra era: %s\n", palavraSecreta);
        }

        printf("\n=========================================\n");
        printf("💡 REVISAO DO CONCEITO\n");
        printf("Termo: %s\n", palavraSecreta);
        printf("Explicacao: %s\n", explicacaoConceito);
        printf("=========================================\n");

        // Pergunta ao usuário se ele quer continuar jogando
        printf("\nDeseja jogar novamente? (S/N): ");
        scanf(" %c", &continuar);
        continuar = toupper(continuar); // Transforma em maiúsculo para aceitar 's' ou 'S'

    } while (continuar == 'S'); 

    printf("\nObrigado por jogar! Ate a proxima.\n");
    return 0;
}