#define CPF_LEN 11

int limpa_cpf(const char *entrada, char *saida);
void cabecalho();
int todos_iguais(const char *digitos);
int valida_cpf(const char *digitos);
int calcula_digito(const char *digitos, int n);
void exibe_resultado(int resultado, const char*digitos);
void formata_cpf(const char *digitos, char *saida);
