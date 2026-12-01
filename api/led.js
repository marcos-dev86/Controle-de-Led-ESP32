const { Redis } = require('@upstash/redis');

// A integração do Upstash na Vercel cria KV_REST_API_URL / KV_REST_API_TOKEN
// (ou UPSTASH_REDIS_REST_URL / UPSTASH_REDIS_REST_TOKEN). Aceita os dois.
const redis = new Redis({
    url: process.env.KV_REST_API_URL || process.env.UPSTASH_REDIS_REST_URL,
    token: process.env.KV_REST_API_TOKEN || process.env.UPSTASH_REDIS_REST_TOKEN,
});

const QTD_LEDS = 3;
const CHAVE = 'leds'; // um "hash" no Redis: { "1": 0|1, "2": 0|1, "3": 0|1 }

// Devolve ['1','0','1'] com o estado dos LEDs 1, 2 e 3.
async function lerTodos() {
    const dados = (await redis.hgetall(CHAVE)) || {};
    const estados = [];
    for (let n = 1; n <= QTD_LEDS; n++) {
        estados.push(String(dados[n]) === '1' ? '1' : '0');
    }
    return estados;
}

// Rotas (as mesmas que a página já usa):
//   /led/1/on, /led/1/off, /led/1/toggle, /led/1/status   (LED 1, 2 ou 3)
//   /led/todos/status   -> estado dos três juntos, ex.: "101" (usado pelo ESP32)
module.exports = async (req, res) => {
    res.setHeader('Cache-Control', 'no-store');
    res.setHeader('Content-Type', 'text/plain; charset=utf-8');

    const { n, acao } = req.query;

    try {
        if (n === 'todos' && acao === 'status') {
            return res.status(200).send((await lerTodos()).join(''));
        }

        const numero = Number(n);
        if (!Number.isInteger(numero) || numero < 1 || numero > QTD_LEDS) {
            return res.status(404).send('LED invalido');
        }

        let ligado = (await lerTodos())[numero - 1] === '1';

        if (acao === 'on') ligado = true;
        else if (acao === 'off') ligado = false;
        else if (acao === 'toggle') ligado = !ligado;
        else if (acao !== 'status') return res.status(404).send('Acao invalida');

        if (acao !== 'status') {
            await redis.hset(CHAVE, { [numero]: ligado ? 1 : 0 });
        }

        return res.status(200).send(ligado ? '1' : '0');
    } catch (e) {
        return res.status(500).send('Erro no servidor');
    }
};
