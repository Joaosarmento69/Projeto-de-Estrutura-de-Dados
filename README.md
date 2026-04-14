# 🕹️ Super Pong Adventure - Projeto em C

Uma releitura completa e autoral do clássico Pong, desenvolvida em linguagem **C** como projeto principal para a disciplina de Estrutura de Dados 1 na UFERSA. O jogo transpõe a lógica básica do Pong para uma experiência rica com **elementos narrativos (história)**, **recursos gráficos (assets)** e **mecânicas de Power Ups**, demonstrando complexidade no gerenciamento de estados do jogo e manipulação de estruturas de dados.

## ✨ Funcionalidades e Diferenciais
- **Campanha com História:** Progressão narrativa que guia o jogador pela experiência do jogo.
- **Mecânicas de Power Ups:** Alterações dinâmicas de gameplay durante a partida.
- **Interface Gráfica:** Utilização de elementos visuais (sprites, backgrounds) para enriquecer a imersão.
- **Sistema de Ranking:** Persistência de dados com leitura e escrita das melhores pontuações no arquivo `ranking.txt`.
- **Física Customizada:** Implementação manual de colisão entre a bola, raquetes, power ups e limites do cenário (Game Loop).

## 🛠️ Desafios Técnicos e Conceitos Aplicados
A complexidade adicionada exigiu uma aplicação robusta de engenharia de software em C:
1. **Gestão de Estados do Jogo:** Desenvolvimento de uma Máquina de Estados (State Machine) para controlar transições entre menus, história e gameplay ativa.
2. **Manipulação de Arquivos (File I/O):** Implementação de persistência de dados em formato texto.
3. **Estruturas de Dados:** Uso intensivo de **Structs** para encapsular informações de entidades complexas (Jogador, Bola, Power Up).

## 💻 Como Compilar e Executar (Linux)

Este projeto utiliza a biblioteca gráfica **Allegro 5** para renderizar os gráficos, capturar inputs e gerenciar os assets visuais e mecânicas do jogo.

### Pré-requisitos
Certifique-se de ter as bibliotecas do Allegro 5 instaladas no seu sistema. 
- Em distribuições baseadas em Arch Linux:
  ```bash
  sudo pacman -S allegro

Em distribuições em debian/ubunto:
```bash
  sudo apt install liballegro5-dev liballegro-image5-dev liballegro-font5-dev liballegro-primitives5-dev liballegro-audio5-dev liballegro-acodec5-dev
```
Clone o repositorio:
```bash
git clone [https://github.com/Joaosarmento69/Projeto-de-Estrutura-de-Dados.git](https://github.com/Joaosarmento69/Projeto-de-Estrutura-de-Dados.git)
```
Acesse o diretorio:
```bash
cd Projeto-de-Estrutura-de-Dados
```
Copile o codigo com as dependencias do Allegro 5:
```bash
gcc main.c -o jogo_pong -lallegro -lallegro_main -lallegro_image -lallegro_font -lallegro_primitives -lallegro_audio -lallegro_acodec
```
Execute o jogo:
```bash
./jogo_pong
