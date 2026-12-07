#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <mmsystem.h>
#include "audio.h"

void tocar_audio(const char *caminho_arquivo) {
    char comando[350];
    mciSendStringA("close musica_atual", NULL, 0, NULL);

    snprintf(comando, sizeof(comando), "open \"%s\" type mpegvideo alias musica_atual", caminho_arquivo);
    if (mciSendStringA(comando, NULL, 0, NULL) != 0) {
        printf("\n[AVISO DE AUDIO] Nao foi possivel abrir o arquivo: %s\n", caminho_arquivo);
        return;
    }

    mciSendStringA("play musica_atual", NULL, 0, NULL);
}

void pausar_audio() {
    mciSendStringA("pause musica_atual", NULL, 0, NULL);
}

void retomar_audio() {
    mciSendStringA("resume musica_atual", NULL, 0, NULL);
}

void parar_audio() {
    mciSendStringA("stop musica_atual", NULL, 0, NULL);
    mciSendStringA("close musica_atual", NULL, 0, NULL);
}

int audio_terminou() {
    char status[64] = {0};
    if (mciSendStringA("status musica_atual mode", status, sizeof(status), NULL) == 0) {
        if (strcmp(status, "stopped") == 0) {
            return 1;
        }
    }
    return 0;
}

/**
 * Avança (ou retrocede, se negativo) a posição da música atual em segundos.
 */
void avancar_segundos(int segundos) {
    char pos_str[64] = {0};
    char comando[128];

    if (mciSendStringA("status musica_atual position", pos_str, sizeof(pos_str), NULL) == 0) {
        long pos_ms = atol(pos_str);
        long nova_pos = pos_ms + (segundos * 1000L);
        if (nova_pos < 0) nova_pos = 0;

        snprintf(comando, sizeof(comando), "play musica_atual from %ld", nova_pos);
        mciSendStringA(comando, NULL, 0, NULL);
    }
}

/**
 * Obtém o tempo decorrido e a duração total real do MP3 em segundos.
 */
void obter_tempo_atual(int *atual_seg, int *total_seg) {
    char pos_str[64] = {0};
    char len_str[64] = {0};

    *atual_seg = 0;
    *total_seg = 0;

    if (mciSendStringA("status musica_atual position", pos_str, sizeof(pos_str), NULL) == 0) {
        *atual_seg = (int)(atol(pos_str) / 1000L);
    }
    if (mciSendStringA("status musica_atual length", len_str, sizeof(len_str), NULL) == 0) {
        int lido = (int)(atol(len_str) / 1000L);
        if (lido > 0 && lido <= 600) {
            *total_seg = lido;
        }
    }
}

/**
 * Pula diretamente para um minuto e segundo específicos da música atual.
 */
void ir_para_tempo(int minutos, int segundos) {
    char len_str[64] = {0};
    char comando[128];

    long alvo_ms = ((minutos * 60L) + segundos) * 1000L;
    if (alvo_ms < 0) alvo_ms = 0;

    // Verifica a duração total real do arquivo para evitar ultrapassar o fim
    if (mciSendStringA("status musica_atual length", len_str, sizeof(len_str), NULL) == 0) {
        long total_ms = atol(len_str);
        if (total_ms > 0 && alvo_ms >= total_ms) {
            alvo_ms = total_ms - 1000L; // Posiciona 1 segundo antes do fim
            if (alvo_ms < 0) alvo_ms = 0;
        }
    }

    snprintf(comando, sizeof(comando), "play musica_atual from %ld", alvo_ms);
    mciSendStringA(comando, NULL, 0, NULL);
}