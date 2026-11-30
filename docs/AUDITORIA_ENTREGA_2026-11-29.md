# FITID — revisão final PW3/PAM2 (29/11/2026)

## Base e método

Base: `FITID_CONSOLIDADO_2026-10-28.rar`, pasta usada pela equipe na apresentação de 27/11. A extração final terminou sem erros; os arquivos-fonte não gerados conferiram com os CRCs registrados no RAR. A auditoria de 26/11 foi preservada como registro histórico. Foram consultados o enunciado final, a devolutiva de 66%, Cinefilia 13, Eureca 07 e o rascunho do DOCX. O objetivo é atender aos critérios sem substituir a arquitetura nem rebaixar funcionalidades.

## Matriz de evidências e pendências

| Critério | Evidência no código distribuído | Estado |
|---|---|---|
| Web: pastas e subpastas Cinefilia | `web/src/pages/{autenticacao,administracao,aluno,dispositivo,publico,institucional}`; `components`, `contexts`, `hooks`, `firebase`, `routes`, `schemas`, `services`, `types` | Revisado; nomes equivalentes em inglês, decisão final do professor |
| Web: CSS global e CSS Modules | `styles/global.css`; módulos em componentes e páginas; `AparelhoTela.module.css` acrescentado; tema de login compartilhado | Presente, inspeção visual pendente |
| Web: cores/fontes/tamanhos | `:root` em `global.css`; módulos ainda têm valores específicos de layout | Presente; não se afirma que todos os números/cores são tokens |
| Web: react-router-dom | `main.tsx`, `routes/AppRoutes.tsx`, links, proteção de `/admin` e `useNavigate` | Presente; teste em execução pendente |
| Web: RHF/Zod | `schemas/index.ts`; todos os formulários HTML identificados em páginas usam `useForm` e resolver Zod | Presente por inspeção; teste dos erros pendente |
| Web: Sobre | `pages/institucional/Sobre` contém resumo e quatro nomes | **Fotos não fornecidas; ainda parcial** |
| Web: TypeScript | `types/index.ts`, props e tipos de formulários | Compilação sem erros; estilo de tipagem não necessariamente idêntico ao exemplo |
| Web: documentação API | `services/api.ts`, comentários das páginas, `docs/INTEGRACAO_HARDWARE_API.md` | Presente |
| Web: credenciais | `.env.example`, `.gitignore`; local omitido | Revisado na cópia pública; histórico remoto não auditado |
| Web: Firebase conexão/contexto/hook | `firebase/Firebase.ts`, `contexts/AuthContext.tsx`, `hooks/useAutenticacao.ts` | Presente; testes reais de login/cadastro/logout e persistência pendentes |
| Web: operações e exceções | Cadastro Firebase e MySQL, login duplo, tratamento de erro e logout | Implementado; arquitetura não valida ID token Firebase no backend e requer endurecimento para produção |
| Mobile: padrão Eureca | `app`, `components`, `context`, `hooks`, `services`, `constants`, `types` na raiz de `mobile/` em vez de `src/` | Responsabilidades equivalentes; mantido para evitar regressão Expo |
| Mobile: StyleSheet, constantes e fontes | `StyleSheet.create`, `Cores.ts`, `Fontes.ts`, Inter incluída no bundle | Presente |
| Mobile: ícones | `@expo/vector-icons` MaterialCommunityIcons, baseado em react-native-vector-icons | Presente, não é a dependência direta do exemplo |
| Mobile: Expo Router | `app/_layout.tsx`, `app/(auth)/_layout.tsx`, rotas e redirecionamento | Presente; testar no Expo Go |
| Mobile: Sobre | Objetivo, funcionalidades e quatro nomes | **Fotos não fornecidas; ainda parcial** |
| Mobile: TypeScript | `types/AparelhoPublico.ts`, props `Cabecalho`/atalho | Compilação sem erros |
| Mobile: API e variáveis | `services/api.ts`, `.env.example`, documentação | Presente; oito testes de serviço passaram, rede real pendente |
| Mobile: autenticação e exceções | `services/Firebase.ts`, `context/AutenticacaoContexto.tsx`, `hooks/useAutenticacao.ts`, telas login/cadastro/logout | Presente; persistência, operações e exceções dependem de teste real |
| Mesmo backend Web/Mobile | `GET /aparelhos-publicos/:codigo` em `backend/server.js` e `mobile/services/api.ts` | Integração pública implementada; confirmar dados reais |
| GitHub | README e pacote limpo, sem credenciais locais | Publicação não confirmada: conector não retornou README remoto legível |
| DOCX e envio | Rascunho de 26/11 com nomes, link, descrição e imagens Web | Faltam imagens Mobile, confirmação GitHub e revisão final; prazo 30/11 |

## Alterações de 29/11

- Agrupamento de páginas Web por responsabilidade e atualização dos imports, sem alterar URLs ou regras do backend.
- CSS local na tela de aparelho; navegação via React Router para área do aluno; remoção dos dados de senha/RFID do estado de erro do modal onde aplicável.
- Mensagem específica para API Mobile não configurada e limite de 12 segundos na consulta de lotação; cancelamento no desmontar da tela.
- Oito testes automatizados da função `consultarLotacao` com respostas controladas (`npm run test:api` no Mobile).
- Documentação e scripts: caminho do checkpoint V4 corrigido e sua presença obrigatória na verificação, Expo Tunnel e importação local de ambiente sem importar SQL ou alterar a pasta antiga.
- Cópia de distribuição exclui `.env` reais, `config.h`, dependências, builds e caches. Configuração Wi-Fi do diagnóstico e UIDs físicos em material histórico/V2/SQL foram substituídos por exemplos; hashes de senha do SQL foram recriados para senha exclusivamente fictícia de demonstração. O RAR original permanece intacto. A V4 e o backend não foram alterados funcionalmente.

## Verificações executadas

| Teste | Resultado |
|---|---|
| Web TypeScript (`tsc -b --force`) antes e após mudanças | OK |
| Mobile TypeScript (`tsc --noEmit`) antes e após mudanças | OK |
| Backend (`npm run check` e sintaxe de config/database) | OK |
| Mobile (`npm run test:api`) | 8/8 OK |
| SHA-256 V4 ativa vs. checkpoint e original | idênticos: `4dd7906696c4e8d5e55b278e47b72ee9d914496be126e39e684a6176af5bcb65` |
| `node scripts/validar-release.mjs` | OK na cópia limpa |
| Vite build Linux | Não executado até o fim: dependências nativas Rollup/esbuild do RAR são de Windows; validar no PC |
| Firebase/MySQL/Expo Go | Não executados neste ambiente, exigem configuração local e dispositivos |
| GitHub | Conector não permitiu leitura do README; não foi publicado nem alterado remotamente |

## Limites e próximos passos

Não há cálculo garantido de menção ou nota. As marcações anteriores de uso de IA exigem entendimento e participação da equipe. Não expor o backend local diretamente à internet; a autorização privada Mobile por UID Firebase não está implementada, e a área Web do aluno ainda usa RFID para identificação de demonstração. Sem migração para Firestore, sem módulos de dieta e sem alteração da V4. Testar no PC antes da publicação; obter fotos autorizadas dos quatro integrantes e imagens reais de login, home, lotação e Sobre Mobile. O DOCX é o único arquivo para o Teams, após GitHub atualizado e acessível.
