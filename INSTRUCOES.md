# 📘 Instruções – Controle de LED com ESP32

Passo a passo para montar, publicar, gravar e testar o projeto. Para entender a ideia geral, leia antes o [README.md](README.md).

## Sumário

1. [O que você precisa](#1-o-que-você-precisa)
2. [Montar o circuito](#2-montar-o-circuito)
3. [Publicar na Vercel](#3-publicar-na-vercel)
4. [Configurar e gravar o ESP32](#4-configurar-e-gravar-o-esp32)
5. [Como testar](#5-como-testar)
6. [Solução de problemas](#6-solução-de-problemas)
7. [Personalizações](#7-personalizações)

---

## 1. O que você precisa

**Hardware**
- ESP32 DevKit e cabo USB **de dados** (cabo só de carga não grava)
- 3 LEDs, 3 resistores de 220 Ω a 330 Ω, protoboard e jumpers

**Software e contas**
- [Node.js](https://nodejs.org) (para usar a Vercel CLI)
- Conta na [Vercel](https://vercel.com) e conta no GitHub
- [VS Code](https://code.visualstudio.com) com a extensão **PlatformIO IDE** (ou a Arduino IDE)

**Rede**
- Um Wi-Fi de **2,4 GHz com internet**. Redes de escola ou empresa com login próprio costumam não funcionar; use o hotspot do celular se necessário.

---

## 2. Montar o circuito

> O guia completo, com esquema e lista de conferência, está em **[CIRCUITO.md](CIRCUITO.md)**. Abaixo vai o resumo.

| LED | Pino do ESP32 | Ligação |
|---|---|---|
| LED 1 | GPIO 33 | pino → resistor → perna **longa** do LED |
| LED 2 | GPIO 32 | pino → resistor → perna **longa** do LED |
| LED 3 | GPIO 27 | pino → resistor → perna **longa** do LED |

A perna **curta** de cada LED vai ao **GND**.

**Atenção ao GND**
- O GND é o trilho **negativo (−)**, o da linha azul da protoboard. Nada de sinal no trilho **+**.
- Todos os retornos dos LEDs precisam estar no **mesmo trilho** ligado ao GND do ESP32.
- Em protoboards grandes, o trilho lateral costuma ser **cortado no meio**. Se o GND está numa metade e os LEDs na outra, não há conexão. Se tiver dúvida, ligue os retornos direto em um pino **GND** do ESP32.
- Não ligue o LED sem resistor: isso força o pino do ESP32 e pode queimar o LED.

---

## 3. Publicar na Vercel

### 3.1 Subir o projeto

**Opção A, pelo GitHub (recomendada):**
1. Faça o push deste repositório para o GitHub.
2. Na Vercel, clique em **Add New → Project** e importe o repositório.
3. Mantenha as configurações padrão e clique em **Deploy**.

**Opção B, pela linha de comando:**
```bash
npm i -g vercel
vercel login
vercel          # na pasta do projeto; responda com os padrões
```

### 3.2 Conectar o Redis (Upstash)

A Vercel não guarda dados entre uma chamada e outra, então o estado dos LEDs fica num Redis.

1. No painel da Vercel, abra o projeto e vá na aba **Storage**.
2. Clique em **Create Database** e escolha **Upstash Redis** (Marketplace).
3. Conecte o banco ao projeto. As variáveis de acesso (`KV_REST_API_URL` e `KV_REST_API_TOKEN`) são criadas automaticamente.

### 3.3 Publicar de novo

Depois de conectar o Redis, é preciso publicar outra vez para as variáveis valerem:

- Pelo painel: **Deployments → ⋯ → Redeploy**, ou
- Pela linha de comando: `vercel --prod`

Anote o endereço de **produção** do projeto (ex.: `https://controle-de-led.vercel.app`). Se esse endereço pedir login ou retornar `401`, confira em **Settings → Deployment Protection**.

---

## 4. Configurar e gravar o ESP32

### 4.1 Projeto PlatformIO

Crie um projeto PlatformIO para a placa **Espressif ESP32 Dev Module**, com Arduino framework, e copie o conteúdo de `main.cpp` para `src/main.cpp`. O `platformio.ini` pode ficar assim:

```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
monitor_speed = 115200
```

As bibliotecas `WiFi`, `WiFiClientSecure` e `HTTPClient` já vêm com o framework, sem instalar nada.

### 4.2 Editar o `main.cpp`

Troque estas três linhas pelos seus dados:

```cpp
const char *ssid = "NOME_DO_SEU_WIFI";
const char *password = "SENHA_DO_SEU_WIFI";
const char *URL_ESTADO = "https://SEU-PROJETO.vercel.app/led/todos/status";
```

Se você está usando o projeto já publicado pela equipe, a URL é `https://controle-de-led.vercel.app/led/todos/status`.

### 4.3 Gravar

1. **Feche o monitor serial** (Ctrl+C), porque ele ocupa a porta COM e impede a gravação.
2. Na barra azul do VS Code, clique na **seta →** (*PlatformIO: Upload*). Não use o ícone do frasco (*Test*), que dá o erro `Nothing to build`.
3. Se aparecer `Connecting......` e não avançar, **segure o botão BOOT** da placa até a gravação começar.
4. Abra o monitor serial (ícone de tomada) a **115200 baud**.

---

## 5. Como testar

Teste em etapas. Assim, se algo falhar, você sabe em qual parte está o problema.

### Etapa 1: o hardware, sem Wi-Fi

Grave temporariamente este código, que pisca os três LEDs a cada segundo:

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

Se os três LEDs piscarem, a montagem está certa. Depois grave de volta o `main.cpp` do projeto.

### Etapa 2: a API, sem o ESP32

No navegador (ou com `curl`), teste as rotas trocando pelo seu endereço:

| Endereço | Resposta esperada |
|---|---|
| `/led/1/on` | `1` |
| `/led/todos/status` | `100` (só o LED 1 ligado) |
| `/led/2/on` | `1` |
| `/led/todos/status` | `110` |
| `/led/1/toggle` | `0` |
| `/led/1/off` | `0` |
| `/led/4/on` | erro `404` (LED inexistente) |

```bash
curl https://SEU-PROJETO.vercel.app/led/1/on
curl https://SEU-PROJETO.vercel.app/led/todos/status
```

### Etapa 3: o ESP32 conectado

No monitor serial devem aparecer mensagens como:

```
Conectando ao Wi-Fi....
Conectado! IP: 192.168.x.x
Estado: 100
Estado: 100
```

Se aparecer `Erro HTTP: ...`, veja a [solução de problemas](#6-solução-de-problemas).

### Etapa 4: o projeto completo

1. Abra a página (`https://SEU-PROJETO.vercel.app`) no celular ou no computador.
2. Aperte **Ligar** no primeiro grupo de botões: o LED 1 deve acender na placa em até ~1 segundo.
3. Teste **Desligar** e **Alternar** em cada grupo.
4. Teste **Ligar todos**, **Desligar todos** e **Alternar todos**. O "Alternar todos" inverte cada LED individualmente.
5. Abra a página em dois aparelhos. Ao mudar um LED num deles, o outro se atualiza em até 2 segundos.

---

## 6. Solução de problemas

| Problema | Causa provável | O que fazer |
|---|---|---|
| Nenhum LED acende, nem no teste de piscar | Retorno (GND) não conectado | Ligue o retorno direto num pino GND do ESP32; confira o trilho − e se ele é cortado no meio |
| Um LED não acende | Perna invertida, fora do conector ou LED queimado | Confira a perna longa/curta, aperte o contato, troque o LED de lugar |
| Página mostra "ligado", mas o LED não acende | Estado gravado, mas o ESP32 não está lendo, ou hardware | Veja o monitor serial; faça a Etapa 1 |
| Monitor serial: `Erro HTTP: -1` | Sem internet, ou URL errada | Confira o Wi-Fi, o `https://` e o endereço |
| Monitor serial: `Erro HTTP: 401` | Proteção de deploy da Vercel | Use o endereço de produção; veja Settings → Deployment Protection |
| Monitor serial: `Erro HTTP: 404` | URL ou rota errada | A URL deve terminar em `/led/todos/status` |
| Monitor serial: `Erro HTTP: 500` | Redis não conectado | Conecte o Upstash Redis e faça um novo deploy |
| ESP32 não conecta ao Wi-Fi | Rede 5 GHz ou com login próprio | Use rede 2,4 GHz comum ou o hotspot do celular |
| `Failed to connect to ESP32: No serial data received` | Porta ocupada ou cabo sem dados | Feche o monitor serial, segure BOOT, troque o cabo ou a porta USB |
| `Nothing to build` | Rodou *Test* em vez de *Upload* | Use a seta → (Upload) ou `pio run -t upload` |
| Página mostra LED ligado, mas a placa não mudou | A página perdeu contato e está simulando | Recarregue a página; confira se `/led/todos/status` responde |

---

## 7. Personalizações

- **Trocar os pinos:** altere os `#define led1/led2/led3` no `main.cpp`.
- **Mudar o intervalo de consulta:** altere `INTERVALO_MS` no `main.cpp` (menor = mais rápido, mais requisições).
- **Mudar as cores da página:** edite as classes `.led.vermelho.on`, `.led.verde.on` e `.led.azul.on` no CSS de `public/index.html`.
- **Adicionar mais LEDs:**
  1. `api/led.js`: aumente `QTD_LEDS`.
  2. `main.cpp`: inclua o novo pino em `ledPinos` e ajuste os laços `for (int i = 0; i < 3; i++)` e o `resposta.length() >= 3`.
  3. `public/index.html`: adicione o LED, os botões e ajuste o laço de `atualizar()` e `enviarTodos()`.

## Limitações conhecidas

- O LED responde com até ~1 segundo de atraso, porque o ESP32 consulta o servidor periodicamente.
- Sem autenticação: quem tiver o endereço controla os LEDs.
- A página mostra o estado guardado no Redis, e não uma confirmação de que o LED acendeu.
