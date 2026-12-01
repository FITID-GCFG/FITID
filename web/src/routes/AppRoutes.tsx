import type { ReactNode } from 'react';
import { Navigate, Route, Routes } from 'react-router-dom';
import { AdminLayout } from '../layouts/AdminLayout/AdminLayout';
import { useAuth } from '../contexts/AuthContext';
import { Login } from '../pages/autenticacao/Login/Login';
import { CadastroAcademia } from '../pages/autenticacao/CadastroAcademia/CadastroAcademia';
import { Dashboard } from '../pages/administracao/Dashboard/Dashboard';
import { Alunos } from '../pages/administracao/Alunos/Alunos';
import { Grupos } from '../pages/administracao/Grupos/Grupos';
import { Aparelhos } from '../pages/administracao/Aparelhos/Aparelhos';
import { Exercicios } from '../pages/administracao/Exercicios/Exercicios';
import { Treinos } from '../pages/administracao/Treinos/Treinos';
import { Historico } from '../pages/administracao/Historico/Historico';
import { Publico } from '../pages/publico/Publico/Publico';
import { AlunoLogin } from '../pages/autenticacao/AlunoLogin/AlunoLogin';
import { AlunoPerfil } from '../pages/aluno/AlunoPerfil/AlunoPerfil';
import { Sobre } from '../pages/institucional/Sobre/Sobre';
import { Home } from '../pages/publico/Home/Home';
import { Simulador } from '../pages/administracao/Simulador/Simulador';
import { AparelhoTela } from '../pages/dispositivo/AparelhoTela/AparelhoTela';
import { Estatisticas } from '../pages/administracao/Estatisticas/Estatisticas';

interface ProtectedRouteProps {
  children: ReactNode;
}

function ProtectedRoute({ children }: ProtectedRouteProps) {
  const { usuario, loading } = useAuth();

  if (loading) return <div className="container card carregando-autenticacao">Carregando autenticação...</div>;
  if (!usuario) return <Navigate to="/login" replace />;
  return <>{children}</>;
}

export function AppRoutes() {
  return (
    <Routes>
      <Route path="/" element={<Home />} />
      <Route path="/login" element={<Login />} />
      <Route path="/cadastro-academia" element={<CadastroAcademia />} />
      <Route path="/publico" element={<Publico />} />
      <Route path="/aluno-login" element={<AlunoLogin />} />
      <Route path="/aluno" element={<AlunoPerfil />} />
      <Route path="/aparelho/:token" element={<AparelhoTela />} />
      <Route
        path="/admin"
        element={
          <ProtectedRoute>
            <AdminLayout />
          </ProtectedRoute>
        }
      >
        <Route index element={<Dashboard />} />
        <Route path="alunos" element={<Alunos />} />
        <Route path="grupos" element={<Grupos />} />
        <Route path="aparelhos" element={<Aparelhos />} />
        <Route path="exercicios" element={<Exercicios />} />
        <Route path="treinos" element={<Treinos />} />
        <Route path="historico" element={<Historico />} />
        <Route path="simulador" element={<Simulador />} />
        <Route path="estatisticas" element={<Estatisticas />} />
        <Route path="sobre" element={<Sobre />} />
      </Route>
      <Route path="*" element={<Navigate to="/login" replace />} />
    </Routes>
  );
}
