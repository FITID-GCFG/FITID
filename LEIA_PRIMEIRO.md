# FITID — preparação da entrega de 30/11/2026

**Não sobrescreva a pasta que funcionou na apresentação.** Extraia este ZIP em outra pasta. O código foi revisado, mas ainda deve passar pelos testes reais no seu Windows. Preserve o RAR original, as configurações privadas e um backup do banco.

## 1. Preparar a cópia local

1. Abra `scripts/windows/IMPORTAR_AMBIENTE_LOCAL.bat`. Informe o caminho da pasta que você usou na apresentação. Ele copia apenas os quatro arquivos de configuração local necessários e, opcionalmente, as dependências instaladas se os lockfiles forem idênticos. Não apaga ou altera a origem. Revise os avisos e não compartilhe a cópia com as configurações locais.
2. Se faltar dependência, rode `scripts/windows/PREPARAR_FITID.bat` ou use `npm ci` dentro de cada uma das três pastas. Não altere versões de dependências sem necessidade.
3. **Não importe `database/fitid.sql` no banco existente.** Esse script apaga a base e cria dados de exemplo. O MySQL atual deve ser preservado.
4. Rode `scripts/windows/VERIFICAR_FITID.bat`: verifica backend, TypeScript, build Web e testes Mobile. Em caso de erro, envie a mensagem completa. Não publique uma versão que não passou no seu PC.

## 2. Executar e capturar telas

- Inicie o serviço MySQL existente.
- Abra `scripts/windows/INICIAR_FITID.bat` para backend e Web.
- Abra `scripts/windows/MOSTRAR_IP_LAN.bat` e confira `mobile/.env.development` (`EXPO_PUBLIC_API_URL=http://IP_DO_PC:3000`). No celular e PC, use a mesma rede; teste `http://IP_DO_PC:3000/diagnostico` no navegador do celular.
- Abra `scripts/windows/INICIAR_MOBILE.bat` e escaneie o QR Code com Expo Go. O túnel Expo não publica automaticamente a API Node. Não use `localhost` como API em celular físico.
- Web: teste login/logout, recarregar `/admin`, dashboard, alunos, aparelhos, treinos, histórico, área do aluno, simulador e lotação. Mobile: cadastro/login, fechar e reabrir app, lotação correta, código inexistente, Sobre, logout e erro de senha. Compare a lista Mobile com a Web.
- Capture login, home, lotação com aparelhos carregados e Sobre Mobile. Para o DOCX, evite mostrar dados pessoais ou credenciais. As três capturas Web já estão no rascunho; atualizar se a interface mudar.

## 3. Publicar

Não envie `.env` reais, `config.h`, `node_modules`, `dist`, caches ou banco real. A versão limpa do ZIP pode servir de base para atualizar o repositório depois dos testes. Use GitHub Desktop ou Git, mantenha o histórico do repositório original e revise os arquivos modificados antes de commit/push. Não copie o diretório `.git` de outro projeto e não force push. Como as páginas Web mudaram de caminho, a pasta `web/src/pages` antiga deve ser substituída, não apenas mesclada. Confirme o GitHub pelo link em uma janela anônima (se público) ou garanta acesso ao professor (se privado). Caso já tenham sido publicados segredos no passado, revogue-os/rotacione-os antes de entregar.

## 4. Documento

Completar o rascunho com capturas reais e, se possível, fotos autorizadas dos quatro integrantes nas páginas Sobre da Web e Mobile. O único arquivo a enviar no Teams é o DOCX, até 30/11/2026, por um integrante do grupo. A publicação do GitHub é necessária; o ZIP é apenas para organização do código e não para envio no Teams.

Ver `docs/AUDITORIA_ENTREGA_2026-11-29.md` para resultados e pendências.
