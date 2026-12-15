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
