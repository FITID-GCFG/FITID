# FITID

**Seu treino começa na pulseira.**

O FITID nasceu como nosso Trabalho de Conclusão de Curso em Desenvolvimento de Sistemas na Etec de Hortolândia. Queríamos facilitar tanto a rotina de quem treina quanto a de quem trabalha na academia.

A ideia é simples: o aluno aproxima a pulseira RFID do aparelho e encontra na tela o exercício da sua ficha, com séries, repetições e tempo de descanso. Ao terminar, o sistema registra o uso e libera o equipamento. A academia acompanha essas informações pelo painel, e o aluno também pode consultar a lotação pelo celular.

## O que você encontra no FITID

- **Web:** cadastro de academias, alunos, grupos, aparelhos e exercícios, montagem de treinos, histórico, estatísticas, área do aluno, lotação pública e simulador RFID.
- **Mobile:** criação de conta, login, perfil e consulta dos aparelhos disponíveis na academia.
- **Protótipo físico:** leitura da pulseira, exibição do exercício com GIF, acompanhamento das séries e registro da sessão.

## Como o sistema funciona

| Parte do projeto | Tecnologias |
| --- | --- |
| Web | React, Vite, TypeScript, CSS Modules, React Router, React Hook Form e Zod |
| Mobile | React Native, Expo, TypeScript e Expo Router |
| Backend | Node.js, Express e Socket.IO |
| Banco de dados | MySQL |
| Autenticação | Firebase Authentication (e-mail e senha) |
| Hardware | ESP32-S3, leitor RC522 e display Hosyond ST7796U |

A Web e o aplicativo usam a mesma API Node.js. O MySQL guarda os cadastros, treinos e registros de utilização; o Firebase cuida da autenticação. A ESP32 consulta a API por Wi-Fi para buscar o exercício e registrar a sessão. O Socket.IO atualiza a ocupação dos aparelhos na Web.

```text
FITID/
├── web/         Site e painel administrativo
├── mobile/      Aplicativo Expo
├── backend/     API e regras do sistema
├── database/    Banco de demonstração e migrações
├── firmware/    Código do protótipo e versões de teste
├── docs/        Documentação técnica
└── scripts/     Utilitários de execução no Windows
```

## Como executar

Você vai precisar de Node.js (compatível com as versões do Vite e do Expo do projeto), MySQL, um projeto Firebase com login por e-mail e senha habilitado e, para testar o app no celular, Expo Go compatível.

### 1. Banco de dados e configurações

- Para um banco de demonstração novo, importe `database/fitid.sql`. **Atenção:** esse script executa `DROP DATABASE`; não o utilize sobre um banco com dados que você deseja preservar. Para atualizar um banco existente, consulte a [documentação das migrações](docs/AUDITORIA_CONSOLIDACAO_2026-10-28.md) e faça backup antes.
- Copie `backend/.env.example` para `backend/.env` e informe os dados do MySQL e uma chave de sessão local.
- Copie `web/.env.example` para `web/.env.local` e `mobile/.env.example` para `mobile/.env.development`. Configure ambos com o mesmo projeto Firebase.
- Para o celular, informe em `EXPO_PUBLIC_API_URL` o endereço do computador na rede, por exemplo `http://IP_DO_PC:3000`. O celular precisa conseguir acessar a API; o túnel do Expo não publica o backend.

### 2. Backend e Web

Com o MySQL em execução, abra um terminal para cada aplicação:

```bash
cd backend
npm ci
npm start
```

```bash
cd web
npm ci
npm run dev
```

A Web fica em `http://localhost:5173` e o backend em `http://localhost:3000`. Para entrar no painel, cadastre uma academia pela interface ou configure uma conta Firebase correspondente ao administrador de demonstração do banco.

### 3. Aplicativo Mobile

```bash
cd mobile
npm ci
npx expo start --tunnel --clear
```

Abra o QR Code no Expo Go. Entre com sua conta e consulte a lotação usando o código de uma academia cadastrada.

No Windows, os scripts em `scripts/windows/` ajudam a preparar, iniciar e verificar o projeto.

### 4. Protótipo físico

O firmware utilizado na apresentação está em `firmware/fitid_firmware_v4_gif/`. Copie `config.example.h` para `config.h`, configure o Wi-Fi, o endereço da API, o código da academia e o ID do aparelho. Depois, compile e grave o firmware na ESP32-S3 pelo Arduino IDE. Consulte o [guia do hardware](docs/HARDWARE.md) e as [instruções do firmware](firmware/README.md) para as ligações e bibliotecas.

## Situação do projeto

Apresentamos o TCC em 27/11/2026 e confirmamos o funcionamento da Web e do Mobile no nosso ambiente de testes. O protótipo V4 já havia sido validado com a leitura RFID, exibição do exercício e registro de sessões. Para a entrega de PW3/PAM2, revisamos a organização do código, as interfaces e a documentação, além de incluir as fotos da equipe.

As verificações automatizadas podem ser executadas com `npm run check` (backend, Web e Mobile), `npm run build` (Web) e `npm run test:api` (Mobile).

O acesso aos treinos e ao histórico individual pelo aplicativo ainda é uma melhoria futura. No momento, o Mobile permite consultar a lotação e gerenciar o acesso à conta. O sistema foi desenvolvido e testado para demonstração local; não é uma implantação pública de produção.

## Documentação

- [Arquitetura do FITID](docs/ARQUITETURA.md)
- [Aplicação Web](web/README.md) e [aplicativo Mobile](mobile/README.md)
- [Hardware e firmware](firmware/README.md)
- [Integração com a API](docs/INTEGRACAO_HARDWARE_API.md)
- [Decisões técnicas](docs/DECISOES.md)
- [Auditoria da versão de entrega](docs/AUDITORIA_ENTREGA_2026-11-29.md)

Senhas, chaves de sessão, arquivos `.env` reais e o `config.h` do dispositivo ficam fora do repositório. Os arquivos de exemplo servem apenas para orientar a configuração local. O ambiente de demonstração não deve ser exposto como serviço de produção sem uma revisão adicional de segurança.

## Nossa equipe

- Gustavo Squisatti Silva
- Giovanne Vieira Reinaldi
- Caleb Costa Jorge
- Fabricio De Campos Costa

3º ano de Desenvolvimento de Sistemas — Etec de Hortolândia, 2026.
