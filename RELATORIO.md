# Mugen Battle Clímax 0.35 para PS3

[Instalador](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-35/BattleClimax-0.35.pkg) · [Vídeo](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-35/Combate.mp4) · [Combos testados](CONEXOES.md) · [Especiais por pasta](ESPECIAIS.md) · [Downloads](https://github.com/hunter007891-cpu/Naruto-mugen/tree/entrega-combate-35)

## O que a versão reproduz

O compilador consulta os arquivos do jogo fornecido pelo usuário. A base de 134 perfis é pré-processada. Cada perfil tem pelo menos uma técnica com animação e dados ofensivos carregados. As pastas novas podem ser abertas diretamente no PS3 com suporte mais limitado. Os comandos de controle são atalhos do port. Os testes medem o comportamento do port sem demonstrar equivalência quadro a quadro com o MUGEN do PC.

| Medida | 0.34 | 0.35 |
|---|---:|---:|
| Técnicas no banco | 391 | 577 |
| Perfis com técnicas | 111 | 134 |
| Técnicas candidatas pendentes | 656 | 501 |
| Regras de cancelamento | 1.125 | 1.206 |
| Perfis com regras | 106 | 113 |
| Pares com acerto nos dois sentidos contra alvo parado | 744 | 1.065 |
| Pares contínuos nos dois sentidos contra defesa após o primeiro acerto | 11 | 744 |
| Perfis com pelo menos um par contínuo | 8 | 102 |

### Alterações

- O compilador segue os arquivos do DEF, conserva a primeira definição de estado em duplicatas e considera os comandos humanos do arquivo IA.cns nos perfis gigantes. Doze perfis gigantes têm 46 técnicas no conjunto gerado. O tratamento de variáveis de transformação ainda é parcial.
- O ataque pode suspender a reação do defensor e o relógio durante SuperPause, respeitando movetime e a proteção inicial nos casos suportados. As pausas de impacto dos dois jogadores são distintas. A colisão consulta a caixa vulnerável do quadro atual e considera deslocamentos da animação.
- A ponte interpreta alguns intervalos de tempo, repetições e mudanças de velocidade. No Bunshin Rendan do Naruto Kid, o estado 1400 gera dez chamadas do auxiliar 1420. A flecha do Sasuke The Last usa auxiliares de queda. Chamadas de auxiliar não equivalem necessariamente a acertos. Há suporte parcial ao escurecimento e à composição AIR.
- O banco limita a 128 partes por técnica e 9 milhões de bytes de dados gráficos por lado. O compilador compartilha imagens repetidas. Dos 134 perfis, 119 usaram limite de 112 pixels, 13 de 80 e dois de 56 na maior dimensão dos sprites das técnicas. A redução evita parte das perdas por memória e pode reduzir a nitidez. Não houve medição do pico de RAM e VRAM no console.

### Como repetir

No treino com chakra infinito, use o adversário à direita e complete o comando durante o contato. Inverta as direções no outro lado.

| Personagem | Abertura | Comando | Observação no teste |
|---|---|---|---|
| Naruto Kid | X | ↓↘→ + △ | Bunshin Rendan contínuo a 260 unidades |
| Naruto Kid | △ | ↓↘→ + △ | Bunshin Rendan contínuo a 180 unidades |
| Naruto Kid | X | ↓↘→ + X | Rasengan acerta o alvo passivo a 180, sem continuidade confirmada |
| Sasuke War | □ | ↓↘→ + X e △ juntos | Susanoo Arrow contínuo a 300, custa 3.000 |

O teste em C usa o alvo de índice 100, três aberturas, chakra cheio, dois lados e distâncias de 100 a 380 em passos de 40. Para cada par basta uma distância positiva por lado. Ao defender, o alvo deve continuar em reação sem bloquear e o contador deve alcançar dois. Cada TSV traz 2.952 linhas de dados, inclusive falhas. A amostra cobre os perfis com regras e as técnicas do banco. O conjunto de comandos mudou entre versões. Uma combinação de abertura e técnica conta uma vez, mesmo se funcionar em várias distâncias.

Os testes locais passaram para limites de catálogo, guarda, comandos simultâneos, pausa, colisões espelhadas, troca de estado e leitura do banco. Foram lidos 69.589 quadros e 436 das 577 técnicas atingiram o alvo estático a 240 unidades. Em 113 perfis, 525 entradas terrestres corresponderam às regras de cancelamento. Das combinações testadas, 1.170 iniciaram a técnica nos dois sentidos e 744 mantiveram a reação contra defesa, com 307 técnicas distintas. Consulte unit35, bank35, tech35.tsv, cancel35.tsv e gen35d no ZIP do fonte.

## Instalação e gravação

Reutilizei o ambiente com GCC PPU, PSL1GHT, zlib, stb, dr_mp3, FFmpeg, PulseAudio e RPCS3 0.0.44-20769 com OpenGL e firmware 4.93. O título NMBC00035 é separado do NMBC00034. O RPCS3 confirmou a instalação. O aviso de diferença de 58.238 bytes corresponde à tabela, nomes e preenchimento do pacote. check_install.py contou 1.003 entradas, verificou 997 arquivos idênticos e conferiu o formato e tamanho de EBOOT.BIN. O jogo abriu pelo executável instalado.

Copiei G6_Naruto_Kid e TrainingField com música para os diretórios de expansão da instalação. O jogo reconheceu o nº 137 na página 2, exibiu o retrato 9000,1 e iniciou a luta. pastas.log registra a abertura dos arquivos locais, inclusive CMD, CNS, AIR, SFF, SND e MP3. Essa verificação confirma leitura e entrada na luta. Não mede a execução de todos os scripts. Retirei os extras de teste antes de gravar a versão padrão.

Combate.mp4 contém 80,77 segundos em 1280 × 720, H.264 a 30 FPS e áudio AAC. O treino com Naruto Kid e Sasuke Kid inclui abertura, seleção, carregamento, clones a partir de 40 s, Rasengan, pausa, invocação e retorno ao menu. As legendas mostram amostras do título da janela do emulador. Entre 39 e 56 segundos, 16 amostras variaram de 36,67 a 60,66 FPS com média de 57,08. A taxa do vídeo e a taxa da emulação são independentes. As teclas e medições estão em steps35.txt e amostras35.txt. Não há medição desta versão em Super Slim físico.

## Pendências e perdas conhecidas

O conjunto de 1.078 candidatas é apenas a parte identificada pelo compilador. Há 501 pendências nessa lista. Técnicas com condições de forma, mudanças de estado condicionais, agarrões, comandos aéreos, alvos externos e auxiliares complexos ainda podem falhar. Alguns projéteis prendem o atacante na ação ou desaparecem com a interrupção. IA, vozes, entradas, efeitos e cortes de animação exigem comparação adicional. Os atalhos e os limites de tamanho impedem afirmar igualdade com o PC.

Comparando pasta e estado com a 0.34, entraram 198 técnicas e saíram 12. Os arquivos do PC permanecem intactos. A nova seleção de estados, filtros de forma e validação de trilhas não conservaram as seguintes entradas no banco executável.

| Pasta | Estados ausentes da 0.35 |
|---|---|
| G6_Sasuke_The_Last | 3000 Amaterasu e 3100 Tsukuyomi |
| Hagoromo_Otsutsuki | 3900, 10003, 11001, 12002, 13003 e 14003 |
| Boruto time skip | 7770 |
| kawaki | 1200 e 3100 |
| naruto_1_cola | 1200 |

Prioridades de validação são recuperar esses estados na forma correta, comparar tempos de impacto com o PC, separar o ciclo dos projéteis do dono e medir memória e latência no console. Veja também a [arquitetura e os testes de console](ARQUITETURA.md).
