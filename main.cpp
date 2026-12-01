#include <WiFi.h>
#include <WebServer.h>

#define led1 32
#define led2 27
#define led3 33

const char *ssid = "ESP32-MARCOS-MIGUEL";
const char *password = "123456789";

const int ledPinos[3] = {led1, led2, led3};
bool ledLigado[3] = {false, false, false};

WebServer server(80);

void aplicarLed(int numeroLed)
{
    if (numeroLed < 1 || numeroLed > 3)
        return;

    int indice = numeroLed - 1;
    digitalWrite(ledPinos[indice], ledLigado[indice] ? HIGH : LOW);
}

void responderEstado(int numeroLed)
{
    if (numeroLed < 1 || numeroLed > 3)
    {
        server.send(404, "text/plain", "LED invalido");
        return;
    }

    server.send(200, "text/plain", ledLigado[numeroLed - 1] ? "1" : "0");
}

char PAGINA[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="pt-BR">

<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Controle de Led</title>
    <style>
        body {
            font-family: system-ui, -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, Oxygen, Ubuntu, Cantarell, 'Open Sans', 'Helvetica Neue', sans-serif;
            background: #111827;
            color: #f9fafb;
            display: flex;
            flex-direction: column;
            align-items: center;
            justify-content: center;
            min-height: 100vh;
            margin: 0;
            gap: 24px;
        }

        .led {
            width: 110px;
            height: 110px;
            border-radius: 50%;
            background-color: #374151;
            transition: background-color 1s ease, box-shadow 1s ease;
            box-shadow: inset 0 0 12px #000;
        }

        .leds {
            display: flex;
            gap: 24px;
        }

        /* Cores dos LEDs quando acesos */
        .led.vermelho.on {
            background-color: rgb(242, 42, 42);
            box-shadow: 0 0 50px 12px rgba(191, 57, 57, 0.79);
        }

        .led.verde.on {
            background-color: rgb(42, 242, 42);
            box-shadow: 0 0 50px 12px rgba(57, 191, 57, 0.79);
        }

        .led.azul.on {
            background-color: rgb(42, 42, 242);
            box-shadow: 0 0 50px 12px rgba(57, 57, 191, 0.79);
        }

        .led.piscar {
            animation: piscar 1s ease;
        }

        @keyframes piscar {

            0%,
            100% {
                opacity: 1;
            }

            50% {
                opacity: .15;
            }
        }

        h1 {
            margin: 0;
            font-size: 1.6rem;
        }

        .estado {
            font-size: 1.1rem;
            color: #9ca3af;
        }

        .botoes {
            display: flex;
            gap: 12px;
        }

        button {
            font-size: 1.1rem;
            padding: 14px 28px;
            border: none;
            border-radius: 10px;
            cursor: pointer;
            color: #fff;
        }

        #btnLigar {
            background: #16a34a;
        }

        #btnDesligar {
            background: #dc2626;
        }

        #btnAlternar {
            background: #2563eb;
        }

        button:active {
            transform: scale(.90);
        }
    </style>
</head>

<body>
    <h1>Controle de Led</h1>
    <div class="leds">

        <div>
            <div id="led1" class="led vermelho"></div>
            <div id="estado1" class="estado">LED DESLIGADO.</div>
        </div>

        <div>
            <div id="led2" class="led verde"></div>
            <div id="estado2" class="estado">LED DESLIGADO.</div>
        </div>

        <div>
            <div id="led3" class="led azul"></div>
            <div id="estado3" class="estado">LED DESLIGADO.</div>
        </div>

    </div>

    <div class="botoes">
        <button id="btnLigar" onclick="enviar(1, 'on')">Ligar</button>
        <button id="btnDesligar" onclick="enviar(1, 'off')">Desligar</button>
        <button id="btnAlternar" onclick="enviar(1, 'toggle')">Alternar</button>
    </div>
    
    <div class="botoes">
        <button id="btnLigar" onclick="enviar(2, 'on')">Ligar</button>
        <button id="btnDesligar" onclick="enviar(2, 'off')">Desligar</button>
        <button id="btnAlternar" onclick="enviar(2, 'toggle')">Alternar</button>
    </div>

    <div class="botoes">
        <button id="btnLigar" onclick="enviar(3, 'on')">Ligar</button>
        <button id="btnDesligar" onclick="enviar(3, 'off')">Desligar</button>
        <button id="btnAlternar" onclick="enviar(3, 'toggle')">Alternar</button>
    </div>

    <div class="botoes">
        <button id="btnLigar" onclick="enviarTodos('on')">Ligar todos</button>
        <button id="btnDesligar" onclick="enviarTodos('off')">Desligar todos</button>
        <button id="btnAlternar" onclick="enviarTodos('toggle')">Alternar todos</button>
    </div>

    <script>
        const TIMEOUT_MS = 1500;   // tempo máximo de espera pelo ESP32
        const INTERVALO_MS = 2000; // intervalo da sincronização de estado

        let consultando = false;

        // n = número do LED (1, 2 ou 3)
        function mostrar(n, ligado) {
            document.getElementById('led' + n).classList.toggle('on', ligado);
            document.getElementById('estado' + n).textContent = 'LED ' + (ligado ? 'LIGADO.' : 'DESLIGADO.');
        }


        // Faz a requisição com timeout, para não travar quando não há ESP32.
        async function pedir(caminho) {
            const ctrl = new AbortController();
            const timer = setTimeout(() => ctrl.abort(), TIMEOUT_MS);
            try {
                const resp = await fetch(caminho, { signal: ctrl.signal, cache: 'no-store' });
                if (!resp.ok) throw new Error('HTTP ' + resp.status);
                return (await resp.text()).trim();
            } finally {
                clearTimeout(timer);
            }
        }

        async function enviar(n, acao) {
            const led = document.getElementById('led' + n);

            if (acao === 'toggle') {
                led.classList.remove('piscar');
                void led.offsetWidth; // reinicia a animação
                led.classList.add('piscar');
                setTimeout(() => led.classList.remove('piscar'), 1000);
            }

            try {
                const resposta = await pedir('/led/' + n + '/' + acao);
                mostrar(n, resposta === '1');
            } catch (e) {
                // Sem ESP32: simula o comportamento localmente.
                const ligado = led.classList.contains('on');
                mostrar(n, acao === 'on' ? true : acao === 'off' ? false : !ligado);
            }
        }

        // Aplica a ação nos três LEDs.
        function enviarTodos(acao) {
            enviar(1, acao);
            enviar(2, acao);
            enviar(3, acao);
        }

        async function atualizar() {
            if (consultando) return;
            consultando = true;
            for (let n = 1; n <= 3; n++) {
                try {
                    const resposta = await pedir('/led/' + n + '/status');
                    mostrar(n, resposta === '1');
                } catch (e) {
                    // Sem ESP32: mantém o estado local.
                }
            }
            consultando = false;
        }

        atualizar();
        setInterval(atualizar, INTERVALO_MS);
    </script>
</body>

</html>
)rawliteral";

void setup()
{
    Serial.begin(115200);
    delay(100);

    pinMode(led1, OUTPUT);
    pinMode(led2, OUTPUT);
    pinMode(led3, OUTPUT);

    aplicarLed(1);
    aplicarLed(2);
    aplicarLed(3);

    WiFi.mode(WIFI_AP);

    if (WiFi.softAP(ssid, password))
    {
        Serial.println("Rede Wi-Fi criada!");
    }
    else
    {
        Serial.println("Erro ao criar a rede Wi-Fi.");
    }

    Serial.print("Rede: ");
    Serial.println(ssid);
    Serial.print("Senha: ");
    Serial.println(password);
    Serial.print("IP do ESP32: ");
    Serial.println(WiFi.softAPIP());

    Serial.println("Configurando rotas...");
    server.on("/", HTTP_GET, []()
              { server.send(200, "text/html", PAGINA); });
    server.on("/led/1/on", HTTP_GET, []()
              {
        ledLigado[0] = true;
        aplicarLed(1);
        responderEstado(1); });
    server.on("/led/1/off", HTTP_GET, []()
              {
        ledLigado[0] = false;
        aplicarLed(1);
        responderEstado(1); });
    server.on("/led/1/toggle", HTTP_GET, []()
              {
        ledLigado[0] = !ledLigado[0];
        aplicarLed(1);
        responderEstado(1); });
    server.on("/led/1/status", HTTP_GET, []()
              { responderEstado(1); });
    server.on("/led/2/on", HTTP_GET, []()
              {
                
        ledLigado[1] = true;
        aplicarLed(2);
        responderEstado(2); });
    server.on("/led/2/off", HTTP_GET, []()
              {
        ledLigado[1] = false;
        aplicarLed(2);
        responderEstado(2); });
    server.on("/led/2/toggle", HTTP_GET, []()
              {
        ledLigado[1] = !ledLigado[1];
        aplicarLed(2);
        responderEstado(2); });
    server.on("/led/2/status", HTTP_GET, []()
              { responderEstado(2); });
    server.on("/led/3/on", HTTP_GET, []()
              {
        ledLigado[2] = true;
        aplicarLed(3);
        responderEstado(3); });
    server.on("/led/3/off", HTTP_GET, []()
              {
        ledLigado[2] = false;
        aplicarLed(3);
        responderEstado(3); });
    server.on("/led/3/toggle", HTTP_GET, []()
              {
        ledLigado[2] = !ledLigado[2];
        aplicarLed(3);
        responderEstado(3); });
    server.on("/led/3/status", HTTP_GET, []()
              { responderEstado(3); });

    Serial.println("Servidor HTTP iniciado");
    server.begin();
}

void loop()
{
    server.handleClient();
}
