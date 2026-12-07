import ctypes
import json
import os
from flask import Flask, render_template, jsonify

app = Flask(__name__)

# Carrega a biblioteca compartilhada compilada em C
caminho_dll = os.path.abspath("player.dll")
lib_c = ctypes.CDLL(caminho_dll)

# Configura os tipos de argumentos e retornos do C (CPython ctypes)
lib_c.api_iniciar.restype = None
lib_c.api_adicionar_musica.argtypes = [ctypes.c_int]
lib_c.api_avancar_segundos.argtypes = [ctypes.c_int]
lib_c.api_ir_para_tempo.argtypes = [ctypes.c_int, ctypes.c_int]
lib_c.api_obter_estado_json.restype = ctypes.c_char_p

# Inicializa as estruturas dinâmicas (Lista, Fila e Pilha) na memória do C
lib_c.api_iniciar()

@app.route("/")
def index():
    return render_template("index.html")

@app.route("/api/estado")
def estado():
    raw_json = lib_c.api_obter_estado_json().decode("utf-8")
    return jsonify(json.loads(raw_json))

@app.route("/api/adicionar/<int:musica_id>", methods=["POST"])
def adicionar(musica_id):
    lib_c.api_adicionar_musica(musica_id)
    return estado()

@app.route("/api/playlist", methods=["POST"])
def playlist():
    lib_c.api_modo_playlist()
    return estado()

@app.route("/api/proxima", methods=["POST"])
def proxima():
    lib_c.api_proxima()
    return estado()

@app.route("/api/voltar", methods=["POST"])
def voltar():
    lib_c.api_voltar()
    return estado()

@app.route("/api/pausar", methods=["POST"])
def pausar():
    lib_c.api_pausar_retomar()
    return estado()

@app.route("/api/loop", methods=["POST"])
def loop():
    lib_c.api_alternar_loop()
    return estado()

@app.route("/api/avancar/<int:segundos>", methods=["POST"])
def avancar(segundos):
    lib_c.api_avancar_segundos(segundos)
    return estado()

@app.route("/api/tempo/<int:minutos>/<int:segundos>", methods=["POST"])
def tempo(minutos, segundos):
    lib_c.api_ir_para_tempo(minutos, segundos)
    return estado()

if __name__ == "__main__":
    app.run(debug=False, port=5000, threaded=False)