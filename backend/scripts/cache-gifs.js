require('../config');
const db = require('../database');
const { obterGif } = require('../gif-cache');

async function main() {
    const [rows] = await db.promise().query(`
        SELECT id, nome, gif
        FROM exercicios
        WHERE ativo = 1 AND gif IS NOT NULL AND TRIM(gif) <> ''
        ORDER BY academia_id, id
    `);

    if (rows.length === 0) {
        console.log('[FITID] Nenhum GIF ativo para armazenar em cache.');
        return;
    }

    let ok = 0;
    let falhas = 0;
    for (const item of rows) {
        try {
            const resultado = await obterGif(item.gif);
            console.log(`[FITID] GIF #${item.id} ${item.nome}: ${resultado.origemCache}`);
            ok++;
        } catch (err) {
            console.error(`[FITID] GIF #${item.id} ${item.nome}: FALHA - ${err.message}`);
            falhas++;
        }
    }

    console.log(`[FITID] Cache de GIFs concluído: ${ok} sucesso(s), ${falhas} falha(s).`);
    if (falhas > 0) process.exitCode = 2;
}

main()
    .catch((err) => {
        console.error('[FITID] Falha no cache de GIFs:', err);
        process.exitCode = 1;
    })
    .finally(() => db.end());
