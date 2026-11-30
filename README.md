# FITID

**Seu treino começa na pulseira.**

O FITID é nosso Trabalho de Conclusão de Curso em Desenvolvimento de Sistemas na Etec de Hortolândia.

A ideia é levar a ficha de treino até o próprio aparelho. O aluno aproxima a pulseira RFID, confere o exercício, as séries, as repetições e o descanso na tela e inicia a sessão. Ao finalizar, o FITID registra o uso e libera o aparelho. Pelo painel, a academia organiza os treinos e acompanha a ocupação; pelo aplicativo, o aluno pode entrar na conta e consultar os aparelhos disponíveis.

## Equipe

- Gustavo Squisatti Silva
- Giovanne Vieira Reinaldi
- Caleb Costa Jorge
- Fabricio De Campos Costa

## Estado atual — entrega PW3/PAM2 (29/11/2026)

A equipe informou que a apresentação de 27/11 foi concluída com sucesso. A revisão de 29/11 reorganiza as páginas Web por domínio, extrai o CSS da tela do aparelho, melhora o tratamento de falhas na consulta Mobile e remove configurações privadas da cópia de distribuição. Esta revisão **não substitui** o sistema físico validado na feira. A Web e o backend permanecem na arquitetura já utilizada; o Mobile ganhou uma primeira consulta real da API Node/MySQL: **Lotação dos aparelhos**, por código da academia. A V4 do firmware foi preservada sem alterações e seu hash confere com o checkpoint de 28/10/2026. A revisão de linguagem atualizou a apresentação pública, as telas Sobre e os textos de uso da Web e do app, sem mudar as regras de negócio.

**Validação:** o fluxo físico e o build da Web são testes históricos realizados pela equipe em outubro. As alterações foram verificadas por TypeScript e sintaxe Node; o build e os testes reais ainda precisam ser executados no Windows/Expo Go. Não há integração privada de treinos via Mobile nem publicação em produção verificada nesta entrega. Consulte `docs/AUDITORIA_FINAL_PW3_PAM2_2026-11-26.md`.

## Estado final da feira — 29/10/2026

- Web: React + Vite + TypeScript
- Mobile: React Native + Expo + TypeScript
- Backend: Node.js + Express + Socket.IO
- Banco: MySQL
- Autenticação: Firebase Authentication (somente Auth; MySQL permanece o banco oficial)
- Hardware: ESP32-S3 N16R8 + RC522 + Hosyond ST7796U
- V3 física: preservada como rollback validado
- V4 física com GIF: **validada de ponta a ponta**
- Rede de feira via Acesso Pessoal do iPhone: **validada**
- Web: tema visual final preto/índigo incorporado por merge seletivo
- Touch FT6336U: pendente do level shifter I2C 3,3 V <-> 5 V

## Fluxo físico validado

`tag RFID -> RC522 -> ESP32 -> Wi-Fi -> API -> MySQL -> exercício -> GIF -> séries/descanso -> heartbeat -> finalizar -> histórico -> aparelho livre`

Checkpoint V4:

`firmware/checkpoints/fitid_firmware_v4_gif_validado_2026-10-28/`

## Estrutura

```text
FITID/
├── backend/        API, Socket.IO, cache/serviço de GIF e Web legada
├── web/            aplicação React/Vite
├── mobile/         aplicação Expo/React Native
├── database/       baseline, migrações e auditorias SQL
├── firmware/       checkpoints, firmware atual e diagnósticos ESP32
├── docs/           arquitetura, decisões, hardware, feira e checkpoints
└── scripts/windows utilitários locais
```

## Banco

### Banco novo

Importe `database/fitid.sql` **somente em banco descartável/novo**. O script executa `DROP DATABASE` e contém dados de demonstração; não use sobre o banco já existente. Os dois administradores de exemplo no SQL têm a senha fictícia `FitidDemo!2026`, criada apenas para um ambiente local descartável; não reutilize em contas reais. Os UIDs do SQL são exemplos fictícios. Para executar a demonstração Web, configure uma conta Firebase compatível com a conta administrativa no MySQL ou cadastre uma academia pela interface.

### Banco existente da versão anterior

1. faça backup;
2. execute `database/auditoria_estado_atual_2026-10-28.sql`;
3. revise duplicidades/resíduos;
4. se necessário, use `database/limpeza_residuos_auditoria_2026-10-28.sql`;
5. execute `database/migrations/2026-10-28_consolidacao_auditoria.sql`;
6. execute a auditoria novamente.

A migração não apaga duplicidades automaticamente.

## Backend

Copie:

`backend/.env.example -> backend/.env`

Preencha DB, `SESSION_SECRET` e demais valores locais.

```bash
cd backend
npm ci
npm start
```

Diagnóstico:

`http://localhost:3000/diagnostico`

## Web

Copie:

`web/.env.example -> web/.env.local`

Preencha a configuração do Firebase Authentication.

```bash
cd web
npm ci
npm run dev
```

Interface principal:

`http://localhost:5173`

Os HTMLs em `backend/public` são legado/backup; não são a Web principal.

## Mobile

O Mobile utiliza Expo Router, Firebase Authentication com persistência e **consulta a lotação pública pelo mesmo backend Node/MySQL** usado pela Web. O acesso privado aos treinos ainda depende de vinculação segura entre Firebase UID e aluno MySQL.

Copie:

`mobile/.env.example -> mobile/.env.development`

```bash
cd mobile
npm ci
npm run check
npx expo start --tunnel --clear
```

Preencha `EXPO_PUBLIC_API_URL=http://IP_DO_PC:3000` no `mobile/.env.development`. Para celular físico, `localhost` não funciona como IP do computador. Teste a API no navegador do celular antes de consultar a lotação. A versão Mobile deve ser executada e capturada em um aparelho real para compor a entrega do professor.

## Firmware V4

Copie:

`firmware/fitid_firmware_v4_gif/config.example.h -> config.h`

Configure:

- SSID/senha da rede;
- `API_BASE_URL` apontando para o IPv4 do computador que roda o backend;
- código da academia;
- ID do aparelho.

Arquitetura do GIF:

`URL no exercício -> cache do backend -> HTTP LAN -> LittleFS -> AnimatedGIF -> Hosyond`

O GIF é cooperativo por frame e mantém RFID/heartbeat/máquina de estados ativos.

## Rede recomendada para a feira

Foi validado o Acesso Pessoal do iPhone com **Maximizar Compatibilidade**.

Antes da demonstração:

1. conectar o computador ao hotspot;
2. rodar `ipconfig`;
3. confirmar o IPv4;
4. conferir o mesmo IP em `API_BASE_URL` no `config.h` da ESP32.

No teste anterior o PC recebeu `172.20.10.2`, mas esse valor é DHCP e pode mudar.

Consulte `docs/HOSPEDAGEM_E_APRESENTACAO_2026-11-27.md`.

## Proteções consolidadas

- RFID único por academia;
- grupo ativo único por academia;
- aparelho ativo com nome único por academia;
- exercício ativo com nome único por academia;
- nome de treino ativo único por aluno;
- mesmo exercício não pode aparecer duas vezes no mesmo plano;
- grupo com vínculo não pode ser removido;
- exercício usado em treino ativo não pode ser retirado da biblioteca;
- aluno inativo não recebe novo plano nem edição de montagem;
- exclusão permanente de aluno apenas sem treinos, sessões ou histórico;
- status `ocupado` controlado por sessão RFID;
- academia inexistente diferenciada de academia vazia na lotação pública;
- mensagens de interface sem JSON técnico;
- rota de consulta de sessão administrativa não gera `401` esperado no login.

## Segurança e arquivos locais

Não versionar nem compartilhar:

- `backend/.env`
- `web/.env.local`
- `mobile/.env.development`
- `firmware/**/config.h`
- `node_modules/`
- `backend/cache/`

Os `.env.example` e `config.example.h` contêm somente placeholders.

## Documentação principal

- `docs/CHECKPOINT_CANONICO_2026-10-28.md`
- `docs/AUDITORIA_ENTREGA_2026-11-29.md`
- `docs/GUIA_DEFESA_TECNICA_PW3_PAM2_2026-11-26.md`
- `docs/GIF_HOSYOND.md`
- `docs/AUDITORIA_CONSOLIDACAO_2026-10-28.md`
- `docs/HARDWARE.md`
- `docs/ARQUITETURA.md`
- `docs/ROADMAP.md`
- `docs/DECISOES.md`

## Entrega PW3 e PAM2 — professor Ralfe (30/11/2026)

1. Conferir os critérios e testes em `docs/AUDITORIA_FINAL_PW3_PAM2_2026-11-26.md`.
2. Instalar dependências e validar Web, Mobile e backend no computador da equipe.
3. Atualizar e conferir o repositório público no GitHub (não é atualizado automaticamente pelo ZIP).
4. Produzir **um DOCX** com os quatro nomes completos, link acessível do GitHub, breve descrição técnica e **capturas de Web e Mobile em execução**.
5. Um integrante envia somente o DOCX pelo Teams até 30/11.

## Hospedagem

Não é necessário migrar para Firestore. Veja `docs/HOSPEDAGEM_E_APRESENTACAO_2026-11-27.md` para a arquitetura Web + Node + MySQL, requisitos de segurança e motivo para manter o plano local validado na apresentação de 27/11. O servidor atual não deve ser exposto à internet como produção antes de reforçar a segurança e as sessões.
