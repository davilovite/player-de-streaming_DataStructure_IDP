#ifndef AUDIO_H
#define AUDIO_H

void tocar_audio(const char *caminho_arquivo);
void pausar_audio();
void retomar_audio();
void parar_audio();
int audio_terminou();
void avancar_segundos(int segundos);
void ir_para_tempo(int minutos, int segundos);
void obter_tempo_atual(int *atual_seg, int *total_seg);

#endif