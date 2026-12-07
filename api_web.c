#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "musica.h"
#include "lista.h"
#include "fila.h"
#include "pilha.h"
#include "audio.h"

#define EXPORT __declspec(dllexport)

static Lista *biblioteca = NULL;
static Fila *fila_reproducao = NULL;
static Pilha *historico = NULL;
static Musica tocando_agora;
static int tem_musica_atual = 0;
static int pausado = 0;
static int repetir_atual = 0;
static char buffer_json[32768];

EXPORT void api_iniciar() {
    if (biblioteca != NULL) return;

    biblioteca = criar_lista();
    fila_reproducao = criar_fila();
    historico = criar_pilha();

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
        inserir_fim_lista(biblioteca, catalogo[i]);
    }
}

EXPORT void api_verificar_autoplay() {
    if (tem_musica_atual && !pausado && audio_terminou()) {
        if (repetir_atual) {
            ir_para_tempo(0, 0);
        } else {
            empilhar(historico, tocando_agora);
            if (!fila_vazia(fila_reproducao)) {
                desenfileirar(fila_reproducao, &tocando_agora);
                tocar_audio(tocando_agora.caminho_arquivo);
            } else {
                tem_musica_atual = 0;
                parar_audio();
            }
        }
    }
}

EXPORT void api_adicionar_musica(int id) {
    Musica selecionada;
    if (buscar_por_id(biblioteca, id, &selecionada)) {
        if (!tem_musica_atual && fila_vazia(fila_reproducao)) {
            tocando_agora = selecionada;
            tem_musica_atual = 1;
            pausado = 0;
            tocar_audio(tocando_agora.caminho_arquivo);
        } else {
            enfileirar(fila_reproducao, selecionada);
        }
    }
}

EXPORT void api_modo_playlist() {
    int total = enfileirar_toda_lista(biblioteca, fila_reproducao);
    if (total > 0 && !tem_musica_atual && !fila_vazia(fila_reproducao)) {
        desenfileirar(fila_reproducao, &tocando_agora);
        tem_musica_atual = 1;
        pausado = 0;
        tocar_audio(tocando_agora.caminho_arquivo);
    }
}

EXPORT void api_proxima() {
    if (!tem_musica_atual && fila_vazia(fila_reproducao)) return;
    repetir_atual = 0;

    if (tem_musica_atual) {
        empilhar(historico, tocando_agora);
    }

    if (!fila_vazia(fila_reproducao)) {
        desenfileirar(fila_reproducao, &tocando_agora);
        tem_musica_atual = 1;
        pausado = 0;
        tocar_audio(tocando_agora.caminho_arquivo);
    } else {
        tem_musica_atual = 0;
        pausado = 0;
        parar_audio();
    }
}

EXPORT void api_voltar() {
    if (!tem_musica_atual && pilha_vazia(historico)) return;

    int seg_atual = 0, seg_total = 0;
    if (tem_musica_atual) {
        obter_tempo_atual(&seg_atual, &seg_total);
    }

    if (tem_musica_atual && (seg_atual > 3 || pilha_vazia(historico))) {
        ir_para_tempo(0, 0);
        pausado = 0;
    } else {
        repetir_atual = 0;
        if (tem_musica_atual) {
            enfileirar_inicio(fila_reproducao, tocando_agora);
        }
        desempilhar(historico, &tocando_agora);
        tem_musica_atual = 1;
        pausado = 0;
        tocar_audio(tocando_agora.caminho_arquivo);
    }
}

EXPORT void api_pausar_retomar() {
    if (!tem_musica_atual) return;
    if (pausado) {
        retomar_audio();
        pausado = 0;
    } else {
        pausar_audio();
        pausado = 1;
    }
}

EXPORT void api_alternar_loop() {
    repetir_atual = !repetir_atual;
}

EXPORT void api_avancar_segundos(int seg) {
    if (tem_musica_atual) {
        avancar_segundos(seg);
        pausado = 0;
    }
}

EXPORT void api_ir_para_tempo(int min, int seg) {
    if (tem_musica_atual) {
        ir_para_tempo(min, seg);
        pausado = 0;
    }
}

EXPORT const char* api_obter_estado_json() {
    api_verificar_autoplay();

    int seg_atual = 0, seg_total = 0;
    if (tem_musica_atual) {
        obter_tempo_atual(&seg_atual, &seg_total);
        if (seg_total <= 0) seg_total = tocando_agora.duracao_segundos;
    }

    int pos = 0;
    int max = sizeof(buffer_json);

    pos += snprintf(buffer_json + pos, max - pos,
        "{\"tem_atual\":%d,\"pausado\":%d,\"repetir\":%d,\"seg_atual\":%d,\"seg_total\":%d,",
        tem_musica_atual, pausado, repetir_atual, seg_atual, seg_total);

    if (tem_musica_atual) {
        pos += snprintf(buffer_json + pos, max - pos,
            "\"atual\":{\"id\":%d,\"titulo\":\"%s\",\"artista\":\"%s\"},",
            tocando_agora.id, tocando_agora.titulo, tocando_agora.artista);
    } else {
        pos += snprintf(buffer_json + pos, max - pos, "\"atual\":null,");
    }

    pos += snprintf(buffer_json + pos, max - pos, "\"biblioteca\":[");
    if (biblioteca != NULL) {
        NoLista *no_l = biblioteca->inicio;
        while (no_l != NULL && pos < max - 256) {
            pos += snprintf(buffer_json + pos, max - pos,
                "{\"id\":%d,\"titulo\":\"%s\",\"artista\":\"%s\",\"duracao\":%d}%s",
                no_l->dados.id, no_l->dados.titulo, no_l->dados.artista, no_l->dados.duracao_segundos,
                no_l->proximo != NULL ? "," : "");
            no_l = no_l->proximo;
        }
    }
    pos += snprintf(buffer_json + pos, max - pos, "],");

    pos += snprintf(buffer_json + pos, max - pos, "\"fila\":[");
    if (fila_reproducao != NULL) {
        NoFila *no_f = fila_reproducao->inicio;
        while (no_f != NULL && pos < max - 256) {
            pos += snprintf(buffer_json + pos, max - pos,
                "{\"id\":%d,\"titulo\":\"%s\",\"artista\":\"%s\"}%s",
                no_f->dados.id, no_f->dados.titulo, no_f->dados.artista,
                no_f->proximo != NULL ? "," : "");
            no_f = no_f->proximo;
        }
    }
    pos += snprintf(buffer_json + pos, max - pos, "],");

    pos += snprintf(buffer_json + pos, max - pos, "\"historico\":[");
    if (historico != NULL) {
        NoPilha *no_p = historico->topo;
        while (no_p != NULL && pos < max - 256) {
            pos += snprintf(buffer_json + pos, max - pos,
                "{\"id\":%d,\"titulo\":\"%s\",\"artista\":\"%s\"}%s",
                no_p->dados.id, no_p->dados.titulo, no_p->dados.artista,
                no_p->abaixo != NULL ? "," : "");
            no_p = no_p->abaixo;
        }
    }
    snprintf(buffer_json + pos, max - pos, "]}");

    return buffer_json;
}