# 0.39.22 | Entrada na partida no PS3 HEN

**[Baixar BattleClimax-0.39.22.pkg](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.22.pkg)** · [Partida com Random](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Sorteio3922.mp4) · [Fonte, registros e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.22.zip)

Feche o jogo, ative o HEN e instale pelo Package Manager do XMB. Confira a versão **01.22** e o ID **NMBC00039**. O pacote completo serve para instalar do zero ou atualizar a instalação existente. Não apague o jogo e não instale os patches antigos depois dele. Não é necessário usar multiMAN.

- Tamanho — 582.057.632 bytes
- SHA-256 — `3a702e87955c120c96848e6f40ecdfff90dce124bc5047ae3d7d6089a39004e8`

## Diagnóstico e correção

O relato foi de uma parada na tela de confronto após escolher Random. As versões anteriores dependiam da presença dos dados de vários pacotes. Ao entrar em uma luta, o programa consultava até nove arquivos adicionais por tipo de banco e por jogador. O trabalho de cada lutador inteiro ocupava uma única atualização. Durante essa chamada, a tela e o controle ficavam sem atualização. Não foi possível determinar à distância qual operação bloqueou o Super Slim.

A 01.22 reúne os recursos instaláveis em um único PKG. Cada um dos dois bancos consolidados contém 139 registros, incluindo as formas extras. O exportador conferiu o CRC, o limite de tamanho e a descompressão dos 278 fluxos antes de copiar os bytes originais. A leitura usa diretamente tech.bin e cues.bin. Os arquivos antigos podem permanecer no HDD sem interferir na busca. Não há alteração de dano, tempo de golpe ou paleta nesta correção. A lista de 1.002 recursos e seus hashes fica em ps3/assets3922.sha256. Repeti a consolidação a partir da instalação limpa e obtive os mesmos recursos.

Dividi a entrada de cada jogador em oito leituras. A tela indica perfil, golpes, poses, sons e efeitos, comandos, sprites, jutsus e retrato. O loop consulta o controle e atualiza o áudio entre as leituras. O identificador resolvido pertence à carga em andamento. A próxima etapa só pode executar na ordem correta. O jogo continua a validar as identidades e volta à seleção de mapa ao detectar erro. O botão de voltar cancela entre etapas. Uma leitura de disco que não devolve o controle ao processo ainda pode bloquear a execução.

## O que rodei

**PKG publicado.** Compilei com PSL1GHT sem avisos do compilador e instalei em uma pasta limpa do RPCS3 0.0.44-20769, firmware 4.93 e OpenGL por software llvmpipe. O instalador sem interface registrou sucesso e depois encerrou com código 134. O aviso de 58.675 bytes corresponde a metadados e alinhamento. O verificador confirmou 1.004 arquivos idênticos e o EBOOT.BIN com 48 bytes de preenchimento zero. Baixei o PKG do GitHub e comparei com o original byte a byte.

**Gravação do jogo.** O Random escolheu Sasuke Kid CS2 (12), Pain (76) e 5 Kages Meeting (23). A gravação mostra menu, seleção, carregamento, luta, pausa e retorno ao menu. O vídeo tem 67,2 s, 1280 × 720, H.264 a 30 quadros/s e áudio estéreo AAC. Entre 33 e 52,5 s, as 19 amostras do contador do emulador indicaram mediana de 58,17 FPS e mínimo de 33,85. O vídeo usa os valores medidos pelo RPCS3. Não houve medição de FPS no console.

**Teste separado no RPCS3.** O programa de diagnóstico usa os objetos da mesma compilação, com uma entrada própria para carregar pares de personagens, preparar o mapa, desenhar o primeiro quadro e liberar a luta. O primeiro ensaio usou por engano o ELF anterior ao processamento de ligações do PSL1GHT e parou antes do teste. Corrigi o roteiro para usar o arquivo preparado da pasta build. O ELF de diagnóstico não está no PKG.

| Verificação | Resultado |
|---|---|
| Instalação limpa, load-test.tsv | 68 de 68 duplas carregaram, 134 lutadores base e dois extras distribuídos pelos 29 cenários |
| Leitura e primeiro quadro no diagnóstico | Mediana de 324 ms e máximo de 451 ms, com arquivos em memória no host. Exclui a apresentação do confronto e o tempo real de HDD |
| Cópia de teste sem h0.gz e s1.jpg, recovery.tsv | Uma falha de retrato e três do mapa ausente, como esperado. As 64 duplas válidas carregaram |
| Testes nativos de panorama | 29 de 29 comparações idênticas por pixel. Pico de 9.397.249 bytes no espaço temporário compartilhado |
| Seleção e identidade | 65.536 sorteios por configuração em catálogos de 134 e 161 lutadores. As oito substituições de registros por dados de outro lutador foram rejeitadas |
| Regressão da 01.21 | As tabelas de 1.742 entradas, 132 finalizações e 16 casos de montaria e névoa permaneceram idênticas |

A compilação tem 831.964 bytes de texto, 17.440 de dados e 158.662.912 de BSS. O BSS permaneceu igual ao da 01.21. O tamanho do PKG não representa a memória alocada em uma partida.

## Arquivos e limites

As mudanças estão no carregador de fight.c e fight.h, na atualização de main.c, menu.h e view.c, na leitura de tech_runtime.h e cue_runtime.h, na consolidação e no empacotamento. O ZIP inclui alterados3922.txt com a relação completa, COMMIT, os fontes integrados em upstream, os testes e os registros. As instruções de recompilação estão em ps3/README.md.

A gravação usa o executável distribuído. O teste por duplas cobre o início das lutas, sem esgotar todas as combinações, modos ou comandos. O teste de arquivos ausentes usa uma cópia separada da instalação do emulador. A causa específica no hardware ainda precisa de confirmação. Caso a versão 01.22 pare, uma foto com P1, P2, mapa e a última etapa visível permite localizar a leitura sem abrir o gerenciador de arquivos.

Continuam os limites de compatibilidade de golpes e efeitos descritos no [relatório da 01.21](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3921.md), incluindo os estados adicionais de montaria, a intensidade da sobreposição de névoa com água e as piscadas de cor ainda sem causa confirmada.
