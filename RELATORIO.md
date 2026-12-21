# Mugen Battle Clímax • PS3 • 0.39.8

**Resultado da validação — versão de teste.** O PKG compila e inicia no RPCS3. Os testes não sustentam equivalência integral com o PC. Há lacunas de movimentos, efeitos, áudio condicional e desempenho. Não recomendo apresentar esta versão como a edição definitiva.

[Patch cumulativo](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.8.pkg) · [Base 0.39](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.pkg) · [Fonte e medições](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.8.zip) · [Compilação](https://github.com/hunter007891-cpu/Naruto-mugen/blob/revisao-cns/ps3/README.md) · [Versão anterior](https://github.com/hunter007891-cpu/Naruto-mugen/blob/entrega-combate-39/RELATORIO397.md)

## Instalação

1. Confira o ID **NMBC00039**. Feche o jogo e guarde uma cópia das personalizações, especialmente de arquivos com os nomes abaixo.
2. Ative o HEN. Instale a base 0.39 pelo Package Manager se ela ainda não estiver instalada. Quem usa 0.38 ou anterior precisa da nova base.
3. Instale apenas o patch 0.39.8 sobre a base. Ele inclui as revisões 0.39.1 a 0.39.7. Confira a versão **01.08** no XMB. O patch sozinho não tem os dados da base.

O patch tem 280.027.648 bytes e SHA-256 `949bfe1803fd53cba8d395e5386e657cfe56987e7060383fdb218a3568cc5f05`. A lista SHA256SUMS na pasta de downloads permite conferir os arquivos.

## Elenco e controle de identidade

✔️ As 134 pastas iniciais conferem com a ordem de selectHD.def. Há 134 registros distintos para o corpo do personagem. A geração de bank_ids.h a partir da instalação produziu uma tabela idêntica à compilada. profile398.tsv contém a relação por pasta, incluindo os cinco registros de formas adicionais. Cada jogador usa o próprio estado de luta.

✔️ A simulação abriu os bancos dos 134 perfis, passou pelas cinco formas previstas e rejeitou formas de outros donos. Em um diretório temporário, redirecionei a posição 0 para um registro de outro lutador, um arquivo por vez. Os seis testes recusaram as substituições em poses, recuo, técnicas, efeitos, lista e cancelamentos. Os arquivos instalados ficaram intactos. Consulte identity398.log, verified398.log e routes398.log.

🟡 Os CRCs comparam com os bancos de referência. Um desenho incorreto que já estava no banco pode passar nessa comparação. Não há validação visual de todos os retratos, cores, vozes e quadros. O carregador de pastas abriu 136 de 137 DEF de lutador testados. A variante G6_Naruto_Rikudou_unotag.def aponta para Naruto.cmd em uma subpasta ausente na extração. O DEF principal abriu. Carregar o arquivo não prova execução de todo o CNS.

## Movimentação e combate

✔️ Para recuar, toque duas vezes para trás e solte entre os toques. Com o adversário à direita, use ← ←. A janela lida nos 91 perfis reconhecidos é de 10 ticks. Foram 73 perfis com velocidade no tempo 2 e 18 com impulso por elemento AIR. Em 30 casos foi extraído PlaySnd literal. O sistema usa o efeito da pasta, mantém o tempo dos quadros sem sprite e respeita as caixas de vulnerabilidade do recuo. Não foi criada uma invulnerabilidade comum.

Foram 364 ensaios de recuo em solo e no ar, nos dois sentidos. Os testes conferiram tempo, direção, distância espelhada, efeito, evento sonoro, interrupção por dano e o limite de 10 contra 11 ticks. back398.tsv registra os resultados. Os 43 casos sem adaptação estão identificados por pasta e motivo em retreat398.tsv. Há comandos, controladores, velocidades e sons condicionais fora do subconjunto aceito, além de dependências ausentes. Nenhum deles recebeu recuo emprestado.

✔️ A posição de disparos em voo passa a usar o ponto de criação no desenho e na colisão. Mudanças de velocidade continuam após o fim do estado do dono. O teste isolado confere origem, orientação, interrupção, expiração e ausência de disparo. Os limites finitos de entidades permanecem.

| Simulação no computador com dados do port | Resultado |
|---|---|
| 748 rotas em 134 perfis | 91.024 quadros descritos. 518 rotas tocaram um alvo de teste a 240 unidades |
| Kurama Hunt e Rain of Explosive Kunais | 1.608 entradas em 1.608 tentativas. Houve dano em 292 e 344 das 804 tentativas respectivas |
| Dez técnicas com 11 sequências de controle | 8.844 entradas em 8.844 tentativas, 6.722 com dano e nenhum par assimétrico nos 4.422 pares |
| Quatro comandos adicionais | 3.216 testes com resultados idênticos aos da revisão anterior |
| Ataque normal seguido de especial | De 1.944 pares, 1.530 iniciaram, 1.320 conectaram nos dois lados e 850 mantiveram a sequência contra tentativa de guarda |
| Ataques normais | 641 pares registrados em 120 perfis. Naruto Kid passou por 400 → 410 → helper 415 → 420 dos dois lados |
| Eventos da revisão anterior | 484 ensaios reproduziram a tabela anterior. A conferência não detectou perda de eventos de som e efeito do conjunto comparado |

🟡 A mudança de origem alterou o ensaio com estado forçado e alvo sintético a 240 unidades. Kurama Hunt passou de um contato para zero e Rain of Explosive Kunais de 16 para 15. O total de rotas com contato caiu de 519 para 518. O teste pela entrada normal a 200, 400 e 600 unidades reproduziu a tabela anterior nos dois sentidos contra os 134 defensores. A diferença a 240 exige medição no PC. Veja paths397.log, paths398.log, original398.tsv e projectiles398.tsv. A tabela original398.tsv é a referência do port anterior, não uma execução no Windows.

❌ Não foram comprovados todos os combos, transições por botão, tempos de início, quadros ativos, recuperação, hitstun e cancelamentos do PC. Permanecem 391 candidatos em pending397.tsv, incluindo auxiliares e variantes. São 325 sem validação conjunta de HitDef e Clsn1, 41 com quadro ou sprite indisponível, 18 sem animação e sete sem estado. A atualização preserva as tabelas de ataques da 0.39.7. Não adiciona cadeias inventadas nem impõe repetição ou cancelamento global.

[Sequências de botões](BOTOES.md) · [Conexões](CONEXOES.md) · [Especiais](ESPECIAIS.md)

## Cenários, sprites e câmera

✔️ O catálogo padrão tem 29 mapas da base e dois cenários adicionais do PC com os respectivos SFF, DEF e MP3. Gedo Mazo teve 16 contribuições na composição e Puente Kannabi teve sete. Cada um preservou uma camada frontal animada independente. Os arquivos de música foram localizados e abertos. Os dois cenários usam o leitor de mapas adicionais e contam no teto de 48. Se já houver muitos mapas personalizados, os que excederem o teto poderão ficar de fora.

✔️ Foram removidos o alargamento artificial da arena e o fator extra em Ninja World Tournament. A câmera limita o centro, o zoom e a linha de amostragem do fundo. Os testes cobriram 10.440 posições em 29 mapas, 26 camadas independentes em dez deles e mais 720 posições nos dois mapas adicionais. A varredura de arquivos abriu 31 DEF de cenário. Veja camera398.log, extra398.log e direct398.log.

🟡 O leitor de cenário trata mistura aditiva e subtrativa nos formatos reconhecidos e exclui faixas exteriores vazias. Isso corrige o retângulo escuro observado no carregamento de Gedo Mazo sem apagar preto de roupas e contornos. Os testes unitários cobrem também transparência parcial e índice de máscara do SFF 2.01. O Chidori Negro continua com pixels ampliados e pode ocupar grande parte da tela. Não houve restauração de resolução de todo o acervo nem verificação de todas as paletas. O DEF Hidden Leaf Village Reconstruction citado na seleção não foi localizado. Não se comprovou que todos os menus, faixas, efeitos, camadas e personagens do PC estejam presentes e idênticos.

## Compilação e memória

✔️ A compilação de atualização com PSL1GHT produziu ELF, SELF e PKG sem erro ou aviso do compilador no registro rebuild398.log. O teste dos módulos em unit398.log passou. Comparei os seis arquivos C do jogo e todos os cabeçalhos do repositório com os arquivos usados no pacote. As instruções e versões das dependências estão em ps3/README.md, tools/setup.sh e ps3/build.sh.

A seção BSS do ELF PPU ocupa 165.069.440 bytes, dos quais 82.028.296 correspondem à estrutura global de luta. O tamanho de Actor no compilador do computador foi 41.013.872 bytes. Esses tamanhos não medem o pico total em execução. Não se deve somar os dois atores novamente à estrutura de luta nem contabilizar os 256 MiB de memória gráfica como RAM da CPU. O recuo reutiliza a área de poses e mantém PCM e metadados por jogador. A leitura e descompressão são feitas no carregamento do perfil. Não há leitura de banco por quadro para reproduzir o recuo. Não medi o pico de XDR ou VRAM no console nem estabilidade em sessões prolongadas.

## Instalação e gravação real no emulador

O teste usou RPCS3 0.0.44-20769, firmware 4.93, OpenGL e teclado mapeado como controle. A instalação foi sobre uma base 0.39 com atualizações anteriores e uma compilação de teste, sem reinstalação limpa. O RPCS3 gravou sucesso para NMBC00039 versão 01.08. O processo de instalação sem interface terminou com código 134 ao destruir o objeto de emulação. A mensagem de 1.184 bytes se explica pela tabela, nomes e alinhamento do pacote. A checagem encontrou todas as 18 entradas, incluindo quatro diretórios. Treze arquivos conferiram por SHA-256. EBOOT.BIN foi conferido pelo cabeçalho e tamanho após empacotamento e executado em dois processos novos. Consulte installation398, install398.log e verified398.log.

Os vídeos mostram abertura, menu, seleção, carregamento, luta de treino, lista de golpes e retorno ao menu. O FFmpeg capturou a tela virtual e o áudio do emulador a 1280×720 e 30 quadros por segundo. A legenda mostra as amostras do título da janela, aproximadamente uma por segundo. Os dados abaixo são médias aritméticas de 19 amostras entre 30 e 49 segundos de cada tomada, com o fim excluído. A primeira tomada coincidiu com compactação e envio de arquivos. As medições incluem o custo da captura e não servem como comparação controlada de mapas.

| Vídeo do RPCS3 | Duração | Média | Mínimo | Máximo |
|---|---:|---:|---:|---:|
| [Naruto Kid e Sasuke Kid em Gedo Mazo](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Recuo398.mp4) | 64,40 s | 40,41 FPS | 30,95 | 53,63 |
| [Sasuke Kid CS2 e Sasuke Kid em Puente Kannabi](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Ponte398.mp4) | 63,83 s | 54,11 FPS | 9,74 | 60,18 |

❌ Não houve 60 FPS constantes. Esta revisão não foi testada em PS3 físico com DualShock 3 nem comparada quadro a quadro com uma sessão de referência sincronizada do PC. O funcionamento das versões anteriores no Super Slim não certifica a 0.39.8.

## Manifesto do PKG

O patch preserva o ID e a arte de XMB. Inclui o executável, os metadados, os quatro bancos cumulativos de combate, o banco de recuo e seis arquivos de cenário e música. Não substitui pastas de personagens.

```text
ICON0.PNG
PARAM.SFO
USRDIR/EBOOT.BIN
USRDIR/cancel.bin
USRDIR/cues393.bin
USRDIR/guide.bin
USRDIR/retreat.bin
USRDIR/sound/Gedou mazou.mp3
USRDIR/sound/Puente Kannabi.mp3
USRDIR/stages/PC398/Gedo_Mazo.sff
USRDIR/stages/PC398/Gedo_Mazo_1.1.def
USRDIR/stages/PC398/Puente Kannabi.def
USRDIR/stages/PC398/Puente Kannabi.sff
USRDIR/tech393.bin
```

## Arquivos do repositório alterados desde 7e9e1da

```text
ARQUITETURA.md
BOTOES.md
CONEXOES.md
ESPECIAIS.md
README.md
RELATORIO.md
ps3/AutoCharDiscovery.h
ps3/README.md
ps3/bank_ids.h
ps3/bank_ids.py
ps3/branches.h
ps3/build.sh
ps3/camera.h
ps3/capture.sh
ps3/check_identity.sh
ps3/check_motion.sh
ps3/check_patch.sh
ps3/check_retreat.sh
ps3/cue_runtime.h
ps3/fight.c
ps3/fight.h
ps3/index_pc.py
ps3/main.c
ps3/patch.sh
ps3/profile_cache.h
ps3/raw_actor.h
ps3/raw_stage.h
ps3/report_buttons.py
ps3/report_guard.py
ps3/retreat.h
ps3/retreat.py
ps3/sound.c
ps3/stance.h
ps3/tech.h
ps3/tech_runtime.h
ps3/test_extra.c
ps3/test_flight.c
ps3/test_identity.c
ps3/test_motion.c
ps3/test_retreat.c
ps3/video.sh
ps3/view.c
```
