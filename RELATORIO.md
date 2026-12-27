# 0.39.25 | Onda de Zabuza e visibilidade na névoa

## Instalação no XMB

Ative o HEN e instale um único PKG pelo Package Manager. Confira NMBC00039, versão 01.25. Não é preciso remover o jogo ou usar multiMAN.

| Instalação atual | Arquivo | Bytes |
|---|---|---:|
| Base completa 01.22, 01.23 ou 01.24 | [Patch](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.25.pkg) | 8.059.168 |
| Anterior, incompleta ou primeira instalação | [Jogo completo](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.25.pkg) | 589.626.160 |

O patch inclui o executável, os metadados do XMB, os dois registros de Jiraiya da 01.23 e o novo registro de Zabuza. O pacote completo inclui também os 1.002 recursos base. Os dados da seleção Random e o carregamento clássico permanecem como na 01.24. Nenhum arquivo de configuração do jogador é instalado pelos pacotes.

## Alterações verificadas

O estado 2770 em Supers.cns usa a ação 3250, escala 3 e rotação de −25 graus. Antes desta atualização a conversão só conferia o ângulo. Agora o exportador gira cada imagem em torno do eixo de origem. Ele preserva os tempos e a geometria AIR dos 61 quadros e confere que a tabela de transições e as outras dez técnicas continuam iguais. A maior dimensão da textura exportada passou de 70 para até 82 pixels. Ainda há pixelização sob grande ampliação.

O auxiliar usa mistura aditiva integral até o tick 139. Entre os ticks 140 e 182 a contribuição de luz da onda passa a seguir o valor de 256 menos a idade do auxiliar. O brilho chega a 74/256 no último tick. Essa redução vem do CNS e independe do controle da névoa. O teste de combate confirmou 28 acertos de 10 e custo de 2.000 nos doze ensaios do especial, em seis distâncias e nos dois lados.

Em **Opções → Brilho da névoa** há quatro níveis. O padrão 100% mantém o peso original. Os níveis de 25%, 50% e 75% são uma opção de visibilidade adicionada ao port. Escolha **Salvar** para manter a preferência. O leitor importa as configurações anteriores e os controles dos dois jogadores. O arquivo salvo no formato novo não abre na versão anterior. O ajuste só atua no desenho da névoa. Não interfere em dano, defesa, tempo, som ou cancelamento.

A PPU reaproveita trechos horizontais da textura e evita somar áreas transparentes. A cobertura parcial continua individual. O teste local confrontou 180 combinações de recorte, ganho, espelhamento e escala com a fórmula por pixel. O caminho vetorial AltiVec foi executado no emulador. A compilação com PSL1GHT terminou sem avisos. O ELF tem 834.372 bytes de código, 17.416 de dados e 160.122.944 de BSS. O BSS não cresceu. O atlas de técnicas de Zabuza usa 9.353.952 dos 9.450.000 bytes reservados por lutador.

## Testes locais

- Os 1.742 testes de comandos, 132 casos de finalização e 26 registros de montaria e névoa coincidiram com os resultados da 01.24. Os testes de névoa verificam 1.250 ticks em oito cenários. As verificações de poses cobriram 326 quadros de corpo e 127 de movimento e carga.
- As 134 posições base passaram na verificação de identidade. Todas as onze tentativas de colocar registros válidos de outro lutador foram recusadas, inclusive a substituição do novo banco da onda.
- As imagens panorâmicas dos 29 mapas conferiram pixel a pixel com o decodificador de referência. O pico no espaço temporário compartilhado foi 9.397.249 bytes. A seleção aleatória foi exercitada 65.536 vezes em cada um dos dois tamanhos de catálogo.
- A comparação entre o leitor nativo e o exportador confirmou dimensões, eixos e cores visíveis de 1.493 sprites de Jiraiya, 1.439 de Jiraiya Sennin e 770 de Zabuza. O teste inclui 27 imagens grandes.

## Auditoria dos arquivos de personagem

O arquivo sff-tables.tsv do ZIP lista os caminhos declarados pelos DEF, resumos SHA-256 e contagens por pasta. Os 134 arquivos SFF base têm hashes distintos. O levantamento encontrou 133.428 chaves únicas dentro de suas respectivas pastas. Nos 128 SFF2 houve 7.754 vínculos numéricos. Os seis SFF1 entram apenas no inventário, sem o teste de duplicatas da versão 2.

Das 759 chaves repetidas em 80 arquivos SFF2, 159 apresentaram diferenças de imagem visível ou eixo em 55 pastas. O leitor nativo e o exportador selecionaram a mesma imagem e o mesmo eixo para as 759 chaves. Sakura e Sakura da Guerra têm quatro chaves divergentes cada. Jiraiya e Jiraiya Sennin também têm quatro cada. Zabuza e Obito Rikudou não têm duplicatas. Esse resultado elimina uma hipótese para estes dois últimos personagens. Ainda é preciso comparar no PC qual ação o personagem seleciona durante cada transformação e cada especial. A verificação não mede essa escolha.

## Instalação e gravação

No RPCS3 0.0.44-20769 com firmware 4.93, instalei a 01.24 e apliquei o patch. Em outro perfil, instalei o pacote completo diretamente. O instalador sem interface registrou sucesso e depois abortou ao encerrar, com código 134. O verificador independente confirmou os cinco arquivos do patch mais o EBOOT e os 1.007 arquivos do pacote completo mais o EBOOT. Os avisos de 407 e 58.888 bytes conferem com a diferença de tamanho de metadados e alinhamento. A instalação atualizada também passou na verificação SHA-256 dos 1.005 recursos.

O [vídeo da 01.25](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Duelo3925.mp4) mostra o EBOOT instalado pelo patch. São 86,9 segundos em H.264 a 1280 × 720 e 30 quadros por segundo com áudio AAC estéreo. A gravação contém o menu, a configuração a 25%, seleção, confronto, luta, lista de golpes e retorno ao menu. O roteiro usou teclas mapeadas no controle virtual do RPCS3 e o renderizador OpenGL llvmpipe. O vídeo traz o contador de FPS do emulador.

| Medição nas duas capturas | 01.24 | 01.25 |
|---|---:|---:|
| Fator da névoa | 100% | 25% |
| Área quase branca na névoa, mediana | 58,71% | 0,75% |
| Área quase branca nos seis segundos após o comando da onda, máximo | 95,04% | 89,52% |
| Amostras de FPS entre o comando da névoa e a pausa | 24 | 23 |
| FPS mediano nesse intervalo | 50,92 | 50,13 |
| FPS mínimo nesse intervalo | 23,86 | 21,69 |

O script check_mist_video.py amostra o vídeo cinco vezes por segundo em uma faixa de 1.280 × 480 pixels a partir da linha 140. Conta valores de cinza a partir de 245 em 255. A medição da névoa vai de 3,5 segundos após a ativação até o comando de água. A comparação ilustra o efeito do ajuste opcional em duas execuções. Não isola o desempenho do código nem reproduz o mesmo quadro do Windows. Ainda existe um clarão durante a onda. A mediana da gravação inteira foi de 46,87 FPS e o mínimo foi 8,10 FPS.

No perfil com o pacote completo, um ELF de diagnóstico separado reutilizou os objetos da mesma compilação. As 68 duplas chegaram ao primeiro quadro, cobrindo os 134 lutadores base, dois extras e 29 cenários. O tempo mediano de preparação e primeiro desenho foi 417 ms, com máximo de 637 ms no ambiente de teste em memória, sem a apresentação VS. O ensaio não mede o disco do console nem comprova uma partida inteira para cada dupla.

## Limites e reprodução

Ainda faltam testes no Super Slim e no DualShock 3 físico, comparação quadro a quadro com o PC e cobertura de todos os controladores CNS, especiais e transformações. Os testes não demonstram 60 FPS constantes nem o fim de todas as piscadas. A ação 9023 e o som S5,15 ausentes nos dados examinados de Jiraiya continuam sem substituições inventadas.

O [ZIP de fontes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.25.zip) traz o código integrado, os três registros de atualização, instruções em ps3/README.md, logs, tabelas dos ensaios e a lista de arquivos modificados em alterados3925.txt. Os hashes abaixo permitem conferir os downloads.

- Patch SHA-256 `8c0f2fdf916a50b34eead5997ebe00c515f8cd58531320f9fff9fc96d1e9a335`
- Completo SHA-256 `3bbd6453025ff36ff6dc971b2fa090d8973aad2d33e2b93564062306cf523878`
