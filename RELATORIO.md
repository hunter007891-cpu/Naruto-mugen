# Mugen Battle Clímax 0.28 | NMBC00028

## Entrega e revisão

[Downloads no GitHub](https://github.com/hunter007891-cpu/Naruto-mugen/tree/entrega-combate-28) · [Arquitetura e checklist](ARQUITETURA.md) · [Compilação](https://github.com/hunter007891-cpu/Naruto-mugen/blob/main/ps3/README.md)

✔️ A pausa agora tem apenas Continuar e Sair, com destaque amarelo. Foram removidos o guia e o tutorial automático. Os comandos continuam documentados fora da luta. A revisão separou o sorteio da primeira vaga adicional, corrigiu a contagem do tempo, ajustou a espera da entrada e incluiu os resultados, a queda, o placar e a tela de vitória. A versão usa um ID separado para manter a instalação anterior.

✔️ A compilação reutilizou o ambiente PSL1GHT, toolchain PPU, zlib, stb_image, stb_vorbis, RPCS3 0.0.44-20769, OpenGL, Xvfb, PulseAudio e FFmpeg já configurados. A base convertida anterior foi reaproveitada com os recursos de vitória. O comando bash ps3/build.sh --reuse produziu o PKG com PARAM.SFO e ICON0.PNG. A instalação registrou aviso de 55.007 bytes. check_install.py conciliou essa diferença com metadados e alinhamento e verificou os 966 arquivos, totalizando 100.587.425 bytes idênticos.

✔️ Combate.mp4 mostra a instalação em execução a 1280 × 720, com seleção, carregamento, pausa, sequência de cinco golpes e retorno. A média de dez amostras do título do RPCS3 entre 43 e 53,5 s foi 60,13 FPS. A captura tem 30 quadros por segundo. A legenda mostra o valor amostrado pelo emulador. Essa janela curta não mede o pior caso nem o desempenho no Super Slim.

✔️ O segundo teste usou duas pastas adicionais após instalar o pacote. O primeiro retrato exibiu a folha inteira. O conversor passou a aplicar os eixos do sprite 9000,1 e o recorte do HUD 9000,95. O novo teste confirmou a correção. As duplicatas de teste ficaram fora do PKG. A leitura da árvore original identificou 163 entradas embutidas entre mapas e lutadores.

✔️ Os testes no computador cobriram 10.440 amostras de câmera em 29 arenas, 1.162 registros de golpes, 3.502 pares de limites espelhados, 3.454 clipes não vazios, 59 projéteis e 209 efeitos temporizados. Esses números medem cobertura dos recursos convertidos. Não demonstram equivalência integral. Os testes de catálogo usam metadados sintéticos nos limites.

🟡 A ponte ainda exige preparação no computador. O combate legado seleciona uma parte dos estados originais e ainda possui regras específicas. A preservação integral de comportamento, vozes, paletas e animação dos mapas continua pendente. O próximo passo técnico é executar os controladores e expressões originais isoladamente e comparar trajetórias, tempos, sons e dano com a referência. Falta também validar esta versão no console físico.

---

## Histórico anterior à revisão

# Mugen Battle Clímax 0.27 | NMBC00027

## ✔️ Downloads e demonstração

- [Instalador de PS3](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-27/BattleClimax-0.27.pkg)
- [Captura do RPCS3 com FPS](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-27/Combate.mp4)
- [Código, scripts, bibliotecas usadas no build e recursos convertidos](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-27/Fonte-0.27.zip)
- [Guia completo de sequências por personagem](SEQUENCIAS.md)

O vídeo do Drive foi baixado e identificado como MP4 de 35 min 39 s. Examinei amostras da seleção e da tela VS no início, da carga de chakra por volta de 4 min 10 s e dos efeitos e invocações durante as lutas. A análise por amostragem não confirma os comandos internos ou a contagem exata de frames.

## ✔️ Combos e controles

A versão anterior desenhava duas combinações fixas de botões no guia. Agora Start → Guia de golpes abre a página de combos da forma em uso. Cima e baixo paginam, esquerda e direita alternam o lutador e Triângulo mostra os golpes. O menu usa os botões configurados. Veja a [captura do guia](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-27/Guia.png).

O código prioriza ligações já importadas e permite novas continuações de curta distância entre ataques existentes. Acrescentei um avanço máximo de 40 unidades em continuações terrestres próximas e uma janela mínima de reação para encaixar o golpe seguinte. Chomei tem recuo reduzido nos dois primeiros acertos de Quadrado. Isso altera o equilíbrio. As ligações adicionais e os nomes portugueses são adaptações do port.

O programa find_chains.c usa a fila de comandos e colisões da luta, com Madara parado em até 30 posições, nos dois sentidos. Ele exige novo contato para cada ação e manutenção do estado de reação do adversário. A tabela traz uma distância inicial válida por sequência, testada de 100 a 680 em passos de 20. O teste aciona o próximo comando no impacto. Não garante execução em qualquer distância, defesa, velocidade ou adversário.

Foram 44 sequências de botões distintas, com 804 ocorrências de três ações e 1.863 de quatro entre 134 seleções e uma forma adicional. São 2.667 combinações de forma e sequência. A lista inclui sequências já possíveis na 0.26 e as novas. Ashura tem 32 opções e Naruto criança com uma cauda tem 15. Orochimaru da guerra, Chocho, Saiken, Kurama e Kurama Chakra Mode têm só uma sequência validada cada.

## ✔️ Tutorial e transformação

No primeiro início, a luta de treino com Naruto e Sasuke crianças ensina movimento, salto, defesa, carga, sequência e Rasengan. Select pula o treino. O marcador tutorial.dat é gravado ao sair. A gravação mostra a primeira parte e a saída antecipada. Os textos do tutorial usam a configuração padrão.

Tobi gasta 3000 de chakra ao segurar R2 e apertar Triângulo. Testei a [forma inicial](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-27/Tobi.png) e o [Serious Mode](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-27/Serious.png) no RPCS3. O conversor importa poses 15000 e ataques 15200, 15210, 15300 e 15310. Muro e Izanagi utilizam os estados finais 18291 e 18103. O contra-ataque e a cena completa de Izanagi continuam pendentes. A forma reutiliza retrato e sons de Tobi.

## 🟡 Som, cenário e formação

Importei sons de carga de 116 seleções e trechos adicionais de voz para 35 especiais e 32 supers. O mixer toca a voz em paralelo com o efeito do golpe. A carga ganhou os anéis do AIR 7014 do Naruto infantil nas poses disponíveis. Os supers diretos pagos escurecem o fundo nos 22 primeiros ticks. Essa transição não inclui todas as cutscenes.

O novo conversor avalia quadros de ações e velocidade dos fundos em cinco instantes separados por seis ticks. Ele reserva cerca de 633 KiB para diferenças de luminosidade em baixa resolução, sem carregar cinco panoramas completos. A amostragem detectou movimento em 13 dos 29 cenários. A reprodução usa um ciclo curto. As demais arenas continuam com panorama estático e câmera móvel. Parallax completo, partículas e cores animadas precisam de trabalho adicional.

Arcade e Versus permitem Solo, Duo e Team. O jogador escolhe uma formação de um, dois, três ou quatro integrantes por lado. O próximo entra após o nocaute. Ainda não há dois lutadores ativos por lado.

## ✔️ Empacotamento, testes e desempenho

Usei a instalação existente de PSL1GHT, ps3toolchain, zlib, stb, GCC, Python 3.12, Pillow, NumPy, FFmpeg, PulseAudio e Xvfb. Compilei o executável e gerei o PKG com PARAM.SFO e ICON0.PNG a partir da pasta release atualizada. As instruções do ZIP estão em ps3/README.md.

O RPCS3 0.0.44-20769, firmware 4.93, confirmou a instalação. O processo sem interface abortou ao encerrar o instalador. A verificação independente encontrou 965 entradas, 963 arquivos idênticos por SHA-256 e o SELF instalado com cabeçalho e comprimento válidos. Os 54.789 bytes do aviso correspondem aos metadados e alinhamento. Iniciei o EBOOT instalado em 1280 × 720 com OpenGL.

O vídeo H.264 com áudio AAC tem 99,03 segundos e 30 quadros por segundo. As legendas usam 98 leituras positivas da janela do RPCS3, mediana 59,97 FPS e mínimo de 2,90 na inicialização. De 48 a 97 segundos, incluindo guia e reinício, as 49 amostras variaram de 56,91 a 60,87 FPS, com mediana 60,01. O áudio da captura teve média de −21,8 dB e pico de −5,1 dB. Não medi o desempenho no console físico.

Os testes nativos verificaram navegação, equipes, paginação, guarda, cancelamento, salto e 3.502 pares espelhados de limites de contato. A simulação não substitui a inspeção visual de todos os personagens.

## ❌ Pendências do pedido abrangente

Continuam pendentes a revisão visual completa das formas, Rasengans das demais versões, revisão do alcance da mão e do gancho com clones, variações de ataques aéreos, marionetes, invocações temporárias, Susanoo na defesa, puxões com efeitos, auras individuais, cortes e fogo contínuo em todas as variantes. Também faltam vozes e efeitos específicos de cada estado, balanceamento individual, demais especiais e ultimates, finais com cenas e falas, revisão da escala original dos mapas, paridade com o MUGEN e validação desta versão no Super Slim. A tabela de golpes diretos das 134 seleções ainda registra 51 com especial e 41 com super.

## Histórico da 0.26

# Mugen Battle Clímax 0.26 | NMBC00026

## ✔️ Entrega e testes

O [pacote](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-26/BattleClimax-0.26.pkg) instala uma versão separada da 0.25. A [gravação](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-26/Combate.mp4) de 80,2 s mostra a abertura, o menu, a escolha de personagens, a tela VS, a luta de treino, o guia e o Barrage com clones. Aos 68 s, os clones aparecem junto ao oponente no ar.

Reutilizei PSL1GHT, ps3toolchain, zlib, stb, FFmpeg, PulseAudio, Xvfb e RPCS3 0.0.44-20769 com firmware 4.93 e OpenGL. Extraí do arquivo do jogo os MP3 dos cenários. O build incorpora o decodificador stb_vorbis da revisão já usada para stb_image. A conversão de vozes requer Python 3.11 ou 3.12 com audioop. O [ZIP](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-26/Fonte-0.26.zip) contém release com os recursos convertidos. Consulte ps3/README.md para compilar com --reuse.

O instalador sem interface registrou sucesso e abortou durante o encerramento no fixed_typemap. O aviso de 52.987 bytes foi conferido com check_install.py. Esse valor corresponde aos metadados e alinhamento do pacote. São 933 entradas, 931 arquivos comparados por SHA-256 e executável SELF validado separadamente. Iniciei o EBOOT instalado no disco virtual. O registro de inicialização confirmou 1280 × 720.

A janela do emulador forneceu 79 amostras positivas, com mediana de 59,92 FPS e mínimo de 4,59 na inicialização. Entre 33 e 79 segundos, incluindo pausa e reinício, 45 amostras ficaram entre 53,38 e 60,41 FPS, mediana 60. O vídeo foi capturado a 30 quadros por segundo com áudio AAC, média de −22,1 dB e pico de −4,7 dB na captura. Estes dados não medem o Super Slim físico.

## ✔️ Combate

- O teste test_flow.c confirma quebra após cinco impactos defendidos, recuperação após 90 ticks, cancelamento em especial durante a pausa de impacto e salto para perseguir um lançamento. A velocidade padrão corresponde a 60 ticks por segundo. Pausas de impacto e outras velocidades alteram o tempo real.
- O conversor usa o corpo do Naruto infantil e a caixa AIR do helper do Rasengan. A esfera foi redimensionada e posicionada na mão. No teste com distância inicial de 800, o dano foi 98 na forma normal e 118 com uma cauda nos dois sentidos. O normal perdeu o Odama da transformação. O Barrage continua separado e encadeia o gancho com os clones.
- Sasuke criança com marca usa o estado 17000 e AIR 17050 no Chidori negro. Minato jounin usa as variantes 15000 disponíveis e a preparação 17300. Minato jounin e Hokage se deslocam após acertar a kunai sem defesa.
- Os projéteis usam 70% da velocidade anterior, ou 50% no caso do Kakashi adulto da casa 28. O corte de Mifune atravessa o alvo com um acerto. A bola de fogo do Itachi Edo pode acertar três vezes com intervalo de sete ticks. O deslocamento do Orochimaru foi reduzido em 25% e a animação de ataque avança em três de cada quatro ticks.

## 🟡 Cobertura e adaptações

A verificação nativa processou 134 seleções, 1.162 espaços de golpes e 3.502 pares de limites de contato espelhados. As 3.158.112 comparações de poses entre duplas verificam simetria, sem reproduzir toda a lógica CNS. Os 59 lançadores acertaram em ambas as direções em pelo menos uma distância contra Madara. Há 51 seleções com especial direto, 41 com super direto e 22 com os dois. Consulte [golpes](GOLPES.md), [combos](COMBOS.md) e [variantes](VARIANTES.md).

O banco adicional contém corrida para 121 seleções e carga para 116. Os controles usam duplo toque para correr, R2 para carregar e R2 com Triângulo para transformar sete formas base ao custo de 3000. A troca lê os recursos em disco, conserva vida e posição e pode causar uma pausa. Os tempos e o custo são ajustes do port.

As entradas agora duram 120 ticks antes do anúncio. Há sons de entrada para 132 seleções, usando PlaySnd ou um trecho do grupo 0 como alternativa. Isso inclui efeitos e falas que podem estar fora de contexto. Faltam entradas de Orochimaru da guerra e Mecha Naruto. Há 27 entradas com indicação EnvShake convertida em tremida curta, sons de salto para os 134, lançamento para 59 e impacto adicional para 47. A música é lida em blocos mono de 24 kHz. As 29 faixas vieram dos campos bgmusic dos DEF, com trechos de até 90 segundos em repetição para caber no limite por arquivo do GitHub.

A largura do panorama cresceu cerca de 40%, ou 67% no Ninja World Tournament. O cenário é esticado horizontalmente. Kurama Chakra Mode teve escala reduzida em 20%. As medidas são aproximações. O YouTube devolveu HTTP 403 na tentativa de acessar a playlist.

Em outra execução no RPCS3, selecionei Naruto criança contra Sasuke criança e confirmei a [transformação](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-26/Transformacao.png) com R2 + Triângulo. A barra caiu do nível 9 para o 6.

## ❌ Pendências

Ainda faltam a revisão visual completa das formas e dos golpes de cada lutador, incluindo Naruto adolescente, Tobi Serious Mode, marionetes, invocações temporárias, Susanoo defensivo, puxões de Pain e Sasuke, auras e demais efeitos condicionais. Faltam finalizações cinematográficas, transições de super, tela de vitória com falas, tutorial inicial, animações de cenário e a seleção Solo, Duo e Team no formato solicitado. Os nomes no guia, variantes, golpes de fogo, cortes contínuos, equilíbrio de dano, controle aéreo e sons ainda têm cobertura parcial. A versão 0.26 precisa de teste no PS3 físico.

## Histórico da versão anterior

# Mugen Battle Clímax 0.25 | NMBC00025

## Menus e controles

✔️ Baixei o ZIP do Drive e incluí os sete arquivos originais em ps3/menu_art. O conversor menu_pack.py monta menu.gz com os dois conjuntos de letras, o pergaminho com o sapo, a faixa, a moldura, as setas e os botões. O jogo lê o arquivo uma vez na inicialização. A fonte amarela indica a opção selecionada. O texto das demais opções fica branco. O guia mostra ícones do controle configurado, inverte as setas conforme o lado da luta e permite alternar entre P1 e P2. Mantive a tela principal original. Redesenhei pausa, guia, treino, equipes, espectador e confirmação de saída. Nas configurações e no remapeamento adaptei as linhas selecionáveis.

## Clones e efeitos

✔️ O conversor limitava a duração de cada pose dos auxiliares a 16 ciclos. O desenho da continuação aérea agora usa o tempo do AIR e alinha as ações 3111, 3112 e 3113 com os momentos de impacto. A abertura lança Madara a uma altura máxima de 556 unidades e ele permanece 123 ciclos no ar na simulação. Os golpes da continuação ocorrem nos ciclos 22, 45, 70 e 96 após o lançamento. A captura mostra os três clones, a troca de lado e a finalização. O Barrage custa 3000 ao acertar e 500 na defesa. Registrei 198 de dano no acerto e 6 na defesa nas duas primeiras seleções e nos dois sentidos.

✔️ O último clone independente tenta saltar sobre o oponente quando há espaço para aterrissar. O salto dura 32 ciclos. A altura entra no cálculo das colisões de defesa. Os testes verificaram a passagem por cima e a mudança de direção nas duas versões infantis. A preparação, o ataque e a dissipação continuam usando o material fornecido.

✔️ A fumaça original do grupo 9011 estava sendo desenhada de forma opaca. A mistura aditiva remove o preto da composição. Também reduzi escala e intensidade da fumaça. O conversor passou a interpretar as marcações AIR A, A1 e AS256D256 nas sequências auxiliares e efeitos de disparo. As tabelas de efeitos de 64 seleções mudaram em comparação com a 0.24.

## Verificação e limites

✔️ Reutilizei PSL1GHT, Python, Pillow, zlib, RPCS3 0.0.44-20769, firmware 4.93, OpenGL, Xvfb, PulseAudio e FFmpeg. A instalação do PKG de 101.740.448 bytes conferiu com os 901 arquivos da build. O aviso de 50.831 bytes corresponde a metadados e alinhamento. A captura do pacote instalado tem 69,7 segundos em 720p a 30 quadros por segundo. As 68 amostras positivas do contador da janela tiveram mediana de 59,13 FPS, mínimo de 7,63 na inicialização e mínimo de 46,65 a partir de 35 segundos. O vídeo contém áudio AAC e imagem H.264.

✔️ Passaram os testes de menu, combate, 29 arenas, 10.440 amostras de câmera, 1.163 slots e 3.168.832 comparações de poses. As 134 seleções conectaram pelo menos uma rota mista nos dois sentidos contra Madara parado. A validação das 134 seleções foi feita em simulação nativa. A captura no RPCS3 mostra Naruto de uma cauda contra Madara. Para compilar com o ZIP use ps3/README.md e bash ps3/build.sh --reuse. A conversão completa também usa o arquivo original game.bin.

🟡 O Barrage ainda usa uma continuação programada depois da primeira colisão e o salto do clone é uma adaptação. A mistura A1 é aproximada. Efeitos de outros grupos e transições condicionais ainda precisam de revisão individual. O guia cobre os comandos disponíveis, sem ensinar todas as rotas avançadas.

✔️ O jogador confirmou o funcionamento no PS3 Super Slim até a 0.23. O retorno ao XMB foi resolvido.

❌ Não testei a 0.25 em console físico ou em 1080p.

---

# Mugen Battle Clímax 0.24 | NMBC00024

✔️ O jogador confirmou o funcionamento das versões até a 0.23 no Super Slim. O problema de retorno ao XMB foi resolvido. Esta compilação foi testada no RPCS3.

✔️ Chōmei usa AIR 3430 no Quadrado e 3420 no X com o mesmo HitDef. O projétil fica em baixo, frente e Quadrado. O Gedō Mazō mantém a pose inicial da continuação até o adversário subir, com limite de 28 ciclos. O guia de ambos indica Quadrado seguido de X. Não ampliei as caixas de colisão. As 134 seleções acertaram pelo menos uma rota mista nos dois sentidos em simulação contra Madara parado. As duas rotas funcionaram em 118. Chōmei acertou em 180 e 200 unidades no sentido positivo. Isso não garante que o adversário ativo fique sem reação.

✔️ Os clones independentes avançam em três velocidades e podem ser dispersados por golpes diretos nas caixas AIR. Os testes confirmaram que um golpe alto passa sobre o clone de uma cauda e outro o dispersa sem ferir o dono. Os efeitos de impacto acompanham o clone.

🟡 127 entradas têm sequências de múltiplos quadros no banco. Sete reutilizam a sequência de salto para a descida. As transições de Rock Lee, Darui e Hanzō combinam poses de entrada e repouso. Kaguya usa a alternativa 195. Há cortes na invocação do Gedō Mazō. A gravação revelou fumaça preta opaca e grande demais nos clones. O gancho ainda requer revisão.

Reutilizei PSL1GHT, Python, Pillow, zlib, RPCS3 0.0.44-20769, firmware 4.93, OpenGL, PulseAudio, Xvfb e FFmpeg. Reconverti Chōmei e o banco de entradas. Instalei o PKG e confirmei os 900 arquivos. O aviso de 50.772 bytes corresponde a metadados e alinhamento. A captura de 90 segundos em 720p teve 88 leituras positivas com mediana de 59,755 FPS e mínimo de 17,93 na inicialização. A suíte passou em 29 arenas e 3.168.832 comparações de poses. O vídeo mostra treinos e o combo do Gedō Mazō. A confirmação da sequência de Chōmei vem da simulação. Para compilar com os recursos do ZIP, siga ps3/README.md e use bash ps3/build.sh --reuse.

---

# Mugen Battle Clímax 0.23 | NMBC00023

A 0.23 inclui as alterações da 0.22 descritas abaixo e corrige duas animações em que o auxiliar substituía o lutador. O código e a mídia da [versão anterior](https://github.com/hunter007891-cpu/Naruto-mugen/tree/entrega-combate-22) continuam disponíveis.

✔️ Ashura mantém o corpo da ação 420 durante Baixo + Triângulo. A Gudodama aparece no local do adversário a partir do sexto ciclo, com a escala de 0,6 do CNS, mistura subtrativa do AIR e colisão espelhada. A imagem e a área vulnerável do lutador permanecem presentes nos nove quadros do auxiliar.

✔️ Kabuto mantém o corpo da ação 210 enquanto a cobra aparece após cinco ciclos. O efeito e as caixas de ataque da ação 215 usam o deslocamento original de 60 unidades locais à frente. As duas rotas mistas conectaram contra Madara nos dois sentidos. O total passou para 132 de 134 seleções com pelo menos uma rota mista confirmada.

✔️ Reutilizei as ferramentas e os arquivos da 0.22. Reconverti os dois lutadores e o banco de entradas e efeitos, recompilei com PSL1GHT e instalei no RPCS3. Os 900 arquivos conferem com o pacote. O aviso de 50.762 bytes corresponde a metadados e alinhamento. Repeti a suíte de testes da 0.22, inclusive os oito cenários de Barrage, e conferi os 14 quadros dos dois auxiliares com o teste adicional abaixo.

    python3 ps3/check_helpers.py release/USRDIR

🟡 Continuam pendentes os combos mistos de Chōmei e Gedō Mazō contra Madara, os efeitos e scripts ainda não convertidos, as entradas condicionais e o comportamento completo dos clones. O guia mostra os comandos disponíveis e custos. Ainda não ensina passo a passo cada sequência avançada. O teste de contato não garante que um oponente ativo não consiga escapar.

❌ Esta versão ainda não passou por teste no Super Slim físico nem em saída 1080p.

A captura em 1280 × 720 mostra o menu, a seleção, a pausa, os guias e treinos de Ashura e Kabuto. O contador do RPCS3 registrou 68 amostras positivas com mediana de 59,645 FPS e mínimo de 19,94 FPS durante a inicialização. Os dois vídeos são capturas a 30 quadros por segundo. A gravação da 0.22 mostra também o Barrage e a rolagem de Chōchō.

---

# Mugen Battle Clímax 0.22 | NMBC00022

## Alterações

✔️ Start pausa a simulação e abre quatro ações. O guia começa no lado do controle que pausou, lê os slots de ataque e custos do personagem ativo e respeita o remapeamento. Esquerda e direita alternam entre os dois lutadores. A tela usa os retratos e nomes do HUD, a fonte do port e o realce das opções. Reiniciar restaura ambos os times e zera o placar. Testei a pausa do P2 e a troca de guia em simulação e a pausa do P1, os dois guias e o reinício no RPCS3.

✔️ A rolagem da Chōchō passou de 48 para 24 unidades por ciclo no avanço principal. O acerto a 800 unidades passou de 9 para 82 de dano. O super 3200 da Tenten passou de 400 para 215. Os testes usam Madara parado como referência. Especiais e supers corporais pagos têm teto de 135 e 215 por impacto. Golpes pagos de impacto único sem máscara recebem piso de 45, com exceção do Chidori. Disparos pagos com dano positivo ficam entre 38 e 210. São ajustes do port e ainda é necessário comparar o dano total de sequências entre adversários diferentes.

✔️ Ashura agora usa o conjunto de sprites 13000 para repouso, caminhada, salto e defesa, mantendo a roupa dos ataques. O Triângulo e o Baixo + Triângulo usam as poses 310 e 425 no lugar das poses repetidas. Esses dois comandos mantêm as regras dos estados 300 e 400. A mudança não implementa a transformação completa.

🟡 Nas duas primeiras seleções de Naruto, baixo, trás e Triângulo ativa uma adaptação do Uzumaki Barrage de Supers.cns. O golpe de abertura usa as caixas da ação 3100. A continuação usa 3103 e os auxiliares 3111 a 3113. O primeiro impacto lança os dois lutadores, depois três clones entram em sequência. Os próximos impactos usam tempos fixos após a confirmação inicial. Não há simulação independente das caixas de cada clone nessa continuação. Os testes nos dois sentidos registraram 198 de dano e custo de 3000 ao acertar, 6 de dano e custo de 500 na defesa. Os clones independentes ganharam preparação da ação 1100 quando disponível e fumaça 1150. A IA deles continua simplificada.

🟡 O conversor reuniu 120 sequências de entrada com vários quadros e quatro poses únicas para Rock, Darui, Hanzō e Kaguya. A exibição ajusta a duração para 56 ciclos. Nas dez seleções sem sequência extra, o código usa descida com a pose 3465 quando o ataque base é 3430 e repouso nos outros casos. Faltam as condições de entrada específicas de cada confronto, vozes e efeitos de várias ações. O banco compactado usa um índice por seleção e descompacta apenas os recursos dos dois lutadores ativos. O primeiro teste falhou ao ler o banco porque faltava posicionar a leitura no deslocamento do personagem. Corrigi e reinstalei o pacote antes da captura final.

## Validação

✔️ Reutilizei os arquivos originais já extraídos e as instalações de PSL1GHT, zlib, Pillow, RPCS3 0.0.44-20769, firmware 4.93, OpenGL, PulseAudio, Xvfb e FFmpeg. Reconverti Ashura e gerei entries.bin. O ZIP traz o diretório release para compilar com bash ps3/build.sh --reuse seguindo ps3/README.md. O instalador reconheceu o título NMBC00022. O aviso de 50.766 bytes corresponde ao alinhamento e metadados. O verificador comparou os 900 arquivos instalados com os da build e confirmou todos.

✔️ Testes de 29 arenas, 10.440 posições de câmera, 3.168.832 comparações de poses e 1.163 slots de ação. As rotas mistas conectaram dos dois lados em 131 seleções contra Madara. Kabuto, Chōmei e Gedō Mazō continuam sem confirmação nessas duas rotas. Os resultados por seleção estão em VARIANTES.md. Para reproduzir os testes a partir da raiz do ZIP, execute os comandos abaixo.

    bash ps3/check.sh
    python3 ps3/check_roster.py release/USRDIR >result22.txt 2>mixed22.txt
    python3 ps3/mixed.py mixed22.txt <slots >VARIANTES.md

✔️ O vídeo tem 105 segundos em 720p com 102 leituras positivas do contador do RPCS3. A mediana foi 59,57 FPS e o mínimo foi 19,60 na inicialização. O vídeo mostra o guia, o reinício e três treinos.

❌ A revisão do vídeo revelou que a ação 425 do Ashura substitui o corpo durante Baixo + Triângulo. É preciso separar o efeito Gudodama do lutador. Ainda faltam validação física, efeitos e scripts completos.

---

# Mugen Battle Clímax 0.21 | NMBC00021

## Apresentação e controles

✔️ Baixei do Drive o PNG de Hunter de 510 × 687. O jogo lê o RGBA sem redesenho, com 16 pixels de margem acima e 17 abaixo na imagem interna de 720p. O retrato aparece à direita em 55 quadros. O crédito “criador do port: Hunter” entra à esquerda em 45. Depois da pausa, a cena escurece por 35 quadros e o menu aparece em 30. Start pula para a entrada do menu. A tela VS usa o grupo 200 de systemHD.sff e os retratos da seleção. Permanece por 120 quadros antes da leitura dos lutadores. O texto de carregamento não mede progresso.

✔️ R2 carrega chakra em todas as 134 entradas. Há 107 taxas importadas e 27 usam 10 pontos por ciclo. É possível remapear “Salto + / Chakra” por jogador. O limite é 9000. No treino, desligue super infinito para observar o ganho. A janela de comando aceita baixo seguido de frente em até 14 ciclos, com diagonal opcional. Use X para especial, Triângulo para super e Quadrado para projétil quando disponíveis. Para o Chidori de estado 1000 das entradas 11 a 21, baixo e trás com X reduz velocidade e duração do avanço. O ajuste de dano vale para impactos corporais de especiais e supers pagos abaixo de 80. Acrescentei 12 no Chidori e um sexto arredondado para cima nos demais, até 80 por impacto. Não alterei a tabela dos normais.

## Combate e testes

✔️ Corrigi o deslocamento do estado 17501 de Naruto infantil e alinhei a imagem de ataque da Chōchō ao chão na ação 1000. A rolagem agora avança. A 800 unidades de Madara, nos dois sentidos, os testes registraram 80 de dano com Naruto infantil e sua versão de uma cauda e 9 com Chōchō. Também ajustei a velocidade do super 3200 de Naruto The Last.

🟡 Baixo e trás com Quadrado nas duas primeiras casas invoca três clones por 1000 pontos. Os auxiliares compartilham os sprites do dono, aproximam-se e verificam os retângulos AIR de X ou Quadrado. Cada um acerta uma vez. A duração, a escolha de movimentos e o dano são adaptações simplificadas. As variantes, o balanceamento e os comandos são decisões do port. Não há interpretação integral dos scripts CNS.

✔️ Passaram as suítes nativas, as verificações de câmera, assets, projéteis, cauda e 3.168.832 comparações de poses espelhadas. Os 134 lutadores aceitaram X → Quadrado e Quadrado → X após o teste isolado de acerto. Na simulação contra Madara em 29 distâncias, 124 conectaram a primeira rota nos dois sentidos, 124 a segunda e 131 pelo menos uma delas. A tabela VARIANTES.md registra os resultados. O contador de combo não garante que o alvo esteja impedido de reagir. Para reproduzir, rode na raiz com slots do ZIP.

    d=/workspace/scratch/v21/release/USRDIR
    python3 ps3/check_roster.py "$d" > result21.txt 2> mixed.txt
    python3 ps3/mixed.py mixed.txt < slots > VARIANTES.md

🟡 As rotas mistas falharam contra Madara com Kabuto, Chōmei e Gedō Mazō. Kabuto conectou uma sequência com Triângulo. A simulação encontrou 16 trocas de lado em combo contra 17 na 0.20. Próximos testes devem preservar as ramificações originais ao misturar botões e verificar alvos altos e baixos. Há 51 especiais, 42 supers e 59 disparos convertidos. Ainda faltam variantes e efeitos do original.

## Build e desempenho

✔️ Reutilizei PSL1GHT, Python, Pillow, RPCS3 0.0.44-20769 com firmware 4.93, OpenGL, Xvfb, PulseAudio e FFmpeg. Reaproveitei os assets da 0.20, reconverti Chōchō e gerei os dois recursos de apresentação. O ZIP inclui release para compilar com bash ps3/build.sh --reuse conforme ps3/README.md. O PKG de 100.003.184 bytes foi instalado no RPCS3 em tela virtual. O aviso de 50.698 bytes corresponde a metadados e alinhamento. O verificador confirmou 899 arquivos idênticos em 901 entradas.

✔️ A captura de 85,7 segundos em 1280 × 720 a 30 quadros por segundo mostra abertura, menu, seleção, carregamento e três treinos. O vídeo traz o contador da janela do emulador. Nas 83 leituras positivas, a mediana foi 58,74 FPS. A primeira leitura positiva foi 11,71 FPS durante a inicialização. Depois dos primeiros dois segundos, o mínimo foi 31,14 FPS e a mediana 59,04. Houve quedas durante a execução.

❌ Não validei esta versão em PS3 físico ou saída 1080p. Falta medir o custo dos efeitos no console e testar a configuração com dois controles físicos.

---

# Mugen Battle Clímax 0.20 | NMBC00020

✔️ Restaurei a cauda do Naruto infantil por padrão. O conversor separa os 88 quadros de chakra dos 82 quadros de corpo. A camada usa o tempo da ação AIR e transparência pela diferença entre vermelho e verde, sem somar o fundo branco. Conferi a gravação na neve e no fundo escuro. A opção Cauda Naruto infantil permite desligar a camada.

✔️ Converti o JPEG enviado pelo Drive em PNG de 588 × 237 e gerei ICON0.PNG em 320 × 176, mantendo a proporção. Confirmei que o arquivo instalado é idêntico. Acrescentei 59 efeitos de defesa de 13 entradas e três de impacto. O jogo usa 967 efeitos de impacto. Os testes passaram em 3.168.832 comparações de poses nos dois sentidos, 1.163 movimentos, 10.440 amostras de câmera e 29 arenas. A simulação de comandos contra Madara não mudou em relação à 0.19.

Reutilizei PSL1GHT, RPCS3 0.0.44-20769, firmware 4.93, OpenGL, Xvfb, PulseAudio e FFmpeg. O instalador registrou sucesso e abortou ao encerrar. O verificador encontrou 899 entradas, 897 arquivos idênticos e 50.566 bytes de metadados e alinhamento. Executei o pacote instalado em 720p. A gravação incluiu 58 amostras do contador, mediana de 59,86 FPS e mínimo de 46,45 FPS.

🟡 Nem todos os efeitos, transformações e combos do jogo original estão disponíveis. A cor da cauda é adaptada e não houve nova medição em 1080p nesta versão.

❌ Sem teste em PS3 físico desta versão.

---

# Mugen Battle Clímax 0.19 | NMBC00019

## Correções visuais

✔️ **Mecha Naruto**. A borda inferior da imagem de repouso ficava quatro pixels abaixo do eixo AIR. Os seis quadros da caminhada ficavam a 3, 11, 11, 3, 11 e 11 pixels. O conversor ajusta apenas a origem vertical das imagens 20 e 21 para alinhar os pés ao repouso. Os seis quadros exportados da ação 20 agora terminam em 4. Mantive as durações, a velocidade e as caixas AIR, que já acompanhavam o piso. Veja Mecha.jpg e o vídeo perto de 20 s.

✔️ **Naruto infantil de uma cauda**. A segunda casa mantém as poses transformadas. Retirei a composição de brilho sobre o corpo. As partículas externas ficam desligadas por padrão e podem ser reativadas em Opções → Aura Naruto 1 cauda. A quarta casa mantém o desenho de cauda vermelha original. O vídeo mostra as duas juntas perto de 43 s. O teste check_cloak.py comparou os 82 quadros da segunda casa com uma conversão sem nenhuma camada de aura. O corpo opaco coincidiu pixel a pixel em coordenadas AIR, incluindo espelhamento. A duração e as caixas coincidiram. O teste do menu também verificou a persistência da opção.

✔️ **Orochimaru**. A troca de pose na 0.17 deixou a ação de repouso sem Clsn2. Recuperei as caixas da ação 310 para a mesma imagem 0,0 com os mesmos deslocamentos e orientação, sem copiar o ataque. A validação agora exige caixa corporal em cada quadro de repouso, caminhada, salto e defesa nas 134 entradas.

## Combate e som

Os testes nativos passaram nos 1.163 movimentos e nos 3.510 pares de limites espelhados. Acrescentei 3.168.832 comparações espelhadas entre 134 atacantes e 134 defensores, em quatro distâncias e quatro poses. Em 1.528.137 houve contato. Os dois lados concordaram em contato e dano. Um ataque fora de alcance deve errar. Esses números medem simetria em poses estáticas, sem afirmar que cada combinação tenha sido jogada no console.

Para Kabuto e Kimimaro, resolvi as referências condicionais de impacto do banco original. O super 1500 de Kimimaro alterna entre S9,49 e S9,48 após o tick 45 do golpe no port. Para as outras 15 referências ausentes usei os sons comuns 5,0 e 6,0 de impacto e defesa, mantendo silêncios explícitos. Consulte hud19.log no ZIP. O pacote tem 3.459 clipes referenciados com áudio, deduplicados em 159 blocos PCM. Permanecem 59 disparos, 211 efeitos temporizados em 86 lutadores e 964 efeitos de impacto em 127.

## Instalação e testes

Reutilizei os arquivos do projeto, PSL1GHT, RPCS3 0.0.44-20769, firmware 4.93, OpenGL, Xvfb, PulseAudio e FFmpeg. O instalador sem janela registrou sucesso e abortou ao encerrar. O verificador confirmou as 898 entradas, 896 arquivos idênticos e 50.513 bytes de metadados e alinhamento. Executei o EBOOT instalado pelo pacote.

O vídeo em 720p dura 58,2 segundos e contém áudio, seleção, carregamento, luta e o contador do RPCS3 em legendas. Nas janelas de 19 a 27 e 43 a 56 segundos, 21 amostras deram mediana de 59,87 FPS e mínimo de 47,62 FPS. Os testes de câmera cobriram 10.440 amostras numéricas nas 29 arenas.

Também abri as 29 arenas em Versus no RPCS3. A primeira passagem capturou uma transição preta no campo de treino e a seleção na última arena. Aumentei o intervalo de entrada, repeti ambas e confirmei as imagens das lutas. A galeria Arenas.jpg resume as capturas em maps19, com a correspondência de nomes em INDEX.txt.

Em 1080p ampliado pelo RSX, Mecha Naruto contra Naruto infantil de uma cauda, 22 amostras sem captura contínua deram mediana de 52,88 FPS e mínimo de 41,85 FPS.

🟡 A galeria mostra uma abertura por cenário. Não testa cada salto ou extremo de câmera em todas as duplas. Ainda há combos, transformações, sons e efeitos condicionais sem reprodução completa. A aura opcional acompanha os quadros do corpo. A validação no emulador foi com a configuração padrão.

❌ Sem teste da 0.19 no PS3 físico. A versão confirmada pelo jogador no Super Slim foi a 0.17.

---

# Mugen Battle Clímax 0.18 | NMBC00018

✔️ O jogador confirmou o funcionamento da 0.17 no PS3 Super Slim. A 0.18 usa uma pasta nova no XMB para manter a instalação anterior disponível. O teste desta versão foi feito no RPCS3.

## Combate

- Sasuke BTM, Minato, Minato Jonin, Obito e Obito Rikudou tinham deslocamento instantâneo no segundo golpe. Estabeleci alcance de 240 unidades entre eixos e intervalo de 90 ticks de ação após um teleporte bem-sucedido. O bloqueio impede reativar o mesmo comando durante o intervalo. Testei entradas repetidas a 800 e 180 unidades, nos dois sentidos.
- Nas dez versões de Sasuke com especial 1000, o Chidori avança a 40 unidades por tick após a preparação. Mantém o elemento ativo da animação até acertar ou alcançar a parede. O oponente no ar pode cruzar pelo golpe sem receber dano. Testei nos dois sentidos a 800 unidades, com Madara parado e pulando no tick 72. O efeito usa as posições e escalas dos controladores originais de 9023, 3180, 3181 ou 1030. O último usa amostragem de dois quadros por posição para caber na memória.
- O lutador vira para onde anda no chão. Ao parar, volta a encarar o adversário. Defesa, salto e golpe têm orientação própria.
- A camada do Naruto infantil de uma cauda usa soma de cor fora do corpo. Removi os tons residuais de baixa intensidade do fundo dessa camada.
- Liberei a memória dos candidatos descartados durante a conversão de efeitos. A reserva de imagens por lutador para projéteis e efeitos passou de 3,2 para 3,6 MB, com pico medido de 3.416.472 bytes de imagens distintas. Jiraiya, Jiraiya Sennin, Itachi Edo e Yugito ganharam disparos.

## Cenários e validação

As paredes laterais, o recuo, o destino de teleporte e os disparos usam os limites DEF até onde há arte no panorama. A câmera pode afastar os jogadores sem reduzir o fundo além do recorte seguro. Elevei a margem de proteção superior e ajustei os cenários 0, 6 e 27. A referência visual orientou o enquadramento. Os limites numéricos e os parâmetros de equilíbrio são ajustes do port.

Os testes nativos passaram em 10.440 amostras dos 29 cenários, 3.510 pares de limites espelhados e 1.163 movimentos. Na simulação dos 134 lutadores contra Madara parado, acertaram os 51 especiais, 42 supers e 59 disparos cadastrados. O conversor exportou 211 efeitos temporizados em 86 entradas. Consulte COMBOS.md e GOLPES.md.

## Instalação e desempenho

Reutilizei os arquivos do projeto, PSL1GHT, RPCS3 0.0.44-20769 com firmware 4.93, OpenGL, Xvfb, PulseAudio e FFmpeg. O instalador sem janela voltou a abortar no encerramento após registrar sucesso. O verificador comparou as 898 entradas e os 896 arquivos instalados. Os 50.487 bytes extras correspondem aos metadados e ao alinhamento. A execução partiu do EBOOT instalado pelo PKG.

O vídeo de 59,2 s em 720p contém áudio e amostras do contador do RPCS3. Mostra a seleção, Naruto infantil de uma cauda e Sasuke BTM contra Madara. O Chidori aparece perto de 44 s. A esquiva por salto foi testada na simulação nativa. Nos trechos de 16 a 25 e 41 a 57 segundos, 25 amostras do emulador deram mediana de 60,03 FPS e mínimo de 52,42 FPS.

Em 1080p ampliado pelo RSX, Kurama contra Madara, 22 amostras sem captura contínua deram mediana de 55,39 FPS e mínimo de 37,36 FPS.

🟡 Ainda há estados condicionais, sons e efeitos de personagens sem cobertura. Os especiais e supers listados são os disponíveis no port. A simulação não comprova todos os confrontos, nem equivalência quadro a quadro. A câmera foi validada numericamente nos 29 cenários, com inspeção visual em três nesta versão. Algumas panorâmicas têm menos área de rolagem que o original.

❌ Sem confirmação de desempenho da versão 0.18 em PS3 físico.

---

# Mugen Battle Clímax 0.17 | NMBC00017

✔️ **Seleções separadas**. O par G6_Naruto_Kid e G6_Naruto_Kid_1_Tail compartilhava poses básicas. A segunda casa agora usa o conjunto 15000 e as camadas de chakra do IA.cns, compostas durante a conversão. A quarta casa é naruto_1_cola. Corrigi o tratamento de imagens vinculadas e paletas PCX compartilhadas nos arquivos SFF v1. Comparei pixels de repouso, caminhada e ataque leve em seis pares com as variantes de Naruto e Sasuke. Os três testes distinguem cada par. Isso não comprova que cada comando execute a lógica da forma correta.

✔️ **Combate**. Impedi que uma pausa no mesmo quadro reativasse a colisão. No teste nativo do Orochimaru da Guerra, o máximo da sequência aérea caiu de 81 para 2. O recuo percorre a caminhada em ordem inversa, mantendo a orientação pelo oponente. Testei cruzamento no ar, recuo de ambos os lados, guarda e 3.510 pares de limites espelhados em 1.163 movimentos. A defesa desconta o maior valor entre o dano de guarda importado e 5% do dano normal arredondado para cima. Esta regra do port permite nocaute em guarda.

✔️ **Opções**. Melhor de 1, 3, 5, 7 ou 9, com padrão de duas vitórias em três e repetição em empate. O treino permite alternar super infinito e recuperação ao voltar ao repouso após a sequência. Configurações em formato novo, sem migração da 0.16. Testei menu, gravação e contagem de vitórias em C. A captura mostra treino, sem uma série de rounds completa.

✔️ **Imagens e efeitos**. Preservei a primeira pose válida em AIR duplicado de Pain e Karin. Selecionei a pose 1 do primeiro Orochimaru e a série 13000 de Ashura. Os gigantes usam poses próprias inclusive em reação e queda, com a caixa de defesa de 3470 quando falta uma caixa corporal. O coral 215 de Yagura acompanha a ação 210 a partir do oitavo tick, 40 unidades à frente, com a caixa deslocada. A gravação mostra o Chidori do Sasuke da Guerra perto de 41 s. Usei as três posições de 9023 nos ticks 30, 60 e 70 com amostragem reduzida.

✔️ **Verificação**. Reutilizei os arquivos fornecidos, PSL1GHT, RPCS3 0.0.44-20769 com firmware 4.93 e OpenGL, Xvfb, PulseAudio e FFmpeg. Consultei os dois vídeos do Drive por amostras. O instalador registrou sucesso e abortou ao encerrar. Confirmei 896 arquivos idênticos, 898 entradas e 50.489 bytes de metadados e alinhamento. Executei o EBOOT instalado pelo pacote nos dois modos de vídeo.

| Execução no RPCS3 | Amostras | Mediana | Mínimo |
| --- | ---: | ---: | ---: |
| 720p gravado, trechos de 16–25 e 39–56 s | 25 | 59,82 FPS | 32,43 |
| 1080p ampliado, Kurama contra Madara, sem gravação contínua | 22 | 55,11 FPS | 37,30 |

A gravação de 58,2 s em 720p e 30 quadros por segundo inclui áudio e legendas do contador do emulador. Os dados e os comandos de reprodução estão no ZIP. O limite de pixels por lutador passou de 8 para 20 MB para acomodar Kurama sem perder o segundo ataque. Os efeitos usam até 3,2 MB por lado, com imagens repetidas compartilhadas no banco comprimido. A ampliação da reserva de memória precisa de teste no console.

🟡 **Cobertura**. Na simulação contra Madara parado, os 51 especiais, 42 supers e 55 disparos disponíveis acertaram. Há 176 efeitos temporizados em 78 entradas e 964 efeitos de impacto em 127. Consulte COMBOS.md e GOLPES.md. Há golpes sem variante correspondente que reutilizam animações da forma ou sequências básicas. Os comandos de algumas formas ainda compartilham estados, e a camada de chakra acompanha os quadros do corpo em vez de um relógio independente. A reação de queda dos gigantes é provisória. Algumas caixas altas passam sobre alvos baixos. O log de áudio registra 17 referências não resolvidas. Faltam validar todos os quadros, ataques, combinações, teletransportes e efeitos especiais no emulador.

❌ Sem teste em PS3 Super Slim físico ou confirmação de fidelidade integral. Prioridades seguintes incluem interpretar os estados condicionais das transformações e validar as transições restantes contra as referências.

---

# Mugen Battle Clímax 0.16 | NMBC00016

✔️ R2 dispara em 54 entradas. Quadrado também dispara com Chomei. O conversor exporta uma combinação de preparação e entidade auxiliar por lutador compatível, posições, custo, velocidade, dano e caixas AIR. A simulação contra Madara confirmou acertos nos dois sentidos. Os 51 especiais e 42 supers carregados acertaram nas distâncias simuladas, incluindo os ajustes de posição e velocidade de Kisame, Haku e Tobi. A câmera considera o tamanho visual dos gigantes.

✔️ Há 165 efeitos temporizados para 72 lutadores, além dos efeitos de impacto. O banco compartilhado usa zlib e dois espaços de até 3,2 MB para as imagens dos lutadores atuais. Testes em ps3/check_casts.py e ps3/check_roster.py. O primeiro pacote de teste excedeu o limite de 1.024 entradas do SDK. Agrupei os cabeçalhos e reinstalei. Confirmei as 898 entradas, 896 arquivos idênticos e 50.468 bytes de metadados e alinhamento. O instalador ainda aborta ao encerrar após registrar sucesso.

Reutilizei PSL1GHT, RPCS3 0.0.44-20769, firmware 4.93, OpenGL, Xvfb, PulseAudio e FFmpeg. O vídeo em 720p mostra o treino. Nas janelas de 16 a 26 e 40 a 54 segundos, a mediana de 23 amostras foi 59,95 FPS. Em 1080p sem captura contínua, Shukaku contra Madara, 22 amostras tiveram mediana de 57,14 FPS.

🟡 Sem teste físico ou garantia de 60 FPS. Apenas um disparo ativo por lado, trajetória linear e primeira configuração de caixas do auxiliar. Faltam auxiliares encadeados, condições dinâmicas, sons de lançamento e reprodução completa dos scripts. Os testes de contato não garantem fidelidade visual. Consulte ps3/README.md para compilar.

---

# Mugen Battle Clímax 0.15 | NMBC00015

## Instalação e Super Slim

✔️ Reutilizei os arquivos da distribuição fornecida, PSL1GHT, compilador PPU, zlib, stb, ferramentas de PKG, RPCS3 0.0.44-20769 com firmware 4.93 e OpenGL, Xvfb, PulseAudio e FFmpeg. Reconverti lutadores, áudio e efeitos. Compilei com `bash ps3/build.sh --reuse`. O ZIP contém release, fontes, testes, amostras de desempenho e instruções em ps3/README.md.

O instalador sem interface registrou sucesso, avisou sobre 50.356 bytes e abortou ao encerrar. Conferi a origem no [código do RPCS3](https://github.com/RPCS3/rpcs3/blob/master/rpcs3/Crypto/unpkg.cpp). O progresso compara bytes gravados com o tamanho da seção de dados inteira. As 896 entradas, nomes e alinhamentos explicam exatamente a diferença. O teste ps3/check_install.py confirmou 894 arquivos idênticos por SHA-256, mais um diretório e o EBOOT.BIN finalizado. Para o executável foram conferidos formato, tamanho e inicialização. Mantive o empacotador original após uma experiência com metadados que não alterou o aviso.

🟡 O mesmo pacote iniciou e chegou à luta nas duas resoluções. Não houve teste em console físico. Se o Super Slim com suporte a homebrew voltar ao XMB, o diagnóstico desta versão fica em /dev_hdd0/game/NMBC00015/USRDIR/startup.txt caso o processo consiga gravar o arquivo.

## Combate

✔️ Importei as animações de caminhada, salto e defesa dos nove gigantes recuperados e o impulso vertical indicado no estado 3440 quando disponível. A CPU consulta as caixas dos ataques 3430 e 3432 para escolher golpes ao alcance do alvo. Shukaku, Saiken e Gedo Mazou acertaram com Quadrado nas simulações. O teste agora inclui golpes isolados dos gigantes até 680 unidades. Isso amplia a cobertura em relação à 0.14. Chomei ainda não acertou o alvo parado. Seu ataque 3432 invoca a entidade 34370, que precisa de movimento, imagem e colisão independentes. A câmera ainda pode cortar parte dos gigantes. A defesa não implementa integralmente ReversalDef.

✔️ A leitura de comandos aéreos agora aceita outras numerações de estado. Yamato conectou três golpes e Hinata dois. Fuu pode iniciar no ar com Quadrado ou Triângulo. Um HitDef ativado antes do aparecimento da caixa permanece válido até o acerto ou a próxima ativação. O teste nativo encontrou pelo menos um acerto aéreo em 119 entradas, dois em 110 e três em 74. As 17 rotas de troca de lado continuam conectando. O teste cobre mais tempos de entrada e botões que na 0.14.

🟡 Sete comandos ganharam preparação seguida do estado de impacto. Usei transições com tempo fixo ou fim de animação. O custo vem do comando inicial e a tabela mostra o estado de impacto. Alguns efeitos e sons da preparação ainda não são reproduzidos. Há 51 especiais e 42 supers importados. Contra Madara parado, 48 especiais e 42 supers acertaram ao menos uma vez. Os especiais de Kisame, Haku e Tobi não conectaram nesse teste. As tabelas [COMBOS.md](COMBOS.md) e [GOLPES.md](GOLPES.md) detalham os resultados por personagem.

✔️ Passaram os testes de menu, lógica, transições, recursos e câmera. Foram conferidos 1.158 espaços de golpes, 3.502 pares de limites espelhados, 3.428 referências de áudio, 959 efeitos e 6.960 posições de câmera nas 29 arenas.

❌ A execução completa de CMD e CNS permanece pendente. Os próximos pontos são entidades auxiliares, projéteis, movimentos condicionais e validação de cada rota contra adversários em movimento. As regras de combate ainda são parciais.

## Desempenho no RPCS3

O desenho reaproveita linhas repetidas do panorama, elimina pixels fora da tela antes dos laços internos e grava áreas opacas sem mistura de cores. A renderização interna continua em 720p com ampliação pelo RSX para 1080p.

- Em 720p, Shukaku contra Madara sem gravação, 15 amostras variaram de 55,76 a 60,38 FPS com mediana de 59,94.
- O vídeo de 40 segundos em 1080p mostra menu, seleção e luta com áudio e legendas de FPS. A captura a 30 quadros por segundo é independente da taxa indicada pelo emulador. Entre 18 e 40 segundos, 22 amostras variaram de 30,87 a 49,34 FPS com mediana de 41,55. A 0.14 marcou 42,17 na mesma janela. Não houve ganho mensurável nessa comparação.
- Em 1080p sem gravação, repetindo a seleção do vídeo, 22 amostras variaram de 47,79 a 60,15 FPS com mediana de 58,52.

As amostras vêm do título da janela uma vez por segundo. Os combates variam entre execuções. A meta de 60 FPS constantes ainda não foi demonstrada.

---

# Mugen Battle Clímax 0.14 | NMBC00014

## XMB e instalação

✔️ O título registrado no PARAM.SFO é **Mugen Battle Clímax**. O ícone de 320×176 usa a imagem 3,3 de systemHD.sff sem o selo Naruto. O ICON0.PNG instalado no RPCS3 é idêntico ao arquivo em ps3. O novo identificador permite manter a 0.13 instalada e usa configurações separadas.

Reutilizei a biblioteca de recursos do jogo, PSL1GHT, compilador PPU, zlib, stb, ferramentas NPDRM, RPCS3 0.0.44-20769 com firmware 4.93 e OpenGL, Xvfb, PulseAudio e FFmpeg. Reconverti lutadores, retratos, sons e efeitos. Compilei o pacote com bash ps3/build.sh --reuse. O ZIP inclui os recursos convertidos e o procedimento em ps3/README.md.

🟡 O instalador sem interface avisou sobre uma diferença de 50.369 bytes e abortou ao encerrar, após registrar sucesso. Conferi o conteúdo de release contra os arquivos instalados sem encontrar divergências. Executei o EBOOT instalado em 720p e 1080p. O Super Slim físico continua sem validação. O console precisa suportar homebrew.

## Desaparecimento nos combos

✔️ O conversor usava uma imagem transparente de 1×1 para elementos AIR sem desenho. A versão 0.14 mantém a pose anterior da mesma ação ou a primeira visível quando o vazio abre o golpe. Essa escolha pode tirar um breve desaparecimento intencional de teleporte. A posição do lutador e o momento da troca de lado continuam sob controle da simulação.

Comparei 8.612 registros da 0.13 com os atuais usando ps3/check_pose_regression.py e as duas pastas release/USRDIR. Foram corrigidas 39 poses em 20 lutadores. As durações, caixas de ataque e de defesa permaneceram iguais. O teste de recursos agora rejeita quadros de ataque totalmente transparentes. Ele não detecta todas as formas de ocultação por outros sprites ou deslocamentos.

## Elenco e testes

✔️ A animação 3450 indicada em common1.cns recuperou a pose inicial de nove entradas. As 134 agora são selecionáveis. Conferi Isobu contra Madara em 720p. Os testes passaram em 1.134 espaços de golpes, 3.368 pares de limites espelhados, 6.960 amostras de câmera nas 29 arenas, 3.359 referências sonoras e 949 efeitos.

🟡 As nove entradas ainda têm animações limitadas. Shukaku, Saiken, Chomei e Gedo Mazou não acertaram Madara nas distâncias simuladas. Contra o mesmo alvo parado, 105 lutadores acertaram pelo menos dois golpes no ar e as 17 sequências importadas de troca de lado conectaram. Há 45 entradas com especial, 41 com super e 107 com carga. Consulte [combos](COMBOS.md) e [golpes](GOLPES.md).

❌ A execução integral de CMD e CNS, incluindo estados auxiliares e projéteis complexos, continua pendente. O protótipo usa regras próprias. O próximo teste deve cobrir alcances dos gigantes e comparar visualmente cada sequência com a referência.

## Desempenho

A câmera em movimento desenha o cenário diretamente no buffer de transferência. O fundo só é guardado para reutilização quando a câmera estabiliza. A saída de 1080p usa a ampliação pelo RSX do quadro interno de 720p.

- Em 720p sem gravação, Isobu contra Madara, 12 amostras ficaram entre 45,28 e 60,15 FPS com mediana de 59,87.
- O vídeo de 40 segundos em 1080p inclui menu, seleção e luta. A captura é de 30 quadros por segundo. As legendas usam a taxa informada pela janela do emulador. Entre 18 e 40 segundos, 22 amostras ficaram entre 27,63 e 51,98 FPS com mediana de 42,17. Na 0.13 a mediana nesse intervalo foi 37,93.

São cenas e cargas variáveis. Esses números não isolam o ganho da otimização nem demonstram 60 FPS constantes no PS3.

---

# Battle Climax 0.13 | NMBC00013

## Inicialização e vídeo

✔️ Reproduzi no RPCS3 a saída da 0.12 em 1920×1080 com código 3. O programa exigia exatamente 1280×720. Isso pode explicar a volta ao XMB no Super Slim. Na 0.13 os buffers seguem a resolução informada pelo sistema. O jogo continua renderizando em 1280×720. Em 720p usa DMA direto e em 1080p usa ampliação bilinear pelo RSX. Removi o buffer de profundidade sem uso no desenho 2D. A troca de resolução preserva as coordenadas de colisão.

✔️ Reutilizei PSL1GHT, compilador PPU, ferramentas de PKG, recursos convertidos, RPCS3 0.0.44-20769 com firmware 4.93 e OpenGL, Xvfb, PulseAudio e FFmpeg. Compilei com `bash ps3/build.sh --reuse`. Instalei o PKG e executei o EBOOT instalado até a luta em [720p](Tela720.png) e [1080p](Tela1080.png). O instalador sem interface indicou sucesso, mas avisou sobre uma diferença de 48.384 bytes e abortou ao encerrar. A comparação de todos os recursos em release com os instalados não revelou divergências.

🟡 O Super Slim precisa de suporte a homebrew. Não testei em hardware físico. Se a saída persistir, confira a última etapa gravada em `/dev_hdd0/game/NMBC00013/USRDIR/startup.txt`. A ausência do arquivo também pode indicar que o executável nem entrou em main ou que a escrita falhou. Outras resoluções permanecem sem validação.

## Câmera e desempenho

✔️ O zoom do cenário agora respeita a área útil acima e abaixo do piso, separadamente do zoom dos lutadores. O piso permanece alinhado. A arena 13 exclui a descontinuidade a partir da linha 940. Os testes de limites passaram em 6.960 passos nas 29 arenas. Conferi visualmente os saltos e o afastamento na arena 13 nesta versão.

🟡 O vídeo de 40 segundos mostra menu, seleção e luta no modo Espectador. A captura a 30 quadros por segundo inclui amostras do título do RPCS3. Entre 18 e 40 segundos, 22 amostras variaram de 18,33 a 47,32 FPS com mediana de 37,93. O desempenho inclui o custo da gravação. Falta medir no console e otimizar para 60 FPS estáveis.

## Combate

✔️ Corrigi a troca de lado junto à borda, a temporização vertical, estados intermediários e quadros invisíveis. Tobi War agora respeita pausas independentes de 10 e 20 ciclos para atacante e defensor. Sasuke Indra, Hanzo, MaskedMan e Tobi War completaram as quatro rotas pendentes. As 17 rotas importadas conectaram em simulação nativa contra Madara parado.

✔️ Passaram os testes de lógica, recursos e 3.332 verificações de contato espelhadas. Entre 125 lutadores simulados, 105 conseguiram pelo menos dois acertos aéreos e 70 chegaram a três ou mais. Consulte [combos](COMBOS.md) e [golpes](GOLPES.md).

🟡 O protótipo ainda tem regras próprias. Há especiais em 45 entradas e supers em 41. Os testes não cobrem todas as combinações de adversários. Faltam poses iniciais utilizáveis em nove entradas e a execução integral dos estados originais do MUGEN.

---

# Battle Climax 0.12 | NMBC00012

## Combos e variantes

Conferi a sequência de 103 a 111 segundos do vídeo fornecido e os CMD e CNS das 134 entradas. A [tabela de combos](COMBOS.md) separa as referências nos arquivos originais, os estados convertidos e os resultados dos testes. A [tabela de golpes](GOLPES.md) lista os atalhos terrestres e custos. Nove personagens não apresentaram uma pose inicial utilizável no conversor.

Em Naruto Kurama, X seguido de Quadrado duas vezes permite passar pelos estados 200, 310 e 320. Os dois últimos usam PosAdd no ciclo 4 e Turn no ciclo 5. No ar há uma sequência de 600 para 610 e 620. Madara também possui esses três estados aéreos, com deslocamentos diferentes. A [sequência de imagens](Combos.jpg) mostra a troca de lado perto de 18 segundos e o combo aéreo entre 20 e 21 segundos na captura do RPCS3.

O port guarda a próxima entrada por até sete ciclos de simulação e aceita o comando durante a pausa de impacto. X, Quadrado e Triângulo selecionam continuações a, b e c quando reconhecidas. O deslocamento usa a posição e as larguras dos lutadores. Se não houver espaço atrás do adversário, a troca é suprimida. O conversor agora preserva quadros invisíveis de transição das novas ações. A CPU pode variar a continuação e atacar na descida do salto.

## Cobertura e testes

Em simulação nativa com os dados exportados, 125 lutadores enfrentaram Madara parado. Testei os dois lados e cinco distâncias. Dos 125, 113 acertaram pelo menos um golpe em sequência iniciada no ar, 105 conectaram dois ou mais e 68 chegaram a pelo menos três. Para as trocas de lado também testei aberturas alternativas e três continuações mistas. Dos 17 personagens com instruções de reposicionamento e giro convertidas, 13 acertaram após a mudança de lado. Os quatro sem confirmação foram Sasuke (entrada 19), Hanzo, MaskedMan e Tobi War. Um resultado zero indica ausência de acerto nas situações testadas. A gravação do emulador cobre Naruto Kurama contra Madara.

- O teste C de contatos validou 3.304 pares de limites nas duas orientações em 1.111 espaços de golpe. A verificação de recursos encontrou 928 efeitos para 118 personagens e 3.292 referências de áudio não vazias. O banco voices.pcm elimina cópias idênticas dos sons. O teste de câmera passou nas 6.960 amostras das 29 arenas.
- Reutilizei PSL1GHT, zlib, stb, Python, Pillow, FFmpeg, PulseAudio e Xvfb. Reconverti os recursos com combat_assets.py, hud.py, pack_audio.py e sparks.py. Compilei com bash ps3/build.sh --reuse. O PKG de 92.612.528 bytes contém PARAM.SFO, ICON0.PNG e EBOOT.BIN. SHA-256 `6e31670dbfac07203d99e74fa8b6b67616591526fdf0011ba91c78039edf4b4f`.
- RPCS3 0.0.44-20769, firmware 4.93 e OpenGL em 720p. O instalador confirmou sucesso, avisou “Missing 46896 bytes” e abortou ao encerrar. Os recursos de entrada coincidiram com os da instalação. O EBOOT instalado executou o treino gravado. No MP4 de 38 segundos a 30 FPS, as 38 amostras do emulador tiveram mediana de 59,805 FPS, máximo de 60,64 e mínimo de 32,52 no menu.

## Limitações

O conversor reconhece um subconjunto de MoveHit, MoveContact, PosAdd, Turn, VelSet e AnimElem. A janela de entrada e os atalhos são adaptações. Ainda faltam as condições completas de script, outras rotas aéreas, clones, projéteis, transformações, animações de fundo e validação em console físico. Doze ações incompletas foram descartadas. Há especiais em 45 personagens, supers em 41 e recarga em 107. A prioridade seguinte é conferir as quatro trocas sem acerto confirmado e as transições que dependem de Helper.

---

# Battle Climax 0.11 | NMBC00011

## Câmera e ritmo da partida

Comparei os segundos 103 a 114 da referência com a captura da 0.10 a partir de 16 s. A referência alterna aproximações, recuos, golpes com efeitos de luz e saltos. A 0.10 mostrava o treino com alvo parado e a câmera frequentemente atingia o mesmo limite de zoom em quase toda a luta. A nova [sequência de 24 quadros](Camera.jpg) mostra Naruto Kurama Mode e Madara no modo Espectador na arena Madara vs 5 Kage. A luta começa por volta de 17 s. Por volta de 31 s aparece o punho estendido e em seguida a câmera acompanha os saltos.

A escala de perto dessa arena passa de 0,70 para 0,90, cerca de 29% de aumento no tamanho linear dos personagens à mesma distância curta. O alvo de zoom varia com a separação e altura. O centro segue o ponto médio com suavização e a câmera abre para manter os dois corpos visíveis. O HUD continua em coordenadas de tela. A curva é um ajuste visual do port. Em dois panoramas baixos o salto extremo exigiu estender a última linha do cenário atrás do HUD. O nível de zoom e a velocidade de acompanhamento ainda precisam de comparação quadro a quadro.

A CPU passou a manter decisões por vários ciclos para se aproximar, recuar, saltar, defender e carregar energia. Os dois lados usam a mesma rotina no modo Espectador. As decisões usam distância, espaço até a parede, recuperação e nível de dificuldade. O adversário parado continua disponível no treino. A IA permanece uma aproximação e os ciclos da simulação e a velocidade da gravação foram preservados.

## Efeitos, custo e testes

- O conversor lê o primeiro Explod de impacto compatível com MoveHit, com ação AIR de 7000 a 7099, posição, escala, orientação e duração. Reaproveita sprites idênticos do SFF. O arquivo comprimido ocupa cerca de 2,1 MiB e o banco de pixels descomprimido usa 12.529.640 bytes. Há 449 efeitos associados a golpes de 117 lutadores. A composição aditiva é aproximada e só um efeito por atacante pode ficar ativo.
- ps3/check_camera.sh verificou 6.960 amostras sintéticas distribuídas pelas 29 arenas com aproximação, afastamento e salto. ps3/check.sh passou nos testes de combate e menu. ps3/check_all_contacts.py passou em 1.618 pares de verificações nos 565 espaços de ataque. ps3/check_assets.py validou os 449 vínculos de efeitos, as imagens, os limites do banco e 1.673 clipes de áudio. A captura do emulador cobre apenas o confronto indicado acima.
- Reutilizei PSL1GHT, zlib, stb, Python, Pillow, Xvfb, PulseAudio e FFmpeg. Mantive os recursos de combate da 0.10, gerei sparks.gz com ps3/sparks.py e compilei com bash ps3/build.sh --reuse. O script de conversão completa também extrai os CMD.
- PKG com PARAM.SFO, ICON0.PNG e EBOOT.BIN de 100.687.424 bytes no total. SHA-256 `c52396b7375c2f8bb549228ff38715b3780b6b4120fd380ca9f0343d153d46f4`. RPCS3 0.0.44-20769, firmware 4.93, OpenGL em 720p. O instalador confirmou sucesso e registrou “Missing 48354 bytes”, depois abortou ao encerrar. Os recursos convertidos coincidiram com a instalação e a execução usou o EBOOT instalado.

## Desempenho

A gravação H.264 com áudio AAC tem 40 segundos a 30 FPS. Os números sobrepostos vêm do RPCS3, amostrados aproximadamente uma vez por segundo.

| Trecho | Amostras | Mínimo | Mediana | Máximo |
|---|---:|---:|---:|---:|
| Menu e entrada até 17 s | 17 | 51,46 | 59,56 | 61,14 |
| Combate de 17 a 40 s | 23 | 45,51 | 59,84 | 60,58 |

## Pendências

O [repertório](GOLPES.md) permanece em 108 personagens com sequência de X, 45 com especial, 41 com super e 107 com recarga. Faltam suporte integral a Helper e Projectile, transições cinematográficas, demais efeitos, animação dos fundos, nove personagens, estabilidade de desempenho e teste em console físico. O próximo passo de otimização é reduzir a reamostragem do panorama pela CPU durante o zoom.

---

# Battle Climax 0.10 | NMBC00010

## Golpes e comandos

[Consulte a tabela por personagem](GOLPES.md). A versão inclui 565 espaços de ataque preenchidos nos 125 lutadores disponíveis. Um estado pode aparecer em mais de um espaço. Nove seleções continuam indisponíveis.

| Recurso | Cobertura nos dados exportados |
|---|---:|
| Primeira transição de combo em X | 108 personagens |
| Sequência com pelo menos duas transições | 77 personagens |
| Especial em L1 | 45 personagens |
| Super em R1 | 41 personagens |
| Especial e super no mesmo personagem | 19 personagens |
| Recarga em L2 | 107 personagens |
| Golpes com múltiplas ativações AnimElem | 4 espaços |

A importação reconhece transições de ChangeState com comando a e MoveContact ou MoveHit. O jogo guarda X durante a pausa e distingue contato defendido de acerto. Uma sequência permitida pode errar por distância ou terminar após a recuperação do adversário. A IA pode tentar continuar sequências e gastar energia, mas ainda segue regras simplificadas. Os botões adicionais são atalhos do port. O treino começa com 9000 pontos para facilitar testes.

Para L1 e R1 selecionei um estado terrestre por faixa de energia com ChangeState no CMD, dano literal positivo, HitDef direto e caixa Clsn1 no AIR. Usei o requisito de energia como custo e o limiar de 2000 como classificação provisória. Isso pode divergir de PowerAdd, dos nomes originais e das condições de transformação. L2 usa o ganho constante do estado 500 quando reconhecido. A recarga não reproduz a animação desse estado.

A versão lê até 36 quadros por ação e 16 caixas de cada tipo por quadro. A reativação usa gatilhos AnimElem literais do primeiro HitDef. Não há interpretação completa de variáveis, de todos os gatilhos nem de cada HitDef alternativo. Mantive o limite de 8 MB de pixels por lutador e armazenei até 18 trechos de áudio por lado. Corrigi a leitura dos IDs de estado para buscar os sons. Foram validados 1673 trechos não vazios. Seis ações adicionais com quadros incompletos ficaram desativadas em Sasuke Hebi CS2, Kurenai, Boruto time skip e Kawaki. Consulte conv10.log e hud10.log no ZIP.

## Validação

- ps3/check.sh passou nos testes de combo durante pausa, carga e consumo de energia, reativação por quadro, defesa, salto, recuo e contato.
- ps3/check_assets.py conferiu os 29 mapas e os recursos dos 125 lutadores. ps3/check_all_contacts.py executou a rotina C com os dados exportados dos 565 espaços. Nos 1618 pares de verificações, uma caixa vulnerável pontual na borda dianteira foi atingida e um pixel além ficou fora, nas duas orientações. O teste isola cada caixa. Não garante que um golpe alcance todos os adversários ou reproduza o tempo do MUGEN.
- A gravação de 32 segundos mostra o treino com Naruto The Last e Sasuke Kid. O HUD indica dois acertos perto de 17 s. L1 foi acionado em 19,75 s e R1 em 22,91 s. O vídeo H.264 com áudio AAC tem 30 FPS. Em 32 amostras do RPCS3 a mediana foi 59,645 FPS, mínimo de 38,20 e máximo de 60,64. As quedas de desempenho continuam.
- Reutilizei PSL1GHT, zlib, stb, Python, Pillow, FFmpeg, Xvfb e PulseAudio. Reconverti os recursos de combate e áudio com combat_assets.py e hud.py e compilei com bash ps3/build.sh --reuse. O pacote de 98.490.800 bytes inclui ICON0.PNG, PARAM.SFO e EBOOT.BIN. SHA-256 `253bad0b9aca3c2c266af9e559cc686679e29a77fc2963daf820fe7ff5ef0613`.
- RPCS3 0.0.44-20769 com firmware 4.93 e OpenGL em 720p registrou instalação bem-sucedida e aviso “Missing 48302 bytes”. O instalador abortou ao encerrar. Todos os arquivos de entrada coincidiram com a cópia instalada. A captura usou o EBOOT instalado. Falta validar em console físico.

## Limites

A maior lacuna é o suporte a Helper, Projectile, agarrões, transformações e sequências cinematográficas que transferem o dano para outros estados. A próxima etapa é executar esses estados com seus próprios eixos, caixas e tempo de vida. A câmera, os efeitos, a IA, os sons e o HUD permanecem parciais. Os cenários continuam estáticos.

---

# Battle Climax 0.9 | NMBC00009

## Correção do punho

No estado 210 de G6_Naruto_Bijuu o quadro 200,11 mede 128 por 60 e começa em x = -20. O eixo escolhido entre a faixa preta e os dedos fica em torno de x = 87 em coordenadas locais. É uma adaptação visual solicitada, ausente no HitDef. A caixa original de ataque continua de x = 12 até 105. Quando há contato terrestre sem defesa mais perto do que o eixo escolhido, o defensor se afasta em quatro ciclos durante a pausa de 12 ciclos. Na escala desse Naruto, em contato de perto com 120 pixels de distância, o espaço entre os eixos passa a 348 pixels antes do deslizamento. O recuo normal de 16 pixels no primeiro ciclo e o atrito continuam depois da pausa. O ajuste respeita a borda da arena e nunca puxa de volta um alvo distante. Ele não se aplica ao bloqueio, ao alvo no ar ou aos outros ataques.

## Dados e efeitos

- O conversor lê os dois componentes de air.velocity e o componente vertical de ground.velocity. Em 247 dos 250 ataques convertidos há movimento aéreo diferente de zero após aplicar os padrões. Em caso de expressão sem suporte, X usa a velocidade terrestre e Y usa zero. Durante a trajetória aérea não se aplica atrito de chão.
- O tremor segue envshake.time em 218 golpes com duração positiva. A amplitude aproximada é de três pixels para cima e para baixo. O HUD permanece fixo.
- ps3/check.sh passou nos testes de alinhamento nos dois sentidos, duração do tremor, velocidade aérea, pausa, defesa, alcance, parede e salto. ps3/check_assets.py validou dados de 125 personagens, 29 cenários e 745 clipes. A cobertura visual desta versão se limita ao confronto gravado.

## Ambiente

Reutilizei PSL1GHT, zlib, stb, Python, Pillow, FFmpeg, PulseAudio, Xvfb e RPCS3 0.0.44-20769 com firmware 4.93 e OpenGL. Reconverti os lutadores pelo combat_assets.py e compilei com bash ps3/build.sh --reuse. O instalador registrou sucesso, aviso “Missing 46852 bytes” e abortou ao encerrar. A comparação encontrou todos os recursos de entrada idênticos no jogo instalado, além de PARAM.SFO, ICON0.PNG e EBOOT.BIN. Iniciei o executável instalado em 720p.

SHA-256 do PKG `6a0fec60bb77bc961a2a94909aeadc051bb7f7a8cd790e3a46d5d051ec72f564`.

## Desempenho e limites

A primeira tentativa de captura caiu a 14,25 FPS e os comandos automatizados abriram outra tela. Repeti o teste após reiniciar o emulador. Na gravação publicada de 28 segundos a 30 FPS, as amostras do RPCS3 ficaram assim.

| Intervalo | Mínimo | Mediana | Máximo |
|---|---:|---:|---:|
| Menu, seleção e transição (0 a 14 s) | 50,74 | 59,87 | 60,59 |
| Entrada e luta (14 a 28 s) | 54,57 | 59,70 | 60,18 |

[Sequência do golpe aos 15 segundos](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-09/Contato.jpg). O primeiro contato ainda pode ocorrer no braço. O ajuste desloca o alvo para o punho durante a pausa.

Continuam parciais a reação no ar, a compatibilidade CMD e CNS, múltiplos acertos, especiais, IA, efeitos, sons, câmera e HUD. Faltam animações dos fundos, nove personagens, 60 FPS sustentados e validação no PS3 físico.

---

# Battle Climax 0.8 | PS3 • NMBC00008

## Contato do soco estendido

Na gravação da 0.7, o segundo jogador sempre aparecia na frente. Ao receber dano ele se deslocava 25 pixels imediatamente e ficava branco durante a pausa. Na 0.8 a ordem de desenho segue sprpriority dos ataques e o personagem atingido mantém as cores da animação. Removi o deslocamento fixo.

O estado 210 de G6_Naruto_Bijuu tem sprpriority 2 e VelSet inicial de 1. A caixa Clsn1 do quarto quadro da ação 210 vai de (12, -46) até (105, -11). Ela inclui o braço e o punho. Mantive o contato possível em toda a extensão prevista pelo AIR, inclusive a curta distância. O golpe usa pausa de 12 ciclos e ground.velocity de -4. Depois da pausa o defensor desliza para longe do atacante, inicialmente 16 pixels de mundo por ciclo, com atrito de 0,85 para Madara. O zoom muda o deslocamento em tela.

O conversor extrai valores literais de ground.velocity, guard.velocity, VelSet horizontal inicial, stand.friction e sprpriority para os dois ataques de cada lutador convertido. Na falta de valor literal usa recuo zero, defesa igual ao recuo terrestre, avanço e prioridade zero e atrito 0,85. Não executa expressões arbitrárias. A reação aérea ainda usa o modelo horizontal terrestre e a pausa continua compartilhada.

## Testes

- ps3/check.sh passou com teste de alcance exato, ausência de deslocamento durante a pausa, primeiros passos de recuo, defesa espelhada, parede e salto.
- ps3/check_assets.py conferiu as 29 arenas, 125 lutadores, 745 clipes e os dados específicos do estado 210. O teste de arena por arena no emulador permanece documentado na 0.7.
- Reutilizei PSL1GHT, zlib, stb, Python e os recursos de interface, arenas e áudio da 0.7. Reconverti os lutadores com combat_assets.py, compilei com bash ps3/build.sh --reuse e instalei o PKG no RPCS3 0.0.44-20769, OpenGL, firmware 4.93. O instalador registrou sucesso e o aviso “Missing 47852 bytes”, depois abortou ao encerrar. A pasta USRDIR instalada contém todos os recursos convertidos idênticos aos de entrada. A gravação usa o EBOOT da instalação.
- SHA-256 do pacote com PARAM.SFO, ICON0.PNG e EBOOT.BIN é `a408875fbcd44c37db9b8d1f4131db8bcf9e860e0d39b0f6f4d39c90f7f5748c`.
- A captura com FFmpeg e PulseAudio dura 28 s em 720p a 30 FPS. Em 28 amostras do RPCS3, mínimo de 45,98, mediana de 59,895 e máximo de 60,36 FPS. Entre 14,7 e 15,3 s a ponta do punho encontra Madara, há uma pausa e ele desliza para trás. A curta distância o braço também acerta. [Sequência da captura](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-08/Contato.jpg).

## Pendências

A validação visual cobre essa dupla e esse golpe. Faltam as reações aéreas, execução completa de estados e comandos, golpes especiais e múltiplos acertos, IA, sons e efeitos completos, câmera e HUD quadro a quadro, fundos animados, nove personagens, 60 FPS sustentados e teste em PS3 físico.

---

# Battle Climax 0.7 | PS3 • NMBC00007

## Medições no RPCS3

Comparei dez leituras do relógio a intervalos de um segundo no vídeo enviado (a partir de 103 s) e nas capturas do port (a partir de 14 s). Em nove segundos a referência caiu de 992 para 931, a 0.6 de 999 para 992 e a 0.7 de 998 para 938. A configuração framespercount de data/MugenClimax/fightHD.def exige 9 ciclos por unidade. A 0.6 usava 60. A simulação agora usa o tempo de sistema para executar 60 ciclos por segundo, recupera até quatro ciclos por desenho e guarda entradas entre ciclos. Quedas prolongadas ainda podem atrasar o jogo.

A gravação real de 28 s mostra o menu, seleção, carregamento e Versus com Naruto Kurama Mode e Madara na arena Madara vs 5 Kage. Em 28 amostras do emulador, a mediana foi 59,90 FPS, com mínimo de 46,82 e máximo de 60,43. O MP4 é de 30 FPS, sem acelerar a reprodução. O ritmo do relógio se aproximou da referência. Isso não comprova a duração de cada golpe.

Reduzi o ganho da mistura para 0,398107 do anterior antes da saturação, mantendo o ajuste do jogador. FFmpeg volumedetect em dez segundos a partir dos mesmos instantes deu os seguintes níveis em dBFS. São trechos distintos, sujeitos a diferenças de conteúdo.

| Gravação | Média | Pico |
|---|---:|---:|
| Referência | -11,4 | -0,1 |
| 0.6 | -10,2 | 0,0 |
| 0.7 | -18,2 | -2,5 |

## Movimento e contato

- O conversor lê constantes CNS de caminhada, salto, gravidade, altura, larguras no ar e no chão e escalas por eixo. Para a dupla gravada, o avanço passou de 8 para 16 pixels do mundo por ciclo (4 unidades originais), com salto de -9 e gravidade de 0,44 em unidades originais.
- Desenho e colisões usam a mesma escala da pose. As caixas AIR têm cantos normalizados, até 16 por tipo por quadro. Removi os retângulos genéricos. Sem caixa vulnerável não há dano. A separação dos corpos leva em conta paredes e cruzamentos no ar. A câmera considera as larguras dos corpos e a altura do salto dentro do panorama.
- Para os 125 lutadores convertidos há dois ataques com HitDef e Clsn1 ativa. Quando 200 ou 210 não servem, o conversor escolhe outra ação terrestre válida. Essa escolha pode mudar o golpe original. Dano, dano na defesa, pausa e reação usam constantes quando disponíveis e aproximações quando dependem de expressões. Persiste o limite de um acerto por ataque.
- O contador de combos usa sprites de VPHD_Combo.sff. O conversor encontrou 745 clipes para 750 eventos dos golpes selecionados. Três eventos são silêncios explícitos. Os estados 200 e 215 de Boruto time skip pedem S2,1 ausente no banco. Mantive silêncio nesses dois casos. O recorte mono de até meio segundo limita vozes e efeitos.

## Compilação e testes

Reutilizei PSL1GHT, compilador PPU, RSX, zlib, stb JPEG, Python com Pillow e NumPy, FFmpeg, PulseAudio e Xvfb. Compilei com bash ps3/build.sh --reuse. O pacote inclui ICON0.PNG, PARAM.SFO e EBOOT.BIN. O limite de pixels armazenados por lutador é 8 MiB. Consulte ps3/README.md para reprodução.

- PKG de 89.632.464 bytes com SHA-256 `16ef73e6b1596cde6c948ee1169042f95aee01335b00afcf2795a08f0ace3765`.
- RPCS3 0.0.44-20769, firmware 4.93, OpenGL, 720p. O instalador sem interface registrou sucesso, aviso “Missing 48352 bytes” e abortou ao encerrar. Na comparação com a pasta de empacotamento, apenas EBOOT.BIN tinha 48 bytes adicionais, todos zero ao final. A execução e as capturas usaram a instalação. A compatibilidade em PS3 físico continua em aberto.
- ps3/check.sh passou nos testes de alcance, defesa, entrada pendente, parede, cruzamento por salto e 30 ciclos em dez intervalos de 50 ms. ps3/check_assets.py validou 29 arenas, os dois ataques dos 125 lutadores e os clipes. Os testes automáticos não cobrem todos os confrontos.

- [As 29 arenas](https://github.com/hunter007891-cpu/Naruto-mugen/tree/entrega-combate-07/maps07) entraram em combate no RPCS3. Conferi as 29 capturas e os 29 fundos no log. O teste cobre a entrada em luta, sem avaliar partidas inteiras.

## Pendências

Ainda faltam nove personagens, execução completa de CMD e CNS, especiais, múltiplos acertos, IA original, animação de cenários, efeitos e validação quadro a quadro do HUD e da câmera. O próximo passo é comparar sequências idênticas de comandos e substituir as aproximações por execução dos estados originais.

---

# Battle Climax 0.6 • câmera e interface

## ✔️ Referência e teste no RPCS3

Baixei o vídeo fornecido no Drive, de 640×360 e aproximadamente 542 segundos. Comparei o menu, as opções, a seleção e o combate, em especial a abertura a 1 min 42 s. A captura Abertura.png é um quadro da execução do PKG, reduzido à resolução da referência. O vídeo do Drive não está incluído na distribuição.

A partida gravada usa Naruto Kurama Mode e Madara na arena Madara vs 5 Kage. O DEF define início em −450 e +450, zoom máximo de 0,7 e piso em 600. Em 640×360, isso projeta os eixos iniciais aproximadamente em 162 e 478, com piso em 300. As posições visuais ficaram próximas da referência. As poses, os efeitos dourados, as fontes e a transparência ainda diferem.

## ✔️ Mudanças

- Retirei as faixas de instrução e identificação acrescentadas sobre o menu e a seleção. O título e os textos já presentes na arte do MUGEN permanecem. A seleção usa os cursores do systemHD.sff e 29 miniaturas de VP_MBCStage.sff. Os ajustes em português rolam dentro da moldura de opções original. Ajuda, remapeamento e formação de equipes continuam adaptações do port.
- O HUD usa os retratos 9000,95 dos 125 lutadores disponíveis, os nomes displayname dos DEF e o círculo animado do relógio. Mantive o HUD de combate original, interpretando o pedido de remoção como referente aos painéis adicionados pelo port.
- A nova exportação compõe uma área maior do cenário. Exportei 29 panoramas de 1920×1080 com os parâmetros de câmera. Corrigi o tratamento de HiRes em Konoha Destroyed e 5 Kages Meeting. A câmera segue os eixos dos personagens e leva em conta limites, distância, tensão e saltos. A PPU reutiliza o fundo projetado enquanto a câmera não muda. O RSX recebe a imagem final de 1280×720.
- O conversor verifica estados auxiliares referenciados por Helper e eventos PlaySnd declarados após HitDef. Resolveu mais 14 entradas. Nos 750 eventos avaliados, 711 contêm áudio, três têm silêncio explícito e 36 continuam sem som por falta de uma correspondência segura. Faltam 10 movimentos, 12 acertos e 14 bloqueios. Detalhes em hud06.log. As músicas usam G.711 µ-law mono de 24 kHz com perdas para manter o pacote em um único arquivo.

## 🟡 Resultados e limitações

O código-fonte do motor original não está disponível nos arquivos utilizados. Usei o vídeo para comparação visual. O cálculo da câmera é uma aproximação baseada nos DEF. O motor de combate próprio já presente na versão 0.5 permanece. Não extraí lógica de combate do vídeo. Ajustei posições iniciais e escala visual. A escala de colisão herdada pode diferir da escala de desenho. Persistem limitações de física, comandos, IA, personagens, especiais e equipes. Cenários continuam com camadas estáticas. A câmera é limitada à arte exportada e não há parallax completo. O enquadramento e o chão ainda precisam de revisão individual.

Reutilizei PSL1GHT, zlib, stb_image, Python 3.12, Pillow, NumPy, FFmpeg e RPCS3 conforme histórico. O pacote NMBC00006 inclui PARAM.SFO, ICON0.PNG padrão e EBOOT.BIN. O instalador confirmou sucesso e apontou uma diferença contábil de 40.693 bytes. Os recursos instalados conferem. O EBOOT contém os mesmos bytes mais 32 zeros ao fim. O download do GitHub conferiu byte a byte com o pacote de 88.922.400 bytes usado no teste.

SHA-256 do PKG `361e0cb06968921bfd5d12cff69c03e5232e2fbe2aed43bf49f5234927e3c601`

Os testes ps3/check.sh e ps3/check_assets.py passaram. O segundo verificou os 29 conjuntos de câmera, imagens e miniaturas, 125 retratos e tamanhos de clipes. O teste de abertura de todos os mapas na versão 0.4 não valida a nova câmera em cada arena. Nesta build, testei o menu, as opções, a seleção e a luta em Madara vs 5 Kage no RPCS3 0.0.44-20769 com OpenGL e firmware 4.93. A captura a 30 FPS inclui som e as leituras do emulador adicionadas na edição. Em 28 amostras, a mediana foi 59,56 FPS e o intervalo foi de 28,77 a 60,67 FPS. O mínimo ocorreu perto de 23,5 s. Não houve teste em console físico.

## ❌ Próximas verificações

Comparar os demais mapas com as respectivas execuções originais, completar as camadas móveis e as referências sonoras, verificar escala de colisões e investigar as quedas de desempenho. A reprodução exata do motor exige uma implementação compatível comprovada ou acesso ao código original. Instruções de compilação em ps3/README.md.

---

# Battle Climax 0.5 • HUD e áudio

## ✔️ Teste dos mapas da versão 0.4

No RPCS3, entrei no Versus com Naruto Kid e Sasuke Kid em cada um dos 29 mapas do PKG 0.4. Capturei uma imagem por luta e comparei a área central com os 29 fundos por diferença média absoluta de cor. Em cada captura, o arquivo mais próximo foi o da arena selecionada. O teste confirma carregamento e entrada em combate, sem avaliar uma partida inteira por arena. Os fundos permanecem estáticos. Há recortes, camadas ausentes e desalinhamentos de chão, por exemplo em Konoha Destroyed. Hidden Leaf Village Reconstruction continua ausente do material disponível. A versão 0.5 reutiliza os mesmos arquivos de arena.

[Galeria de capturas do RPCS3](https://github.com/hunter007891-cpu/Naruto-mugen/tree/entrega-combate-05/maps04)

## 🟡 Alterações da versão 0.5

- O conversor lê as ações 301 e 302 de fightHD.def e os sprites originais de fightHD.sff. A abertura usa 18 entradas em 76 ciclos e o encerramento usa 43 em 96 ciclos. A PPU reutiliza imagens repetidas e decodifica somente trechos visíveis em uma tabela de 18.047.292 bytes carregada uma vez. O último quadro transparente encerra o aviso. A interpolação de escala e a mistura aditiva não são exatas. O relógio e as barras ainda não têm todas as animações.
- A busca de sons passou a considerar a animação do estado e o controlador PlaySnd. O conversor separa eventos de movimento, acerto e bloqueio, respeita silêncio explícito e remove as substituições pelo banco de Naruto Kid. Dos 750 eventos, 697 têm áudio convertido, três indicam silêncio e 50 permanecem sem referência resolvida. Esses 50 ficam sem som, sendo 16 movimentos, 16 impactos e 18 defesas. Os detalhes estão em hud05.log no ZIP. A leitura ainda não executa todas as expressões e condições do CNS. Um canal por jogador limita sobreposições.
- Os testes de ps3/check.sh incluem seleção do banco de áudio, silêncio explícito, referências ausentes, navegação, colisão e defesa. A build reutiliza o ambiente PSL1GHT, zlib, stb_image, Python, NumPy, Pillow e FFmpeg descritos abaixo. As instruções estão em ps3/README.md.

## ✔️ Validação do pacote

O PKG NMBC00005 tem 102.300.848 bytes, PARAM.SFO, ICON0.PNG e EBOOT.BIN. O RPCS3 registrou sucesso e um aviso de diferença de 33.690 bytes no cálculo do instalador. Os recursos instalados conferem. O executável preservou o conteúdo e ganhou 32 bytes ao fim. O pacote baixado do GitHub confere byte a byte com o arquivo usado no teste. SHA-256 do PKG

`f12c63f6991cb7eb58bece426aba17be81b23fb004f7d1dd42d4194f66716059`

No RPCS3 0.0.44-20769, firmware 4.93 e OpenGL em 720p, testei Valley of the End - Day. O vídeo de 25 segundos mostra menu, seleção, entrada, combate, encerramento e revanche. Nas 25 amostras do título da janela durante a captura, a mediana foi 59,84 FPS, com mínimo de 53,46 e máximo de 60,47. O vídeo foi gravado a 30 FPS.

## ❌ Pendências

Completar as referências de áudio e a sincronização dos eventos, animar os demais componentes do HUD e as camadas de cenário, corrigir o enquadramento, investigar o aviso do instalador e medir em PS3 físico. As limitações anteriores de personagens, especiais e equipes permanecem.

---

# Battle Climax 0.4 para PS3

## ✔️ HUD, seleção e áudio

A seleção inicia o combate ao confirmar a arena ou concluir a equipe nos modos com sorteio automático. Vida e tempo ficam em Opções. O rodapé de instruções e os painéis desenhados para a versão 0.3 foram retirados da luta.

A versão 0.4 usa as posições da seção Lifebar de MugenClimax/fightHD.def, as imagens de fightHD.sff para vida, dano recente, energia, início e fim da luta, as fontes VPHD_Time e VPHD_Power e a fonte de nomes EVE_KOF.fnt. O acesso ao vídeo de referência do YouTube retornou HTTP 403. A referência usada foi o material fornecido no RAR.

O conversor ps3/hud.py lê estados 200 e 210 dos CNS e procura os efeitos de movimento, contato e defesa nos bancos SND. Em Naruto Kid, os dois golpes indicam S5,6 para movimento, S1,6 para impacto e S4,1 para defesa. O som de confirmação do menu foi retirado dos impactos. Cada lutador ativo mantém seis clipes PCM mono de 16 kHz em memória, com duração máxima de meio segundo. A mistura no CellAudio usa o volume de efeitos. A captura contém os sinais de movimento e impacto, verificados por correlação com os clipes convertidos.

## ✔️ Build e teste

Reutilizei o ambiente PSL1GHT e RPCS3 descrito no histórico, sem instalar outro SDK. Extraí os arquivos CNS, SND, fontes e imagens adicionais com unrar. A conversão usa Python, NumPy e Pillow. A compilação PPU e o empacotamento geraram NMBC00004 com PARAM.SFO, ICON0.PNG padrão e USRDIR. Instruções em ps3/README.md. O ZIP inclui release, fontes, dependências de desenho e descompressão, hud.log e dados da captura. Os testes de ps3/check.sh passaram.

O instalador headless do RPCS3 confirmou a instalação e avisou sobre 33.655 bytes no cálculo do tamanho total. Comparei os arquivos com a árvore de empacotamento. O EBOOT instalado tem 16 bytes zero adicionais ao fim e o restante é idêntico. Executei esse EBOOT no RPCS3 0.0.44-20769 com firmware 4.93, OpenGL e 720p. A gravação mostra Versus, seleção, TrainingField, luta entre Naruto Kid e Sasuke Kid e encerramento. O vídeo de 25 segundos inclui áudio e a leitura de FPS do emulador. Nas 25 amostras, a mediana foi 59,92 FPS e o intervalo foi de 53,79 a 60,31 FPS. A gravação usa 30 quadros por segundo.

O PKG de 96.688.400 bytes foi baixado do GitHub e comparado com o arquivo local. SHA-256 do pacote

`8c039b6653f6fac48c8c454b5c0380da63831bc05ef77f9507c014792578dd96`

## 🟡 Limitações

O HUD usa quadros estáticos dos avisos de início e fim. Faltam animações completas, retratos, pontuação e contagem de rounds. A energia usa poweradd simples. O tempo conserva a contagem do protótipo. Não houve alteração da lógica de golpes com base no vídeo. Dos 750 clipes previstos para 125 lutadores, 108 entradas sem referência resolvida usaram efeitos do banco de Naruto Kid, incluindo 68 movimentos, 20 impactos e 20 defesas. O teste gravado cobre uma dupla.

## ❌ Próximos testes

Validar o HUD contra a execução original, completar os eventos de PlaySnd e HitDef, resolver os nove personagens pendentes e testar a instalação e o desempenho no PS3 físico. As limitações anteriores de especiais, cenários e modos de equipe permanecem.

---

# Battle Climax 0.3 • protótipo de combate no PS3

## ✔️ Entrega e verificação

O PKG NMBC00003 contém PARAM.SFO, ICON0.PNG padrão do PSL1GHT e USRDIR com EBOOT.BIN. Tem 91.849.984 bytes. O arquivo publicado no GitHub foi baixado e comparado byte a byte com o pacote instalado.

SHA-256 do PKG `de276dbf59cf1a0a57d62604db7b3c5a830a7970978c764d6c2f346017a61e4a`

O RPCS3 0.0.44-20769, com firmware 4.93 e OpenGL, registrou instalação bem-sucedida. Também avisou sobre diferença de 26.666 bytes no tamanho total declarado e abortou ao encerrar o instalador headless. A comparação recursiva do diretório instalado com build/pkg não encontrou arquivo ausente ou diferente. Em outra execução, iniciei o EBOOT instalado e joguei Versus com Naruto Kid e Sasuke Kid em TrainingField.

O vídeo de 25 segundos mostra menu, seleção, transição para a arena, salto, trocas de ataques, dano e vitória. A captura real a 30 quadros/s usa Xvfb, xdotool, FFmpeg e PulseAudio. O texto sobreposto vem do título da janela do emulador. Nas 25 amostras do trecho publicado, a mediana foi 56,27 FPS, com mínimo de 22,58 e máximo de 61,11. A queda mais forte ocorreu durante a luta, perto de 20,4 s. A medição inclui o custo de gravar na nuvem. Não comprova 60 FPS estáveis nem desempenho no console.

## ✔️ Implementação e ferramentas

Reutilizei os recursos extraídos do RAR fornecido, o SDK livre PSL1GHT, seu compilador PPU, ferramentas SELF e PKG, o RPCS3 e o ambiente de captura descritos no histórico abaixo. Acrescentei zlib 1.3.1 e stb_image com revisões fixadas em ps3/build.sh. O conversor usa Python e Pillow. FFmpeg converteu a música de TrainingField para PCM mono de 24 kHz e 16 bits. Essa faixa toca em todas as lutas. O impacto reutiliza um som da interface.

As telas e sequências do menu são lidas em gzip. Retratos e cenários usam JPEG com perdas. O carregamento mantém dois espaços fixos de 7 MB para pixels dos lutadores, sobrescritos nas trocas. A PPU compõe o quadro a 1280×720 e transfere a imagem ao RSX com buffers alternados. O áudio é lido em blocos. A versão 0.2 ocupava cerca de 412 MiB. A 0.3 cabe em um único arquivo no GitHub.

O teste ps3/check.sh passou nos percursos do menu e incluiu uma luta sintética com colisão, aplicação única de dano, defesa espelhada, pausa e saída. Os arquivos amostras.txt e steps03.txt no ZIP documentam o teste gravado. As instruções de compilação estão em ps3/README.md.

## 🟡 Compatibilidade parcial

- 125 dos 134 personagens tiveram dados convertidos. O teste gravado cobre uma dupla. Foram compostos 29 cenários estáticos. Camadas, escala, transparência e alinhamento do chão podem divergir.
- O conversor guarda até 36 quadros por ação e seis caixas por tipo por quadro. Reaproveita duração, eixos, espelhamento horizontal e Clsn1/Clsn2 quando disponíveis. Há ações substitutas, caixas aproximadas e escala inteira derivada da pose inicial. A lógica de dano, gravidade, guarda, recuo e CPU é própria. O relógio depende dos quadros executados.
- Nove slots sem pose inicial compatível ficam fora do sorteio e da confirmação. São Shukaku, Matatabi, Isobu, Son Goku, Saiken, Chomei, Gyuki, Datara e Gedo Mazou.
- Os modos compartilham a luta 1 contra 1. Há substituição por reservas, treino com opções de alvo e espectador com CPU. O menu ainda permite formações simultâneas que se comportam por turnos. A campanha e a sobrevivência não avançam por vários combates. O segundo controle físico não foi validado.

## ❌ Pendências

Implementar os comandos CMD, estados CNS, especiais, projéteis, IA e sons individuais, validar cada lutador, completar equipes simultâneas e cooperação, restaurar animações e músicas dos estágios e medir o custo de composição para migrar o desenho de sprites ao RSX. Nenhuma tarefa foi enviada às SPUs nesta versão. Investigar o aviso de tamanho do PKG e testar em PS3 físico antes de afirmar compatibilidade.

---

# Histórico das versões anteriores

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

## Resultado após a liberação da rede

✔️ Download completo do RAR5 de 3.741.186.952 bytes. O teste integral do UnRAR passou. O inventário em evidencias/inventario.json registra o SHA-256 e 2.617 caminhos, incluindo diretórios. Foram encontrados 197 SFF, 142 SND, 139 AIR, 138 CMD, 817 CNS e 222 DEF. O pacote original permanece em /workspace/scratch/game.bin, fora do Git por tamanho. O inventário não substitui o arquivo.

✔️ O readme indica MUGEN 1.1 Beta 1. O perfil DirectX usa 1280×720 e GameSpeed 60 na seção Config. A cadeia de configuração é data/mugen.cfg → data/systemHD.def → data/selectHD.def e data/MugenClimax/fightHD.def. A grade tem 15 linhas e 9 colunas. Os três EXE são de Windows. Não foi localizado código da engine em C, C++, Pascal ou Go. A execução no PS3 exige uma implementação compatível.

🟡 O leitor em src/roster.c compila para PPU e foi executado no Linux. Lê o primeiro campo de cada entrada, preserva ordem e normaliza barras. Não interpreta parâmetros de luta. A conferência sem distinção de caixa encontrou as 134 definições de personagens, uma posição aleatória e 29 de 30 cenários configurados. A verificação retorna 1 porque stages/Hidden Leaf Village Reconstruction.def está ausente. Manter o aviso e evitar carregar essa entrada até recuperar o cenário. A integridade do RAR não garante que o autor incluiu todos os arquivos.

Para reproduzir na raiz do projeto após instalar as dependências, use Bash com Python 3.11 ou superior.

```bash
source tools/env.sh
rar=/workspace/scratch/game.bin
python3 tools/rar_inventory.py "$rar" > /tmp/inventory.json
unrar-nonfree p -inul "$rar" '*/data/selectHD.def' > /tmp/selectHD.def
ppu-gcc -Wall -Werror -c src/roster.c -o /tmp/roster.o
gcc -Wall -Werror -DROSTER_CLI src/roster.c -o /tmp/roster
/tmp/roster < /tmp/selectHD.def | python3 tools/check_roster.py /tmp/inventory.json
```

✔️ O firmware oficial 4.93 passou na comparação MD5 com o identificador da URL da Sony. O RPCS3 registrou instalação bem-sucedida e abortou ao encerrar o instalador (134). Na abertura seguinte, padtest.elf executou com OpenGL Mesa llvmpipe em Xvfb. A janela de boas-vindas cobriu parte do exemplo. Não houve teste físico de controle. O firmware permanece local.

❌ Ainda não há execução do jogo, pacote instalável, vídeo de luta ou medição de FPS do port. A compilação do leitor produziu um objeto PowerPC, sem engine de combate ou renderização.

## Análise estática do executável Windows

Os três arquivos EXE do RAR são PE32 com quatro seções e sem dados após a última seção. Nenhum contém a assinatura EVB seguida de byte zero usada pelo evbunpack. O site do EnigmaVBUnpacker retornou HTTP 403. O código da alternativa evbunpack foi consultado, sem executar o extrator. Para descompilação foi utilizado o Ghidra 12.2 com Temurin JDK 25, ambos conferidos por SHA-256.

Reprodução no ambiente Linux x86-64 a partir da raiz do repositório, depois da instalação das dependências do projeto e com o RAR presente.

```bash
bash tools/ghidra.sh
source tools/env.sh
mkdir -p /workspace/scratch/exes
unrar-nonfree e -o- /workspace/scratch/game.bin '*.exe' /workspace/scratch/exes/
bash tools/decompile.sh '/workspace/scratch/exes/Naruto MUGEN Battle Climax 2018.exe'
```

O script imprime a pasta do projeto Ghidra, com run.log e pseudo.c. A entrada principal tem SHA-256 3071c3657a4848754ecc2fbbf45c1269f9527b81cfd3d3a6a76e08e627d0e922. A análise é estática. O pseudocódigo contém inferências, chamadas específicas do Windows e referências sem símbolos de depuração. Não pode ser compilado diretamente com PSL1GHT.

O Ghidra exportou 2.411 funções em 154.716 linhas. Uma função (004c0cc0) ficou indisponível. Há 909 linhas com WARNING e o log registra leitura incompleta na análise de 00456350. O arquivo contém seis referências textuais a mugen.cfg. A correspondência funcional com o jogo ainda não foi testada. A saída da engine de terceiros e o projeto Ghidra ficaram no ambiente local. O repositório contém os scripts de reprodução. Os executáveis 3v3 e 4v4 passaram apenas pela inspeção de formato.

## Revisão da função 004c0cc0

✔️ O Ghidra exportou a função ausente em uma segunda análise do projeto salvo. O limite passou de 30 para 180 segundos, com 64 MiB de saída e até 200 mil instruções por função. O processo de descompilação ultrapassou 50 segundos. A primeira execução não registrou a causa exata da falha.

A rotina consulta a versão do OpenGL via glGetString(GL_VERSION) e contém 377 nomes distintos de extensões GL. Para o port, essas consultas dependem do backend gráfico. A rotina não implementa a lógica de combate.

Para repetir apenas a correção sobre a exportação antiga, execute `bash tools/retry.sh /workspace/scratch/analysis.QfuCbj`. O script abre o projeto em modo de leitura, preserva pseudo.c e produz pseudo-completo.c. Exige a mesma ordem de endereços, sem duplicatas nem funções indisponíveis. As próximas exportações completas já usam os limites novos.

✔️ Resultado local de 156.324 linhas com os mesmos 2.412 endereços únicos. SHA-256 de pseudo-completo.c `1ec88e90d5752d3fd9d0cb9b02ad114512344ca363074a405b77174a096467e9`.

🟡 Restam 909 linhas com WARNING. A cobertura das funções identificadas não comprova equivalência de comportamento nem recupera nomes, tipos, comentários e estrutura do projeto original. Nenhuma build do jogo foi gerada nesta revisão.

## Demonstração PS3 0.1 · menu e seleção

**Escopo verificado.** Projeto nativo em C para PPU com PSL1GHT. O PKG NMBC00001 inclui PARAM.SFO, o ícone padrão do SDK, EBOOT.BIN e três arquivos de recursos. SHA-256 do pacote testado `b68c8205ee7f3a994db59810e7968460d500c99effad53fe6e9b83d6db1916d6`. Instruções de compilação e controles em [ps3/README.md](ps3/README.md).

**Adaptação.** A ferramenta de conversão lê PCX em SFF v1 e o subconjunto PNG e RLE8 de SFF v2 usado pelo tema. O leitor do elenco preserva 134 posições e uma opção aleatória. A grade usa retratos 9000,0 e os painéis laterais usam regiões diferentes do atlas 9000,1. A primeira versão misturava partes do atlas. A segunda foi testada com os recortes corrigidos. Há 11 opções visuais e 13 quadros da ação 106 com durações em ordem de bytes da PPU. A composição do fundo é estática. As outras ações de abertura, interpolação e rolagem ainda não foram implementadas.

**Memória e vídeo.** Pré-composição em XRGB antes do empacotamento. A PPU lê uma página e um painel lateral de cada vez, usando cerca de 4,42 MiB para essas duas áreas. Dois buffers RSX de 1280×720 consomem 7,03 MiB adicionais. Esses valores não incluem o espaço reservado pelo auxiliar RSX ou pelo sistema. Durante uma tela estática, apenas os dois primeiros flips após a mudança copiam a página para os buffers. A troca reduz cópias em tempo de execução e aumenta o tamanho do pacote para cerca de 332 MiB. O emulador registra upload de superfície da CPU. Sem shaders próprios ou SPUs nesta etapa.

**Teste no RPCS3.** O instalador headless registrou sucesso e aviso de diferença de 362 bytes no total, depois abortou na finalização com código 134. Os três arquivos gráficos, SFO e ícone instalados correspondem aos originais. O EBOOT instalado tem o mesmo prefixo completo e 48 bytes adicionais. A causa do aviso permanece em investigação. A execução foi iniciada pelo EBOOT instalado. O teste percorreu o menu, abriu a grade, movimentou os dois cursores, confirmou as escolhas e voltou ao menu. Captura X11 com aviso inicial de leitura, conferida visualmente e decodificada com FFmpeg. Em 17 segundos há 506 quadros H.264 e uma trilha de legendas. Nas 16 leituras do título da janela, o RPCS3 indicou 46,83 a 60,54 FPS, mediana 59,885, via OpenGL llvmpipe. Esses valores não medem o combate ou o hardware físico.

**Pendências.** Sem luta, carregamento de cenários, som, IA, controles simultâneos, opções funcionais ou teste em console. Saída limitada a 720p. O código é uma implementação nova para o tema fornecido. O pseudocódigo Windows não foi compilado. Próxima etapa de compatibilidade é ler a ação de espera dos lutadores e seus dados de colisão para testar a transição da seleção à arena.

## Versão 0.2 • menu, modos e configurações

O pacote BattleClimax-Menu-0.2.pkg usa o identificador NMBC00002 e a tela 1280×720. O SFO gerado pelo SDK indica versão interna 01.00. O ícone é o padrão do PSL1GHT. O SHA-256 do PKG testado é `a58237a70195fd7909d9a12c3fbb1cbc1483c6c3bfb66984d968ed35c5cf340b`. A instalação da versão 0.1 pode permanecer separada. Consulte [instruções e controles](ps3/README.md).

### O que a versão entrega

✔️ O menu permite entrar nas onze opções do tema. Os nove modos levam à preparação da partida, com regras de seleção, sorteios e resumo. A seleção usa os 134 personagens e a posição aleatória. Estão disponíveis as 29 referências de arenas encontradas. No Versus, Team Versus, treino e espectador, a escolha da arena é manual. Nos outros modos ela é automática. É possível desfazer escolhas e recomeçar. O menu de saída permite cancelar ou fechar.

✔️ Opções tem 13 ajustes, dois mapeamentos de oito comandos, teste de controles, padrões, carregar, salvar e voltar. O arquivo de 34 bytes inclui identificação, versão, limites validados, duas permutações de botões e verificação XOR. O teste gravou dificuldade 2/8 e a leitura automática manteve o valor ao reiniciar. A gravação mostra a restauração dos padrões e nova gravação no perfil de teste.

✔️ Som de navegação do grupo 100 do system.snd e músicas MENU.mp3 e select.mp3. FFmpeg converte para PCM de 16 bits big endian, mono, 24 kHz para as músicas e 48 kHz para os efeitos. O misturador usa CellAudio a 48 kHz com os dois canais iguais, duplicação de amostras de música e um efeito por vez. O áudio está sujeito às limitações desta conversão. A máquina não tinha dispositivo de som utilizável. PulseAudio forneceu a saída virtual Game e o vídeo gravou o monitor desse dispositivo.

🟡 As ações 100 a 106 e 150 a 156 foram adaptadas especificamente para o tema. O conversor usa as durações das entradas e trata deslocamento, escala e transparência nos trechos conhecidos. As sequências usam 44 e 34 quadros lógicos. Há rolagem no título e engrenagens nas opções. A composição, as posições e as interpolações são aproximações. Não foi feita comparação quadro a quadro com o executável Windows. Há camadas estáticas, recortes de retratos pré-calculados e dicas de botões que podem divergir após remapeamento.

### Implementação e desempenho

A versão acrescenta menus em C, leitor SFF com LZ5 e sprites vinculados, processamento de recursos com Python, NumPy e Pillow e texto de interface com DejaVu Sans Mono Bold. A primeira tentativa de transferência genérica travou antes do menu. O pacote final usa rsxSetTransferImage, duas áreas alternadas de 4 MiB mapeadas na memória principal e dois buffers de vídeo de 1280×720. O programa evita reenviar telas imóveis depois de atualizar os dois buffers. As animações usam blocos horizontais de pixels alterados e a seleção mantém em memória apenas os painéis laterais atuais. Os arquivos de recursos ocupam cerca de 412 MiB em disco. O log ainda indica upload de superfície pela CPU no emulador. A composição continua na PPU e não foram implementados shaders ou rotinas de SPU.

O instalador headless do RPCS3 0.0.44-20769 com firmware 4.93 registrou sucesso, mas avisou sobre 922 bytes de diferença no total e abortou na finalização (134). A comparação confirmou arquivos de dados, SFO e ícone idênticos. O EBOOT instalado preserva os 119.568 bytes originais e contém 32 bytes adicionais. O aviso permanece sem explicação definitiva. A execução gravada usou o EBOOT instalado pelo pacote final.

A captura de 76,73 s inclui 2.299 quadros H.264, som AAC e legendas opcionais com leituras reais do título da janela. O FFmpeg emitiu um aviso inicial de captura X11. A reprodução foi verificada por decodificação integral, inspeção de quadros e medição de áudio. As [76 amostras](evidencias/menu02/fps02.txt) ficaram entre 43,06 e 60,53 FPS, mediana de 59,49. O backend foi OpenGL llvmpipe. A captura tem alvo de 30 quadros por segundo. As leituras de emulação dizem respeito ao menu e à seleção e não demonstram 60 FPS constantes no PS3.

### Verificação e limites

✔️ O roteiro [capture.sh](ps3/capture.sh) percorreu os nove modos, ajuda, opções, mapeamentos, teste dos botões, restauração, salvar, carregar, cancelar saída e retorno ao início com teclado emulado. Depois da gravação, confirmar a saída encerrou o programa. Os testes em [check.sh](ps3/check.sh) verificaram os fluxos, limites, retorno, troca de botões e rejeição de um arquivo truncado, além de cinco testes Python. O teste independente test_view.c em PowerPC64 big endian no QEMU confirmou as durações e renderizou as telas iniciais. O teste do programa para PS3 foi feito no RPCS3.

🟡 A leitura dos dois controles foi implementada, mas o teste usou somente um teclado emulado, em sequência. Não há validação com dois DualShock 3 físicos. As formações e ajustes de luta são parâmetros de preparação. Os dois modos cooperativos compartilham o mesmo percurso de seleção.

❌ Não existe simulação da luta nesta versão. Não há carregamento gráfico da arena, golpes, IA, progressão de Arcade ou sobrevivência, revezamento em combate, execução de treino ou partida automática. A tela final identifica essa limitação. O vídeo mostra a interface executada, sem gameplay de luta. O próximo passo técnico é integrar o carregamento de um cenário, os estados de espera e os colisores dos dois lutadores.
