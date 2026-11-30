# FITID — auditoria preparatória para PW3/PAM2 — 26/11/2026

## Fontes

- ZIP canônico fornecido pela equipe: `FITID_FINAL_FEIRA_2026-10-29(1).zip`.
- Devolutiva da Versão 2 do professor Ralfe: 66%, menção R, com vários critérios parciais e anotações de uso excessivo de IA.
- Cinefilia 13 (Firebase/Firestore/Avaliações): **referência didática de organização**, não fonte para substituir a arquitetura do FITID.
- Enunciado da Versão Final: Web React/Vite e Mobile React Native/Expo consumindo o mesmo backend, README/GitHub e **um DOCX** com integrantes, URL do repositório, descrição e screenshots de execução. Prazo 30/11/2026 pelo Teams.

## Escopo desta consolidação

1. **Preservado**: backend Node/Express, banco MySQL, Firebase Authentication, fluxo RFID, firmware V4 e checkpoint V4.
2. **Web**: mantidos React Router, React Hook Form/Zod, serviços, tipos, contexto/hook de autenticação e tema visual. Adicionados módulos CSS locais a páginas de gestão que ainda dependiam exclusivamente das classes globais; pequenas correções conceituais na página Sobre.
3. **Mobile**: mantidos Expo Router, Firebase Auth com persistência, `StyleSheet` e fonte Inter. Implementada tela de **Lotação**, com tratamento de erro de rede/servidor, utilizando `GET /aparelhos-publicos/:codigo` do **mesmo backend Node/MySQL** que a Web. Configuração por `EXPO_PUBLIC_API_URL`.
4. **Documentação**: atualizadas instruções de execução, README e limitações/etapas para entrega e hospedagem.

## Devolutiva anterior — estado após revisão estática

| Exigência | Constatação atual | Pendente / observação |
|---|---|---|
| Web: estrutura por funções | `src/pages`, `components`, `contexts`, `hooks`, `schemas`, `services`, `types`, `routes` | Professor usa nomes em português; estrutura equivalente, não cópia literal. |
| Web: CSS global e módulos | Tema e tokens em `styles/global.css`; módulos próprios nas telas principais e de gestão | Revisão visual real no navegador ainda necessária. |
| Web: Router | `AppRoutes.tsx`, proteção `/admin` | Testar login/refresh/logout novamente no ambiente configurado. |
| Web: RHF + Zod | Formulários principais usam `useForm` e `zodResolver` | Simulador/estatísticas usam seletores sem formulário; não transformados artificialmente. |
| Web: autenticação e exceções | Firebase Auth + `AuthContext`/`useAutenticacao` + sessão Node; erros tratados | Não foi introduzido Firestore. Produção exigiria autenticação/token robustecidos. |
| Web: Sobre, equipe e tipos | Nome completo dos quatro integrantes, lista de tecnologias, interfaces/types | **Fotos individuais ainda não fornecidas**; não inventar fotos. |
| Mobile: Expo Router | `app/`, `(auth)`, rotas protegidas; nova `/lotacao` | Testar Expo Go no aparelho real. |
| Mobile: StyleSheet, constants e fontes | Estilos por `StyleSheet`; `Cores.ts` e `Fontes.ts`; Inter empacotada pelo Expo | Revisão visual real no celular. |
| Mobile: ícones | `@expo/vector-icons` / MaterialCommunityIcons | Baseado em RN Vector Icons; confirmar se o professor exige a dependência direta. |
| Mobile: autenticação | Firebase Auth, contexto, hook, AsyncStorage; login/cadastro/logout | Validar persistência/logout e erros reais no Firebase. |
| Mobile: mesmo backend | **Implementado** consumo do endpoint público `/aparelhos-publicos/:codigo` | Dados pessoais de aluno, treino e histórico **não** estão associados ao Firebase UID; exigem projeto de autorização para futura etapa. |
| Sobre Mobile + tipos | Nomes da equipe, descrição e tipos `UsuarioMobile`/`AparelhoPublico` | **Faltam fotos**. |
| README, código e DOCX | README atualizado; ZIP consolidado preparado | Confirmar publicação efetiva no GitHub e produzir capturas Mobile reais para DOCX. |

## Limites de validação

- **Fatos historicamente confirmados pela equipe:** V4 física, rede iPhone + PC + ESP32, GIF, ocupação, finalização e histórico na feira; Web local compilada após patch de CSS em outubro.
- **Checagens nesta consolidação:** compactação, presença de arquivos, integridade/hash V4, sintaxe JavaScript do backend, leitura de caminhos/imports, inspeção de alterações e varredura de segredos. A ausência de acesso a credenciais/MySQL, SDK Expo e dispositivos impede declarar testes funcionais de login, build e integração física da nova versão como concluídos.
- **Antes da entrega:** `npm ci`, `npm run check` e `npm run build` na Web; `npm ci`, `npm run check` e `npx expo start --tunnel --clear` no Mobile; `npm run check` no backend. Fotos/capturas devem vir da aplicação realmente executada.

## Decisões técnicas justificadas

- Firestore foi usado pelo Cinefilia, mas **não é necessário** para o FITID. Mantivemos MySQL para preservar integridade relacional (academia -> aluno -> treino -> exercício -> sessão -> histórico) e a API já validada.
- O Mobile usa somente **consulta pública** da API. Não é correto chamar um cadastro Firebase de "aluno FITID autenticado" sem associar a conta ao registro no MySQL e verificar autorização no backend.
- Nenhum endpoint de alteração/cadastro administrativo foi liberado para o Mobile. O firmware V4 não sofreu mudanças.
- O pacote público não deve incluir `.env`, configuração Wi-Fi local, tokens Firebase, senhas nem `node_modules`.

## Dados ainda necessários da equipe

1. Screenshots reais das telas **Mobile** em execução após configuração das variáveis locais e teste no Expo Go.
2. Fotos dos integrantes para satisfazer literalmente o critério "foto e nome completo" na página Sobre, caso a professora exija esse aspecto.
3. Confirmação do endereço/visibilidade do repositório remoto e atualização efetiva dos arquivos (não concluída automaticamente nesta consolidação).
