> Cópia de distribuição: identificadores RFID físicos foram substituídos por valores fictícios.

# Decisões técnicas registradas

- Firebase Authentication foi incorporado e passa a ser parte permanente do projeto.
- MySQL continua sendo o banco oficial no baseline atual.
- Firestore é uma opção futura, não uma funcionalidade já implementada.
- O backend Node.js continua necessário para regras de negócio e será preservado mesmo se o banco mudar.
- A Web principal é React/Vite/TypeScript; os arquivos HTML/JS em `backend/public` são legado funcional e serão removidos apenas quando todas as rotas antigas forem definitivamente substituídas.
- O Mobile atual é uma base autenticada; ainda não representa toda a área do aluno planejada.
- O repositório `FITID` passa a ser o repositório principal do TCC, reunindo software, banco, documentação e firmware.

- A estação física não executa o treino inteiro localmente como regra final: ela consulta o exercício compatível com o grupo do aparelho atual.
- O backend é a fonte de verdade para identificação RFID, exercício, séries, repetições, descanso, ocupação e histórico.
- `POST /historico` é legado; o firmware finaliza por `/sessoes/:token/finalizar`.
- O tempo de descanso passa a ser configurável por item de treino, com padrão de 45 segundos.
- A tag `AA:00:00:02` é a credencial física oficial do Bruce no seed de demonstração.
- Credenciais Wi-Fi e IP do backend ficam em `firmware/fitid_firmware_v3_api/config.h`, ignorado pelo Git.

## Consolidação 28/10/2026

- A V3 API fisicamente validada é preservada como checkpoint e não será alterada por experimentos de GIF/touch.
- Nomes de aparelhos e exercícios ativos passam a ser únicos por academia.
- Um aluno não deve ter dois planos ativos com o mesmo nome.
- O mesmo exercício não pode aparecer duas vezes no mesmo plano.
- Exercício usado em treino ativo não pode ser retirado da biblioteca antes de remover o vínculo do treino.
- Exclusão permanente de aluno é excepcional: exige aluno inativo e ausência total de treinos, sessões e histórico.
- Detalhes técnicos/JSON ficam nos logs, não em modais normais de usuário.
- Para GIF, o backend atua como cache/proxy local. A ESP32 baixa pela LAN e guarda em LittleFS; não depende diretamente de HTTPS externo durante a sessão.
- GIF é melhoria visual: falha na mídia nunca pode impedir identificação, heartbeat ou finalização da sessão.
