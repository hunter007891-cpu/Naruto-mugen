# PS3 | 0.38

Use os dois ZIPs da 0.38 juntos para recompilar com --reuse. O banco tech.bin da 0.37 é incompatível com esta versão.

## Compilação

No Debian 13 x86-64, use o diretório /workspace/Naruto-mugen. São necessários GCC, zlib1g-dev, Make, Git, FFmpeg, Python 3.11 ou 3.12, Pillow, NumPy e fonte DejaVu Sans Mono Bold. Execute na raiz da cópia de trabalho.

    bash tools/setup.sh
    bash ps3/check.sh
    bash ps3/build.sh

A conversão usa o RAR original /workspace/scratch/game.bin, identificado por evidencias/inventario.json. Depois de extrair os dois ZIPs juntos com os recursos prontos, é possível substituir a última etapa por:

    mkdir -p /workspace/scratch/v38
    cp -r release /workspace/scratch/v38/
    bash ps3/build.sh --reuse

O resultado fica em /workspace/scratch/v38/v38.gnpdrm.pkg. Para gerar apenas os binários sem PKG, use ELF_ONLY=1. Para testes de desenvolvimento use v38/build/v38.elf, processado pelo PSL1GHT, com os recursos instalados no diretório NMBC00038/USRDIR.

O script parte do Makefile de padtest e de rsxutil do exemplo graphics/cairo do PSL1GHT. A cópia de rsxutil.c remove o include não utilizado do Cairo. As fontes de apoio, licenças do SDK, GPLv3 e aviso da fonte de texto estão na pasta upstream do ZIP. Os direitos dos recursos originais permanecem com seus titulares.

## Captura no ambiente virtual

Após instalar o PKG e dispensar a tela inicial do RPCS3, execute em terminais separados:

    bash tools/pulse.sh
    PULSE_SERVER=unix:/workspace/scratch/pa/socket bash tools/virtual.sh --no-gui /workspace/scratch/.config/rpcs3/dev_hdd0/game/NMBC00038/USRDIR/EBOOT.BIN

Com o controle padrão, teclado emulado, perfil de teste e primeiro item ativo, passe a tela Xvfb impressa pelo segundo comando no lugar de :N. Para gravar a abertura, inicie capture.sh antes da execução do jogo em uma tela de número conhecido com o cache do RPCS3 já preparado. O roteiro seleciona Treinamento com Naruto Kid e Sasuke Kid no Training Field. Para gravar em 1080p, configure a saída do RPCS3 e a janela em 1920×1080, ajuste a tela do Xvfb para 1920x1080x24 e passe 1920x1080 como segundo argumento de capture.sh. Use um perfil de teste.

    bash ps3/capture.sh :N
    bash ps3/video.sh

A captura usa a saída isolada Game.monitor do PulseAudio. As amostras de FPS vêm do título da janela, em intervalos de aproximadamente um segundo. A taxa de gravação é separada da taxa de emulação.

## Conferência da versão 0.38

Após a conversão ou cópia dos arquivos do ZIP, execute `python3 ps3/check_assets.py /workspace/scratch/v38/release/USRDIR` com Python 3.12 e Pillow. O teste confere os limites de câmera e as imagens dos 29 mapas, os 134 pares de retratos, o tamanho dos clipes e os parâmetros de abertura de Madara vs 5 Kage.

A conversão completa deve partir do RAR. A opção --reuse consome os dados já convertidos. Não execute visuals.py duas vezes sobre as mesmas faixas, pois a entrada esperada é PCM de 16 bits e a saída usa G.711 µ-law.

Para testar os limites das caixas de ataque com GCC e zlib no host, execute os comandos a partir da raiz do ZIP.

    python3 ps3/check_all_contacts.py release/USRDIR
    python3 ps3/coverage_moves.py release/USRDIR <slots
    bash ps3/check.sh
    bash ps3/check_camera.sh release/USRDIR

Na raiz do ZIP, use o teste nativo abaixo para simular o elenco contra Madara e conferir os números da tabela. Para refazer a auditoria dos comandos, indique também a raiz extraída do jogo original, que contém chars.

    python3 ps3/check_roster.py release/USRDIR >resultado.txt
    python3 -B ps3/audit_routes.py "$root" release/USRDIR resultado.txt <slots >COMBOS.md

No Super Slim, use um sistema compatível com homebrew. Se o jogo voltar ao menu, confira a última etapa em `/dev_hdd0/game/NMBC00038/USRDIR/startup.txt`, se o arquivo existir.

## Conferência do pacote instalado

Após instalar a versão 0.38 no RPCS3, execute na raiz do projeto, ajustando o diretório do emulador se necessário.

    python3 ps3/check_install.py /workspace/scratch/v38/v38.gnpdrm.pkg /workspace/scratch/v38/build/pkg /workspace/scratch/.config/rpcs3/dev_hdd0/game/NMBC00038

A conferência compara os hashes de dados, PARAM.SFO e ICON0.PNG e contabiliza a tabela de entradas, nomes e preenchimento. Para EBOOT.BIN verifica a assinatura de formato e o comprimento após empacotamento. A inicialização deve ser testada separadamente.

### Testes de imagem e colisão da 0.38

Com os arquivos originais extraídos e o diretório USRDIR convertido, compare a forma infantil de uma cauda com a imagem sem a camada de chakra.

    python3 -B ps3/check_cloak.py /workspace/scratch/assets/* /workspace/scratch/v38/release/USRDIR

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
    python3 -B ps3/report_guard.py tech38.tsv livre.tsv guarda.tsv > CONEXOES.md

O ZIP inclui tech38.tsv, tests38.tsv e guards38.tsv. Use os últimos dois no lugar de livre.tsv e guarda.tsv para reproduzir a tabela sem repetir as lutas. O segundo argumento opcional de check_direct.sh é a pasta original do PC com chars e stages. O teste das pastas percorre os arquivos locais sem enviar dados.

### Movimento e golpes da 0.38

Com os dois ZIPs extraídos na mesma pasta, execute os comandos a partir da raiz.

    bash ps3/check_routes.sh release/USRDIR
    bash ps3/check_routes.sh release/USRDIR helpers
    bash ps3/check_routes.sh release/USRDIR barrage
    bash ps3/check_routes.sh release/USRDIR buttons > buttons.tsv
    python3 -B ps3/report_buttons.py slots buttons.tsv > BOTOES.md

check_routes.sh requer GCC, zlib e stdbuf. O teste das variantes usa as cinco entradas extras do banco. A tabela de botões usa as 134 entradas da base. A conversão integral requer o arquivo original. Para recompilar com os dados fornecidos, use --reuse. Os arquivos tech.bin, cancel.bin e poses.bin são específicos desta versão.

Para repetir a gravação complementar com as direções iniciais preservadas, use uma nova execução do RPCS3 e os comandos abaixo. O número da tela depende do Xvfb.

    bash ps3/capture.sh :0 1280x720 henge
    bash ps3/video.sh henge
