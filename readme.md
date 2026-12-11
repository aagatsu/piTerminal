# Terminal PI II

Terminal desenvolvido em linguagem C para o Projeto Integrador II (Cibersegurança e Criptografia), PUC-Campinas.

O programa mostra um prompt, lê o que o usuário digita, interpreta a linha como um comando e executa a ação correspondente, repetindo o processo até o usuário digitar `sair`.

## Integrantes

- Ana Lúcia Eller Sano - RA: 26026041 (NALUzy)
- Ana Carolina Dias - RA: 26028667 (anadsvieira)
- Emile Cristine Gomes Nogueira - RA: 26892562 (EmileCristine)
- Gustavo Souza Carreira Filho - RA: 26891432 (aagatsu)
- João Carlin - RA: 26004347 (joaocarlin-ds)
- Thamize Muniz Bueno - RA: 26027163 (muniztb)

## Compilação

É preciso ter o `gcc` instalado. O projeto não usa bibliotecas de criptografia.

```
gcc *.c auth/*.c -o main
```

## Uso

```
./main
```

No Windows, use `.\main.exe`.

O prompt aparece como `>`. Digite um comando e aperte Enter. Para sair, digite `sair`.

## Comandos

### Gerais

| Comando | O que faz |
|---|---|
| `ajuda` | Lista todos os comandos. |
| `ajuda <comando>` | Mostra a sintaxe e um exemplo do comando. |
| `sair` | Encerra o terminal. |
| `ec <texto>` | Escreve o texto na tela. |
| `criar <arquivo> <texto>` | Cria um arquivo com o texto (substitui, se já existir). |
| `cat <arquivo>` | Mostra o conteúdo de um arquivo. |

### Usuários e sessão

| Comando | O que faz |
|---|---|
| `registrar <usuario>` | Cria uma conta. A senha é pedida duas vezes. |
| `login <usuario>` | Pede a senha e inicia a sessão. |
| `logout` | Encerra a sessão atual. |
| `quem-sou` | Mostra o usuário da sessão. |

### Cifra de César

| Comando | O que faz |
|---|---|
| `cesar cifrar -t <texto> <deslocamento>` | Cifra um texto. |
| `cesar cifrar -f <arquivo> <deslocamento>` | Cifra um arquivo; gera `<arquivo>.cifrado`. |
| `cesar decifrar -t <texto> <deslocamento>` | Decifra um texto. |
| `cesar decifrar -f <arquivo> <deslocamento>` | Decifra um arquivo; gera `<arquivo>.decifrado`. |

### Cifra de Vigenère

| Comando | O que faz |
|---|---|
| `vigenere cifrar -t <texto> <chave>` | Cifra um texto. |
| `vigenere cifrar -f <arquivo> <chave>` | Cifra um arquivo; gera `<arquivo>.cifrado`. |
| `vigenere decifrar -t <texto> <chave>` | Decifra um texto. |
| `vigenere decifrar -f <arquivo> <chave>` | Decifra um arquivo; gera `<arquivo>.decifrado`. |

## Exemplos

```
> cesar cifrar -t ABC 3
DEF
> vigenere cifrar -t ATAQUE SOL
SHLIIP
> vigenere decifrar -t SHLIIP SOL
ATAQUE
> registrar ana
Senha:
Repita a senha:
Usuario ana cadastrado com sucesso.
> login ana
Senha:
Bem-vindo, ana!
> quem-sou
ana
> logout
Sessao encerrada.
```

## Regras de uso

- **Aspas:** um texto com espaços deve ficar entre aspas duplas, como em `cesar cifrar -t "ola mundo" 3`. Em `ec` e `criar`, palavras soltas também funcionam.
- **Deslocamento (César):** número inteiro de 0 a 25.
- **Chave (Vigenère):** somente letras, sem espaços, números ou acentos. Maiúsculas e minúsculas na chave têm o mesmo efeito.
- **Letras:** as cifras preservam maiúsculas e minúsculas. Espaços, números, pontuação e letras acentuadas não mudam.
- **Nomes de arquivo:** `criar` não aceita barras (`/` ou `\`).
- **Usuário:** até 50 caracteres, sem espaços, e não pode repetir.
- **Senha:** de 1 a 50 caracteres, sem espaços nem aspas e sem conter apenas números. Antes de ser gravada, é cifrada com Vigenère usando a chave `matrix`.

## Organização do código

| Arquivo | Conteúdo |
|---|---|
| `main.c` | Laço principal e escolha do comando. |
| `entrada.c` / `entrada.h` | Leitura da linha, separação em palavras e comparação de textos. |
| `comandos.c` / `comandos.h` | `ajuda` e `ec`. |
| `arquivos.c` / `arquivos.h` | `criar` e `cat`. |
| `cesar.c` / `cesar.h` | Cifra de César. |
| `vigenere.c` / `vigenere.h` | Algoritmo da cifra de Vigenère. |
| `vigenere_cmd.c` | Comando `vigenere`: validação, texto e arquivo. |
| `auth/auth.h` e `auth/auth_core.c` | Declarações e funções compartilhadas da autenticação. |
| `auth/registrar.c`, `login.c`, `logout.c`, `quem_sou.c` | Um arquivo para cada comando de usuário. |
| `cores.h` | Cores ANSI usadas nas mensagens. |
| `usuarios.txt` | Contas cadastradas, uma por linha. |

## Limitações conhecidas

- A proteção da senha é simples e reversível: a chave é fixa e está no código. Números e símbolos não são alterados. Não use senhas reais.
- A senha aparece na tela enquanto é digitada.
- Linhas e palavras têm no máximo 255 caracteres.

## Estado do projeto

- [x] Entrega A1: `ajuda`, `sair`, `ec`, `criar`, `cat` e cifra de César.
- [x] Entrega A2: `registrar`, `login`, `logout`, `quem-sou` e cifra de Vigenère.
- [x] Senha transformada antes de ser gravada.
