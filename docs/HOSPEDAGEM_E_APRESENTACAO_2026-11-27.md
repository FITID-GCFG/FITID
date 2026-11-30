# FITID — apresentação 27/11 e hospedagem posterior

## Para a apresentação (prioridade de estabilidade)

Manter o ambiente fisicamente validado como **plano A**: MySQL + backend no PC, Web Vite e ESP32-S3 com a API apontada ao IP da rede local. Conferir `ipconfig`, `/diagnostico`, ocupação inicial, leitura RFID, GIF, finalização e histórico. A conexão por hotspot pode trocar o IPv4 DHCP; verificar antes de iniciar a ESP32. Não modificar o firmware validado apenas para publicar a Web.

O **Mobile** passa a ter uma demonstração complementar real: com Firebase configurado, abrir "Lotação dos aparelhos", informar o código da academia e consultar o mesmo backend pelo IP do PC. Em celular físico, `localhost:3000` aponta para o próprio celular, e não para o computador. Usar `EXPO_PUBLIC_API_URL=http://IP_DO_PC:3000` com ambos na mesma rede. Verificar firewall e acesso a `/diagnostico` no navegador do celular.

## Hospedagem mantendo MySQL

É possível hospedar React, Node/Express e MySQL sem Firestore. O Firebase Authentication continua sendo um serviço separado de identidade. Exemplo de topologia:

- Web React compilada e servida por HTTPS;
- Node/Express/Socket.IO em hospedagem de execução contínua;
- MySQL gerenciado/restrito a conexões do backend;
- ESP32 com conectividade de rede e autenticação de dispositivo compatível com o servidor;
- Mobile consumindo a API pública com HTTPS.

**Não declarar produção pronta.** Antes de publicar, é necessário corrigir/verificar:

1. Persistência segura e compartilhada da sessão administrativa (não usar o MemoryStore padrão para produção), `SESSION_SECRET` forte, proxy/HTTPS e cookies configurados corretamente.
2. Autorização de dispositivos RFID e dos endpoints públicos de sessão. O firmware em rede local não deve tornar o backend irrestritamente acessível à internet.
3. Autenticação de dados pessoais por validação de ID token Firebase no servidor e vínculo explícito entre Firebase UID e aluno MySQL. RFID isolado não deve ser usado como senha de acesso remoto.
4. CORS com domínios reais, proteção contra abuso, logs sem segredos, backup/restore de MySQL, health checks e monitoramento.
5. Caminhos de GIF e HTTPS: a V4 validada usa HTTP LAN, LittleFS e cache; conexões HTTPS públicas exigem testes específicos de TLS/certificados e do formato de mídia.
6. Endereços externos no `VITE_API_URL` e `EXPO_PUBLIC_API_URL`; o `VITE_...` é incorporado no build e precisa ser definido antes da compilação.

**Não confundir Firebase Hosting com Firestore:** um pode servir arquivos estáticos do React; o outro é banco NoSQL. Nenhum substitui automaticamente o backend Node e o MySQL deste TCC.
