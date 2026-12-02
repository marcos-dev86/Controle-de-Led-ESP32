<div align="center">

# 💡 Controle de LED com ESP32

**Acenda, apague e alterne 3 LEDs de qualquer lugar do mundo, direto do navegador.**

Página web e API na Vercel · Estado guardado em Redis · ESP32 conectado ao Wi-Fi

<br>

![ESP32](https://img.shields.io/badge/ESP32-E7352C?style=for-the-badge&logo=espressif&logoColor=white)
![PlatformIO](https://img.shields.io/badge/PlatformIO-F5822A?style=for-the-badge&logo=platformio&logoColor=white)
![Vercel](https://img.shields.io/badge/Vercel-000000?style=for-the-badge&logo=vercel&logoColor=white)
![Node.js](https://img.shields.io/badge/Node.js-339933?style=for-the-badge&logo=nodedotjs&logoColor=white)
![Upstash Redis](https://img.shields.io/badge/Upstash_Redis-00E9A3?style=for-the-badge&logo=redis&logoColor=black)

<br>

[**🌐 Ver a página no ar**](https://controle-de-led.vercel.app) &nbsp;•&nbsp;
[**🔌 Montar o circuito**](CIRCUITO.md) &nbsp;•&nbsp;
[**📘 Passo a passo**](INSTRUCOES.md)

</div>

<!--
  Dica: para exibir uma imagem da página, salve uma captura de tela em docs/preview.png
  e descomente o bloco abaixo.

<p align="center">
  <img src="docs/preview.png" alt="Página de controle dos LEDs" width="640">
</p>
-->

---

## Sumário

- [Sobre o projeto](#sobre-o-projeto)
- [Funcionalidades](#funcionalidades)
- [Como funciona](#como-funciona)
- [Tecnologias](#tecnologias)
- [Hardware e circuito](#hardware-e-circuito)
- [API](#api)
- [Estrutura do repositório](#estrutura-do-repositório)
- [Como começar](#como-começar)
- [Documentação](#documentação)
- [Limitações e ideias de melhoria](#limitações-e-ideias-de-melhoria)
- [Integrantes](#integrantes)

---

## Sobre o projeto

Este projeto da disciplina de **IoT** permite controlar **3 LEDs ligados a um ESP32** por uma página web hospedada na internet. Não é preciso estar na mesma rede da placa: basta abrir a página, de qualquer celular ou computador, e apertar os botões.

O desafio central é que um servidor na internet **não consegue enviar comandos diretamente a um ESP32**, já que a placa fica atrás do Wi-Fi e não tem endereço público. A solução adotada inverte o fluxo: o servidor guarda o estado desejado dos LEDs, e **é o ESP32 quem consulta esse estado periodicamente** e o aplica nos pinos.

## Funcionalidades

- 💡 Controle **individual** de cada LED: ligar, desligar e alternar.
- ⚡ Controle de **todos os LEDs de uma vez**: ligar todos, desligar todos e alternar todos.
- 🔄 A página **se atualiza sozinha** a cada 2 segundos, então vários aparelhos enxergam o mesmo estado.
- 🌍 Funciona **de qualquer lugar**, bastando o ESP32 estar num Wi-Fi com internet.
- 🧪 A página continua funcionando em modo simulação quando não há comunicação com o servidor.

## Como funciona

```mermaid
sequenceDiagram
    participant U as 👤 Navegador
    participant V as ▲ Vercel (página + API)
    participant R as 🗄️ Redis (Upstash)
    participant E as 📡 ESP32

    U->>V: GET /led/2/on
    V->>R: grava o estado do LED 2
    V-->>U: 1

    loop a cada 1 segundo
        E->>V: GET /led/todos/status
        V->>R: lê o estado dos LEDs
        V-->>E: "010"
        E->>E: aplica nos pinos 33, 32 e 27
    end
```

1. **Comando:** a página envia o comando para a API, por exemplo `/led/2/on`.
2. **Estado:** a API grava o estado dos três LEDs no Redis. A Vercel não guarda dados entre uma chamada e outra, por isso o banco é necessário.
3. **Consulta:** o ESP32 pergunta `/led/todos/status` a cada segundo e recebe uma resposta como `010`, em que cada dígito é um LED (`1` = ligado, `0` = desligado).
4. **Ação:** o ESP32 liga ou apaga os pinos de acordo com a resposta, então o LED reage em até cerca de 1 segundo.

## Tecnologias

| Camada | Tecnologia | Função |
|---|---|---|
| Microcontrolador | **ESP32** + Arduino framework | Lê o estado na internet e aciona os LEDs |
| Ambiente | **PlatformIO** (VS Code) | Compilação e gravação do firmware |
| Interface | **HTML, CSS e JavaScript** | Página de controle, sem frameworks |
| Servidor | **Vercel** + Node.js | Hospedagem da página e da API (função serverless) |
| Banco de dados | **Upstash Redis** | Guarda o estado dos LEDs |

## Hardware e circuito

| Item | Quantidade |
|---|---|
| ESP32 DevKit | 1 |
| LEDs 5 mm | 3 |
| Resistores de 220 Ω a 330 Ω | 3 |
| Protoboard e jumpers | — |

| LED | Pino do ESP32 |
|---|---|
| LED 1 | GPIO 33 |
| LED 2 | GPIO 32 |
| LED 3 | GPIO 27 |

Cada LED liga **pino → resistor → perna longa**, e a **perna curta → GND**. O guia completo, com esquema e lista de conferência, está em **[CIRCUITO.md](CIRCUITO.md)**.

## API

Todas as rotas usam `GET` e respondem em texto puro.

| Rota | Ação | Resposta |
|---|---|---|
| `/led/{1-3}/on` | Liga o LED | `1` |
| `/led/{1-3}/off` | Desliga o LED | `0` |
| `/led/{1-3}/toggle` | Inverte o LED | `1` ou `0` |
| `/led/{1-3}/status` | Consulta o LED | `1` ou `0` |
| `/led/todos/status` | Consulta os três (usada pelo ESP32) | ex.: `101` |

LED inexistente ou ação inválida retornam `404`. Exemplo:

```bash
curl https://controle-de-led.vercel.app/led/1/on
# 1
curl https://controle-de-led.vercel.app/led/todos/status
# 100
```

## Estrutura do repositório

```
Controle-de-Led-ESP32/
├── api/
│   └── led.js          # API: função serverless da Vercel
├── public/
│   └── index.html      # Página de controle
├── main.cpp            # Firmware do ESP32 (PlatformIO / Arduino)
├── package.json        # Dependência: @upstash/redis
├── vercel.json         # Rotas /led/:n/:acao → /api/led
├── README.md
├── CIRCUITO.md         # Como montar o circuito
└── INSTRUCOES.md       # Passo a passo completo
```

## Como começar

> Precisa de um ESP32, 3 LEDs, 3 resistores, uma conta na Vercel e um Wi-Fi de **2,4 GHz com internet**.

1. **Monte o circuito** seguindo o [CIRCUITO.md](CIRCUITO.md).
2. **Publique na Vercel:** importe este repositório e, na aba **Storage** do projeto, conecte um banco **Upstash Redis**. Depois faça um novo deploy.
3. **Configure o ESP32:** no `main.cpp`, preencha o nome e a senha do Wi-Fi e o endereço do seu projeto:
   ```cpp
   const char *ssid = "NOME_DO_SEU_WIFI";
   const char *password = "SENHA_DO_SEU_WIFI";
   const char *URL_ESTADO = "https://SEU-PROJETO.vercel.app/led/todos/status";
   ```
4. **Grave a placa** com o PlatformIO (botão **Upload**, a seta →).
5. **Abra a página** e controle os LEDs. 🎉

Detalhes, testes e solução de problemas estão no **[INSTRUCOES.md](INSTRUCOES.md)**.

## Documentação

| Arquivo | Conteúdo |
|---|---|
| [CIRCUITO.md](CIRCUITO.md) | Materiais, esquema elétrico, montagem na protoboard e erros comuns |
| [INSTRUCOES.md](INSTRUCOES.md) | Publicação na Vercel, gravação do ESP32, testes e solução de problemas |

## Limitações e ideias de melhoria

**Limitações atuais**

- O LED responde com até ~1 segundo de atraso, porque o ESP32 consulta o servidor periodicamente.
- Não há autenticação: quem tiver o endereço pode controlar os LEDs.
- No firmware, `client.setInsecure()` desativa a validação do certificado HTTPS, por simplicidade.
- A página mostra o estado guardado no Redis, e não uma confirmação de que o LED acendeu.

**Ideias de melhoria**

- [ ] Proteger a API com uma senha ou token.
- [ ] Trocar a consulta periódica por **MQTT** ou **WebSocket**, para resposta imediata.
- [ ] O ESP32 confirmar o estado real dos LEDs para a página.
- [ ] Controle de brilho por PWM.
- [ ] Validar o certificado HTTPS no ESP32.

## Integrantes

<div align="center">

| Marcos | Celso | Jacob | Santos | Miguel |
|:---:|:---:|:---:|:---:|:---:|
| 👨‍💻 | 👨‍💻 | 👨‍💻 | 👨‍💻 | 👨‍💻 |

Trabalho de **IoT** desenvolvido em equipe.

</div>

---

<div align="center">
  <sub>Feito com 💡 e ESP32</sub>
</div>
