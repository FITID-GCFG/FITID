# FITID Web

Aplicação Web administrativa do FITID, desenvolvida em React + Vite + TypeScript.

## Principais recursos

- Firebase Authentication com e-mail e senha;
- cadastro do usuário no Authentication;
- login, logout e rota administrativa protegida;
- React Router DOM;
- formulários com React Hook Form e Zod;
- CSS global com variáveis e CSS Modules;
- consumo da API Node/Express já existente no projeto;
- página Sobre com objetivo, funcionalidades e integrantes.

## Configuração do Firebase

Copie `.env.example` para `.env.local` e preencha as variáveis com os dados do projeto Firebase usado também pelo Mobile.

Depois execute:

```bash
npm install
npm run dev
```

O pacote `firebase` já está declarado no `package.json`.

## Relação com o exemplo Cinefilia 13

A organização do FITID é equivalente ao exemplo por responsabilidades: `pages/` agrupa telas em `autenticacao`, `administracao`, `aluno`, `dispositivo`, `publico` e `institucional`, `components/` elementos reutilizáveis, `contexts/` o estado de autenticação, `hooks/` funções de Firebase, `schemas/` regras Zod, `services/` consumo de API, `routes/` navegação e `types/` entidades. Os módulos CSS locais convivem com as variáveis e classes compartilhadas em `styles/global.css`.

**Não foi utilizada Firestore:** o FITID mantém MySQL e backend Node porque já possui relações e regras próprias do sistema de academias.

## Testes no Windows

```powershell
npm ci
npm run check
npm run build
npm run dev
```

Abra a Home, faça login, teste a proteção de `/admin`, abra o Dashboard, consulte Treinos, Histórico e Lotação. Não compartilhe `.env.local`.
