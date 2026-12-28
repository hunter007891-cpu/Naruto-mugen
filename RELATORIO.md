# Mugen Battle Clímax para PS3 HEN | 0.39.27

**Escolha um único arquivo** conforme a versão nas informações do jogo no XMB.

| Versão instalada | Download |
|---|---|
| 01.22 a 01.26 completa | [Patch 01.27 · 8,1 MB](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.27.pkg) |
| Versão anterior ou primeira instalação | [Jogo completo 01.27 · 590 MB](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.27.pkg) |

Feche o jogo, ative o HEN e instale pelo Package Manager do XMB. Confira **01.27** e **NMBC00039**. Pode instalar o completo por cima da instalação anterior. Não precisa apagar o jogo, usar multiMAN ou instalar os patches antigos.

## Correção e reprodução

Na 01.26, o ajudante 415 de Naruto Kid registrava um acerto no segundo ataque de Triângulo, mas o filtro de cancelamentos procurava o contato do corpo no estado 410. No teste com distância inicial de 120 unidades, o comando do Rasengan terminou no ciclo 29. A pausa de impacto acabou no 38. No ciclo 39 da 01.27 o lutador entrou no estado 1000 e consumiu os 500 de chakra. A 01.26 permaneceu em 410 e conservou os 500.

Para reproduzir com o controle padrão, use Naruto Kid normal em Treinamento. Com pelo menos 500 de chakra, aperte △ de perto e repita △ no primeiro contato. Quando o clone acertar, faça ↓ ↘ → + X com o oponente à direita ou ↓ ↙ ← + X com ele à esquerda. A defesa contra o clone impede esse cancelamento.

A versão nova consulta a parte do golpe que realmente acertou o adversário. O gerador helper_cancels.py extrai as condições de criação do ajudante de conexão 700 e os destinos CMD que admitem esse cancelamento. O código de combate confere perfil, estado do lutador, identidade e idade da parte, tipo de contato, custo e destino. A transição de Obito Rikudou de 2405 para 2415 é declarada em RikudouMode.cns quando o lutador entra em 2410. O ID original do ajudante continua 2405.

Os arquivos do PC e os bancos de sprites, áudio e combate da 01.26 foram mantidos. A atualização muda o executável, a identificação da versão e inclui os quatro bancos cumulativos para usuários da 01.22 em diante. Os comandos, o dano e as durações dos golpes não foram editados.

## Ensaios no computador com dados do pacote

Recompilei o simulador anterior e o atual com o mesmo teste e os mesmos dados de personagens. O teste de Naruto Kid contra Madara usa os comandos de controle desde o primeiro golpe. A sequência foi executada nos dois lados, com distância inicial de 80 a 200 unidades, em passos de 20. Nos testes negativos, o programa ajusta a energia, força a postura de defesa, afasta o rival ou omite o comando para isolar cada condição. Para a defesa, usei as três distâncias por lado em que o clone encontrou a caixa de defesa.

| Situação | 01.26 | 01.27 |
|---|---:|---:|
| Rasengan iniciado após o clone acertar | 0/14 | 14/14 |
| Rejeição com 499 de chakra | 14/14 | 14/14 |
| Rejeição contra defesa | 6/6 | 6/6 |
| Rejeição sem contato do clone | 14/14 | 14/14 |
| Nenhuma ativação sem comando | 14/14 | 14/14 |

**O cancelamento funciona, mas o dano seguinte não é garantido.** Nos 14 acertos, o alvo ficou livre da reação antes do impacto do Rasengan. Sem nova defesa, o Rasengan acertou após 71 ciclos, causou 120 de dano e iniciou uma nova contagem de acertos. O arquivo original define ground.hittime de 15 no ajudante 415, SuperPause de 30 com MoveTime de 30 e mudança do estado 1000 para 1001 no tempo 60. Mantive esses parâmetros. Ainda falta comparar o resultado com uma partida executada no Windows.

## Outros perfis

O segundo teste carrega a técnica de origem diretamente. Em seguida, aguarda colisão real no simulador e envia o comando do destino. Ele varre distâncias de 40 a 640 em passos de oito, até encontrar a primeira entrada válida por origem e lado. A execução da 01.26 produziu zero entradas. A 01.27 confirmou 16 transições em dez perfis nos dois lados, totalizando 32 entradas. Esse teste não comprova a sequência de botões até a técnica de origem nem o dano dos destinos.

| Perfil | Estado de origem → destino observado |
|---|---|
| Naruto Kid | 410 → 1000 |
| Sasuke Indra | 420 → 1900 |
| Hashirama e Hashirama Sennin | 410 → 1200 em cada perfil |
| Hiruzen | 420 → 1000 |
| Kimimaro | 420 → 1000 |
| Obito Rikudou | 2310, 2320, 2400 e 2410 → 3000 |
| Yagura | 210, 410 e 420 → 1200 |
| G6_Madara | 420 → 1000 |
| Madara | 220 e 420 → 1000 |

Das 25 regras emitidas, nove não produziram uma transição no ensaio. Cinco não têm técnica de origem correspondente no banco testado, incluindo Kakashi 410, Kabuto 410 e 2410, Konan 410 e Mecha Naruto 410. Shino 410 e Hiruzen 220 não registraram o contato necessário com o alvo do teste. Para Hashirama 320 e Tobirama 220, a duração da parte do ator termina antes da janela exigida no ajudante. A tabela não cobre toda a lógica do Helper 700, nem todas as expressões de estado e condições dos personagens. Pastas externas continuam com o leitor próprio.

## Regressão, compilação e instalação

Os resultados de 1.742 ensaios de entrada dos perfis 48 e 93, 132 finalizações, 26 registros de modos especiais e 139 perfis de movimento coincidiram com as tabelas da 01.26. O teste de identidade verificou 134 posições e rejeitou doze substituições de recursos. O conjunto ps3/check.sh passou, incluindo 1.608 padrões de comandos espelhados.

A compilação PSL1GHT produziu 841.428 bytes de código, 17.496 bytes de dados e 160.153.024 bytes de BSS. A reserva estática cresceu 64 bytes de BSS em relação à 01.26. A tabela de condições é constante e a checagem não precisa de alocação por quadro. Estes dados não medem o pico de memória do PS3.

Instalei o patch sobre a 01.26 e o pacote completo em diretório limpo no RPCS3 0.0.44-20769 com firmware 4.93. Em ambos os casos o instalador sem interface registrou sucesso e abortou ao encerrar o processo com código 134. O verificador conferiu os seis arquivos do patch e os 1.008 da instalação completa, além do EBOOT com 48 bytes de preenchimento zero em cada pacote. Os avisos de tamanho de 472 e 58.953 bytes conferem com os metadados e o preenchimento. O jogo foi iniciado separadamente.

Na instalação limpa, um ELF de diagnóstico compilado com os objetos PPU desta versão carregou e desenhou o primeiro quadro de 68 duplas, cobrindo 134 posições base, duas entradas extras e 29 mapas sem falhas. O tempo medido por dupla variou de 80,41 a 389,17 ms com mediana de 308,91 ms. Esse teste não mede a apresentação VS nem a duração total da partida.

## Gravação da partida

[Vídeo de 1 min 16 s com áudio e FPS](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Clone3927.mp4). A gravação vem do executável instalado pelo patch. Mostra abertura, menu, seleção, tela VS, treino contra Sasuke Kid, pausa, lista de golpes e volta ao menu. A primeira sequência começa em 00:32. O clone atinge o adversário e Naruto inicia o Rasengan com Sasuke no ar. O contador do HUD chega a 15. O vídeo foi codificado em H.264 a 1280 × 720 e 30 quadros por segundo, com áudio estéreo AAC. O controle foi emulado por teclado.

No trecho dos comandos da luta até a pausa, de 31,407 a 63,657 s, o RPCS3 informou 32 amostras com mínimo de 53,29 FPS, mediana de 60,03 e máximo de 60,43. O renderizador foi OpenGL por software em llvmpipe. Esses números não representam o desempenho em um PS3 físico.

Também repeti as 14 entradas positivas no simulador com Sasuke Kid. O Rasengan entrou em todas. No ensaio automatizado de Versus o contador recomeçou no primeiro dano do Rasengan, enquanto a gravação em Treinamento exibiu a continuação da contagem. Os testes usam posições iniciais e instantes de comando controlados e carregam os registros necessários à simulação. A gravação usa a partida completa e entradas em tempo real. A diferença de contagem permanece sem causa confirmada. Não há garantia de combo inescapável, equivalência quadro a quadro com o PC ou 60 FPS constantes. Esta versão não foi testada em Super Slim e DualShock 3 físicos.

## Rastreabilidade

[Fontes, registros e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.27.zip). O arquivo COMMIT identifica a revisão de código. A lista de arquivos está em alterados3927.txt e a reprodução em ps3/README.md. Consulte before.tsv e after.tsv para os cinco cenários contra Madara, sasuke.tsv para o segundo alvo e roster-before.tsv e helper-roster.tsv para a varredura dos perfis. Em continuity.tsv e sasuke-continuity.tsv as colunas representam lado, distância inicial, ciclos até o primeiro dano, dano total subsequente, contador no primeiro dano, saída do estado de reação antes do dano e ciclo de retorno ao repouso. O vídeo é acompanhado das amostras de FPS, horários dos comandos e imagens de conferência.

| Pacote | Bytes | SHA-256 |
|---|---:|---|
| Patch-0.39.27.pkg | 8.111.824 | `63164c4e97e03b69d44ad5122437ec0ebcec80df177f613a28ab55ffb1566bf7` |
| BattleClimax-0.39.27.pkg | 589.678.816 | `625b6e0e841ce47410250416536c5fa667716f53c48845c51f84865d7afa0f19` |
