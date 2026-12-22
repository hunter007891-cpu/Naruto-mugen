# Mugen Battle Clímax para PS3 HEN · 0.39.10

**Seis especiais voltaram a funcionar nos testes do port.** O PKG de 18.238.976 bytes atualiza a 0.39.9 do jogo NMBC00039. Confira 01.10 no XMB. A instalação inicial usa a ordem base 0.39 → 0.39.8 → 0.39.9 → 0.39.10. A atualização não requer conversão no computador.

[Comparação 0.39.9 e 0.39.10](Comparacao3910.mp4) · [Treino com Minato](Minato3910.mp4) · [Treino com Mei](Mei3910.mp4) · [Código e dados dos testes](Fonte-0.39.10.zip)

## Comandos e resultados

Teste com o adversário à direita. Inverta as setas horizontais se mudar de lado. Cada linha reúne 804 ensaios com entradas simuladas, 134 oponentes, duas orientações e distâncias iniciais de 200, 400 e 600 unidades internas. A coluna de contato conta os testes em que o adversário perdeu vida. O número de acertos é o maior valor observado no contador de combo.

|Perfil e estado|Golpe|Comando padrão|Chakra|Ativações|Com dano|Acertos máximos|
|---|---|---|---:|---:|---:|---:|
|Minato base 1000|Rasengan|↓↘→ X|500|804|804|8|
|Minato base 1400|Rasenrengan|↓↘→ △|1.000|804|804|10|
|Mei 1100|Suiton Mizurappa|↓↙← X|1.000|804|804|8|
|Utakata 1100|Suiton Mizurappa|↓↙← X|1.000|804|804|8|
|Yahiko 1100|Suiton Mizurappa|↓↙← X|1.500|804|804|8|
|Gyūki 3494|Mizurappa|↓↙← X|2.000|804|558|8|

✔️ Os seis comandos entraram e terminaram em 4.824 ensaios. Houve dano em 4.578. As 246 tentativas sem dano foram do Gyūki na menor distância. O CNS ancora o jato em (100, −110). A primeira coordenada horizontal mínima das caixas do efeito é −18. O alvo pode ficar atrás do início do jato. Mantive os valores do personagem. A equivalência desse comportamento com o PC requer medição. O Rasengan do Minato causou dano sem lançamento final em 12 ensaios contra Kawaki e Momoshiki. Os dados completos estão em pulse3910.tsv.

## O que mudou no jogo

- Minato base usa os estados 1000–1003 e 1400–1403. O compilador resolve a forma do pai, a posição de BindToParent e a escala de AngleDraw. A rotação aditiva de 1051 e de 1451/1452 é independente da colisão de 1050 e 1450. O segundo especial respeita o mínimo de P2BodyDist para reposicionamento.
- Cada HitDef usa o período de três ticks e pausa local de seis. A troca de velocidade de saída e pausa da vítima segue o tempo do pai em 59 ou 80. A falta de contato antecipa a recuperação em 34 ou 45 ticks. A guarda mantém a sequência e usa o dano de defesa. O teste de alvo fixo, bloqueio e erro passou nas duas direções.
- O Mizurappa exige até 46 caixas Clsn1 por quadro. O limite de 16 impedia compilar a animação. O leitor agora valida até 64 e lê todas as coordenadas. A pose do emissor fica no elemento AIR definido por ChangeAnim enquanto o helper existe. O jato dura 60 ticks, com TimeMod de cinco, condição Time < 50 e limite HitCount < 8. O estado 1150 usa o áudio do SND da própria pasta.
- A cor amarelada do efeito de Mei aparece no SFF dela, inclusive em 3060,17. A última imagem 3060,59 não está no SFF de Mei. O AIR reserva dois ticks sem caixas. O port conserva esse intervalo transparente. Não usei a imagem de outro lutador.
- Os bancos de técnicas e áudio trazem apenas os cinco perfis alterados. A tabela de CRC rejeitou trocas nas oito categorias de recursos testadas. O maior conjunto de pixels e sons da tabela de técnicas passou a ocupar 8.961.520 bytes entre esses perfis, abaixo do teto de 9.000.000. Para Mei, o limite de dimensão do novo jato é 72 pixels no armazenamento, com escala de exibição e coordenadas independentes. Os golpes existentes dela mantiveram as texturas anteriores. Não houve aumento do orçamento global dos bancos.

## Fidelidade e testes

A referência de dados é o RAR DirectX do MediaFire, SHA-256 `c3a96105857516abb3436f18d24ae2c4f15e8a63d92842034d14bfbf4110dd17`. Reutilizei a extração e a instalação PSL1GHT da execução anterior. A correspondência de DEF e dependências foi confirmada para 134 de 134 pastas, inclusive o teste de rejeição de ACT alterado. A identificação da pasta não prova equivalência da luta.

- ✔️ Compilação PSL1GHT sem avisos no log. Passaram 25 testes Python e as verificações nativas de check.sh. A segunda geração dos bancos produziu os mesmos bytes. Os 37 caminhos anteriores dos cinco perfis mantiveram o conteúdo dos quadros, caixas, sons embutidos e parâmetros após normalizar endereços. O compilador também verificou a preservação dos eventos prévios.
- ✔️ O teste de técnicas percorreu 754 caminhos nos 134 perfis, 91.813 quadros de trilhas e 523 contatos na distância fixa de 240. Combinações simultâneas, gasto e rejeição por chakra insuficiente passaram. As 8.844 entradas de regressão de captures ficaram idênticas à 0.39.9.
- 🟡 Os testes chains3910.tsv e guards3910.tsv cobrem 3.918 casos cada. Nos ensaios contra o alvo de referência, Mei, Utakata e Yahiko conseguiram conectar Mizurappa sem interrupção após os três botões iniciais em ambas as direções. Minato conseguiu iniciar os novos especiais após quadrado, com intervalo de recuperação do alvo. Gyūki ficou fora desse teste de cancelamento por falta de regra correspondente no banco. Não forcei novos cancels.
- 🟡 A análise das chaves 1–9 do elenco inicial passou de 752 para 758 linhas aceitas. Há 318 candidatas pendentes nesse grupo, das quais 271 ficaram sem um caminho validado de HitDef e Clsn1, 30 sem quadro ou sprite utilizável, 10 sem animação disponível e 7 sem o estado. Incluindo rotas internas e formas extras, pending3910.tsv tem 385 registros. A contagem do teste de 754 caminhos exclui quatro comandos de repetição que usam chaves internas acima de 9.
- ❌ Ainda faltam comparação quadro a quadro com o PC e teste desta versão no PS3 físico. Permanecem limitações do interpretador em condições dinâmicas, transformações, IA, PalFX e cenas complexas. Dois sons de outros estados foram solicitados pelos scripts e não localizados nos SND locais, Mei 1005 S7,7 e Gyūki 3497 S4,6. Não inseri substitutos.

## Instalação e gravações

RPCS3 0.0.44-20769, OpenGL, tela de 1280 × 720. O instalador confirmou a versão 01.10 e depois encerrou com código 134 na desmontagem do processo. A conferência de oito entradas encontrou seis arquivos idênticos, EBOOT com cabeçalho e tamanho alinhado esperados e um diretório. Os 444 bytes citados no aviso de tamanho conferem com metadados e alinhamento. As sessões de treino partiram do EBOOT instalado e voltaram ao menu.

|Trecho do vídeo|Amostras de FPS do RPCS3|Média|Mínimo|Máximo|
|---|---:|---:|---:|---:|
|Minato, 25 a 44 s|19|59,34|56,99|60,55|
|Mei, 32 a 47 s|15|58,78|49,20|60,25|

O vídeo de Mei registrou 13 FPS na abertura e 29,20 durante o carregamento. Os MP4 usam H.264 a 30 quadros por segundo e áudio AAC. O texto de FPS vem da janela do emulador. A comparação de Minato alinha a primeira caminhada, confere a ordem dos comandos e usa o áudio da versão nova. Compara duas versões do port. Os testes de Utakata, Yahiko e Gyūki foram nativos no computador.

[Menu](Menu3910.png) · [Seleção](Selecao3910.png) · [Rasengan](Rasengan3910.png) · [Rasenrengan](Rasenrengan3910.png) · [Mizurappa](Mizurappa3910.png)

## Arquivos

O pacote contém PARAM.SFO, ICON0.PNG, USRDIR/EBOOT.BIN, tech3910.bin, cues3910.bin, guide.bin e cancel.bin em USRDIR. SHA-256 do PKG `fc49ba5b73ff6dbbca4e807e5680aaaf0f98e0eb5653f1a6c3f526bc61fe94b9`.

- Motor em ps3/tech.h, tech_runtime.h, branch_runtime.h, cue_runtime.h e bank_ids.h.
- Compilação em ps3/bound_helpers.py, techniques.py, capture_states.py, branch_tracks.py, combat_cues.py, extend_patch.py, bank_ids.py, index_pc.py e patch.sh.
- Validação e captura em ps3/test_bound.c, test_bound_helpers.py, test_motion.c, test_tech.c, check_bound.sh, check_motion.sh, check_identity.sh, verify_overlay.py, capture.sh, compare_minato.sh e video.sh.
- Documentação em README.md, ps3/README.md, ARQUITETURA.md, ESPECIAIS.md e RELATORIO.md. O ZIP de fonte inclui TSV, registros de compilação, instalação, controles e FPS.
