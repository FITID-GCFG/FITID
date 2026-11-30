# FITID — guia de defesa técnica para a equipe

## 1. Por que manter MySQL em vez de Firestore?

O professor apresentou Firestore no Cinefilia como exemplo de banco NoSQL. O FITID já possui banco relacional com academias, alunos, aparelhos, exercícios, planos e histórico. São entidades com vínculos e restrições de integridade, como RFID único por academia e cada exercício apenas uma vez no mesmo plano. Não há exigência de migrar os dados para Firestore para cumprir a arquitetura Web/Mobile nem para hospedar a solução.

## 2. O que o Mobile compartilha com a Web?

A tela de **Lotação** chama `GET /aparelhos-publicos/:codigo` pelo arquivo `mobile/services/api.ts`. A Web chama o mesmo endpoint em `web/src/pages/Publico/Publico.tsx`. A implementação é real, pois quem consulta os dados é o backend Express e a fonte é o MySQL, não uma lista de exemplo no celular.

## 3. Firebase Authentication é a mesma coisa que backend?

Não. O Firebase verifica a identidade via e-mail e senha. O backend Node/Express cuida das regras e dos dados do MySQL. No Mobile, a consulta de lotação usa um endpoint público que não permite acessar informações privadas de outros alunos. Antes de mostrar histórico privado é necessário vincular Firebase UID ao aluno e validar o token no servidor.

## 4. Por que `useAutenticacao`, contexto e rota protegida?

O hook (`web/src/hooks/useAutenticacao.ts`; Mobile `mobile/hooks/useAutenticacao.ts`) reúne os comandos do Firebase. O contexto distribui o usuário autenticado e o estado de carregamento entre telas. A rota protegida verifica esse estado antes de renderizar a área restrita, evitando repetir lógica em cada página. Na Web, a sessão administrativa do Node também é necessária.

## 5. Por que CSS global + CSS Modules?

O arquivo `web/src/styles/global.css` contém tokens da identidade visual e componentes compartilhados (`.card`, `.btn`, grids). Os `.module.css` restringem estilos específicos a páginas e componentes, evitando colisões e reduzindo alterações globais inesperadas. Os novos módulos dos cadastros e Histórico acrescentam limites de largura e rolagem em tabelas no celular, sem trocar a identidade usada na feira.

## 6. Por que React Hook Form e Zod?

O React Hook Form gerencia o estado dos formulários e o Zod verifica formatos e regras simples antes do envio. A validação no backend continua obrigatória porque clientes podem enviar requisições diretamente à API. Exemplos: o cadastro de alunos e a inclusão de exercícios nos treinos.

## 7. Como funciona o protótipo?

A pulseira RFID fornece um identificador ao RC522; a ESP32-S3 solicita à API o exercício compatível com o plano do aluno e o aparelho em uso. O backend consulta MySQL e envia os dados. A V4 mostra séries/repetições/descanso e um GIF que foi cacheado no backend e armazenado no LittleFS; o heartbeat mantém a sessão e a finalização grava o histórico e libera o aparelho. O RFID **não conta repetições automaticamente**.

## 8. O que ainda não está pronto?

- Touch FT6336U (depende de conversor lógico I2C, não conectar diretamente ao ESP32).
- Vinculação de Firebase UID a aluno MySQL para histórico privado no Mobile.
- Hospedagem pública com autenticação de dispositivos, cookies e sessões de produção devidamente tratados.
- Fotos dos integrantes na página Sobre (se forem exigidas pelo professor) e capturas reais do Mobile.

## 9. Perguntas para distribuir entre os quatro integrantes

1. Qual é a responsabilidade de MySQL, Express, Firebase e ESP32 no sistema?
2. O que faz `GET /aparelhos-publicos/:codigo` e por que ele não exige sessão?
3. Onde os arquivos de configuração privados ficam e por que não vão ao GitHub?
4. Por que a validação com Zod não substitui as regras do backend?
5. Como o sistema impede sessões duplicadas em um mesmo aparelho?
6. O que o Mobile realmente consulta hoje e o que ainda depende de controle de acesso?
7. Qual é o papel dos CSS Modules e do contexto de autenticação?
8. Como demonstramos o ciclo livre -> ocupado -> histórico -> livre?

Cada integrante deve conseguir responder usando as próprias palavras e apontando os arquivos que comprovam a explicação.
