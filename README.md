# Processamento de Áudio em Tempo Real com ESP32

Projeto desenvolvido para a disciplina de Sistemas de Tempo Real (STR).

O sistema realiza aquisição e processamento de áudio em tempo real utilizando ESP32 e microfone I2S, aplicando técnicas clássicas de processamento digital de sinais e organização de sistemas embarcados em tempo real.

---

# Objetivo

Implementar um sistema capaz de:

* Capturar áudio continuamente
* Processar o sinal em blocos
* Aplicar filtro FIR
* Detectar eventos sonoros
* Calcular FFT
* Estimar frequência dominante
* Identificar notas musicais
* Exibir informações em tempo real

---

# Tecnologias Utilizadas

* ESP32
* ESP-IDF v6
* Microfone I2S INMP441
* Linguagem C
* FreeRTOS
* ESP-DSP Library

---

# Conceitos de STR Utilizados

O projeto aplica diversos conceitos estudados em Sistemas de Tempo Real:

* Buffer Ping-Pong
* Buffer Circular
* Média móvel
* Processamento em blocos
* Filtro FIR
* FFT
* Detecção de eventos
* Executivo cíclico simplificado

---

# Arquitetura do Sistema

O sistema foi dividido em três camadas principais.

## 1. Aquisição e Buffers

Responsável por:

* Leitura do microfone I2S
* Coleta das amostras
* Controle do buffer ping-pong
* Troca entre buffers

Arquivos principais:

* `i2s_microphone.c`
* `pingpong.c`

---

## 2. Processamento de Sinais

Responsável por:

* Filtragem FIR
* Cálculo de energia
* Detecção de eventos
* FFT
* Frequência dominante
* Média móvel
* Conversão frequência → nota musical

Arquivos principais:

* `fir.c`
* `fft_processing.c`
* `audio_processing.c`
* `circular_buffer.c`
* `note_detection.c`

---

## 3. Interface

Responsável por:

* Exibição das informações no monitor serial

Saídas exibidas:

* Tempo
* Energia
* Evento detectado
* Frequência dominante
* Frequência suavizada
* Nota musical
* Erro em cents
* Status de afinação

---

# Fluxo do Sistema

```text
Aquisição de áudio
        ↓
Buffer ping-pong
        ↓
Filtro FIR
        ↓
Cálculo de energia
        ↓
Detecção de evento
        ↓
FFT
        ↓
Frequência dominante
        ↓
Média móvel
        ↓
Nota musical
        ↓
Monitor serial
```

---

# Configurações Utilizadas

| Parâmetro           | Valor           |
| ------------------- | --------------- |
| Taxa de amostragem  | 16 kHz          |
| Tamanho do buffer   | 1024 amostras   |
| FFT_SIZE            | 1024            |
| Resolução da FFT    | 15,625 Hz       |
| Faixa analisada     | 80 Hz – 1200 Hz |
| Threshold de evento | 0.02            |
| FIR_ORDER           | 5               |

---

# Buffer Ping-Pong

O sistema utiliza dois buffers:

* `buffer_A`
* `buffer_B`

Enquanto um buffer recebe novas amostras do microfone, o outro é processado.

Isso evita perda de dados e permite aquisição contínua em tempo real.

---

# Filtro FIR

Foi implementado um FIR simples baseado em média móvel.

Equação utilizada:

```math
y[n] = \sum_{k=0}^{M-1} h[k]x[n-k]
```

Objetivo:

* Reduzir ruído
* Suavizar o sinal
* Melhorar estabilidade da FFT

---

# FFT

A FFT é utilizada para converter o sinal do domínio do tempo para o domínio da frequência.

A frequência dominante é obtida localizando o pico de maior magnitude no espectro.

Equação utilizada:

```math
f[k] = \frac{k \cdot F_s}{N}
```

Onde:

* `Fs` = taxa de amostragem
* `N` = tamanho da FFT

---

# Detecção de Eventos

A energia do bloco é calculada utilizando:

```math
E = \frac{1}{N}\sum x[n]^2
```

Quando a energia ultrapassa o threshold definido experimentalmente:

```c
#define EVENT_THRESHOLD 0.02f
```

o sistema considera que ocorreu um evento sonoro.

---

# Média Móvel

Foi implementada utilizando buffer circular.

Objetivo:

* Reduzir oscilações entre blocos
* Estabilizar a frequência dominante
* Melhorar a identificação da nota musical

---

# Identificação Musical

A frequência dominante suavizada é convertida para nota musical utilizando a escala temperada.

Referência:

```text
A4 = 440 Hz
```

O sistema também calcula:

* erro em cents
* status de afinação

---

# Exemplo de Saída

```text
t = 2.048 s
Energia = 0.031
Evento = sim
Freq. dominante = 438.5 Hz
Freq. suavizada = 440.2 Hz
Nota = A4
Erro = -2.1 cents
Status = Afinado
```

---

# Tempo Real

Cada bloco possui duração aproximada de:

```text
1024 / 16000 = 64 ms
```

Todo o processamento deve ser concluído antes da chegada do próximo bloco.

---

# Problemas Encontrados

Durante o desenvolvimento ocorreu stack overflow no ESP32 devido à alocação de grandes vetores na stack.

O problema foi resolvido utilizando variáveis `static`, movendo os buffers para memória global.

---

# Como Compilar

```bash
idf.py build
```

---

# Como Gravar no ESP32

```bash
idf.py flash
```

---

# Monitor Serial

```bash
idf.py monitor
```

---

# Autor
Marcos Vinicius França Nunes
Projeto desenvolvido para fins acadêmicos na disciplina de Sistemas de Tempo Real.
