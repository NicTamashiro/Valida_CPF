#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "cpf.h"


int limpa_cpf(const char *entrada, char *saida){
    int count = 0;
    for(int i = 0; entrada[i] != '\0' && count < CPF_LEN + 1; i++){
        if(isdigit((unsigned char)entrada[i])){     // isdigit espera unsigned char ou EOF; o cast evita problemas com char negativo
            saida[count++] = entrada[i];
        }
    }
    saida[count] = '\0';
    return count;
}

void cabecalho(){
    printf("=========================================\n");
    printf("       VALIDADOR DE CPF - Completo       \n");
    printf("=========================================\n");
    printf("  Digite o CPF com ou sem formatacao.\n");
    printf("  Exemplos:\n");
    printf("  - 123.456.789-09\n");
    printf("  - 12345678909\n");
    printf("  Digite 'sair' para encerrar.\n");
    printf("=========================================\n\n");
}

int todos_iguais(const char *digitos){
    for(int i = 1; i < CPF_LEN; i++){
        if(digitos[i] != digitos[0]) return 0;
    }
    return 1;
}

int calcula_digito(const char *digitos, int n){
    int soma = 0;
    int peso = n + 1;

    for(int i = 0; i < n; i++){
        soma += (digitos[i] - '0') * peso;
        peso--;
    }

    int resto = soma % 11;
    return (resto < 2) ? 0 : (11 - resto);
}

int valida_cpf(const char *digitos){
    if (strlen(digitos) != CPF_LEN) return -1;

    if (todos_iguais(digitos)) return -2;

    int d1 = calcula_digito(digitos, 9);
    if(d1 != (digitos[9] - '0')) return -3;

    int d2 = calcula_digito(digitos, 10);
        if(d2 != (digitos[10] - '0')) return -4;

        return 0;
}

void formata_cpf(const char *digitos, char *saida){
    saida[0]  = digitos[0];
    saida[1]  = digitos[1];
    saida[2]  = digitos[2];
    saida[3]  = '.';
    saida[4]  = digitos[3];
    saida[5]  = digitos[4];
    saida[6]  = digitos[5];
    saida[7]  = '.';
    saida[8]  = digitos[6];
    saida[9]  = digitos[7];
    saida[10] = digitos[8];
    saida[11] = '-';
    saida[12] = digitos[9];
    saida[13] = digitos[10];
    saida[14] = '\0';
}

void exibe_resultado(int resultado, const char*digitos){
    char cpf_formatado[15];
    formata_cpf(digitos, cpf_formatado);

    printf("\n");
    printf("===================================================================\n");
    printf("  CPF informado : %s\n", cpf_formatado);
    printf("-------------------------------------------------------------------\n");

    switch (resultado) {
        case 0:
            printf("  Status : VALIDO\n");
            printf("\n");
            printf("  Os digitos verificadores batem e a estrutura esta correta.\n");
            printf("\n");
            printf("  Obs: CPF matematicamente valido.\n");
            printf("  Para confirmar se esta ativo na Receita Federal, consulte:\n");
            printf("  https://servicos.receita.fazenda.gov.br\n");
            break;
        case -1:
            printf("  Status : INVALIDO\n");
            printf("  Motivo : O CPF deve ter 11 digitos.\n");
            break;
        case -2:
            printf("  Status : INVALIDO\n");
            printf("  Motivo : Todos os digitos sao iguais.\n");
            printf("           (ex: 111.111.111-11 nao existe)\n");
            break;
        case -3:
            printf("  Status : INVALIDO\n");
            printf("  Motivo : primeiro digito verificador incorreto.\n");
            break;
        case -4:
            printf("  Status : INVALIDO\n");
            printf("  Motivo : segundo digito verificador incorreto.\n");
            break;
        default:
            printf("  Status : ERRO DESCONHECIDO\n");
            break;
    }

    printf("===================================================================\n\n");
}

int main(){

    char entrada[64];
    char digitos[CPF_LEN + 2];   // margem para detectar digitos a mais 

    cabecalho();

    int continuar = 1;

    do{
        printf("CPF: ");

        if (fgets(entrada, sizeof(entrada), stdin) == NULL){
            continuar = 0;
            continue;
        }

        entrada[strcspn(entrada, "\n")] = '\0';

        if(strcmp(entrada, "sair") == 0 || strcmp(entrada, "SAIR") == 0){
            printf("Encerrando o programa. Ate mais!\n");
            continuar = 0;
            continue;
        }

        int n = limpa_cpf(entrada, digitos);

        int resultado = valida_cpf(digitos);

        if(resultado == -1){
            printf("\n  Entrada: '%s'\n", entrada);
            printf("  Digitos encontrados: %d (esperado: 11)\n", n);
        }

        exibe_resultado(resultado, (n == CPF_LEN) ? digitos : "00000000000");

    } while(continuar);

    return 0;
}