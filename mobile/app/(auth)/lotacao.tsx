import MaterialCommunityIcons from '@expo/vector-icons/MaterialCommunityIcons';
import { useCallback, useEffect, useRef, useState } from 'react';
import { ActivityIndicator, FlatList, Pressable, StyleSheet, Text, TextInput, View } from 'react-native';
import { Cabecalho } from '../../components/Cabecalho';
import { Cores } from '../../constants/Cores';
import { Fontes } from '../../constants/Fontes';
import { consultarLotacao } from '../../services/api';
import type { AparelhoPublico, StatusAparelho } from '../../types/AparelhoPublico';

const nomes: Record<StatusAparelho, string> = {
  livre: 'Livre', ocupado: 'Ocupado', manutencao: 'Manutenção', offline: 'Offline'
};
const coresStatus: Record<StatusAparelho, string> = {
  livre: Cores.destaque, ocupado: '#F0B042', manutencao: Cores.perigo, offline: Cores.textoSecundario
};

/** Consulta de ocupação pública. Não requer sessão administrativa nem expõe RFID. */
export default function Lotacao() {
  const [codigo, setCodigo] = useState('');
  const [aparelhos, setAparelhos] = useState<AparelhoPublico[]>([]);
  const [erro, setErro] = useState('');
  const [consultado, setConsultado] = useState(false);
  const [carregando, setCarregando] = useState(false);
  const [atualizadoEm, setAtualizadoEm] = useState<Date | null>(null);
  const controlador = useRef<AbortController | null>(null);

  useEffect(() => () => {
    controlador.current?.abort();
    controlador.current = null;
  }, []);

  const consultar = useCallback(async () => {
    controlador.current?.abort();
    const novaConsulta = new AbortController();
    controlador.current = novaConsulta;
    setErro('');
    setCarregando(true);
    let expirou = false;
    const timeout = setTimeout(() => {
      expirou = true;
      novaConsulta.abort();
    }, 12000);
    try {
      const resultado = await consultarLotacao(codigo, novaConsulta.signal);
      if (!novaConsulta.signal.aborted) {
        setAparelhos(resultado);
        setConsultado(true);
        setAtualizadoEm(new Date());
      }
    } catch (falha) {
      if (!novaConsulta.signal.aborted || (expirou && controlador.current === novaConsulta)) {
        setAparelhos([]);
        setConsultado(false);
        setErro(expirou ? 'O servidor demorou a responder. Confira a conexão e tente novamente.' : falha instanceof Error ? falha.message : 'Falha na consulta.');
      }
    } finally {
      clearTimeout(timeout);
      if (controlador.current === novaConsulta && (!novaConsulta.signal.aborted || expirou)) setCarregando(false);
    }
  }, [codigo]);

  const livres = aparelhos.filter((a) => a.status === 'livre').length;
  const ocupados = aparelhos.filter((a) => a.status === 'ocupado').length;

  return (
    <View style={styles.pagina}>
      <Cabecalho titulo="Lotação da academia" mostrarVoltar />
      <FlatList
        contentContainerStyle={styles.conteudo}
        data={aparelhos}
        keyExtractor={(item) => String(item.id)}
        keyboardShouldPersistTaps="handled"
        ListHeaderComponent={
          <View style={styles.cabecalho}>
            <Text style={styles.titulo}>Quais aparelhos estão livres?</Text>
            <Text style={styles.texto}>Informe o código da academia e veja a situação dos aparelhos. A disponibilidade pode mudar enquanto você consulta.</Text>
            <Text style={styles.rotulo}>Código da academia</Text>
            <TextInput
              value={codigo}
              onChangeText={setCodigo}
              autoCapitalize="none"
              autoCorrect={false}
              placeholder="Ex.: fitcenter"
              placeholderTextColor={Cores.textoSecundario}
              style={styles.input}
              accessibilityLabel="Código da academia"
            />
            <Pressable style={styles.botao} onPress={consultar} disabled={carregando} accessibilityRole="button">
              {carregando ? <ActivityIndicator color={Cores.branco} /> : <MaterialCommunityIcons name="refresh" size={20} color={Cores.branco} />}
              <Text style={styles.botaoTexto}>{carregando ? 'Consultando...' : consultado ? 'Atualizar consulta' : 'Consultar lotação'}</Text>
            </Pressable>
            {!!erro && <Text style={styles.erro} accessibilityRole="alert">{erro}</Text>}
            {consultado && (
              <View style={styles.resumo}>
                <Text style={styles.resumoTexto}>Total: {aparelhos.length}  •  Livres: {livres}  •  Ocupados: {ocupados}</Text>
                <Text style={styles.textoPequeno}>Última consulta às {atualizadoEm?.toLocaleTimeString('pt-BR', { hour: '2-digit', minute: '2-digit' })}.</Text>
              </View>
            )}
          </View>
        }
        renderItem={({ item }) => (
          <View style={styles.aparelho}>
            <View style={styles.aparelhoTexto}>
              <Text style={styles.aparelhoNome}>{item.nome}</Text>
              <Text style={styles.textoPequeno}>{item.grupo_nome}</Text>
            </View>
            <Text style={[styles.status, { color: coresStatus[item.status] }]}>{nomes[item.status]}</Text>
          </View>
        )}
        ListEmptyComponent={consultado ? <Text style={styles.texto}>Ainda não há aparelhos ativos nesta academia.</Text> : undefined}
      />
    </View>
  );
}

const styles = StyleSheet.create({
  pagina: { flex: 1, backgroundColor: Cores.fundo },
  conteudo: { padding: 20, gap: 12, paddingBottom: 36 },
  cabecalho: { gap: 12, marginBottom: 8 },
  titulo: { color: Cores.texto, fontFamily: Fontes.familia.bold, fontSize: Fontes.tamanho.titulo },
  texto: { color: Cores.textoSecundario, fontFamily: Fontes.familia.regular, lineHeight: 21 },
  textoPequeno: { color: Cores.textoSecundario, fontFamily: Fontes.familia.regular, fontSize: Fontes.tamanho.pequeno },
  rotulo: { color: Cores.texto, fontFamily: Fontes.familia.semiBold },
  input: { color: Cores.texto, backgroundColor: Cores.fundoSecundario, borderColor: Cores.borda, borderWidth: 1, borderRadius: 12, padding: 13, fontFamily: Fontes.familia.regular },
  botao: { backgroundColor: Cores.primaria, borderRadius: 12, padding: 13, flexDirection: 'row', alignItems: 'center', justifyContent: 'center', gap: 10 },
  botaoTexto: { color: Cores.branco, fontFamily: Fontes.familia.semiBold },
  erro: { color: Cores.perigo, fontFamily: Fontes.familia.regular, lineHeight: 20 },
  resumo: { padding: 14, backgroundColor: Cores.fundoSecundario, borderRadius: 12, gap: 4, borderColor: Cores.borda, borderWidth: 1 },
  resumoTexto: { color: Cores.texto, fontFamily: Fontes.familia.semiBold },
  aparelho: { padding: 16, backgroundColor: Cores.fundoSecundario, borderColor: Cores.borda, borderWidth: 1, borderRadius: 14, flexDirection: 'row', alignItems: 'center', gap: 12 },
  aparelhoTexto: { flex: 1, gap: 4 },
  aparelhoNome: { color: Cores.texto, fontFamily: Fontes.familia.bold },
  status: { fontFamily: Fontes.familia.semiBold, fontSize: Fontes.tamanho.pequeno }
});
