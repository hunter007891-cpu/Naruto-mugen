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
