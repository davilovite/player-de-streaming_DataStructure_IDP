#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <conio.h>
#include "musica.h"
#include "lista.h"
#include "fila.h"
#include "pilha.h"
#include "audio.h"

void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void carregar_biblioteca_padrao(Lista *bib) {
    Musica catalogo[10] = {
        {0, "Skyfall", "Adele", 180, "musicas/musica1.mp3"},
        {0, "Careless Whisper", "George Michael", 210, "musicas/musica2.mp3"},
        {0, "The Lazy Song", "Bruno Mars", 195, "musicas/musica3.mp3"},
        {0, "Sucker for Pain", "Imagine Dragons, Lil Wayne, Wiz Khalifa, Logic, Ty Dolla Sign", 240, "musicas/musica4.mp3"},
        {0, "Animals", "Maroon 5", 175, "musicas/musica5.mp3"},
        {0, "Don't Stop The Music", "Rihanna", 220, "musicas/musica6.mp3"},
        {0, "Viva La Vida", "Coldplay", 205, "musicas/musica7.mp3"},
        {0, "Titanium", "David Guetta, Sia", 230, "musicas/musica8.mp3"},
        {0, "Love Me Again", "John Newman", 190, "musicas/musica9.mp3"},
        {0, "Beat It", "Michael Jackson", 215, "musicas/musica10.mp3"}
    };

    for (int i = 0; i < 10; i++) {
        inserir_fim_lista(bib, catalogo[i]);
    }
}

void exibir_painel_completo(Musica *atual, int tem_musica_atual, int pausado, int repetir, Fila *fila, Pilha *historico) {
    printf("\n============================================================\n");
    printf("                    PLAYER DE STREAMING                     \n");
    printf("============================================================\n");

    if (tem_musica_atual) {
        int seg_atual = 0, seg_total = 0;
        obter_tempo_atual(&seg_atual, &seg_total);
        if (seg_total <= 0) seg_total = atual->duracao_segundos;

        printf(" >> %s%s: [%d] %s - %s (%02d:%02d / %02d:%02d)\n",
               pausado ? "PAUSADO" : "TOCANDO AGORA",
               repetir ? " [LOOP ATIVO]" : "",
               atual->id, atual->titulo, atual->artista,
               seg_atual / 60, seg_atual % 60,
               seg_total / 60, seg_total % 60);
    } else {
        printf(" >> TOCANDO AGORA: [Nenhuma musica em reproducao]%s\n",
               repetir ? " [LOOP ATIVO]" : "");
    }

    printf("------------------------------------------------------------\n");
    printf(" PROXIMAS NA FILA (%d):\n", fila->tamanho);
    exibir_fila(fila);

    printf("------------------------------------------------------------\n");
    printf(" HISTORICO - JA TOCADAS (%d):\n", historico->tamanho);
    exibir_pilha(historico);
    printf("============================================================\n");

    printf("\nMenu de Controle:\n");
    printf("  1. Ver Biblioteca e selecionar musica\n");
    printf("  2. Tocar proxima musica (Avancar)\n");
    printf("  3. Reiniciar musica / Voltar para musica anterior (Historico)\n");
    printf("  4. Pausar / Retomar reproducao\n");
    printf("  5. Adicionar toda a Biblioteca na Fila (Modo Playlist)\n");
    printf("  6. Avancar +15 segundos\n");
    printf("  7. Pular para minuto especifico\n");
    printf("  8. Ativar / Desativar Loop da musica atual\n");
    printf("  9. Voltar -15 segundos\n");
    printf("  0. Sair do Player\n");
    printf("Escolha uma opcao: ");
    fflush(stdout);
}

int main() {
    Lista *biblioteca = criar_lista();
    Fila *fila_reproducao = criar_fila();
    Pilha *historico = criar_pilha();

    Musica tocando_agora;
    int tem_musica_atual = 0;
    int pausado = 0;
    int repetir_atual = 0;
    int opcao = -1;

    if (biblioteca == NULL || fila_reproducao == NULL || historico == NULL) {
        printf("Erro critico ao alocar memoria para o player.\n");
        return 1;
    }

    carregar_biblioteca_padrao(biblioteca);

    do {
        exibir_painel_completo(&tocando_agora, tem_musica_atual, pausado, repetir_atual, fila_reproducao, historico);

        // Aguarda uma tecla ser pressionada, mas verifica continuamente se a musica atual acabou
        int avanco_automatico = 0;
        while (!_kbhit()) {
            if (tem_musica_atual && !pausado && audio_terminou()) {
                if (repetir_atual) {
                    ir_para_tempo(0, 0);
                    printf("\n\n[LOOP] Repetindo faixa: %s - %s\n",
                           tocando_agora.titulo, tocando_agora.artista);
                } else {
                    empilhar(historico, tocando_agora);

                    if (!fila_vazia(fila_reproducao)) {
                        desenfileirar(fila_reproducao, &tocando_agora);
                        tocar_audio(tocando_agora.caminho_arquivo);
                        printf("\n\n[AUTOPLAY] Faixa finalizada! Tocando proxima: %s - %s\n",
                               tocando_agora.titulo, tocando_agora.artista);
                    } else {
                        tem_musica_atual = 0;
                        parar_audio();
                        printf("\n\n[FIM DA FILA] Faixa finalizada e fila concluida!\n");
                    }
                }
                avanco_automatico = 1;
                break;
            }
            Sleep(200);
        }

        // Se o loop saiu porque a musica acabou sozinha, apenas redesenha o menu atualizado
        if (avanco_automatico) {
            continue;
        }

        // Caso contrario, le a opcao digitada pelo usuario normalmente
        if (scanf("%d", &opcao) != 1) {
            limpar_buffer();
            opcao = -1;
        } else {
            limpar_buffer();
        }

        switch (opcao) {
            case 1: {
                int id_escolhido;
                Musica selecionada;

                printf("\n--- BIBLIOTECA DE MUSICAS DISPONIVEIS ---\n");
                exibir_lista(biblioteca);
                printf("\nDigite o ID da musica (0 para cancelar): ");

                if (scanf("%d", &id_escolhido) == 1 && id_escolhido > 0) {
                    limpar_buffer();
                    if (buscar_por_id(biblioteca, id_escolhido, &selecionada)) {
                        if (!tem_musica_atual && fila_vazia(fila_reproducao)) {
                            tocando_agora = selecionada;
                            tem_musica_atual = 1;
                            pausado = 0;
                            tocar_audio(tocando_agora.caminho_arquivo);
                            printf("\n[PLAY] Tocando imediatamente: %s - %s\n",
                                   tocando_agora.titulo, tocando_agora.artista);
                        } else if (enfileirar(fila_reproducao, selecionada)) {
                            printf("\n[OK] '%s' adicionada a fila de reproducao!\n", selecionada.titulo);
                        }
                    } else {
                        printf("\n[ERRO] Musica com ID %d nao encontrada na biblioteca.\n", id_escolhido);
                    }
                } else {
                    limpar_buffer();
                }
                break;
            }

            case 2: {
                if (!tem_musica_atual && fila_vazia(fila_reproducao)) {
                    printf("\n[AVISO] Nao ha musica tocando nem proximas na fila!\n");
                } else {
                    repetir_atual = 0;
                    if (tem_musica_atual) {
                        empilhar(historico, tocando_agora);
                    }

                    if (!fila_vazia(fila_reproducao)) {
                        desenfileirar(fila_reproducao, &tocando_agora);
                        tem_musica_atual = 1;
                        pausado = 0;

                        tocar_audio(tocando_agora.caminho_arquivo);
                        printf("\n[PLAY] Tocando agora: %s - %s\n", tocando_agora.titulo, tocando_agora.artista);
                    } else {
                        tem_musica_atual = 0;
                        pausado = 0;
                        parar_audio();
                        printf("\n[FIM DA FILA] Musica enviada ao historico. Nenhuma faixa restante na fila.\n");
                    }
                }
                break;
            }

            case 3: {
                if (!tem_musica_atual && pilha_vazia(historico)) {
                    printf("\n[AVISO] Nenhuma musica tocando e historico vazio!\n");
                } else {
                    int seg_atual = 0, seg_total = 0;
                    if (tem_musica_atual) {
                        obter_tempo_atual(&seg_atual, &seg_total);
                    }

                    if (tem_musica_atual && (seg_atual > 3 || pilha_vazia(historico))) {
                        ir_para_tempo(0, 0);
                        pausado = 0;
                        printf("\n[REINICIAR] Voltando ao inicio da musica atual (00:00).\n");
                    } else {
                        repetir_atual = 0;
                        if (tem_musica_atual) {
                            enfileirar_inicio(fila_reproducao, tocando_agora);
                        }
                        desempilhar(historico, &tocando_agora);
                        tem_musica_atual = 1;
                        pausado = 0;

                        tocar_audio(tocando_agora.caminho_arquivo);
                        printf("\n[VOLTAR] Retornando para: %s - %s (faixa anterior devolvida ao topo da fila)\n",
                               tocando_agora.titulo, tocando_agora.artista);
                    }
                }
                break;
            }

            case 4: {
                if (!tem_musica_atual) {
                    printf("\n[AVISO] Nenhuma musica esta tocando no momento.\n");
                } else if (pausado) {
                    retomar_audio();
                    pausado = 0;
                    printf("\n[PLAY] Reproducao retomada.\n");
                } else {
                    pausar_audio();
                    pausado = 1;
                    printf("\n[PAUSE] Reproducao pausada.\n");
                }
                break;
            }

            case 5: {
                int total = enfileirar_toda_lista(biblioteca, fila_reproducao);
                if (total > 0) {
                    if (!tem_musica_atual && !fila_vazia(fila_reproducao)) {
                        desenfileirar(fila_reproducao, &tocando_agora);
                        tem_musica_atual = 1;
                        pausado = 0;
                        tocar_audio(tocando_agora.caminho_arquivo);
                        printf("\n[MODO PLAYLIST] %d musicas carregadas! Tocando agora: %s - %s\n",
                               total, tocando_agora.titulo, tocando_agora.artista);
                    } else {
                        printf("\n[MODO PLAYLIST] %d musicas adicionadas ao final da fila!\n", total);
                    }
                } else {
                    printf("\n[AVISO] A biblioteca esta vazia.\n");
                }
                break;
            }

            case 6: {
                if (!tem_musica_atual) {
                    printf("\n[AVISO] Nenhuma musica tocando no momento.\n");
                } else {
                    int seg_atual = 0, seg_total = 0;
                    obter_tempo_atual(&seg_atual, &seg_total);
                    if (seg_total <= 0) seg_total = tocando_agora.duracao_segundos;

                    if (seg_total > 0 && (seg_atual + 15 >= seg_total)) {
                        repetir_atual = 0;
                        empilhar(historico, tocando_agora);

                        if (!fila_vazia(fila_reproducao)) {
                            desenfileirar(fila_reproducao, &tocando_agora);
                            tem_musica_atual = 1;
                            pausado = 0;
                            tocar_audio(tocando_agora.caminho_arquivo);
                            printf("\n[AVANCAR +15s] Fim da faixa atingido! Tocando proxima: %s - %s\n",
                                   tocando_agora.titulo, tocando_agora.artista);
                        } else {
                            tem_musica_atual = 0;
                            pausado = 0;
                            parar_audio();
                            printf("\n[FIM DA FILA] Fim da faixa atingido e fila concluida!\n");
                        }
                    } else {
                        int novo_tempo = seg_atual + 15;
                        ir_para_tempo(novo_tempo / 60, novo_tempo % 60);
                        pausado = 0;
                        printf("\n[AVANCAR +15s] Reproducao posicionada em %02d:%02d.\n",
                               novo_tempo / 60, novo_tempo % 60);
                    }
                }
                break;
            }

            case 7: {
                if (!tem_musica_atual) {
                    printf("\n[AVISO] Nenhuma musica tocando no momento.\n");
                } else {
                    int min = 0, seg = 0;
                    printf("\nDigite o minuto desejado: ");
                    if (scanf("%d", &min) != 1 || min < 0) {
                        limpar_buffer();
                        printf("\n[ERRO] Minuto invalido!\n");
                        break;
                    }
                    limpar_buffer();

                    printf("Digite os segundos (0 a 59): ");
                    if (scanf("%d", &seg) != 1 || seg < 0 || seg > 59) {
                        limpar_buffer();
                        printf("\n[ERRO] Segundos invalidos!\n");
                        break;
                    }
                    limpar_buffer();

                    int seg_atual = 0, seg_total = 0;
                    obter_tempo_atual(&seg_atual, &seg_total);
                    if (seg_total <= 0) seg_total = tocando_agora.duracao_segundos;

                    int destino_seg = (min * 60) + seg;
                    if (seg_total > 0 && destino_seg >= seg_total) {
                        printf("\n[ERRO] Tempo invalido! A musica atual tem duracao maxima de %02d:%02d.\n",
                               seg_total / 60, seg_total % 60);
                    } else {
                        ir_para_tempo(min, seg);
                        pausado = 0;
                        printf("\n[TEMPO] Reproducao posicionada em %02d:%02d.\n", min, seg);
                    }
                }
                break;
            }

            case 8: {
                repetir_atual = !repetir_atual;
                if (repetir_atual) {
                    printf("\n[LOOP ATIVADO] A musica atual tocara repetidamente.\n");
                } else {
                    printf("\n[LOOP DESATIVADO] A reproducao seguira a fila normalmente.\n");
                }
                break;
            }

            case 9: {
                if (!tem_musica_atual) {
                    printf("\n[AVISO] Nenhuma musica tocando no momento.\n");
                } else {
                    int seg_atual = 0, seg_total = 0;
                    obter_tempo_atual(&seg_atual, &seg_total);

                    if (seg_atual <= 3 && !pilha_vazia(historico)) {
                        repetir_atual = 0;
                        enfileirar_inicio(fila_reproducao, tocando_agora);
                        desempilhar(historico, &tocando_agora);
                        tem_musica_atual = 1;
                        pausado = 0;

                        tocar_audio(tocando_agora.caminho_arquivo);
                        printf("\n[VOLTAR -15s] Menos de 3s decorridos. Retornando para: %s - %s\n",
                               tocando_agora.titulo, tocando_agora.artista);
                    } else {
                        int novo_tempo = seg_atual - 15;
                        if (novo_tempo < 0) novo_tempo = 0;
                        ir_para_tempo(novo_tempo / 60, novo_tempo % 60);
                        pausado = 0;
                        printf("\n[VOLTAR -15s] Reproducao posicionada em %02d:%02d.\n",
                               novo_tempo / 60, novo_tempo % 60);
                    }
                }
                break;
            }

            case 0:
                printf("\nEncerrando player e liberando memoria...\n");
                parar_audio();
                break;

            default:
                printf("\n[ERRO] Opcao invalida!\n");
        }

    } while (opcao != 0);

    liberar_lista(biblioteca);
    liberar_fila(fila_reproducao);
    liberar_pilha(historico);
    printf("Memoria liberada com sucesso. Ate logo!\n");

    return 0;
}