# Validador de CPF em C
 
Validador de CPF feito em linguagem C pura, sem dependencias externas. Executa no terminal, aceita CPF com ou sem formatacao e retorna um diagnostico detalhado sobre a validade do documento.
 
---
 
## Funcionalidades
 
- Aceita CPF formatado (`123.456.789-09`) ou apenas digitos (`12345678909`)
- Remove automaticamente pontos, tracos e outros caracteres nao numericos
- Valida o comprimento (exatamente 11 digitos)
- Rejeita CPFs com todos os digitos iguais (ex: `111.111.111-11`)
- Calcula e confere os dois digitos verificadores pelo algoritmo oficial da Receita Federal
- Exibe o motivo exato da invalidacao
- Interface interativa no terminal com loop continuo
---
 
## Estrutura do Projeto
 
```
.
├── cpf.c   # Implementacao de todas as funcoes e funcao main
└── cpf.h   # Declaracoes das funcoes e constante CPF_LEN
```
 
---
 
## Exemplo de Uso
 
```
=========================================
       VALIDADOR DE CPF - Completo
=========================================
  Digite o CPF com ou sem formatacao.
  Exemplos:
  - 123.456.789-09
  - 12345678909
  Digite 'sair' para encerrar.
=========================================
 
CPF: 123.456.789-09
 
===================================================================
  CPF informado : 123.456.789-09
-------------------------------------------------------------------
  Status : VALIDO
 
  Os digitos verificadores batem e a estrutura esta correta.
 
  Obs: CPF matematicamente valido.
  Para confirmar se esta ativo na Receita Federal, consulte:
  https://servicos.receita.fazenda.gov.br
===================================================================
 
CPF: 111.111.111-11
 
===================================================================
  CPF informado : 111.111.111-11
-------------------------------------------------------------------
  Status : INVALIDO
  Motivo : Todos os digitos sao iguais.
           (ex: 111.111.111-11 nao existe)
===================================================================
 
CPF: sair
Encerrando o programa. Ate mais!
```
 
---
 
## Algoritmo de Validacao
 
O CPF e validado em tres etapas:
 
1. **Comprimento** — deve ter exatamente 11 digitos numericos.
2. **Digitos iguais** — CPFs como `000.000.000-00` sao invalidos por definicao.
3. **Digitos verificadores** — calculados com base nos 9 primeiros digitos usando pesos decrescentes e modulo 11:
```
Peso inicial = 10 (para o 1o digito verificador) e 11 (para o 2o)
Resto = Soma % 11
Digito = (Resto < 2) ? 0 : (11 - Resto)
```
 
---
 
## Codigos de Retorno de `valida_cpf()`
 
| Codigo | Significado                              |
|--------|------------------------------------------|
| `0`    | CPF valido                               |
| `-1`   | Comprimento diferente de 11 digitos      |
| `-2`   | Todos os digitos sao iguais              |
| `-3`   | Primeiro digito verificador incorreto    |
| `-4`   | Segundo digito verificador incorreto     |
 
---
 
## Observacao
 
Um CPF matematicamente valido nao garante que esteja ativo ou cadastrado na Receita Federal. Para verificar a situacao cadastral, consulte:
 
https://servicos.receita.fazenda.gov.br
 
