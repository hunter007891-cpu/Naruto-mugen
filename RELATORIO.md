# Mugen Battle Clímax para PS3 HEN · 0.39.12

**O Lariat do Raikage Ay agora registra dois impactos, com eletricidade no adversário.** O super de Asuma passou de um para três nos ensaios. A atualização corrige a leitura de golpes que declaram vários HitDef no mesmo estado. Nenhum comando de entrada foi criado.

[Instalar sobre 01.11](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.12.pkg) · [Antes e depois](Comparacao3912.mp4) · [Raikage Ay](Ay3912.mp4) · [Kimimaro](Kimimaro3912.mp4) · [Captura](Lariat3912.png) · [Fonte, registros e testes](Fonte-0.39.12.zip)

Feche o jogo, habilite o HEN e instale o PKG pelo gerenciador de pacotes. Confira NMBC00039 versão 01.12. Para instalação nova, consulte a [ordem dos pacotes](README.md). O arquivo tem 614.144 bytes e SHA-256 `24fc86650367e8302a47a2dcb18d3bdcea968acd559c2a82e1c274f750ff4f25`. Contém PARAM.SFO, ICON0.PNG, USRDIR/EBOOT.BIN e USRDIR/windows3912.bin. Depende dos recursos instalados anteriormente.

## Como reproduzir no treino

Escolha o personagem na primeira coluna e coloque o adversário à direita. Inverta esquerda e direita quando trocar de lado. Os custos são os da tabela de técnicas. O estado numérico evita atribuir nome oficial a rótulos ambíguos do CMD.

| Lutador e estado | DualShock 3 | Chakra | Tentativas com contato antes → agora | Pico de combo | Dano máximo |
|---|---|---:|---:|---:|---:|
| Raikage Ay 1000 | ↓↘→ + X | 1.000 | 804 → 804 | 1 → 2 | 50 → 160 |
| Killer Bee 1000 | ↓↘→ + X | 1.000 | 804 → 804 | 1 → 2 | 60 → 170 |
| Asuma 3100 | ↓ + △ | 3.000 | 804 → 804 | 1 → 3 | 100 → 400 |
| Kimimaro 1100 | ↓↙← + X | 1.000 | 302 → 306 | 7 → 10 | 105 → 160 |
| Han 1800 | ↓ + △ | 2.000 | 804 → 804 | 2 → 2 | 120 → 340 |
| Mecha Naruto 2000 | ↓↘→ + □ | 1.000 | 804 → 804 | 4 → 5 | 32 → 40 |

Os valores são de simulação nativa do port em C. Cada comando passou pelos controles contra os 134 alvos parados, nos dois sentidos, a 200, 400 e 600 unidades internas, durante 850 passos. A referência anterior é a 0.39.11 no commit 6dcdd58. As duas versões iniciaram e encerraram todos os 4.824 comandos. Houve quatro novos casos de contato e nenhum caso de perda total de contato. A repetição com os bancos instalados no RPCS3 gerou o mesmo TSV da simulação atual. O ensaio não mede a fidelidade quadro a quadro contra o executável de PC.

**Casos que exigem comparação no PC.** Mecha Naruto perdeu um contato de oito pontos em 20 testes, todos a 600 unidades, contra dez alvos em ambos os lados. Em 254 casos o dano aumentou. O CNS especifica cinco ativações nos elementos 9, 11, 13, 15 e 17. O resultado depende da posição após cada impacto. Não forcei acertos fora da colisão. Os casos estão em lower3912.tsv. A técnica de Kimimaro ficou sem contato em 498 posições. Na gravação ela conecta sete vezes na primeira tentativa. O pico da tabela depende da distância e do alvo.

## Dados e implementação

✔️ A auditoria verificou a correspondência de 134 conjuntos de origem do DirectX. O identificador e hash do RAR estão em origin399.json. A compilação percorreu esses perfis e cinco formas extras. Localizou 51 ativações inequívocas em 12 estados de Asuma, Hashirama, Hashirama Sennin, Raikage Ay, Kimimaro, Han, Fuu, Killer Bee e Mecha Naruto. windows3912.tsv contém os dados por elemento. A simulação acima cobre seis comandos. Uma entrada interna identificada não comprova que todas as rotas até ela estão acessíveis pelo controle.

✔️ A seleção de HitDef agora considera o elemento AIR e o último contato daquela trilha. O motor preserva a verificação Clsn1 contra Clsn2 e consulta dano, dano sob guarda, pausa por lado, tempo de reação, velocidade, cor, som e tremor correspondentes. O caminho de lançamento lê os estados de saída, incluindo o dano extra de dez pontos quando ocorre o rebote. As faíscas de Ay usam as quatro ações 9030 a 9033, 28 quadros e 100.568 bytes de pixels do próprio perfil. Os bancos de Han e Fuu recebem 71.350 e 36.780 bytes de áudio PCM. Outras amostras usam os dados existentes.

✔️ A construção PSL1GHT gerou o ELF, o SELF e o PKG sem avisos de compilação. A seção BSS do ELF passou de 169.450.624 para 169.597.376 bytes. O aumento de 146.752 bytes inclui tabelas fixas do importador. BSS não mede o pico real de XDR nem a VRAM do RSX. O leitor valida CRC, perfil, intervalos de áudio, dimensões e referências antes de ativar o banco. Os dez testes com dados de outro perfil foram rejeitados.

✔️ Os 25 testes Python, a bateria nativa de check.sh, as verificações de impactos e o teste novo de múltiplos elementos passaram. A rotina de técnicas examinou 754 caminhos, 91.813 quadros e 523 contatos a 240 unidades. A leitura direta reconheceu a nova sequência em Asuma, Sasuke Kid e Sasuke Kid CS2. O teste com CNS sintético cobre condições alternativas, ausência de SND, limite do AIR, elemento duplicado e condição dependente de variável.

## Execução no RPCS3

O RPCS3 0.0.44-20769 confirmou instalação de 01.12. O instalador em modo headless avisou sobre 269 bytes e encerrou com código 134 após a confirmação. O verificador contabilizou os 269 bytes como metadados e alinhamento. Os quatro arquivos instalados conferem com a árvore do pacote, inclusive o EBOOT. O jogo abriu em processos separados e voltou ao menu nas duas gravações.

As capturas OpenGL incluem seleção, carregamento, luta, áudio AAC e legenda com o FPS informado pelo emulador. Os arquivos de vídeo têm 30 quadros por segundo. A comparação sincroniza a primeira caminhada das duas versões do port e valida a ordem dos botões. O agendamento de teclado pode variar em milissegundos. O áudio da comparação é o da 0.39.12.

| Captura | Duração | Janela de combate de 18 s | Média | Mínimo na janela | Mínimo do vídeo |
|---|---:|---|---:|---:|---:|
| Ay | 57,17 s | desde 26,673 s, 18 amostras | 59,44 | 53,41 | 27,28 |
| Kimimaro | 70,20 s | desde 39,573 s, 17 amostras | 56,39 | 38,70 | 38,70 |

A queda maior na gravação de Ay ocorreu no carregamento. Havia testes em paralelo na máquina durante a gravação de Kimimaro. Não há medição isolada do efeito deles. O jogo ainda não sustenta 60 FPS em toda a amostra.

## Limites conhecidos

- 🟡 A leitura sem conversão abriu 136 de 137 DEF de lutador e 29 de 31 mapas. A variante G6_Naruto_Rikudou_unotag.def referencia Naruto.cmd, IA.cns e tag_system.cns em uma subpasta ausente. O DEF principal abriu. Bridge.def e Tsukuyomi Battle.def falharam no carregador direto. O teste de abertura não comprova a execução integral do conteúdo.
- 🟡 A importação direta trata múltiplos HitDef literais em técnicas terrestres compatíveis. O compilador dos perfis preparados aceita condições adicionais específicas. Ainda faltam expressões complexas, variações completas da reação da vítima, helpers e transformações. O rebote usa a pose de reação disponível. Rock Lee e Kankuro ainda precisam de tratamento para outros gatilhos.
- ❌ Esta revisão mantém 318 das 1.076 entradas candidatas das chaves 1–9 sem validação, conforme a auditoria anterior. Há 271 sem caminho confirmado até a colisão, 30 sem quadro ou sprite utilizável, dez sem animação e sete sem estado. Os dados estão em pending3910.tsv. Faltam referência de execução sincronizada no PC e teste desta versão em PS3 físico.

## Arquivos alterados

- Motor em ps3/ — fight.c, fight.h, tech.h, tech_runtime.h, cues.h, cue_runtime.h, impact.h, impact_runtime.h, hit_windows.h, window_ids.h, window_runtime.h e contact_runtime.h.
- Importação e compilação — raw_actor.h, raw_tech.h, raw_windows.h, element_hits.py, contact_follow.py, impact_bank.py e patch.sh.
- Testes e capturas — check_identity.sh, check_motion.sh, check_windows.sh, test_motion.c, test_raw.c, test_windows.c, compare_windows.py, capture.sh, video.sh e compare_ay.sh.
- Documentação — README.md, ps3/README.md, ARQUITETURA.md e RELATORIO.md. O código completo, os registros da instalação, os testes e as tabelas acompanham o ZIP da fonte.
