# PS3 | 0.39.32

## Compilar a atualização e o pacote completo

Extraia [Fonte-0.39.32.zip](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.32.zip) em /workspace/Naruto-mugen. Use Debian 13, GCC, Make, zlib e Python 3.11 ou superior. Instale a versão completa 01.22 no RPCS3. Defina GAME como o caminho da pasta NMBC00039 e ROOT como a pasta do PC que contém chars e data. Use diretórios de saída novos.

    bash tools/setup.sh
    S=/workspace/scratch
    USRDIR="$GAME/USRDIR"
    python3 -B ps3/ride_tracks.py "$ROOT" "$USRDIR" "$S/banks3932"
    python3 -B ps3/wave_tracks.py "$ROOT" "$USRDIR" "$S/banks3932"
    python3 -B ps3/direction_tracks.py "$ROOT" "$USRDIR" "$S/banks3932" < slots > "$S/steps.tsv"
    cmp "$S/direction_ids.h" ps3/direction_ids.h
    python3 -B ps3/recovery_tracks.py "$ROOT" slots "$S/banks3932" > "$S/recovery.tsv"
    cmp "$S/recovery_ids.h" ps3/recovery_ids.h
    python3 -B ps3/timing_tracks.py "$ROOT" slots "$USRDIR" "$S/banks3932" > "$S/timing_rules.h"
    cmp "$S/timing_rules.h" ps3/timing_rules.h
    python3 -B ps3/contact_tracks.py "$ROOT" slots "$USRDIR" "$S/banks3932" > "$S/contact_rules.h"
    cmp "$S/contact_rules.h" ps3/contact_rules.h
    python3 -B ps3/aerial_chase.py "$ROOT" slots > "$S/chase_rules.h"
    cmp "$S/chase_rules.h" ps3/chase_rules.h
    ENGINE="$PWD/upstream" BANKS="$S/banks3932" BASE22="$USRDIR" bash ps3/patch.sh

O ZIP de fontes da 01.32 inclui os sete arquivos em banks3932/. Para usar esses arquivos, copie o diretório para $S/banks3932 e pule a geração e a comparação dos bancos e cabeçalhos. Para regenerá-los, use os arquivos originais dos personagens e Pillow 13.0.0. O manifesto assets3932.sha256 confere os resultados antes de compilar. Omita BASE22 para gerar somente a atualização. O script grava os pacotes e patchpath3932 em $S ou no diretório absoluto OUT informado.

## Reproduzir os testes

Instale o patch sobre uma instalação completa entre 01.22 e 01.31 e defina GAME com a pasta atualizada. Para a verificação completa, defina CLEAN como a pasta NMBC00039 de outra instalação limpa do pacote completo.

    BASE=$(cat "$S/patchpath3932")
    python3 ps3/check_install.py "$S/Patch-0.39.32.pkg" "$BASE/build/delta" "$GAME"
    python3 ps3/check_install.py "$S/BattleClimax-0.39.32.pkg" "$BASE/build/pkg" "$CLEAN"
    python3 -B ps3/helper_cancels.py "$ROOT" slots > "$S/helper_gates.h" 2> "$S/excluded.tsv"
    cmp excluded.tsv "$S/excluded.tsv"
    python3 -B ps3/helper_landing.py "$ROOT" slots 52 225 > "$S/helper_landing.h"
    cmp ps3/helper_landing.h "$S/helper_landing.h"
    cmp "$S/helper_gates.h" ps3/helper_gates.h
    bash ps3/check.sh
    cp before.tsv moving-before.tsv response-before.tsv "$S/"
    bash ps3/check_routes.sh "$GAME/USRDIR" ranges > "$S/after-range.tsv"
    bash ps3/check_routes.sh "$GAME/USRDIR" ranges --responses > "$S/response.tsv"
    bash ps3/check_routes.sh "$GAME/USRDIR" ranges --moving > "$S/moving.tsv"
    bash ps3/check_routes.sh "$GAME/USRDIR" ranges --links > "$S/links.tsv"
    mkdir -p "$S/rivals"
    for i in 11 23 48 82 130; do
        RIVAL_SLOT=$i bash ps3/check_routes.sh "$GAME/USRDIR" ranges --links > "$S/rivals/$i.tsv"
        cmp "rivals/$i.tsv" "$S/rivals/$i.tsv"
    done
    python3 -B ps3/verify_ranges.py "$S"
    bash ps3/check_routes.sh "$GAME/USRDIR" helper_cancel > "$S/after.tsv" 2> "$S/continuity.tsv"
    cmp after.tsv "$S/after.tsv"
    bash ps3/check_routes.sh "$GAME/USRDIR" helper_roster > "$S/helper-roster.tsv"
    cmp helper-roster.tsv "$S/helper-roster.tsv"
    bash ps3/check_routes.sh "$GAME/USRDIR" helper_inputs > "$S/helper-inputs.tsv"
    cmp helper-inputs.tsv "$S/helper-inputs.tsv"
    bash ps3/check_routes.sh "$GAME/USRDIR" helper_lifetime > "$S/lifetime.tsv"
    cmp lifetime.tsv "$S/lifetime.tsv"
    TRACE_RASENGAN="$S/rasengan.tsv" bash ps3/check_routes.sh "$GAME/USRDIR" clone_window > "$S/window.tsv"
    cmp rasengan.tsv "$S/rasengan.tsv"
    bash ps3/check_routes.sh "$GAME/USRDIR" recovery_roster > "$S/launch.tsv"
    cmp launch.tsv "$S/launch.tsv"
    cmp window.tsv "$S/window.tsv"
    bash ps3/check_routes.sh "$GAME/USRDIR" recovery > "$S/recovery-inputs.tsv"
    cmp recovery-inputs.tsv "$S/recovery-inputs.tsv"
    bash ps3/check_routes.sh "$GAME/USRDIR" escape > "$S/escape.tsv"
    cmp escape.tsv "$S/escape.tsv"
    bash ps3/check_routes.sh "$GAME/USRDIR" recovery_profiles > "$S/recovery-profiles.tsv"
    cmp recovery-profiles.tsv "$S/recovery-profiles.tsv"
    python3 -B ps3/verify_recovery.py "$S"
    bash ps3/check_routes.sh "$GAME/USRDIR" routes
    bash ps3/check_forms.sh "$ROOT" "$GAME/USRDIR"
    bash ps3/check_identity.sh "$GAME/USRDIR"
    bash ps3/check_stage_load.sh "$GAME/USRDIR" "$PWD/upstream/include"
    bash ps3/check_routes.sh "$GAME/USRDIR" profiles > "$S/replay.tsv"
    python3 -B ps3/verify_profiles.py "$S/replay.tsv"
    cmp actual-installed.tsv "$S/replay.tsv"
    bash ps3/check_routes.sh "$GAME/USRDIR" finish > "$S/final.tsv"
    cmp actual-finished.tsv "$S/final.tsv"
    bash ps3/check_routes.sh "$GAME/USRDIR" modes > "$S/modos.tsv"
    cmp actual-modes.tsv "$S/modos.tsv"
    gcc -std=c11 -O2 -Wall -Wno-unused-function -fsanitize=undefined ps3/test_sprite_pixels.c -lz -o "$S/checkpix"
    python3 -B ps3/check_sprite_pixels.py "$S/checkpix" "$ROOT"/chars/{G6_Jiraiya,G6_Zabuza,G6_Jiraiya_Sennin}/*.sff
    python3 -B ps3/check_sff_tables.py "$ROOT" slots "$S/checkpix" > "$S/tables.tsv"
    bash ps3/check_routes.sh "$GAME/USRDIR" direction > "$S/direction.tsv"
    cmp direction.tsv "$S/direction.tsv"
    bash ps3/check_direct_walk.sh "$ROOT" slots > "$S/full-direct.tsv"
    python3 ps3/check_direction.py "$GAME/USRDIR" "$S/full-direct.tsv"
    python3 -B ps3/check_bodies.py "$ROOT" "$GAME/USRDIR" < slots
    bash ps3/test_load_ppu.sh "$BASE"

Abra o ELF indicado na última linha no RPCS3 com a instalação limpa. Confira USRDIR/load-test.tsv. O binário de diagnóstico reutiliza os objetos do jogo e substitui a entrada para carregar e desenhar uma sequência de confrontos. Não o inclua no PKG. Para capturar o jogo normal em um display virtual com o dispositivo Game.monitor configurado, use o roteiro clone em uma sessão nova do RPCS3.

    WAIT_BOOT=9 bash ps3/capture.sh :0 1280x720 clone
    bash ps3/video.sh clone

O roteiro clone desta versão seleciona Chiyo e Sasuke Kid. O arquivo de saída Clone3932.mp4 é publicado como Chiyo3932.mp4. Para refazer before.tsv, moving-before.tsv e response-before.tsv, execute as opções padrão, --moving e --responses da revisão 8cb737b com o USRDIR da 01.31. O teste --links usa Madara por padrão. O parâmetro RIVAL_SLOT troca tanto o fluxo AIR quanto as regras do defensor.

Para repetir os acertos contra Sasuke Kid, adicione -DVS_SASUKE à linha gcc do teste helper_cancel e compare com sasuke.tsv. O teste padrão usa Madara. A saída de diagnóstico em stderr inclui o instante do primeiro dano após o cancelamento e a reação do alvo.

O teste clone_window usa os parâmetros de câmera de y3. Compare window-before.tsv (01.31) com window.tsv (01.32). O teste escape simula P2 humano durante a sequência. Em recovery-inputs.tsv as colunas registram lado, combinação de botões, caso, ciclo do comando, primeiro estado, duração da proteção e retorno ao repouso. O teste recovery_profiles isola o defensor com uma queda já iniciada. Não mede o acerto inicial. O teste profiles cobre o ataque aéreo de Jiraiya Sennin. Compare profiles-before.tsv com actual-installed.tsv e use verify_profiles.py para conferir os contatos do estado 15320.

## Referência histórica da 01.21 e anteriores


Os procedimentos antigos a seguir usam os dados e commits correspondentes a cada versão. Para a 01.25 use apenas o procedimento acima.

## Gerar os registros novamente a partir do PC

Use a USRDIR 01.20 como BASE e a pasta extraída do jogo fornecido como ROOT. O ZIP de fonte inclui slots e tech3917.tsv. Execute a partir da raiz do código.

    python3 -B ps3/mist_tracks.py "$ROOT" "$BASE" "$S/regen" < slots
    cp -a "$BASE" "$S/preview3921"
    cp "$S/regen/"*.bin "$S/preview3921/"
    python3 -B ps3/bank_ids.py "$S/preview3921" "$BASE/retreat.bin" tech3917.tsv "$S/ids.tsv" < slots > "$S/ids.h"
    cmp "$S/ids.h" ps3/bank_ids.h

Use uma cópia separada da 01.20 como entrada para gerar os dados. Não use os arquivos já atualizados da 01.21. O exportador verifica as condições de cada estado e compara as trilhas anteriores antes de gravar a nova tabela.

Com o RPCS3 aberto e o perfil de captura configurado, execute cada roteiro separadamente. Reinicie o emulador entre capturas. No teclado padrão do RPCS3, G corresponde a R3.

    WAIT_BOOT=9 bash ps3/capture.sh :0 1280x720 gamaken
    bash ps3/video.sh gamaken
    WAIT_BOOT=15 bash ps3/capture.sh :0 1280x720 mist
    bash ps3/video.sh mist

    WAIT_BOOT=9 bash ps3/capture.sh :0 1280x720 ondas
    bash ps3/video.sh ondas

## Conferir os comandos do PC

O cabeçalho já está incluído. Para auditá-lo com os arquivos DirectX originais, use o arquivo slots do ZIP de fonte. A tabela usa a ordem da base e desconsidera a célula randomselect. Os personagens novos continuam a usar o leitor nativo de pastas.

    python3 ps3/pc_inputs.py "$ROOT" slots "$S/commands.tsv" > "$S/pc_inputs.h"
    cmp "$S/pc_inputs.h" ps3/pc_inputs.h
    cmp "$S/commands.tsv" commands.tsv

## Reproduzir a recuperação e o sorteio

As capturas usam Treinamento com os controles padrão, Iwabe em chars e os dois cenários adicionais de stages/PC398, totalizando 31 mapas válidos. Use um perfil de testes do RPCS3 com o patch instalado. Os passos de desenvolvimento abaixo são dispensáveis no console do jogador.

Para o teste negativo, acrescente uma subpasta ZZ_bad3914 em stages com um DEF apontando para teste.sff, spriteno 0,0 e localcoord 1280,720. Inclua as seções Info, StageInfo, BGDef e BG 0. Grave somente os 11 caracteres ElecbyteSpr no SFF de teste. Abra o jogo em Xvfb com o áudio Game.monitor conforme a seção de captura. No menu inicial use a tela impressa por virtual.sh no lugar de :0.

    WAIT_BOOT=6 bash ps3/capture.sh :0 1280x720 carga
    bash ps3/video.sh carga

O roteiro cancela uma carga, seleciona o mapa incompleto e muda para ZoneOfTheFirstOrb. Feche o jogo, retire a pasta de teste e reabra o emulador para o sorteio. A ordem de pastas, as configurações e o número de mapas influenciam o roteiro. O resultado do Random depende do relógio.

    WAIT_BOOT=10 bash ps3/capture.sh :0 1280x720 random
    bash ps3/video.sh random

## Compilação da base histórica 0.39 com o commit f2ed9a0

No Debian 13 x86-64, use o diretório /workspace/Naruto-mugen. São necessários GCC, zlib1g-dev, Make, Git, FFmpeg, Python 3.11 ou 3.12, Pillow, NumPy e fonte DejaVu Sans Mono Bold. Execute na raiz da cópia de trabalho.

    bash tools/setup.sh
    bash ps3/check.sh
    bash ps3/build.sh

A conversão usa o RAR original /workspace/scratch/game.bin, identificado por evidencias/inventario.json. Depois de extrair os dois ZIPs juntos com os recursos prontos, é possível substituir a última etapa por:

    mkdir -p /workspace/scratch/v39
    cp -r release /workspace/scratch/v39/
    bash ps3/build.sh --reuse

O resultado fica em /workspace/scratch/v39/v39.gnpdrm.pkg. Para gerar apenas os binários sem PKG, use ELF_ONLY=1. Para testes de desenvolvimento use v39/build/v39.elf, processado pelo PSL1GHT, com os recursos instalados no diretório NMBC00039/USRDIR.

O script parte do Makefile de padtest e de rsxutil do exemplo graphics/cairo do PSL1GHT. A cópia de rsxutil.c remove o include não utilizado do Cairo. As fontes de apoio, licenças do SDK, GPLv3 e aviso da fonte de texto estão na pasta upstream do ZIP. Os direitos dos recursos originais permanecem com seus titulares.

## Captura no ambiente virtual

Após instalar o PKG e dispensar a tela inicial do RPCS3, execute em terminais separados:

    bash tools/pulse.sh
    PULSE_SERVER=unix:/workspace/scratch/pa/socket bash tools/virtual.sh --no-gui /workspace/scratch/.config/rpcs3/dev_hdd0/game/NMBC00039/USRDIR/EBOOT.BIN

Com o controle padrão, teclado emulado, perfil de teste e primeiro item ativo, passe a tela Xvfb impressa pelo segundo comando no lugar de :N. Para gravar a abertura, inicie capture.sh antes da execução do jogo em uma tela de número conhecido com o cache do RPCS3 já preparado. O roteiro seleciona Treinamento com Naruto Rikudou e Sasuke Kid no Training Field. Para gravar em 1080p, configure a saída do RPCS3 e a janela em 1920×1080, ajuste a tela do Xvfb para 1920x1080x24 e passe 1920x1080 como segundo argumento de capture.sh. Use um perfil de teste.

    bash ps3/capture.sh :N
    bash ps3/video.sh

A captura usa a saída isolada Game.monitor do PulseAudio. As amostras de FPS vêm do título da janela, em intervalos de aproximadamente um segundo. A taxa de gravação é separada da taxa de emulação.

## Conferência da versão 0.39

Após a conversão ou cópia dos arquivos do ZIP, execute `python3 ps3/check_assets.py /workspace/scratch/v39/release/USRDIR` com Python 3.12 e Pillow. O teste confere os limites de câmera e as imagens dos 29 mapas, os 134 pares de retratos, o tamanho dos clipes e os parâmetros de abertura de Madara vs 5 Kage.

A conversão completa deve partir do RAR. A opção --reuse consome os dados já convertidos. Não execute visuals.py duas vezes sobre as mesmas faixas, pois a entrada esperada é PCM de 16 bits e a saída usa G.711 µ-law.

Para testar os limites das caixas de ataque com GCC e zlib no host, execute os comandos a partir da raiz do ZIP.

    python3 ps3/check_all_contacts.py release/USRDIR
    python3 ps3/coverage_moves.py release/USRDIR <slots
    bash ps3/check.sh
    bash ps3/check_camera.sh release/USRDIR

Na raiz do ZIP, use o teste nativo abaixo para simular o elenco contra Madara e conferir os números da tabela. Para refazer a auditoria dos comandos, indique também a raiz extraída do jogo original, que contém chars.

    python3 ps3/check_roster.py release/USRDIR >resultado.txt
    python3 -B ps3/audit_routes.py "$root" release/USRDIR resultado.txt <slots >COMBOS.md

No Super Slim, use um sistema compatível com homebrew. Se o jogo voltar ao menu, confira a última etapa em `/dev_hdd0/game/NMBC00039/USRDIR/startup.txt`, se o arquivo existir.

## Conferência do pacote instalado

Após instalar a versão 0.39 no RPCS3, execute na raiz do projeto, ajustando o diretório do emulador se necessário.

    python3 ps3/check_install.py /workspace/scratch/v39/v39.gnpdrm.pkg /workspace/scratch/v39/build/pkg /workspace/scratch/.config/rpcs3/dev_hdd0/game/NMBC00039

A conferência compara os hashes de dados, PARAM.SFO e ICON0.PNG e contabiliza a tabela de entradas, nomes e preenchimento. Para EBOOT.BIN verifica a assinatura de formato e o comprimento após empacotamento. A inicialização deve ser testada separadamente.

### Testes de imagem e colisão da 0.39

Com os arquivos originais extraídos e o diretório USRDIR convertido, compare a forma infantil de uma cauda com a imagem sem a camada de chakra.

    python3 -B ps3/check_cloak.py /workspace/scratch/assets/* /workspace/scratch/v39/release/USRDIR

O teste check_roster.py também verifica a simetria de todas as duplas em quatro poses e quatro distâncias. Para capturar as arenas com o teclado padrão, inicie no menu principal sobre Versus e use a tela virtual do RPCS3. O roteiro aceita uma lista opcional de números de 0 a 28 depois da tela.

    bash ps3/check_stages.sh :0


## Conferir as transições e os quadros AIR

Com o diretório do jogo original em ROOT, rode na raiz dos dois arquivos extraídos.

    python3 -B ps3/audit_contacts.py release/USRDIR <slots >contatos-verificacao.md
    cmp contatos-verificacao.md CONTATOS.md
    python3 -B ps3/audit_blanks.py "$ROOT" release/USRDIR <slots 2>quadros.tsv
    cmp quadros.tsv ps3/air_blanks.tsv

## Validação de cancelamentos

Com os recursos extraídos no diretório atual, execute os testes na raiz do fonte.

    bash ps3/check_direct.sh release/USRDIR
    bash ps3/check_chains.sh release/USRDIR > livre.tsv
    bash ps3/check_chains.sh release/USRDIR guard > guarda.tsv
    python3 -B ps3/report_guard.py tech397.tsv livre.tsv guarda.tsv > CONEXOES.md

O ZIP inclui tech397.tsv, tests397.tsv e guards397.tsv. Use os últimos dois no lugar de livre.tsv e guarda.tsv para reproduzir a tabela sem repetir as lutas. O segundo argumento opcional de check_direct.sh é a pasta original do PC com chars e stages. O teste das pastas percorre os arquivos locais sem enviar dados.

### Movimento e golpes da 0.39

Com os dois ZIPs extraídos na mesma pasta, execute os comandos a partir da raiz.

    bash ps3/check_routes.sh release/USRDIR
    bash ps3/check_routes.sh release/USRDIR helpers
    bash ps3/check_routes.sh release/USRDIR barrage
    bash ps3/check_routes.sh release/USRDIR buttons > buttons.tsv
    python3 -B ps3/report_buttons.py slots buttons.tsv > BOTOES.md

check_routes.sh requer GCC, zlib e stdbuf. O teste das variantes usa as cinco entradas extras do banco. A tabela de botões usa as 134 entradas da base. A conversão integral requer o arquivo original. Para recompilar com os dados fornecidos, use --reuse. Os arquivos tech.bin, cancel.bin e poses.bin são específicos desta versão.

Para repetir a gravação complementar com as direções iniciais preservadas, use uma nova execução do RPCS3 e os comandos abaixo. O número da tela depende do Xvfb.

    bash ps3/capture.sh :0 1280x720 indrakid
    bash ps3/video.sh indrakid

## Auditorias adicionais

Para repetir a auditoria das definições de comandos, passe o ZIP do GameDreamFactory e/ou a pasta chars do jogo. A saída conta comandos lidos, comandos vinculados, comandos com mais de uma regra, arestas do grafo, condições avaliáveis no estado inicial e itens ignorados pelo analisador. Estes últimos incluem transições sem destino constante. A coluna de condições não comprova que um golpe acontece em partida.

    gcc -std=c11 -O1 ps3/audit_cmd.c ps3/menu.c -lz -o /tmp/audit_cmd
    python3 -B ps3/audit_cmd.py /tmp/audit_cmd /caminho/arquivo.patch.zip "$ROOT/chars"
    gcc -std=c11 -Wall -O2 -fsanitize=undefined ps3/test_raw.c ps3/menu.c -lz -o /tmp/test_raw
    /tmp/test_raw "$ROOT"/chars/*/*.[dD][eE][fF]
    bash ps3/check_routes.sh release/USRDIR cues
    bash ps3/check_routes.sh release/USRDIR barrage

Para repetir os vídeos, inicie o roteiro antes de abrir o jogo no RPCS3 com o perfil de teclado padrão em Xvfb e o monitor de áudio Game.monitor. Troque :0 pelo display em uso. Execute o jogo em outra sessão. Cada tomada começa com uma nova execução. Na primeira use os comandos abaixo. Nas outras acrescente o mesmo argumento itachi ou chidori a ambos.

    bash ps3/capture.sh :0 1280x720 indrakid
    bash ps3/video.sh indrakid

## Recompilar os bancos a partir dos originais fornecidos

Etapa opcional para desenvolvimento. Para jogar, basta a base e a atualização. Para usar só os binários convertidos, use os arquivos de recursos acima. Para regenerar os bancos, use ROOT apontando à pasta original do PC com chars e data. Os arquivos slots e tech39.tsv no ZIP do fonte fixam a ordem e a referência da base 0.39.

    BASE=/workspace/scratch/v39/release/USRDIR
    OUT=/workspace/scratch/changes397
    OLD=/workspace/scratch/changes396
    unzip -o Recursos-Patch-0.39.6.zip -d "$OLD"
    cp tech396.tsv cues396.tsv "$OLD/"
    python3 -B ps3/extend_patch.py "$ROOT" "$BASE" "$OLD" "$OUT" manifest395.tsv focus397.tsv <slots
    python3 -B ps3/roster_index.py "$ROOT" "$OUT" "$OUT/tech397.tsv" <slots
    python3 -B ps3/cancels.py "$ROOT" "$OUT/tech397.tsv" "$OUT/cancel.bin" <slots >cancel397.tsv
    bash ps3/check_patch.sh "$BASE" "$OUT" cues39.tsv cues396.tsv gains393.tsv patch394.tsv >resultados.tsv
    cmp resultados.tsv branches397.tsv
    python3 -B ps3/audit_pending.py "$ROOT" "$OUT/tech397.tsv" >restantes.tsv
    cmp restantes.tsv pending397.tsv

A recompilação incremental requer os recursos 0.39.6. manifest395.tsv e focus397.tsv delimitam os perfis a rever. Os nomes tech393.bin e cues393.bin permanecem para substituir os bancos anteriores. O teste confere os eventos da base e da revisão anterior, incluindo repetições.

Para conferir no diretório instalado, defina USRDIR com o caminho da instalação após o patch.

    bash ps3/check_direct.sh "$USRDIR" "$ROOT"
    bash ps3/check_routes.sh "$USRDIR" barrage
    bash ps3/check_routes.sh "$USRDIR" cues
    bash ps3/check_chains.sh "$USRDIR" guard
    bash ps3/check_motion.sh "$USRDIR" > movimentos.tsv
    cmp movimentos.tsv motion397.tsv
    bash ps3/check_motion.sh "$USRDIR" captures > entradas.tsv
    cmp entradas.tsv inputs397.tsv

O teste motion percorre os 134 defensores para cada um dos quatro comandos reavaliados, a 200, 400 e 600 unidades de distância, em ambas as direções. A gravação alternativa de Sasuke Indra contra Sasuke Kid usa o argumento indrakid nos dois roteiros de captura.

A opção captures envia 11 sequências de botões para cada defensor, lado e distância. A coluna hold marca o limite em ticks do teste de carga e entered confirma entrada no estado esperado. As animações e colisões vêm dos bancos instalados. Para repetir a tabela de conexões da 0.39.7, use o USRDIR atualizado no lugar da árvore de recursos da base.

    python3 -B ps3/check_inputs.py branches397.tsv entradas.tsv > resumo.tsv
    cmp resumo.tsv summary397.tsv
