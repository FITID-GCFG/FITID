# FITID — Auditoria funcional e consolidação — 28/10/2026

## Escopo

Revisão realizada após a validação física completa do firmware V3 e a auditoria manual do painel Web.

## Validado manualmente

### Autenticação Web
- Firebase Authentication configurado;
- login administrativo funcionando;
- sessão do backend funcionando;
- logout funcionando;
- `/admin` bloqueado sem autenticação;
- refresh mantém sessão válida;
- erros vermelhos observados em `content.js`/`200.js` eram de extensões do navegador e desapareceram em janela anônima;
- permanecem apenas avisos de compatibilidade futura do React Router, sem impacto funcional atual.

### CRUDs e regras funcionais
- Alunos: cadastro, edição, inativação, reativação e validações obrigatórias passaram; RFID duplicado já era bloqueado.
- Grupos: cadastro, edição, duplicidade e remoção sem vínculo passaram; grupo com aparelho/exercício vinculado é protegido.
- Aparelhos: cadastro, edição, status e remoção lógica passaram; `ocupado` não pode ser selecionado manualmente.
- Exercícios: cadastro, edição e remoção sem vínculo passaram.
- Treinos: criação do plano, inclusão/edição/ordenação de itens e remoção passaram.
- Histórico: registros, duração, cancelamento/conclusão, persistência e ordem passaram.
- Simulador RFID: sessão, ocupação, bloqueio de sessão duplicada, cancelamento e incompatibilidade de grupo passaram.
- Dashboard, Estatísticas, Lotação pública e Área do aluno passaram.

## Pontos encontrados e corrigidos nesta consolidação

1. **Duplicidade de aparelho ativo dentro da mesma academia**
   - validação explícita no backend;
   - índice único por `(academia_id, nome_ativo)` no banco.

2. **Duplicidade de exercício ativo dentro da mesma academia**
   - validação explícita no backend;
   - índice único por `(academia_id, nome_ativo)` no banco.

3. **Mesmo exercício repetido no mesmo treino**
   - validação no POST/PUT do backend;
   - índice único `(plano_id, exercicio_id)`.

4. **Treinos ativos duplicados com mesmo nome para o mesmo aluno**
   - validação no backend;
   - índice único por academia + aluno + nome ativo.

5. **Remoção de exercício ainda usado por treino ativo**
   - passa a retornar conflito 409;
   - é necessário remover o item do treino antes de retirar o exercício da biblioteca ativa.

6. **Exclusão de aluno**
   - inativação continua sendo a operação normal;
   - nova exclusão permanente é permitida somente para aluno já inativo e sem treino, sessão ou histórico.

7. **Mensagens da Web**
   - detalhes técnicos/JSON deixam de aparecer por padrão nos modais;
   - mensagens passam a ser amigáveis ao usuário.

8. **Lotação pública com academia inexistente**
   - backend passa a responder 404 com mensagem clara;
   - a Web já possui tratamento para exibir o erro.

9. **Credenciais e arquivos locais**
   - `.env.example` e `config.example.h` usam somente placeholders;
   - `node_modules`, `.env`, `.env.local`, `config.h` e cache de GIF não devem ir ao ZIP/GitHub.

10. **Aluno inativo e novos treinos**
   - o formulário oferece somente alunos com `status = ativo`;
   - o backend também recusa criação de plano para aluno inativo.

11. **Validação numérica dos itens do treino**
   - séries/repetições/ordem precisam ser inteiros positivos;
   - descanso precisa ser inteiro entre 0 e 600 segundos também no backend.

12. **Origem do GIF**
   - cadastro aceita somente URL `http/https`, `/media/...` local ou campo vazio;
   - a Web ganhou ação `Testar GIF`;
   - o backend controla redirecionamentos, bloqueia destinos privados, limita bytes e valida `GIF87a/GIF89a`.

13. **Mídia seed incorreta**
   - `Remada baixa` estava apontando para `remada-alta-com-barra.gif`;
   - a referência incorreta foi retirada até existir uma animação específica do movimento correto.

## Migração do banco existente

Executar:

`database/migrations/2026-10-28_consolidacao_auditoria.sql`

A migração **não apaga duplicidades automaticamente**. Se encontrar dados duplicados, emite aviso e adia a criação do índice correspondente. Isso evita perda acidental de vínculos/histórico.

Antes/depois, pode-se executar:

`database/auditoria_estado_atual_2026-10-28.sql`

Esse script é somente leitura e localiza sessões pendentes, ocupações inconsistentes, duplicidades e resíduos de cadastros de auditoria.

Para os registros temporários criados especificamente durante a auditoria manual, existe também:

`database/limpeza_residuos_auditoria_2026-10-28.sql`

A limpeza é conservadora e não remove registros com histórico/sessão.

## Novo trabalho de GIF

A V3 fisicamente validada foi preservada em:

`firmware/checkpoints/fitid_firmware_v3_api_validado/`

A função de GIF foi implementada separadamente como candidata V4 em:

`firmware/fitid_firmware_v4_gif/`

O caminho escolhido é:

`URL cadastrada -> backend/cache -> HTTP LAN -> LittleFS da ESP32 -> AnimatedGIF -> Hosyond`

A V4 ainda exige compilação no Arduino IDE e validação física antes de substituir a V3 como baseline.
