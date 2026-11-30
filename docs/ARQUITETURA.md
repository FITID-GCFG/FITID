# Arquitetura atual do FITID

## Visão geral

O FITID é um sistema de academia inteligente que combina aplicação Web, aplicação Mobile, backend, banco de dados e hardware RFID.

```text
Aluno com RFID
      |
      v
ESP32-S3 + RC522 + display
      |
      v
API Node.js / Express / Socket.IO
      |
      v
MySQL
      ^
      |
Web React ---------------- Mobile Expo
      \_______ Firebase Authentication ______/
```

## Componentes atuais

### Web
React + Vite + TypeScript. Inclui painel administrativo, cadastros, treinos, histórico, estatísticas, lotação pública, simulador RFID, tela do aparelho e autenticação Firebase.

### Mobile
React Native + Expo + TypeScript. A versão atual implementa autenticação Firebase, criação de conta, rotas protegidas, perfil, tela inicial, Sobre, logout e consulta pública de lotação pela API Node/MySQL. A integração com dados de treino/histórico ainda é futura.

### Backend
Node.js + Express + Socket.IO. Mantém a lógica central do projeto, sessões administrativas, regras de academia, uso dos aparelhos, histórico e comunicação em tempo real. O aparelho físico usa o fluxo `GET /dispositivo/:codigo/:aparelhoId/:rfid` -> `sessao_token` -> heartbeat -> finalização da sessão.

### Banco atual
MySQL. O modelo atual continua sendo a fonte de dados oficial do FITID.

### Autenticação
Firebase Authentication por e-mail e senha, compartilhado entre Web e Mobile.

## Decisão sobre Firestore

O FITID mantém MySQL e Firebase Authentication. O enunciado admite backend distinto do Firebase; não há migração prevista nesta entrega.


## Fluxo físico validado

```text
RFID real
   |
   v
ESP32-S3 + RC522
   | Wi-Fi / HTTP
   v
GET /dispositivo/:codigo/:aparelhoId/:rfid
   |
   v
MySQL valida aluno + aparelho + exercício compatível
   |
   +--> cria sessoes_uso e ocupa aparelho
   |
   v
Hosyond mostra aluno/exercício/séries/descanso
   |
   +--> heartbeat durante uso
   |
   v
POST /sessoes/:token/finalizar
   |
   +--> histórico
   +--> aparelho livre
```


## Mídia/GIF do exercício — V4 validada historicamente

A URL do GIF continua pertencendo ao cadastro do exercício no MySQL. Para o protótipo, a ESP32 não acessa diretamente HTTPS de terceiros.

```text
Exercício.gif (URL)
        |
        v
backend/gif-cache.js
  valida origem/tamanho/assinatura
  cacheia em backend/cache/gifs
        | HTTP pela LAN já validada
        v
ESP32-S3 -> LittleFS -> AnimatedGIF -> TFT_eSPI -> Hosyond
```

O endpoint `GET /midia/exercicios/:id/gif` valida formato GIF, tamanho e destino externo, bloqueia endereços privados e segue redirecionamentos de forma controlada. Se o GIF não estiver disponível, a V4 mantém como fallback a interface textual da V3.

## Regras de integridade consolidadas após auditoria

- RFID é único por academia.
- Grupo ativo possui nome único por academia.
- Aparelho ativo possui nome único por academia.
- Exercício ativo possui nome único por academia.
- O mesmo aluno não pode ter dois planos ativos com o mesmo nome.
- O mesmo exercício não pode aparecer duas vezes no mesmo plano.
- Apenas alunos com `status = ativo` podem receber novos planos ou iniciar sessão física.
- `ocupado` é estado exclusivo da sessão RFID; não é edição manual.
- Exercício pertencente a treino ativo deve ser removido do treino antes de sair da biblioteca ativa.
- Exclusão permanente de aluno é reservada a cadastro inativo sem treinos, sessões ou histórico.

As restrições críticas são validadas no backend e, quando possível, também reforçadas por índices/foreign keys no MySQL.
