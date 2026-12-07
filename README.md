# 🎵 Player de Streaming — Estrutura de Dados em C + Interface Web (CPython)

> **Prova Prática 02 — Estrutura de Dados Aplicada**  
> **Autor(a):** Davi Brandão Cavallari de Oliveira  
> **Disciplina:** Estrutura de Dados  

## 📖 Sobre o Projeto

Aplicação prática de um **Player de Streaming de Áudio** desenvolvida com núcleo em **Linguagem C** (utilizando alocação dinâmica de memória e ponteiros) integrada a uma **Interface Web moderna em Python (Flask)** por meio de biblioteca dinâmica (`.dll`) e `ctypes`.

O sistema permite gerenciar um catálogo de músicas, montar filas de reprodução, controlar o áudio em tempo real (play/pause, loop, avanço/recuo de 15 segundos, salto para minuto específico) e navegar pelo histórico de faixas já reproduzidas.

---

## 🧠 Estruturas de Dados Implementadas

O motor do player combina três estruturas de dados dinâmicas implementadas manualmente em C (`malloc` / `free`):

1. **Lista Encadeada (`lista.h` / `lista.c`) — Biblioteca de Músicas:**
   * Armazena o catálogo completo de faixas disponíveis no sistema.
   * Permite busca por ID (`buscar_por_id`), exibição completa e carregamento em lote para a fila (`enfileirar_toda_lista`).
2. **Fila Dinâmica — FIFO (`fila.h` / `fila.c`) — Fila de Reprodução:**
   * Gerencia a ordem das próximas músicas a serem tocadas (*First-In, First-Out*).
   * Novas músicas entram no final da fila (`enfileirar`) e a próxima faixa a tocar é removida do início (`desenfileirar`). Inclui inserção prioritária no início (`enfileirar_inicio`) quando o usuário retorna à música anterior pelo histórico.
3. **Pilha Dinâmica — LIFO (`pilha.h` / `pilha.c`) — Histórico de Reprodução:**
   * Registra as músicas já finalizadas ou avançadas (*Last-In, First-Out*).
   * Ao acionar o comando **Voltar** (nos primeiros 3 segundos da faixa), a música mais recente é desempilhada (`desempilhar`) e volta a tocar imediatamente.

---

## 🏗️ Arquitetura e Organização dos Arquivos

```text
player-streaming-c/
├── musicas/              # Arquivos de áudio (.mp3)
├── templates/
│   └── index.html        # Interface Web (HTML, CSS e JavaScript)
├── musica.h              # Definição da struct Musica
├── lista.h / lista.c     # TAD Lista Encadeada (Biblioteca)
├── fila.h / fila.c       # TAD Fila Dinâmica (Fila de Reprodução)
├── pilha.h / pilha.c     # TAD Pilha Dinâmica (Histórico)
├── audio.h / audio.c     # Controle de reprodução via Windows Multimedia API (winmm)
├── main.c                # Modalidade 1: Aplicação de Terminal (CLI)
├── api_web.c             # Camada de exportação de funções C para a DLL
├── app.py                # Modalidade 2: Servidor Web Flask integrado via ctypes
└── README.md             # Documentação do projeto
```

---

## ⚙️ Pré-requisitos (Windows)

* **Compilador C:** GCC (MinGW-w64) configurado no `PATH` do sistema.
* **Python 3:** Instalado com o framework **Flask** (`pip install flask`).
* **Sistema Operacional:** Windows (devido ao uso da biblioteca nativa `-lwinmm` para reprodução de áudio).

---

## 🚀 Como Compilar e Executar

Abra o terminal na pasta raiz do projeto (`player-streaming-c`) e escolha uma das modalidades abaixo:

### Modalidade 1: Demonstração Direta em C (Terminal / CLI)

1. **Compile os arquivos fonte em C:**
   ```powershell
   gcc main.c audio.c lista.c fila.c pilha.c -o player.exe -lwinmm
   ```

2. **Execute o programa no terminal:**
   ```powershell
   .\player.exe
   ```

---

### Modalidade 2: Demonstração Web com CPython (Desafio Extra)

1. **Compile o núcleo em C como uma Biblioteca Dinâmica (`.dll`):**
   ```powershell
   gcc -shared -o player.dll api_web.c audio.c lista.c fila.c pilha.c -lwinmm
   ```

2. **Inicie o servidor web em Python (Flask):**
   ```powershell
   py app.py
   ```

3. **Acesse a interface no navegador:**
   Abra `[http://127.0.0.1:5000]` no navegador.

---

## ✨ Funcionalidades Disponíveis

* **Controle de Reprodução:** Play, Pause/Retomar, Avançar faixa e Voltar (reinicia a música após 3 segundos ou retorna à faixa anterior da Pilha nos primeiros 3 segundos).
* **Navegação Precisa de Tempo:** Avançar `+15s` (com transição automática para a próxima música ao atingir o fim), Voltar `-15s` e seleção direta de minuto/segundo ou clique na barra de progresso.
* **Modo Playlist & Loop:** Carregamento rápido de toda a Biblioteca na Fila e repetição contínua da faixa atual.
* **Atualização em Tempo Real:** Sincronização contínua entre o estado das estruturas de dados em C e a interface web.