# Port MUGEN para PS3

## Diagnóstico inicial

O repositório remoto começou vazio. O proxy respondeu HTTP 403 ao tentar abrir o Google Drive e baixar o projeto. O conteúdo e as permissões do arquivo continuam desconhecidos.

O FFmpeg está disponível. RPCS3, ppu-gcc e spu-gcc não foram encontrados no PATH. A máquina não expõe /dev/dri. É preciso validar o renderizador antes de interpretar métricas do emulador.

## Próximas verificações

1. Obter o pacote completo, calcular SHA-256 e inventariar personagens, estágios, telas, scripts e áudio. Identificar versão, resolução, frequência lógica e disponibilidade do código da engine.
2. Avaliar compatibilidade com PSL1GHT. Se houver apenas um executável de PC e dados, avaliar uma engine compatível e documentar divergências.
3. Comparar comandos, colisões, IA e tempo de animação com a referência. Medir memória, tempo por quadro e carregamento. Mapear o DualShock 3 e avaliar uso de RSX e SPUs com base nas medições.
4. Para cada build funcional, registrar o código e instruções, PKG com PARAM.SFO e ICON0.PNG, vídeo real do pacote instalado no RPCS3 com menu, seleção, carregamento e luta, e relatório com métricas e limitações.

Ainda não há build, teste de execução ou medição de FPS.

## Ambiente de compilação verificado

Na raiz do checkout em Debian 13 x86-64, execute `bash tools/setup.sh`, depois `source tools/env.sh` em cada terminal. O script usa /workspace/scratch para os arquivos locais. Os hashes SHA-256 e URLs estão em tools/downloads. O APT valida os índices Debian para libelf-dev, flex e bison.

A toolchain ps3dev com PPU GCC 13.2.0 e o PSL1GHT 045c225d compilaram o exemplo oficial samples/input/padtest em ELF PowerPC de 64 bits big-endian e SELF. A repetição do script terminou com sucesso. As ferramentas sfo e pkg estão instaladas. O exemplo testa o processo de compilação e não contém dados do jogo.

O RPCS3 0.0.44-20769-33afa21f respondeu a `cd /workspace/scratch && HOME=$PWD squashfs-root/AppRun --headless --version`. A sessão sem display X não permitiu validar a interface gráfica. O emulador emitiu aviso sobre o limite de memória bloqueada. Ainda não foram validados firmware, controles, vídeo ou execução de PKG.

A rede ainda bloqueia o Drive. Os domínios de visualização e download foram incluídos no rascunho do ambiente. O link do arquivo permanece fora do repositório.

## Validação gráfica e inventário

✔️ O RPCS3 abriu a janela de boas-vindas no Xvfb. Após a instalação, execute `bash tools/virtual.sh` para iniciar em tela virtual sem acesso TCP. O script imprime o número do display. O FFmpeg gravou [a interface inicial](evidencias/rpc-ui.mp4) em H.264, 1280×720, 20 quadros em 2 s. Houve aviso de captura X11. O ffprobe confirmou a contagem e o primeiro quadro foi decodificado e conferido. A taxa de captura de 10 Hz não mede o desempenho da emulação.

🟡 A tentativa de iniciar padtest.elf em modo headless parou com “Firmware is missing”. O proxy recusou o acesso à página da Sony e ao download do Drive (HTTP 403). O rascunho da nuvem inclui os domínios necessários para novas tentativas. A disponibilidade do arquivo continua desconhecida.

✔️ Para um arquivo ZIP, use Python 3.11+ e execute `python3 tools/inventory.py arquivo.zip > /tmp/inventario.json`. O inventário registra SHA-256, extensões, caminhos e tamanho descompactado declarado, sem validar o conteúdo binário. Um teste com dados sintéticos passou em `python3 -B -m unittest discover -s tools`, incluindo a rejeição de pacote sem SFF. O formato real ainda precisa ser confirmado.

❌ Sem dados do jogo ou firmware, ainda não há port funcional, PKG do jogo, vídeo de luta ou métricas de desempenho.
