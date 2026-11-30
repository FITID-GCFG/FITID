# FITID Mobile — Área do Aluno

Aplicação Mobile simples do FITID, criada para a atividade de PAM II com React Native + Expo + TypeScript.

## Estrutura

A estrutura segue o padrão trabalhado no projeto Eureca:

- `app/`: telas e rotas do Expo Router;
- `app/(auth)/`: telas protegidas;
- `components/`: componentes reutilizáveis;
- `constants/`: cores e fontes;
- `context/`: contexto da autenticação;
- `hooks/`: funções de autenticação;
- `services/`: conexão com Firebase;
- `types/`: interfaces TypeScript.

## Funcionalidades desta versão

- criação de conta no Firebase Authentication;
- login por e-mail e senha;
- proteção das telas privadas;
- persistência da sessão com AsyncStorage;
- logout;
- tela inicial da área do aluno;
- tela de perfil;
- consulta de lotação real por código da academia, via backend Node.js;
- tela Sobre com objetivo, funcionalidades e integrantes.

O Mobile foi mantido propositalmente simples nesta etapa. A tela de lotação consulta o endpoint público GET /aparelhos-publicos/:codigo da mesma API Node.js/MySQL utilizada pela Web. O vínculo seguro entre Firebase UID e cadastro do aluno para treinos privados continua pendente.

## Estilização

- `StyleSheet.create()` em todas as telas/componentes;
- paleta centralizada em `constants/Cores.ts`;
- famílias e tamanhos em `constants/Fontes.ts`;
- fonte Inter carregada pelo pacote `@expo-google-fonts/inter` (o arquivo da fonte é empacotado localmente após a instalação, sem depender de download durante o uso);
- ícones pelo `@expo/vector-icons`, camada do Expo baseada no React Native Vector Icons.

## Firebase

Use o mesmo projeto Firebase da aplicação Web.

1. Copie `.env.example` para `.env.development`.
2. Preencha as variáveis `EXPO_PUBLIC_FIREBASE_*` e `EXPO_PUBLIC_API_URL`. Em um celular físico, configure `EXPO_PUBLIC_API_URL=http://IP_DO_PC:3000` (ambos na mesma rede, firewall liberado).
3. Habilite Authentication > E-mail/senha no Firebase Console.

## Execução

```bash
npm install
npx expo start
```

## Teste com API real

1. Inicie o MySQL e o backend Node com `npm start` na pasta `backend`.
2. Abra `http://IP_DO_PC:3000/diagnostico` em um navegador do celular para confirmar a conexão.
3. Entre no Expo Go, faça login com a conta de demonstração Firebase.
4. Abra **Lotação dos aparelhos**, digite o código da academia e consulte.
5. Confirme a lista e os estados mostrados na Web. Teste também um código inexistente.

**Limite de segurança:** autenticar com Firebase não libera acesso aos dados privados do aluno no MySQL; essa associação ainda requer endpoints autenticados que validem o token Firebase no servidor. A consulta implementada é pública, assim como na Web.
