# ⭕ Jogo da Velha (Tic-Tac-Toe) ❌

Um jogo da velha para terminal com modo Jogador vs Jogador e Jogador vs Máquina. Desenvolvido em C com suporte a interação por mouse em terminals compatíveis com ncurses.

## Funcionalidades

- **Modo Jogador vs Jogador (PvP):** jogue com outra pessoa no mesmo dispositivo.
- **Modo Jogador vs Máquina (PvE):** jogue contra a inteligência artificial.
- **Quatro níveis de dificuldade:** Fácil, Médio, Difícil e Impossível.
- **Interface em terminal:** tabuleiro interativo com uso do mouse.

## Requisitos

- Sistema operacional Linux ou ambiente Linux/WSL no Windows.
- Compilador GCC.
- Utilitário `make`.
- Biblioteca de terminal `ncurses`.

No Debian ou Ubuntu, instale os requisitos com:

```bash
sudo apt update
sudo apt install build-essential libncurses-dev
```

No Fedora:

```bash
sudo dnf install gcc make ncurses-devel
```

No Arch Linux:

```bash
sudo pacman -S base-devel ncurses
```

## Instalação

1. Clone o repositório:

```bash
git clone https://github.com/RenanAraujoGonzalez/Jogo_da_Velha.git
cd Jogo_da_Velha
```

2. Compile o programa:

```bash
cd src
make
```

A compilação cria o executável `src/main`.

## Como executar

A partir da raiz do projeto:

```bash
cd src
./main
```

No terminal, selecione o modo de jogo:

- Digite `1` para Jogador vs Jogador.
- Digite `0` para Jogador vs Máquina.

No modo contra a máquina, escolha a dificuldade digitando `1`, `2`, `3` ou `4`:

| Código | Dificuldade |
| --- | --- |
| 1 | Fácil |
| 2 | Médio |
| 3 | Difícil |
| 4 | Impossível |

Clique em uma casa do tabuleiro com o mouse para realizar sua jogada. O terminal usado deve suportar eventos de mouse do ncurses.

## Remover os arquivos compilados

Dentro do diretório `src`, execute:

```bash
make clean
```

Esse comando remove os arquivos objeto (`.o`) e o executável `main`.

## Solução de problemas

### `gcc: command not found` ou `make: command not found`

Instale o conjunto de ferramentas de compilação indicado para sua distribuição na seção de requisitos.

### `ncurses.h: No such file or directory`

Instale o pacote de desenvolvimento da ncurses:

- Debian/Ubuntu: `libncurses-dev`
- Fedora: `ncurses-devel`
- Arch Linux: `ncurses`

### A tela não reage ao mouse

Use um terminal com suporte a eventos de mouse do ncurses, como GNOME Terminal, Konsole ou a implementação do terminal em ambientes Linux/WSL compatíveis.
