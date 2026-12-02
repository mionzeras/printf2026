*This project has been created as part of the 42 curriculum by gcampos.*

# ft_printf

🇬🇧 [English](#english) | 🇧🇷 [Português](#português)

---

## English

> Because `ft_putnbr()` and `ft_putstr()` aren't enough.

### Description

**ft_printf** is a reimplementation of the `printf()` function from the C standard library. It is built as a static library, `libftprintf.a`, that can be reused in future 42 projects.

The main goal of the project is to learn how **variadic functions** work in C: functions that accept a variable number of arguments of different types, like `printf()` itself. To do that, the project uses the macros from `<stdarg.h>` (`va_list`, `va_start`, `va_arg` and `va_end`).

Prototype:

```c
int	ft_printf(const char *str, ...);
```

The function writes the format string to the standard output, replacing each conversion with the next argument, and returns the **number of characters printed**.

#### Supported conversions

| Conversion | Description | Argument read with `va_arg` |
| --- | --- | --- |
| `%c` | A single character | `int` (a `char` is promoted to `int`) |
| `%s` | A string (`(null)` if the pointer is `NULL`) | `char *` |
| `%p` | A `void *` pointer in hexadecimal, with the `0x` prefix (`(nil)` if `NULL`) | `void *` |
| `%d` | A signed decimal number | `int` |
| `%i` | A signed integer in base 10 | `int` |
| `%u` | An unsigned decimal number | `unsigned int` |
| `%x` | A number in lowercase hexadecimal | `unsigned int` |
| `%X` | A number in uppercase hexadecimal | `unsigned int` |
| `%%` | A percent sign | — |

#### Project rules

- Written in C, following the 42 **Norm**, and compiled with `cc` and `-Wall -Wextra -Werror`.
- Allowed functions: `malloc`, `free`, `write`, `va_start`, `va_arg`, `va_copy`, `va_end`.
- The buffer management of the original `printf()` must **not** be implemented.
- The library is created with `ar` (`libtool` is forbidden).
- The output is compared against the original `printf()`.

### How variadic functions work

When `ft_printf("%d %s", 42, "hi")` is called, all the arguments are already in memory (CPU registers and the stack) before the function starts. A regular function gives a name to each parameter, but a variadic function only names the first one (`str`). The others are there, but the function does not know **how many** there are or **what type** they have.

The `<stdarg.h>` macros work like a **cursor** moving along a queue of arguments:

```
[ str ] [ 42 ] [ "hi" ]
           ↑
   va_start(args, str) places the cursor right after str

va_arg(args, int)      → returns 42 and moves forward
va_arg(args, char *)   → returns "hi" and moves forward
```

| Macro | What it does |
| --- | --- |
| `va_list args;` | Declares the cursor. |
| `va_start(args, str);` | Places the cursor right after the last named parameter. **It does not copy anything.** |
| `va_arg(args, type)` | **Reads** the current argument as `type` and **moves** the cursor to the next one. Always in order, it cannot go back. |
| `va_end(args);` | Ends the traversal. Each `va_start` needs a `va_end` in the same function. |

Since the cursor only knows *where* it is, not *what* is there, someone has to tell it the type of each argument. In `printf`, that information comes from the **format string**: the letter after each `%`. If the format does not match the arguments, `va_arg` reads garbage (undefined behavior), and nothing warns about it.

One important detail is **type promotion**: small types are promoted when passed to a variadic function. A `char` arrives as an `int`, so `%c` is read with `va_arg(args, int)`, never with `char`.

### Algorithm and data structures

#### Structure in three layers

The code is split into three layers, each one with a single responsibility:

1. **`ft_printf`** (`ft_printf.c`): walks through the format string one character at a time. A normal character is written directly. When a `%` is found, it moves to the next character (the conversion letter) and calls the dispatcher.
2. **`ft_print_args`** (`ft_printf.c`): the dispatcher. It looks at the conversion letter, reads the argument with the correct type using `va_arg`, and calls the right printing function.
3. **Printing functions** (`ft_put_utils.c`, `ft_put_utils2.c`): they receive a ready value (an `int`, a `char *`…), write it with `write` and return how many characters were written. They know nothing about `va_list`.

```
ft_printf("Age: %d\n", 42)
   │
   ├─ 'A','g','e',':',' '  → ft_pfputchar()                  (+1 each)
   ├─ '%' → next char 'd'  → ft_print_args(&args, 'd')
   │                            └─ va_arg(*args, int) = 42
   │                               → ft_pfputnbr(42)          (+2)
   └─ '\n'                 → ft_pfputchar()                  (+1)

return 8
```

**Why this structure:** the Norm limits each function to 25 lines. Putting all the `va_arg` calls inside `ft_printf` would make it too long, so they are grouped in the dispatcher. The printing functions stay simple and reusable because they only receive values.

#### Counting the characters

Every printing function returns the number of characters it wrote, and `ft_printf` adds them up in `len`. That sum is the return value.

#### Passing the `va_list` by address

The dispatcher receives `&args` (a `va_list *`) and uses `va_arg(*args, type)`. According to `man 3 stdarg`, if a `va_list` is passed **by value** to a function that calls `va_arg`, the original becomes undefined after that function returns. Passing its address guarantees that there is only one cursor, shared by `ft_printf` and the dispatcher.

#### A single function for every base

`%u`, `%x`, `%X` and `%p` all use the same recursive function:

```c
int	ft_pfputbase(unsigned long n, char *base);
```

The base is a **string used as a lookup table**: `"0123456789"`, `"0123456789abcdef"` or `"0123456789ABCDEF"`. The size of the base is the length of the string, and each digit is printed with `base[n % size]`. The recursion prints the most significant digits first (`n / size`). This removes the need for any `if` to separate numbers from letters, and the function works with any base.

The parameter is an `unsigned long` so the same function can also print addresses for `%p`: on 64-bit Linux, a pointer has 8 bytes and does not fit in an `unsigned int`.

#### Specific cases

- **`%d` / `%i` with `INT_MIN`**: `-2147483648` cannot become positive inside an `int` (the maximum is `2147483647`). The value is copied into a `long` before the sign is inverted.
- **`%p`**: the argument is read as `void *` (its real type) and then cast to `unsigned long`. A `NULL` pointer prints `(nil)`, like the original on Linux. Any other pointer prints `0x` followed by the address in lowercase hexadecimal.
- **`%s` with `NULL`**: prints `(null)`, like the original.
- **`%u`, `%x`, `%X`**: the argument is read as `unsigned int`, so `-1` becomes `4294967295` (`ffffffff`), like the original.

#### A `%` at the end of the string

When the format ends with a lone `%` (for example `ft_printf("abc%")`), the next character is the `'\0'`. Without a check, the loop would skip the `'\0'` and read **outside the string**. Because of this, `ft_printf` checks `str[i + 1]` **before** moving forward: if it is the end of the string, it calls `va_end` and returns **`-1`**.

The C standard says that an invalid format is undefined behavior. On Linux, the original `printf("abc%")` prints **nothing** and returns `-1`, because it detects the error before its internal buffer is written to the screen. Since the subject forbids implementing that buffer, `ft_printf` writes each character immediately with `write`. So `abc` has already been printed when the `%` is found, and the function returns `-1`, the same error value as the original.

#### Why the Libft was not used

The writing functions of the Libft (`ft_putchar_fd`, `ft_putstr_fd`, `ft_putnbr_fd`) return `void`, as required by the Libft subject, while `ft_printf` needs to know how many characters each one writes. Instead of changing the Libft, the project has its own functions with the `ft_pf` prefix that return that number. This also keeps the Makefile simpler.

#### Data structures

No `struct` is used, since the bonus part (flags, width and precision) was not implemented. The only data are the `va_list` (the argument cursor), the integer counters, and the base strings used as lookup tables.

### Instructions

#### Requirements

- A Unix-like system (Linux or macOS)
- `cc` and `make`

#### Compilation

```bash
git clone https://github.com/mionzeras/printf2026.git ft_printf
cd ft_printf
make
```

This creates the static library `libftprintf.a` at the root of the repository.

#### Makefile rules

| Rule | Description |
| --- | --- |
| `make` / `make all` | Compiles the sources and creates `libftprintf.a` |
| `make clean` | Removes the object files (`.o`) |
| `make fclean` | Removes the object files and `libftprintf.a` |
| `make re` | Runs `fclean` and then `all` |

#### Testing

The `main.c` file calls `ft_printf` and the original `printf` with the same arguments, one block per conversion, and prints both return values:

```
===== %d =====
[0] [42] [-42]
[0] [42] [-42]
retornos: 15 15
```

```bash
make
cc -Wall -Wextra -Werror main.c libftprintf.a -o tests && ./tests
```

> `main.c` is only here for study and testing. It is not part of the library (it is not in the Makefile's `SRC`).

### Resources

#### References

- `man 3 printf` and `man 3 stdarg` (Linux man pages)
- [stdarg(3) — Linux manual page](https://www.man7.org/linux/man-pages/man3/va_start.3.html)
- [Variadic Functions – Beej's Guide to C Programming](https://beej.us/guide/bgc/html/split/variadic-functions.html)
- [Variadic functions – cppreference](https://en.cppreference.com/w/c/variadic)

#### Use of AI

AI was used as a **study tool**, not to generate the project's code:

- **Understanding concepts**: explanations of variadic functions and of each `va_` macro, type promotion (`char` → `int`), the `INT_MIN` overflow, and the difference between a `NULL` pointer and an empty string. These explanations also became a PDF study guide about variadic functions.
- **Study plan**: to organize the order in which to study and build the project.
- **Code review**: AI pointed out bugs in my code and explained why they happened (for example, a `static` counter in the recursion of `ft_pfputnbr`, an out-of-bounds index in the base function, and an uninitialized variable), without writing the corrections for me.
- **Tests**: to help create the `main.c` test file.
- **Documentation**: to help write and structure this README.

All the library code (`ft_printf.c`, `ft_put_utils.c`, `ft_put_utils2.c`, `ft_printf.h` and `Makefile`) was written, tested and reviewed by me.

---

## Português

> Porque `ft_putnbr()` e `ft_putstr()` não são suficientes.

### Descrição

O **ft_printf** é uma reimplementação da função `printf()` da biblioteca padrão do C. Ele é compilado como uma biblioteca estática, a `libftprintf.a`, que pode ser reutilizada nos próximos projetos da 42.

O objetivo principal do projeto é aprender como funcionam as **funções variádicas** em C: funções que aceitam um número variável de argumentos, de tipos diferentes, como o próprio `printf()`. Para isso, o projeto usa as macros do `<stdarg.h>` (`va_list`, `va_start`, `va_arg` e `va_end`).

Protótipo:

```c
int	ft_printf(const char *str, ...);
```

A função escreve a string de formato na saída padrão, substituindo cada conversão pelo próximo argumento, e retorna o **número de caracteres impressos**.

#### Conversões suportadas

| Conversão | Descrição | Argumento lido com `va_arg` |
| --- | --- | --- |
| `%c` | Um caractere | `int` (o `char` é promovido para `int`) |
| `%s` | Uma string (`(null)` se o ponteiro for `NULL`) | `char *` |
| `%p` | Um ponteiro `void *` em hexadecimal, com o prefixo `0x` (`(nil)` se for `NULL`) | `void *` |
| `%d` | Um número decimal com sinal | `int` |
| `%i` | Um inteiro em base 10 | `int` |
| `%u` | Um número decimal sem sinal | `unsigned int` |
| `%x` | Um número em hexadecimal minúsculo | `unsigned int` |
| `%X` | Um número em hexadecimal maiúsculo | `unsigned int` |
| `%%` | O sinal de porcentagem | — |

#### Regras do projeto

- Escrito em C, seguindo a **Norma** da 42, e compilado com `cc` e `-Wall -Wextra -Werror`.
- Funções permitidas: `malloc`, `free`, `write`, `va_start`, `va_arg`, `va_copy`, `va_end`.
- O gerenciamento de buffer do `printf()` original **não** pode ser implementado.
- A biblioteca é criada com `ar` (o uso de `libtool` é proibido).
- A saída é comparada com a do `printf()` original.

### Como funcionam as funções variádicas

Quando `ft_printf("%d %s", 42, "oi")` é chamado, todos os argumentos já estão na memória (registradores do processador e a pilha) antes de a função começar. Uma função comum dá um nome a cada parâmetro, mas uma função variádica só dá nome ao primeiro (`str`). Os outros estão lá, mas a função não sabe **quantos** são nem **de que tipo**.

As macros do `<stdarg.h>` funcionam como um **marcador** que anda por uma fila de argumentos:

```
[ str ] [ 42 ] [ "oi" ]
           ↑
   va_start(args, str) coloca o marcador logo depois do str

va_arg(args, int)      → devolve 42 e avança
va_arg(args, char *)   → devolve "oi" e avança
```

| Macro | O que faz |
| --- | --- |
| `va_list args;` | Declara o marcador. |
| `va_start(args, str);` | Coloca o marcador logo depois do último parâmetro com nome. **Não copia nada.** |
| `va_arg(args, tipo)` | **Lê** o argumento atual como `tipo` e **avança** o marcador para o próximo. Sempre em ordem, sem voltar. |
| `va_end(args);` | Finaliza o percurso. Cada `va_start` precisa de um `va_end` na mesma função. |

Como o marcador só sabe *onde* está, e não *o que* tem ali, alguém precisa dizer o tipo de cada argumento. No `printf`, essa informação vem da **string de formato**: a letra depois de cada `%`. Se o formato não bater com os argumentos, o `va_arg` lê lixo (comportamento indefinido), e nada avisa.

Um detalhe importante é a **promoção de tipos**: tipos pequenos são promovidos quando passados para uma função variádica. Um `char` chega como `int`, por isso o `%c` é lido com `va_arg(args, int)`, nunca com `char`.

### Algoritmo e estruturas de dados

#### Estrutura em três camadas

O código é dividido em três camadas, cada uma com uma única responsabilidade:

1. **`ft_printf`** (`ft_printf.c`): percorre a string de formato caractere por caractere. Um caractere normal é escrito diretamente. Quando encontra um `%`, avança para o próximo caractere (a letra da conversão) e chama o despacho.
2. **`ft_print_args`** (`ft_printf.c`): o despacho. Olha a letra da conversão, lê o argumento com o tipo certo usando `va_arg` e chama a função de impressão correspondente.
3. **Funções de impressão** (`ft_put_utils.c`, `ft_put_utils2.c`): recebem um valor pronto (um `int`, um `char *`…), escrevem com `write` e retornam quantos caracteres escreveram. Elas não sabem nada sobre `va_list`.

```
ft_printf("Idade: %d\n", 42)
   │
   ├─ 'I','d','a','d','e',':',' ' → ft_pfputchar()           (+1 cada)
   ├─ '%' → próximo char 'd'      → ft_print_args(&args, 'd')
   │                                  └─ va_arg(*args, int) = 42
   │                                     → ft_pfputnbr(42)   (+2)
   └─ '\n'                        → ft_pfputchar()           (+1)

retorna 10
```

**Por que essa estrutura:** a Norma limita cada função a 25 linhas. Colocar todos os `va_arg` dentro do `ft_printf` deixaria a função grande demais, então eles ficam reunidos no despacho. As funções de impressão continuam simples e reaproveitáveis, porque só recebem valores.

#### Contagem de caracteres

Cada função de impressão retorna o número de caracteres que escreveu, e o `ft_printf` vai somando tudo em `len`. Essa soma é o valor de retorno.

#### O `va_list` passado por endereço

O despacho recebe `&args` (um `va_list *`) e usa `va_arg(*args, tipo)`. Segundo o `man 3 stdarg`, se um `va_list` for passado **por valor** para uma função que chama `va_arg`, o original fica indefinido quando essa função retorna. Passar o endereço garante que existe um único marcador, compartilhado entre o `ft_printf` e o despacho.

#### Uma única função para todas as bases

`%u`, `%x`, `%X` e `%p` usam a mesma função recursiva:

```c
int	ft_pfputbase(unsigned long n, char *base);
```

A base é uma **string usada como tabela de consulta**: `"0123456789"`, `"0123456789abcdef"` ou `"0123456789ABCDEF"`. O tamanho da base é o comprimento da string, e cada dígito é impresso com `base[n % tamanho]`. A recursão imprime primeiro os dígitos mais significativos (`n / tamanho`). Assim não é preciso nenhum `if` para separar números de letras, e a função funciona com qualquer base.

O parâmetro é `unsigned long` para que a mesma função também imprima os endereços do `%p`: no Linux de 64 bits, um ponteiro tem 8 bytes e não cabe num `unsigned int`.

#### Casos específicos

- **`%d` / `%i` com `INT_MIN`**: `-2147483648` não pode virar positivo dentro de um `int` (o máximo é `2147483647`). O valor é copiado para um `long` antes de inverter o sinal.
- **`%p`**: o argumento é lido como `void *` (o seu tipo real) e depois convertido para `unsigned long`. Um ponteiro `NULL` imprime `(nil)`, como o original no Linux. Qualquer outro ponteiro imprime `0x` seguido do endereço em hexadecimal minúsculo.
- **`%s` com `NULL`**: imprime `(null)`, como o original.
- **`%u`, `%x`, `%X`**: o argumento é lido como `unsigned int`, então `-1` vira `4294967295` (`ffffffff`), como no original.

#### Um `%` no fim da string

Quando o formato termina com um `%` sozinho (por exemplo `ft_printf("abc%")`), o próximo caractere é o `'\0'`. Sem uma verificação, o laço pularia o `'\0'` e leria **fora da string**. Por isso, o `ft_printf` verifica `str[i + 1]` **antes** de avançar: se for o fim da string, chama `va_end` e retorna **`-1`**.

O padrão da linguagem C diz que um formato inválido é comportamento indefinido. No Linux, o `printf("abc%")` original **não imprime nada** e retorna `-1`, porque detecta o erro antes de o seu buffer interno ser escrito na tela. Como o subject proíbe implementar esse buffer, o `ft_printf` escreve cada caractere imediatamente com `write`. Então o `abc` já foi impresso quando o `%` é encontrado, e a função retorna `-1`, o mesmo valor de erro do original.

#### Por que a Libft não foi usada

As funções de escrita da Libft (`ft_putchar_fd`, `ft_putstr_fd`, `ft_putnbr_fd`) retornam `void`, como pede o subject da Libft, mas o `ft_printf` precisa saber quantos caracteres cada uma escreve. Em vez de alterar a Libft, o projeto tem as suas próprias funções, com o prefixo `ft_pf`, que retornam esse número. Isso também deixa o Makefile mais simples.

#### Estruturas de dados

Nenhuma `struct` é usada, já que a parte bônus (flags, largura e precisão) não foi implementada. Os únicos dados são o `va_list` (o marcador dos argumentos), os contadores inteiros e as strings de base usadas como tabelas de consulta.

### Instruções

#### Requisitos

- Um sistema Unix (Linux ou macOS)
- `cc` e `make`

#### Compilação

```bash
git clone https://github.com/mionzeras/printf2026.git ft_printf
cd ft_printf
make
```

Isso cria a biblioteca estática `libftprintf.a` na raiz do repositório.

#### Regras do Makefile

| Regra | Descrição |
| --- | --- |
| `make` / `make all` | Compila os arquivos e cria a `libftprintf.a` |
| `make clean` | Remove os arquivos objeto (`.o`) |
| `make fclean` | Remove os arquivos objeto e a `libftprintf.a` |
| `make re` | Executa `fclean` e depois `all` |

#### Testes

O arquivo `main.c` chama o `ft_printf` e o `printf` original com os mesmos argumentos, um bloco por conversão, e mostra os dois retornos:

```
===== %d =====
[0] [42] [-42]
[0] [42] [-42]
retornos: 15 15
```

```bash
make
cc -Wall -Wextra -Werror main.c libftprintf.a -o tests && ./tests
```

> O `main.c` está aqui só para estudo e testes. Ele não faz parte da biblioteca (não está no `SRC` do Makefile).

### Recursos

#### Referências

- `man 3 printf` e `man 3 stdarg` (man pages do Linux)
- [stdarg(3) — Linux manual page](https://www.man7.org/linux/man-pages/man3/va_start.3.html)
- [Variadic Functions – Beej's Guide to C Programming](https://beej.us/guide/bgc/html/split/variadic-functions.html)
- [Variadic functions – cppreference](https://en.cppreference.com/w/c/variadic)

#### Uso de IA

A IA foi usada como **ferramenta de estudo**, e não para gerar o código do projeto:

- **Entendimento de conceitos**: explicações sobre funções variádicas e cada macro `va_`, a promoção de tipos (`char` → `int`), o overflow do `INT_MIN` e a diferença entre um ponteiro `NULL` e uma string vazia. Essas explicações também viraram um guia de estudo em PDF sobre funções variádicas.
- **Plano de estudo**: para organizar a ordem de estudo e de construção do projeto.
- **Revisão de código**: a IA apontou bugs no meu código e explicou por que aconteciam (por exemplo, um contador `static` na recursão do `ft_pfputnbr`, um índice fora dos limites na função de base e uma variável não inicializada), sem escrever as correções por mim.
- **Testes**: para ajudar a criar o arquivo de testes `main.c`.
- **Documentação**: para ajudar a escrever e estruturar este README.

Todo o código da biblioteca (`ft_printf.c`, `ft_put_utils.c`, `ft_put_utils2.c`, `ft_printf.h` e `Makefile`) foi escrito, testado e revisado por mim.
