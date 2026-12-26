# Mugen Battle Clímax 0.39.16 | Impacto ao aterrissar

**Patch para NMBC00039, versão 01.16 no XMB.** Com o jogo fechado e HEN ativado, instale Patch-0.39.16.pkg sobre a 01.15 pelo Package Manager. Não é necessária nenhuma operação no multiMAN. O PKG depende dos dados anteriores. A ordem de instalação do zero está no README.

## Resultado verificado

✔️ O importador descartava movimentos cujo estado inicial contém a subida, mas não contém a caixa de ataque e o dano do golpe. A correção segue o ChangeState do CNS até o estado de impacto. Os oito especiais e duas continuações usam estados e recursos das respectivas pastas do PC. Nenhum arquivo do personagem foi editado.

✔️ A seleção aleatória iniciou uma luta de Shino contra Gedō Mazō no cenário 17 pelo pacote instalado. Sakura e Tsunade também entraram na luta contra o perfil 11 no cenário 3. Cada vídeo inclui seleção, carregamento, combate, áudio, FPS e menu de pausa.

🟡 São testes em RPCS3 e no simulador nativo do projeto. O Super Slim do jogador não foi testado nesta versão. As medições abaixo não garantem 60 FPS no console.

## Comandos para testar

Os botões são os do controle padrão. M indica a sequência baixo, diagonal baixo/trás, trás. Conclua com o botão em até 15 ticks. Trás é relativo ao oponente. O sinal + indica pressionar junto. Os estados identificam a pasta correta mesmo quando existem outras versões do lutador.

| Perfil | Estados | Entrada | Chakra mínimo | Consumo | Contatos nas simulações |
|---|---|---|---:|---:|---:|
| Sakura 22 | 3200 → 3201 | ↓ + X | 2000 | 2000 | 36/36 |
| Choji 38 | 3200 → 3201 | ↓ + Triângulo | 3000 | 3000 | 36/36 |
| Tsunade 46 | 1400 → 1401 | M + Triângulo | 1000 | 1000 | 24/36 |
| Raikage Ay 60 | 3000 → 3001 | ↓ + X | 2000 | 2000 | 36/36 |
| Darui 61 | 1000 → 1001 | M + X | 1000 | 1000 | 30/36 |
| Suigetsu 68 | 1500 → 1501 | M + Triângulo | 1000 | 1000 | 30/36 |
| Killer Bee 99 | 1100 → 1101 | M + X | 500 | 500 | 36/36 |
| Sarada 112 | 3100 → 3101 | ↓ + Quadrado | 2500 | 2000 | 36/36 |

O teste da Sarada também bloqueou o início com 2.499 e confirmou saldo de 500 ao partir de 2.500. A lista na pausa separa o mínimo para ativar do custo efetivo.

| Personagem | Sequência testada com contato | Estados observados |
|---|---|---|
| Tsunade | X → X → X → Triângulo | 200 → 210 → 220 → 221 → 410 |
| Tobirama | X → Triângulo → Triângulo | 200 → 410 → 411 → 420 |

Pressione o próximo botão no contato do anterior. A análise também encontrou 411 → 220 com X no Tobirama. Essa saída foi compilada, mas o ensaio de continuidade usou 420. A lista mostra transições CNS e seus requisitos. Uma transição disponível não prova que o defensor fique sem janela para reagir.

## Procedimento e evidências

- **Simulação nativa com UBSan.** Foram 360 tentativas contra o perfil 100, nos dois sentidos, em 18 distâncias de 120 a 800 unidades do port. As 288 entradas de especiais ativaram o movimento. Houve 264 contatos. A posição no pouso pode deixar o oponente fora da área de acerto. O teste não alargou as caixas AIR para forçar contato. Das 72 tentativas de combo, as 12 a curta distância chegaram à continuação, seis por lutador. As demais não iniciaram o salto. Nenhum dos 300 saltos ativados ficou suspenso ou precisou da saída de segurança de 120 ticks. Os arquivos trials.tsv e installed.tsv são idênticos antes e depois de instalar o PKG.
- **Integridade.** Os 134 perfis carregaram. Quatorze substituições deliberadas de registros foram rejeitadas. A geração conferiu os hashes das técnicas preexistentes após realocar os índices. O teste de comandos reconheceu 770 caminhos principais e leu 93.457 quadros. Desses caminhos, 527 fizeram contato no teste isolado a 240 unidades. A auditoria de cancelamentos leu 1.223 regras de 113 perfis. O teste de vozes comparou 5.226 referências. Esses testes não equivalem a executar todos os ataques em todas as condições.
- **Regressões.** Passaram os testes de 51 elementos de impacto em nove perfis e as comparações de pixels para 29 panoramas da base. As simulações de Random fizeram 65.536 seleções com 134 lutadores e outras 65.536 com 161. O cabeçalho de comandos regenerado a partir do DirectX confere byte a byte. O ZIP inclui unit.log e python.log, com os três testes adicionais do compilador.
- **Compilação.** Reutilizados PSL1GHT, compilador PPU, ferramentas de PKG, RPCS3 0.0.44-20769, Xvfb, PulseAudio e FFmpeg. A compilação terminou sem avisos no build.log. A seção BSS tem 157.942.208 bytes. Esse valor não mede o consumo total do jogo ou do RSX. O PKG contém ICON0.PNG, PARAM.SFO, EBOOT.BIN, tech3916.bin, cues3916.bin e guide.bin. O título e o ID foram mantidos.
- **Instalação.** O RPCS3 registrou sucesso e abortou com código 134 durante o encerramento do instalador headless. O aviso de 393 bytes coincide com metadados e alinhamento. A inspeção das sete entradas conferiu cinco arquivos idênticos, um diretório e o EBOOT com 16 bytes de preenchimento zero. As três execuções partiram do EBOOT instalado. O áudio da primeira tentativa de captura falhou. O servidor de áudio foi reiniciado e a gravação foi refeita.

## Desempenho no RPCS3

Renderer OpenGL por software, llvmpipe. Captura H.264 a 1280 × 720, 30 quadros por segundo e AAC estéreo. As legendas usam a taxa que o RPCS3 informa no título da janela. O intervalo de 33 a 47 segundos de cada vídeo cobre combate ativo. A amostragem é aproximadamente uma vez por segundo.

| Vídeo | Amostras no intervalo | FPS mínimo | Mediana | Máximo |
|---|---:|---:|---:|---:|
| Sakura3916.mp4 | 14 | 28,44 | 57,26 | 60,17 |
| Tsunade3916.mp4 | 13 | 50,60 | 59,68 | 61,01 |
| Aleatorio3916.mp4 | 13 | 54,93 | 59,58 | 60,26 |

A queda para 28,44 ocorreu perto de 41,7 segundos da Sakura. Havia compilação de testes em segundo plano na máquina. A causa da queda não foi isolada. O ZIP inclui as amostras completas, inclusive a inicialização.

## Limites conhecidos

- 🟡 O gerador usou limites de textura de 56 a 160 pixels conforme o espaço livre. O banco de efeitos novos do Killer Bee usa escala 0,40 para caber em 3.000.000 bytes. Os registros antigos de áudio permanecem no mesmo prefixo. O importador não encontrou no SND do Darui as referências S0,16 e S0,7 do estado 1000. Nenhum som de outro lutador foi usado.
- 🟡 O reconhecimento destas aterrissagens cobre os dez estados revisados da base. Importações livres por pasta ainda dependem dos controladores suportados. Não há validação integral quadro a quadro com o PC nem garantia de que o travamento relatado em hardware esteja eliminado em toda combinação.
- ❌ No manifesto dos 134 perfis, restam 302 de 1.076 candidatos a especial e 41 continuações por validar. Das 343 linhas, 284 não tiveram HitDef e Clsn1 reconhecidos no percurso, 35 têm problema de quadro ou sprite, 17 de animação e 7 de estado ausente. A contagem de candidatos inclui comandos condicionais ou repetidos. O arquivo pending3916.tsv inclui também perfis de formas fora dos 134. A prioridade seguinte é verificar os helpers e as condições desses estados no original antes de ativá-los.

## Arquivos alterados

O código está em ps3/. add_landings.py, capture_states.py e techniques.py compilam as trajetórias. bank_ids.py e bank_ids.h identificam os bancos. tech.h, tech_runtime.h, branch_runtime.h, branches.h, fight.c, cue_runtime.h e window_runtime.h executam movimentos, transições e eventos. move_guide.h e guide_render.h exibem as rotas. main.c e patch.sh controlam a versão e o pacote. check_identity.sh, test_tech.c, test_landings.c e test_landings.py verificam os dados. capture.sh e video.sh reproduzem as gravações. README.md, ps3/README.md, ARQUITETURA.md e RELATORIO.md documentam a entrega. O ZIP contém a revisão exata em COMMIT e a lista em alterados3916.txt.

SHA-256 do PKG

    ab140c41d34074015684b1eefb0fbc082a66f2dca2a20c418ed7e8fab9c63525
