import { Image, ScrollView, StyleSheet, Text, View } from 'react-native';
import { Cabecalho } from '../../components/Cabecalho';
import { Cores } from '../../constants/Cores';
import { Fontes } from '../../constants/Fontes';

const integrantes = [
  { nome: 'Gustavo Squisatti Silva', foto: require('../../assets/integrantes/gustavo.jpg') },
  { nome: 'Giovanne Vieira Reinaldi', foto: require('../../assets/integrantes/giovanne.jpg') },
  { nome: 'Caleb Costa Jorge', foto: require('../../assets/integrantes/caleb.jpg') },
  { nome: 'Fabricio De Campos Costa', foto: require('../../assets/integrantes/fabricio.jpg') },
];

export default function Sobre() {
  return (
    <View style={styles.pagina}>
      <Cabecalho titulo="Sobre" mostrarVoltar />
      <ScrollView contentContainerStyle={styles.conteudo}>
        <Text style={styles.titulo}>FITID</Text>
        <Text style={styles.subtitulo}>Seu treino começa na pulseira.</Text>

        <View style={styles.card}>
          <Text style={styles.cardTitulo}>Nossa ideia</Text>
          <Text style={styles.texto}>Criamos o FITID como TCC na Etec de Hortolândia. A ideia é simples: aproxime sua pulseira do aparelho, veja o exercício na tela e treine. Ao finalizar, o sistema registra o uso.</Text>
        </View>

        <View style={styles.card}>
          <Text style={styles.cardTitulo}>O que já funciona</Text>
          <Text style={styles.texto}>No site, a academia organiza alunos, aparelhos e treinos, além de consultar o histórico. Pelo app, você pode acessar sua conta e conferir a lotação dos aparelhos.</Text>
        </View>

        <View style={styles.card}>
          <Text style={styles.cardTitulo}>Integrantes</Text>
          {integrantes.map((integrante) => (
            <View key={integrante.nome} style={styles.integranteLinha}>
              <Image source={integrante.foto} style={styles.integranteFoto} resizeMode="cover" />
              <Text style={styles.integrante}>{integrante.nome}</Text>
            </View>
          ))}
        </View>
      </ScrollView>
    </View>
  );
}

const styles = StyleSheet.create({
  pagina: { flex: 1, backgroundColor: Cores.fundo },
  conteudo: { padding: 22, gap: 14 },
  titulo: { color: Cores.texto, fontFamily: Fontes.familia.bold, fontSize: Fontes.tamanho.destaque },
  subtitulo: { color: Cores.textoSecundario, fontFamily: Fontes.familia.regular, marginBottom: 8 },
  card: { backgroundColor: Cores.fundoSecundario, borderRadius: 18, borderWidth: 1, borderColor: Cores.borda, padding: 18 },
  cardTitulo: { color: Cores.texto, fontFamily: Fontes.familia.bold, fontSize: Fontes.tamanho.medio, marginBottom: 8 },
  texto: { color: Cores.textoSecundario, fontFamily: Fontes.familia.regular, lineHeight: 22 },
  integranteLinha: { flexDirection: 'row', alignItems: 'center', gap: 12, marginTop: 10 },
  integranteFoto: { width: 48, height: 60, borderRadius: 12, borderWidth: 1, borderColor: Cores.borda },
  integrante: { flex: 1, color: Cores.texto, fontFamily: Fontes.familia.regular, lineHeight: 25 }
});
