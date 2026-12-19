# Mugen Battle Clímax 0.37 para PS3

[Pacote](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-37/BattleClimax-0.37.pkg) · [Gravação](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-37/Combate.mp4) · [Botões](BOTOES.md) · [Cancelamentos](CONEXOES.md) · [Especiais](ESPECIAIS.md) · [Arquivos](https://github.com/hunter007891-cpu/Naruto-mugen/tree/entrega-combate-37)

## O que mudou

O pacote NMBC00037 é independente da 0.36. Os comandos abaixo pressupõem o adversário à direita. Inverta as direções horizontais no outro lado. O modo Treinamento com chakra infinito facilita comparar os golpes.

| Naruto Kid | Comando | Chakra | Comportamento observado na simulação com os dados da build |
|---|---|---:|---|
| Kage Bunshin no Jutsu, 1100 | ↓↙← + X | 1.000 | No tick 35, entram três clones nas posições 60, 30 e −30 do CNS. Eles continuam depois da animação de Naruto. O teste também verifica remoção por contato e bloqueio de nova invocação enquanto estão ativos. |
| Kage Bunshin Assault, 1500 | ↓↙← + △ | 1.000 | O auxiliar 1501 usa a posição horizontal do alvo ao nascer. Acertou no tick 38 por 80, com impulso vertical de −10. Se o oponente sai da posição ou passa por cima, erra. |
| Bunshin Rendan, 1400 | ↓↘→ + △ | 1.000 | É a técnica dos dez clones descendentes. Usa uma faixa de tempo própria. |
| Uzumaki Barrage, 3100 | ↓ + □ | 2.500 | A abertura de dano zero precisa acertar. A 180 unidades do port, entraram os três auxiliares 3111, 3112 e 3113 e o final 3104. Foram 290 de dano. A 580 unidades, a sequência parou na abertura sem causar dano. |
| Naruto Ittai Rendan, 3200 | ↓ + △ | 3.000 | Surgem 54 pares, do tick 30 ao 295, em intervalos de cinco ticks. O personagem fica oculto durante 270 ticks, conforme ChangeAnim. A altura e a ação variam. Os testes registraram 174 e 204 de dano com as sementes usadas. |

A simulação usa os mesmos módulos C do combate, com alvo 100 e os dois sentidos. Os ticks correspondem à linha de tempo da técnica. As pausas de impacto podem aumentar a duração em tempo real. O vídeo registra uma sessão separada no RPCS3.

## Cobertura e limites

- O banco contém 617 rotas de especiais nos 134 perfis iniciais, 17 a mais que a 0.36. Nenhum par de pasta e estado importado na 0.36 saiu da lista. Há mais 21 nas cinco formas adicionais. Permanecem 454 candidatos pendentes na base, 24 nas formas e 53 ramificações de ataques normais. A contagem representa o subconjunto reconhecido pelo importador. Uma variante que divide o comando com uma rota já aceita pode ficar fora da contagem.
- Foram lidos 75.194 quadros de técnicas na verificação do banco. O teste estático com distância de 240 detectou contato em 472 rotas. Esse teste não move o alvo e não simula o ciclo autônomo de clones. O teste completo de auxiliares fica em helpers37.txt.
- Os 14 perfis de auxiliares geraram as quantidades previstas nas duas direções. Em 25 dos 28 pares de perfil e distância houve dano nos dois sentidos dentro da janela de 300 ticks após a invocação. Yamato e Deidara Edo não acertaram a 500 unidades e Itachi não acertou a 300. Esses resultados não bastam para diagnosticar erro de alcance sem comparar com o PC.
- Foram confirmados 638 pares de botões em 120 perfis. O teste de cancelamentos registrou 1.118 conexões contra alvo passivo e 769 sequências contínuas segundo o critério de CONEXOES.md. Cada uma foi verificada nos dois sentidos. Um contato isolado não comprova combo garantido.
- Das 134 entradas principais, 117 possuem a ação de dash terrestre, 101 a aérea e 109 o efeito AIR 7015 importado. O SFF v2 usa índices físicos para sprites ligados com identificadores repetidos. A AIR 100 do PC pode compartilhar sprites com o salto. A ação 110 tem precedência no ar quando disponível.
- A luta usa uma reserva de 40 entidades independentes por lado. Os quadros ficam compartilhados no banco de cada ator. O teto antigo de 16 perdia invocações na sequência de 108. O código limita a memória por banco e não aloca uma cópia do atlas por clone. Não houve medição de pico de RAM ou VRAM em console físico.

## Compilação e execução

Reutilizei o ambiente com PSL1GHT, compilador PPU, zlib, stb, dr_mp3, Python, Pillow, FFmpeg, Xvfb e RPCS3 0.0.44-20769 com firmware 4.93. Os bancos de poses, técnicas e cancelamentos foram gerados a partir dos arquivos fornecidos para PC. Os demais recursos partiram da base da 0.36. O empacotamento usou bash ps3/build.sh --reuse. O aviso do compilador sobre depth_buffer sem uso vem do exemplo gráfico do SDK. O ZIP do código inclui as fontes auxiliares usadas na compilação, logs, relatórios e instruções em ps3/README.md. O ZIP Recursos contém a árvore release para recompilar.

O RPCS3 instalou o PKG com 1.004 entradas. check_install.py comparou 998 arquivos de dados por SHA-256 e verificou a estrutura e o tamanho do EBOOT finalizado. O aviso de 58.290 bytes do instalador corresponde à soma de metadados e preenchimento do pacote. A execução partiu do EBOOT instalado em /dev_hdd0/game/NMBC00037/USRDIR.

## Gravação e desempenho

O vídeo tem 87,87 s, 1280 × 720, H.264 a 30 quadros por segundo e áudio AAC. As legendas mostram amostras da taxa informada pelo RPCS3 com OpenGL. Entre 40 e 82 segundos, 41 leituras deram média de 54,66 FPS e faixa de 22,70 a 60,62 FPS. O mínimo ocorreu por volta de 56 s, durante as ondas de clones. A fumaça se sobrepõe bastante nesse trecho. O objetivo de 60 FPS constantes continua pendente. A taxa do emulador inclui a carga de captura e não mede o desempenho de um Super Slim.

| Tempo aproximado | O que conferir |
|---|---|
| 00:14 a 00:32 | Menu, treino com super infinito, seleção de Naruto Kid e Sasuke Kid, carregamento |
| 00:42 a 00:44 | Kage Bunshin Assault e lançamento de Sasuke |
| 00:46 a 00:48 | Dash terrestre e aéreo com a trilha no ponto de impulso |
| 00:49 a 00:58 | Bunshin Rendan e ondas do Naruto Ittai Rendan |
| 01:04 a 01:09 | Uzumaki Barrage. Os clones aparecem, mas o contador fica em dois golpes nesta tentativa. O vídeo não comprova o final 3104. |
| 01:12 a 01:23 | Kage Bunshin, movimentação dos clones, carga e ataque |
| 01:23 até o fim | Pausa e retorno ao menu |

## Pendências de fidelidade

O ambiente executa um subconjunto do CNS. O estado 1150 de transformação dos clones em shuriken pelo segundo comando permanece fora do banco do Naruto Kid. Ainda faltam variantes com condições próprias, incluindo perfis de quatro caudas, KCM2 e Boruto time skip. A máquina de estados dos clones cobre os padrões reconhecidos nos arquivos. Não há equivalência comprovada para a ordem de sorteios, as reações especiais de cada clone, todos os sons, o tempo de cada efeito e as trajetórias do PC. As pastas extras lidas diretamente no PS3 ainda não recebem o mesmo suporte a helpers complexos dos bancos gerados.

Os próximos testes devem comparar com o PC a posição inicial e o ângulo dos acertos do 3113, verificar a cadência dos efeitos por personagem e medir a composição de fumaça no hardware. Esta versão foi testada no RPCS3 e em simulações C, sem teste direto no Super Slim.
