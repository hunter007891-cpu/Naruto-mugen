# Mugen Battle Clímax para PS3 HEN | 0.39.31

**Escolha um único arquivo** conforme a versão nas informações do jogo no XMB.

| Versão instalada | Download |
|---|---|
| 01.22 a 01.30 completa | [Patch 01.31 · 8,5 MB](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.31.pkg) |
| Versão anterior ou primeira instalação | [Jogo completo 01.31 · 590 MB](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.31.pkg) |

Feche o jogo, ative o HEN e instale pelo Package Manager do XMB. Confira **01.31** e **NMBC00039**. Pode instalar o completo por cima da instalação anterior. Não precisa apagar o jogo, usar multiMAN ou instalar os patches antigos.

## Como testar a 01.31

- No Treino, com o adversário à direita, use **↓ ↘ → + △** com Sakura normal ou Sarada. O Shaanaro! custa 1.000 de chakra. Chegue perto e observe a preparação, o impacto e a reação do adversário. No vídeo, o primeiro acerto aparece por volta de **35 segundos**.
- Com Minato ou Minato Jonin, use **↓ ↘ → + □** a média distância com 500 de chakra. Agora os projéteis continuam em cena até a janela de acerto. Inverta as direções quando o rival estiver à sua esquerda.

A revisão recuperou dano em 11 especiais de nove personagens. Cinco das 786 rotas testadas seguem sem dano ou efeito confirmado. O relatório identifica cada uma.

[Vídeo do patch no RPCS3](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Sakura3931.mp4) · [Relatório técnico](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3931.md) · [Fontes, bancos e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.31.zip) · [SHA-256](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/SHA256SUMS)

## O que mudou desde a 01.30

✔️ O teste da versão anterior foi repetido com os mesmos 134 lutadores, 786 rotas, Madara como oponente e 13 distâncias, dos dois lados. Na 01.30, 706 rotas causaram dano em pelo menos uma distância. Na 01.31, foram 717. As 706 anteriores continuaram acertando. As 11 adições aparecem abaixo. Os nomes são os do levantamento do PC.

| Lutador | Estado | Técnica | Primeira atualização com dano¹ |
|---|---|---|---|
| Naruto Kid Uma Cauda | 18000 | Red Chakra Ball | 48 |
| Sakura normal | 1700 | Shaanaro! | 41 |
| Sarada | 1400 | Shaanaro! | 41 |
| Ino | 3100 | Ninpou Hyakka Ryouran | 44 |
| Minato e Minato Jonin | 1200 em cada pasta | Shuriken Kage Bunshin | 56 |
| Saiken | 3490 | Sansan | 48 |
| Saiken | 3495 | Kasoku Houmatsu | 190 |
| Chomei | 3495 | Chakra Cannon | 81 |
| Chomei | 3497 | Assault | 48 |
| Gedo Mazou | 3491 | Bijuudama | 150 |

¹ Menor contagem observada desde o início da sequência direcional, incluindo o comando. A contagem começa em 1. Ela inclui os ciclos de entrada e de espera do motor. A coluna não mede o tempo do executável de PC.

- Sakura e Sarada encerravam a primeira ação em 20 ciclos. O CNS reinicia a ação 1400 enquanto Time é menor que 30, muda para 1401 em 31 e permite o primeiro HitDef em 37. O novo registro mantém os 58 ciclos, os sprites e as caixas AIR de cada pasta. O contato inicial aplica a reação 425 e o tardio usa outro lançamento.
- O ajudante 1250 dos dois Minatos repetia uma animação de quatro ou cinco ciclos. Antes, o disparo sumia antes de sua ativação em 22. O novo relógio de voo mantém a janela, a aceleração quando o estado do pai chega a 53 e a velocidade de saída. Ino, Saiken, Chomei e Gedo Mazou também receberam regras de movimento e duração por ajudante.
- Naruto Kid Uma Cauda volta a ganhar altura no ciclo 31 e muda a velocidade a partir de 45. O movimento aéreo prossegue após sair do especial. Nenhum arquivo original da pasta chars foi modificado.

## Evidência dos testes

✔️ Na simulação nativa com dados instalados e verificação de comportamento indefinido, todas as 20.436 entradas chegaram ao estado solicitado e saíram dele dentro do limite do ensaio. Os acertos foram simétricos. Em 48 rotas houve pelo menos um primeiro acerto depois de o atacante sair do estado. O teste antigo de contato isolado a 240 unidades registrou 544 rotas nesta versão e 541 na anterior. As duas metodologias medem coisas diferentes.

✔️ Em 3.150 tentativas específicas, 60 rotas adicionais produziram o efeito observado pelo teste. Foram 21 contra-ataques ativados, 15 curas, 23 reações do alvo sem dano e uma névoa. Uma reação foi contada pela entrada do alvo em HURT. Isso não valida toda a duração ou os efeitos de cada estado.

✔️ Nas nove restantes, 5.616 tentativas cobriram 26 distâncias, os dois lados e 12 padrões de controle do rival, incluindo aproximação, afastamento, agachamento e saltos. Houve dano em Shikamaru 1300, Kabuto Sennin 3000, Kisame 1300 e Mecha Naruto 1100. Essas quatro são verificações adicionais. A correção de 11 especiais foi medida separadamente.

🟡 **Cinco rotas ainda sem dano ou efeito confirmado**. O comando iniciou o estado em todas elas. As dependências abaixo vêm da leitura dos arquivos de PC. A causa exata de cada falha no port ainda precisa ser isolada.

| Personagem | Estado | Dependência observada no CNS |
|---|---|---|
| Kankuro | 1400 | O ajudante 4300 usa a posição da marionete 4000 |
| Minato KCM | 1800 | O acerto do ajudante 1250 inicia 1801 antes da etapa 1802 |
| Sasori | 1100 | O ajudante 1150 depende da permanência do pai e da passagem a 1155 |
| Chiyo | 1200 | Os ajudantes 4300 e 1960 dependem das posições de duas marionetes |
| Obito Rikudou | 3200 | O contato de 3250 condiciona a transição para 3201 e o ajudante 3280 |

As cinco referências de combo de excluded.tsv constituem outra verificação. Não foi encontrado estado de ataque válido no ponto indicado para Kakashi, Kabuto (duas ocorrências), Konan e Mecha Naruto. Elas continuam fora da tabela de cancelamento. A regeneração dessa tabela e da lista de exclusões coincidiu com os dados anteriores.

✔️ Os testes de regressão incluíram 1.608 padrões de comandos, 1.742 ensaios de entrada por perfil, 1.668 contatos de recuperação com 762 recuperações aéreas, rejeição de 14 substituições de dados de outras pastas e verificação dos 29 panoramas. O teste da recuperação e os relatórios de continuidade da sequência não mostraram regressão nas comparações executadas.

## Instalação, vídeo e desempenho

✔️ PSL1GHT gerou o executável e os dois pacotes sem advertências de compilação no registro. O ELF principal tem 858.020 bytes de código, 17.584 bytes de dados e 160.253.504 bytes em BSS. A BSS não representa o consumo total de RAM ou de VRAM. O teste dos mapas mediu 9.397.249 bytes de pico na área compartilhada de leitura.

🟡 **RPCS3 0.0.44-20769 com firmware 4.93**. O instalador sem interface informou sucesso para o patch sobre 01.30 e para o pacote completo limpo. Nos dois casos, o processo de instalação abortou ao encerrar com código 134. O verificador conferiu os arquivos gravados, o preenchimento do EBOOT e a diferença de tamanho atribuída a metadados e alinhamento. As duas instalações produziram EBOOT idêntico e diferente do executável da 01.30. A advertência é do processo de instalação.

✔️ A captura usa o EBOOT instalado pelo patch. São 73,23 segundos em 1280 × 720, H.264 a 30 quadros/s, com áudio AAC estéreo. Mostra menu, seleção, carregamento, luta, pausa, lista de golpes e saída. Entre o primeiro deslocamento e a pausa, a janela do RPCS3 apresentou 26 amostras de 46,21 a 60,59 FPS com mediana de 59,30 FPS em OpenGL por software (llvmpipe). Na instalação limpa, o ELF de diagnóstico carregou e desenhou o início de 68 confrontos em 29 mapas, com zero falhas. Não foram partidas completas.

❌ Não houve validação em PS3 físico ou comparação quadro a quadro com o PC. Esta amostra cobre as 786 rotas direcionais já cadastradas no banco do port. Não comprova equivalência integral dos personagens, funcionamento de todos os comandos externos, combos e efeitos ou estabilidade contínua a 60 FPS.

## Auditoria e reprodução

O ZIP inclui o identificador do commit, alterados3931.txt, os seis bancos, o fonte da compilação e os registros de testes. Consulte ps3/README.md para compilar e repetir os ensaios. before.tsv corresponde à 01.30. after-range.tsv, response.tsv e moving.tsv registram as três séries da 01.31. Os dados de alcance usam semente fixa e vida elevada para observar a sequência sem KO. ranges.log resume os resultados. O vídeo e os testes em C são evidências separadas.
