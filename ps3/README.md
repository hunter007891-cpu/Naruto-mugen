# PS3 | 0.39.11

A atualização instala sobre a 0.39.10 em NMBC00039. Para reproduzir a 0.39.10 consulte o commit 81f46ab.

## Compilar o patch

Extraia o Fonte-0.39.11.zip em /workspace/Naruto-mugen, no Debian 13 x86-64. Use PSL1GHT, Python 3, Pillow, NumPy, zlib e GCC. Salve Recursos-0.39.zip e Recursos-Patch-0.39.11.zip na raiz do projeto e use diretórios de saída novos. A instalação do jogador exige apenas o PKG sobre a versão indicada.

    bash tools/setup.sh
    S=/workspace/scratch
    mkdir -p "$S/v39"
    unzip -o Recursos-0.39.zip -d "$S/v39"
    unzip -o Recursos-Patch-0.39.11.zip -d "$S/changes3911"
    ELF_ONLY=1 bash ps3/build.sh --reuse
    bash ps3/check.sh
    bash ps3/patch.sh

O instalador fica em /workspace/scratch/Patch-0.39.11.pkg e patchpath3911 indica a árvore da compilação. O ZIP de fonte inclui os fontes integrados em upstream, as licenças e os arquivos de evidência. Preserve a seleção e o controle padrão para repetir os vídeos.

## Verificar a instalação

No RPCS3 instale a base 0.39, a 0.39.8, a 0.39.9, a 0.39.10 e por último a 0.39.11. Com o emulador fechado, defina USRDIR para o diretório instalado. O caminho abaixo é o do ambiente de teste.

    USRDIR="$S/.config/rpcs3/dev_hdd0/game/NMBC00039/USRDIR"
    python3 ps3/check_install.py "$S/Patch-0.39.11.pkg" "$(cat "$S/patchpath3911")/build/pkg" "$USRDIR/.."
    bash ps3/check_identity.sh "$USRDIR"
    bash ps3/check_direct.sh "$USRDIR"
    bash ps3/check_impact.sh "$USRDIR"
    bash ps3/check_motion.sh "$USRDIR" impact >"$S/impact-run.tsv"
    cmp "$S/impact-run.tsv" after3911.tsv
    python3 -B ps3/compare_impact.py before3911.tsv "$S/impact-run.tsv"
    bash ps3/check_bound.sh "$USRDIR"
    python3 -B ps3/verify_overlay.py "$USRDIR" >"$S/readback.tsv"
    cmp "$S/readback.tsv" verify3911.tsv
    bash ps3/check_motion.sh "$USRDIR" pulse >"$S/beam.tsv"
    cmp "$S/beam.tsv" pulse3911.tsv
    bash ps3/check_motion.sh "$USRDIR" captures >"$S/regression.tsv"
    cmp "$S/regression.tsv" inputs3911.tsv
    bash ps3/check_chains.sh "$USRDIR" >"$S/free.tsv"
    bash ps3/check_chains.sh "$USRDIR" guard >"$S/guard.tsv"

## Regenerar os recursos da atualização

Use USRDIR da instalação 01.10 para o procedimento abaixo. ROOT é a pasta extraída do DirectX com chars e data. O ZIP de fonte fornece slots, tech3910.tsv, os resultados de comparação e os cabeçalhos gerados. As pastas originais ficam somente para leitura. O diretório temporário usa links para os bancos já instalados.

    set -e
    out=$(mktemp -d "$S/verify3911.XXXXXX")
    mkdir "$out/game"
    ln -s "$USRDIR"/* "$out/game/"
    python3 -B ps3/restore_hurt.py "$ROOT" "$USRDIR" "$out" <slots >"$out/hurt.tsv"
    for i in 111 121; do ln -sfn "$out/p$i.gz" "$out/game/p$i.gz"; done
    python3 -B ps3/impact_bank.py "$ROOT" "$USRDIR" tech3910.tsv "$out" <slots >"$out/impact.tsv"
    python3 -B ps3/bank_ids.py "$out/game" "$USRDIR/retreat.bin" tech3910.tsv "$out/profile.tsv" <slots >"$out/bank_ids.h"
    cmp "$out/impact_ids.h" ps3/impact_ids.h
    cmp "$out/bank_ids.h" ps3/bank_ids.h
    for f in impact3911.bin p111.gz p121.gz; do cmp "$out/$f" "$S/changes3911/$f"; done
    bash ps3/check_sources.sh "$USRDIR" "$ROOT" slots >"$out/cache.tsv"

## Gravar a comparação no RPCS3

Use tools/pulse.sh e tools/virtual.sh. Com Arcade destacado, rode WAIT_BOOT=3 bash ps3/capture.sh :0 1280x720 prefx na versão 01.10 e repita com impact na 01.11. Para a defesa, use WAIT_BOOT=9 bash ps3/capture.sh :0 1280x720 block antes de abrir a 01.11 com o cache da PPU pronto. Indique o número correto da tela virtual. Finalize com bash ps3/video.sh impact, bash ps3/video.sh block e bash ps3/compare_impact.sh antes de descartar os vídeos brutos.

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
