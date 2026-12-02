# 🔌 Circuito – Como montar

Guia de montagem dos **3 LEDs no ESP32**. Depois de montar, siga o [INSTRUCOES.md](INSTRUCOES.md) para publicar, gravar e testar.

## Sumário

1. [Materiais](#1-materiais)
2. [Esquema elétrico](#2-esquema-elétrico)
3. [Ligações](#3-ligações)
4. [Montagem passo a passo](#4-montagem-passo-a-passo)
5. [Como funciona o LED e o resistor](#5-como-funciona-o-led-e-o-resistor)
6. [Erros comuns](#6-erros-comuns)
7. [Teste rápido da montagem](#7-teste-rápido-da-montagem)

---

## 1. Materiais

| Item | Quantidade | Observação |
|---|---|---|
| ESP32 DevKit | 1 | Com cabo USB **de dados** |
| LED 5 mm | 3 | Pode ser de qualquer cor |
| Resistor de 220 Ω a 330 Ω | 3 | 1 para cada LED |
| Protoboard | 1 | |
| Jumpers | 7 | 3 de sinal, 1 de GND e os de retorno dos LEDs |

---

## 2. Esquema elétrico

```
   ESP32                        Resistor        LED
 ┌─────────┐
 │ GPIO 33 ├────────────────────[ 330 Ω ]────▶|────┐
 │         │                                       │
 │ GPIO 32 ├────────────────────[ 330 Ω ]────▶|────┤
 │         │                                       │
 │ GPIO 27 ├────────────────────[ 330 Ω ]────▶|────┤
 │         │                                       │
 │     GND ├───────────────────────────────────────┘
 └─────────┘
```

- `▶|` é o símbolo do LED: a corrente entra pela **perna longa (ânodo, +)** e sai pela **perna curta (cátodo, −)**.
- Os três LEDs compartilham o mesmo **GND**.
- Cada LED tem o **seu próprio resistor**, e os resistores não são compartilhados.

---

## 3. Ligações

| LED | Pino do ESP32 | Caminho da corrente |
|---|---|---|
| LED 1 | **GPIO 33** (D33) | GPIO 33 → resistor → perna **longa** → perna **curta** → GND |
| LED 2 | **GPIO 32** (D32) | GPIO 32 → resistor → perna **longa** → perna **curta** → GND |
| LED 3 | **GPIO 27** (D27) | GPIO 27 → resistor → perna **longa** → perna **curta** → GND |

Esses são os pinos definidos no `main.cpp` (`led1 = 33`, `led2 = 32`, `led3 = 27`). Se trocar um pino na montagem, troque também no código.

**Sobre a escolha dos pinos:** GPIO 33, 32 e 27 funcionam como saída e não interferem na inicialização da placa. Evite os GPIO 34 a 39 (só entrada), os GPIO 6 a 11 (ligados à memória flash) e, para LEDs fixos, os GPIO 0, 2, 12 e 15 (usados na inicialização).

---

## 4. Montagem passo a passo

> ⚠️ **Desconecte o cabo USB** antes de mexer nas ligações e só conecte de novo no final.

### Como a protoboard conecta os furos

- Cada **fileira de 5 furos** (a–e e f–j) é uma única ligação elétrica. Tudo que está espetado na mesma fileira está ligado entre si.
- O **canal do meio** separa os dois lados, que não se conectam.
- Os **trilhos laterais** (linha **vermelha = +**, linha **azul = −**) ligam os furos no sentido do comprimento.
- Em protoboards grandes, o trilho lateral costuma ser **cortado no meio**. Se for o caso, use só uma das metades ou ligue as duas com um jumper.

### Passo a passo

1. **Ligue o GND ao trilho negativo.** Com um jumper, conecte um pino **GND** do ESP32 ao trilho **−** (linha azul) da protoboard.

2. **Posicione o primeiro LED.** Espete o LED na protoboard com as **duas pernas em fileiras diferentes**. Se as duas ficarem na mesma fileira, o LED entra em curto e não acende. Anote qual é a perna longa.

3. **Ligue o resistor.** Espete uma ponta do resistor na **fileira da perna longa** e a outra ponta em uma fileira livre. Ele não tem lado certo.

4. **Ligue o sinal.** Com um jumper, conecte o **GPIO 33** à fileira onde está a outra ponta do resistor.

5. **Ligue o retorno.** Com um jumper, conecte a **fileira da perna curta** ao trilho **−**.

6. **Repita para os outros LEDs.** O LED 2 usa o **GPIO 32** e o LED 3 usa o **GPIO 27**, cada um com o seu resistor e o seu retorno ao trilho **−**.

7. **Revise tudo** com a [lista abaixo](#lista-de-conferência) e só então conecte o USB.

### Esquema de um LED na protoboard

```
GPIO 33 ──jumper──▶ [fileira 1]
                        │
                    resistor 330 Ω
                        │
                    [fileira 2] ── perna LONGA  (ânodo, +)
                    [fileira 3] ── perna CURTA  (cátodo, −)
                        │
                     jumper
                        │
                  trilho − (GND) ◀──jumper── pino GND do ESP32
```

### Lista de conferência

- [ ] O fio de **GND** do ESP32 está no trilho **−** (linha azul), e não no **+**.
- [ ] Os **três retornos** dos LEDs estão no **mesmo trilho −** ligado ao GND.
- [ ] Os fios de sinal estão nos pinos **D33, D32 e D27** (os nomes ficam impressos na placa).
- [ ] Cada LED tem o seu **resistor**.
- [ ] A **perna longa** de cada LED fica do lado do resistor e do sinal.
- [ ] As duas pernas de cada LED estão em **fileiras diferentes**.
- [ ] Nenhum LED está ligado ao 3V3, ao 5V ou ao VIN.

---

## 5. Como funciona o LED e o resistor

O LED só deixa a corrente passar em um sentido, por isso a polaridade importa. O resistor limita a corrente, porque sem ele o LED tentaria puxar mais corrente do que o pino do ESP32 aguenta.

Os pinos do ESP32 trabalham com **3,3 V** e são recomendados para cerca de **10 a 12 mA**. A corrente de cada LED é, aproximadamente:

```
I = (3,3 V − queda do LED) ÷ R        (queda típica de um LED vermelho/amarelo/verde ≈ 2 V)
```

| Resistor | Corrente aproximada | Brilho |
|---|---|---|
| 220 Ω | ~6 mA | Mais forte |
| 330 Ω | ~4 mA | Moderado (recomendado) |
| 1 kΩ | ~1,3 mA | Fraco |

**Cores do resistor:**
- 220 Ω: vermelho, vermelho, marrom
- 330 Ω: laranja, laranja, marrom
- 1 kΩ: marrom, preto, vermelho

LEDs azuis e brancos têm queda de tensão maior (≈ 3 V) e ficam mais fracos com 3,3 V. É normal.

---

## 6. Erros comuns

| Sintoma | Causa provável | Solução |
|---|---|---|
| Nenhum LED acende | Retorno (GND) não ligado ao trilho certo | Ligue o retorno direto num pino GND do ESP32 e confira se o fio está no trilho **−** |
| Nenhum LED acende | Trilho lateral cortado no meio | Ligue as duas metades com um jumper ou use só uma metade |
| Um LED não acende | Perna invertida | Inverta o LED: a perna longa vai do lado do resistor e do sinal |
| Um LED não acende | Perna solta do conector ou da protoboard | Aperte o contato e dobre levemente as pernas |
| Um LED não acende | Pernas na mesma fileira (curto) | Coloque cada perna em uma fileira diferente |
| Um LED não acende | LED queimado (ligado antes sem resistor) | Teste com outro LED |
| O LED acende fraco | Resistor alto demais | Use 220 Ω a 330 Ω |
| A placa reinicia ou esquenta | Curto entre pinos ou LED sem resistor | Desligue o USB e revise as ligações |

---

## 7. Teste rápido da montagem

Para confirmar que o circuito está certo **sem depender de Wi-Fi, da Vercel nem da página**, grave este código. Ele pisca os três LEDs a cada segundo:

```cpp
#include <Arduino.h>

void setup() {
  pinMode(33, OUTPUT);
  pinMode(32, OUTPUT);
  pinMode(27, OUTPUT);
}

void loop() {
  digitalWrite(33, HIGH);
  digitalWrite(32, HIGH);
  digitalWrite(27, HIGH);
  delay(1000);
  digitalWrite(33, LOW);
  digitalWrite(32, LOW);
  digitalWrite(27, LOW);
  delay(1000);
}
```

- **Os três piscam:** a montagem está correta. Grave de volta o `main.cpp` do projeto e siga o [INSTRUCOES.md](INSTRUCOES.md).
- **Nenhum pisca:** o problema é o retorno (GND) ou a alimentação. Revise a lista de conferência.
- **Só alguns piscam:** o problema está só nas ligações dos que não piscam (perna, resistor ou pino).
