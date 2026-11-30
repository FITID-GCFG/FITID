# FITID — próximos testes após consolidação de 28/10/2026

Esta sequência foi preparada para o banco e o hardware que já passaram pela auditoria manual. Faça na ordem para não misturar diagnóstico de dados, migração e GIF.

## 1. Backup do banco atual

Antes de qualquer limpeza/migração, exporte o schema `fitid` pelo MySQL Workbench (Structure + Data).

## 2. Auditar o banco vivo

Execute:

`database/auditoria_estado_atual_2026-10-28.sql`

Esperado:
- nenhuma sessão antiga indevida em `em_andamento`;
- nenhum aparelho `ocupado` sem sessão;
- relatório explícito de possíveis duplicidades/resíduos da auditoria manual.

## 3. Remover somente os dados temporários da auditoria

Depois de conferir o relatório, execute:

`database/limpeza_residuos_auditoria_2026-10-28.sql`

Esse script é conservador: mira somente nomes usados nos testes e preserva qualquer registro que tenha histórico/sessão ou outro vínculo que impeça exclusão segura.

Execute a auditoria novamente. Se ainda restar algum item de teste, revise-o manualmente antes de seguir.

## 4. Aplicar a migração consolidada

Execute:

`database/migrations/2026-10-28_consolidacao_auditoria.sql`

Ela é idempotente/cumulativa para a baseline atual e:
- garante os campos de descanso da integração física;
- preserva a tag física validada do Bruce quando o banco ainda tiver o RFID fictício antigo;
- cria proteções de unicidade para aparelhos/exercícios/treinos ativos;
- impede o mesmo exercício duas vezes no mesmo plano;
- remove somente a associação de mídia sabidamente incorreta `Remada baixa -> remada-alta-com-barra.gif`.

Se a migração emitir `ATENÇÃO` sobre duplicidades, não force o índice: corrija o dado indicado, rode a auditoria e execute a migração novamente.

## 5. Reiniciar backend e fazer smoke test

No backend:

```bash
npm install
npm run check
npm start
```

Confirme:
- `/diagnostico` -> banco conectado;
- login Web;
- painel abre;
- `Supino 01` livre;
- cadastro duplicado de aparelho/exercício é rejeitado;
- exercício repetido no mesmo treino é rejeitado;
- exercício usado em treino ativo não pode ser retirado da biblioteca.

## 6. Validar o GIF no backend antes do ESP32

Na Web, em **Exercícios**, use o botão **Testar GIF** em `Supino reto`.

Alternativa direta:

`http://localhost:3000/midia/exercicios/1/gif`

Esperado: o navegador recebe um GIF. O primeiro acesso pode baixar a origem externa; os próximos podem vir de `backend/cache/gifs`.

Opcionalmente pré-aqueça todos os GIFs ativos:

```bash
cd backend
npm run cache:gifs
```

Se a origem externa estiver indisponível, corrija a URL no cadastro antes de testar o firmware. Não use um GIF de exercício diferente apenas para preencher a tela.

## 7. Teste físico isolado do GIF — obrigatório antes da V4

Instale pelo Arduino Library Manager:
- `AnimatedGIF` (bitbank2/Larry Bank; API 2.x);

Abra:

`firmware/diagnostics/gif_http_tft_test/gif_http_tft_test.ino`

1. copie `config.example.h` para `config.h`;
2. preencha Wi-Fi e o IP LAN atual do backend;
3. mantenha MySQL + backend ligados;
4. mantenha a montagem física validada (LCD + RC522); touch continua desconectado;
5. carregue o diagnóstico;
6. confirme no Serial `HTTP GIF: 200`, bytes recebidos e dimensões do canvas;
7. confirme o GIF animando fisicamente na Hosyond.

Esse diagnóstico **não cria sessão RFID nem histórico**.

## 8. Só depois: V4 completa

Abra:

`firmware/fitid_firmware_v4_gif/fitid_firmware_v4_gif.ino`

Copie/preencha `config.example.h -> config.h` e faça o fluxo real:

`tag Bruce -> API -> Supino reto -> GIF -> séries -> heartbeat -> finalizar -> histórico -> Supino 01 livre`.

Critérios para promover a V4 a baseline:
1. GIF aparece sem corromper a TFT;
2. RC522 continua lendo no SPI compartilhado;
3. heartbeat permanece HTTP 200;
4. séries/descanso continuam corretos;
5. finalização gera um único histórico;
6. aparelho volta a livre;
7. se o GIF falhar, a interface textual continua funcional.

## 9. Touch fica separado

Não conectar `CTP_SDA`/`CTP_SCL` diretamente ao ESP32. A integração FT6336U só começa após o level shifter bidirecional 3,3 V <-> 5 V estar soldado e testado.
