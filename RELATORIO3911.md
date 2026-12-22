# Mugen Battle Clímax para PS3 HEN · 0.39.11

**O Chidori do Sasuke Kid passou de um para dez contatos no teste contra Naruto Kid.** A revisão também recuperou as reações de Kawaki e Momoshiki e a troca de pose em capturas. Esta versão ainda tem diferenças em relação ao PC.

[Baixar o PKG de 12.752.800 bytes](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.11.pkg) · [Comparar 01.10 e 01.11](Comparacao3911.mp4) · [Treino](Impact3911.mp4) · [Defesa](Block3911.mp4) · [Código e testes](Fonte-0.39.11.zip)

Instale sobre a 0.39.10 em NMBC00039. Feche o jogo, ative o HEN e instale o PKG pelo gerenciador de pacotes. Confira 01.11 no XMB. Para instalação nova, consulte os [links na ordem](README.md). O ZIP de recursos é destinado à compilação. O patch reutiliza os comandos, cenários, sons e tabelas de técnicas da instalação anterior.

## Como conferir no controle

Escolha treino, Sasuke Kid e Naruto Kid. Com 500 de chakra e o adversário à direita, faça ↓↘→ + X. À esquerda, use ↓↙← + X. Teste também com o adversário configurado para defender. O clarão da guarda precede a quebra no quinto bloqueio. A partir da quebra o alvo pode receber os demais acertos. A regra de cinco bloqueios já existia no port.

## Comparação do combate

Os números abaixo são simulações nativas da lógica em C com os bancos do port. São 804 tentativas por perfil, 134 alvos parados, dois lados e três distâncias iniciais de 200, 400 e 600 unidades internas. Cada tentativa usa o caminho de entrada do controle e 850 passos. A referência anterior usa o commit 81f46ab com a mesma sequência de comandos. Os valores de combo e dano são máximos observados.

|Perfil de Sasuke|Estado|Chakra|Acertos 01.10 → 01.11|Dano 01.10 → 01.11|
|---|---:|---:|---:|---:|
|Kid|1000|500|1 → 10|18 → 180|
|Kid CS2|17000|1.000|2 → 11|76 → 220|
|Hebi|1000|500|1 → 10|18 → 180|
|Hebi CS2|17000|1.000|2 → 11|76 → 220|
|Hebi BC|1000|500|1 → 10|18 → 180|
|Akatsuki|1000|1.000|2 → 11|67 → 175|
|Taka|1000|1.000|2 → 11|67 → 175|
|War|1000|1.000|11 → 20|92 → 200|
|The Last|1000|1.000|2 → 11|67 → 175|
|BTM|1000|1.000|11 → 20|89 → 170|

✔️ Nas 8.040 tentativas da 01.11, as dez variantes iniciaram, deram dano, lançaram o alvo e terminaram. O teste verificou expiração da cor e dos efeitos, inclusive ao inverter o lado. A cor foi aplicada em todos os ensaios. Um efeito vinculado foi observado em 7.236. A regra de Hebi CS2 para 17000 não forneceu esse efeito ao compilador. O estado 1000 de BTM tem o nome genérico do arquivo. Sasuke Indra tem uma rota de carga diferente e ficou no conjunto de regressão.

O CNS de Sasuke Kid declara HitDef incondicional, 18 de dano, 9 sob guarda, pausa 10/8 e pausa de guarda 5/3. O motor anterior consumia o contato no primeiro acerto. Agora reavalia os quadros com Clsn1 ativa quando o HitDef satisfaz a regra de lançamento temporizado. Bloqueia um segundo contato no mesmo tick. O lançamento depende da colisão e de Time ≥ 80. O número de acertos resulta do cruzamento de caixas, da pausa e do movimento. Os testes de guarda fixa registraram dez bloqueios em cada sentido e zero contatos com o alvo fora do alcance.

O Explod 9028 acompanha P2 por 35 ticks, respeitando NumExplod. A cor PalFX reinicia a cada contato válido e expira após 45 ticks do último acerto. Uma defesa isolada produz a faísca S7000 no eixo indicado por sparkxy, sem mudar a cor do alvo. A animação longa é lida até o limite de remoção. Os testes verificam o posicionamento, o valor RGB inicial, a oscilação e a expiração.

## Reações de golpe e capturas

- O diagnóstico encontrou dois slots HURT vazios. A primeira simulação usava o quadro seguinte na tabela. No jogo, o carregador passava à pose parada. Para a comparação publicada, o teste anterior foi corrigido para reproduzir essa escolha. Assim, os 30 lançamentos ausentes na primeira simulação não contam como falha comprovada do console. O Rasengan do Minato base obteve o mesmo resultado com a referência corrigida.
- A pasta de Kawaki também contém arquivos de Hiruzen. A exportação da reação usa explicitamente kawaki.air e kawaki.sff, grupo 5000, imagem 21, quatro ticks. No SFF de Momoshiki, uma segunda imagem 5000,0 transparente de 1 × 1 ocultava a primeira. O reparo usa a primeira ocorrência, por cinco ticks. Cada quadro recupera duas caixas Clsn2. O gerador valida a preservação dos registros e pixels antigos.
- Para as capturas detectadas nos perfis 7 e 55, o compilador segue P1StateNo e P2StateNo. O estado da vítima pede o primeiro elemento de 5051 e AngleDraw de −90° a partir de 20 ticks. A imagem foi girada no carregamento dos dados de compilação, mantendo as caixas do AIR. O helper usa o TargetBind de primeiro acerto em (0, 40). Há 125 registros com pose utilizável. Quando ausente, permanece a reação já carregada. A seleção das variantes considera a forma base mapeada, com suporte parcial à variável 10.
- Em 8.844 testes de regressão de capturas e outros comandos, 248 resultados mudaram, todos no estado 1400 de Minato KCM. As tentativas com dano passaram de 428 para 494 em 804. Das 494, 312 tiveram 20 acertos e 182 tiveram 19. As 66 novas conexões não implicam acerto garantido. Contra Kawaki e Momoshiki houve 20 contatos a 200 e 400 unidades e nenhum a 600 em ambos os lados.
- Entre os 4.824 testes de Rasengan, Rasenrengan e Mizurappa, houve dez diferenças de um contato a menos com as novas caixas de Kawaki e Momoshiki, nos perfis 59, 97 e 105. Permanecem 246 tentativas sem dano de Gyūki na distância curta. Os valores exatos dessas interações ainda exigem comparação com o PC.

## Integridade e custo no PS3

✔️ Os arquivos de origem coincidiram com os 134 conjuntos registrados. O teste de identidade rejeitou nove substituições de bancos, inclusive uma troca de efeitos. As 139 entradas de impacto, 134 perfis e cinco formas, passaram pela validação de estrutura e CRC. A auditoria de técnicas percorreu 754 caminhos, 91.813 quadros de trilhas e 523 contatos a 240 unidades. Passaram os 25 testes Python e as verificações nativas de check.sh. Os dados reproduzíveis estão em Fonte-0.39.11.zip. Os scripts de comparação da versão anterior estão em baseline para uso no commit 81f46ab com USRDIR 01.10.

O banco de impacto indexa 1.818 estados em 135 perfis. As categorias se sobrepõem. São 450 regras de cor em 111 perfis, 1.465 faíscas locais de guarda, nove de acerto, 24 efeitos vinculados a P2, 47 pausas de defesa e 18 seletores de lançamento. A indexação não demonstra que cada estado é alcançável. Os números descrevem metadados de golpes existentes.

Cada jogador usa até 2.097.152 bytes de pixels de impacto, com máximo observado de 2.041.048. O motor carrega os dois perfis ativos e reutiliza o buffer de descompressão. A seção BSS do ELF cresceu de 165.087.168 para 169.450.624 bytes. Esse número exclui a pilha, a memória dinâmica, o sistema e a VRAM. A rotação de captura é pré-calculada. Até oito instâncias de impacto convivem por jogador, com reciclagem da mais antiga quando todas estão ocupadas.

## Limites da comparação

A fonte primária é o RAR DirectX fornecido, SHA-256 `c3a96105857516abb3436f18d24ae2c4f15e8a63d92842034d14bfbf4110dd17`. Consultei a [documentação dos controladores MUGEN](https://www.mugen-net.work/wiki/index.php/M.U.G.E.N_Documentation:State_Controller_Reference) e a implementação pública de [contato](https://github.com/ikemen-engine/Ikemen-GO/blob/develop/src/char.go) e [cores](https://github.com/ikemen-engine/Ikemen-GO/blob/develop/src/image.go) do IKEMEN GO como referências. A playlist do YouTube respondeu HTTP 403. Os vídeos fornecidos foram referências visuais. Não houve execução sincronizada do programa DirectX.

- 🟡 O banco considera o primeiro HitDef por estado. Há condições adicionais em Rock Lee, Raikage Ay e Kankuro que ainda não são resolvidas integralmente. Dois pedidos de AIR 7000 do perfil 110 não encontraram a animação. Três efeitos, nos perfis 16, 21 e 26, tiveram a resolução de armazenamento reduzida. Não foi usada arte de outro personagem para preencher lacunas.
- 🟡 A importação por pasta aceita parâmetros literais de cor e pausa de guarda para um HitDef. Expressões dinâmicas, vários HitDef, helpers, IA, transformações e cenas complexas ainda têm suporte parcial. O banco compilado tem cobertura maior. O patch não acrescenta vozes nem troca os sons existentes.
- ❌ Das 1.076 entradas candidatas das chaves 1–9, 758 permanecem aceitas e 318 sem validação. São 271 sem caminho confirmado entre HitDef e Clsn1, 30 sem quadro ou sprite utilizável, dez sem animação e sete sem estado. O arquivo pending3910.tsv inclui também outras rotas e formas. O suporte universal e a equivalência quadro a quadro com o PC continuam sem comprovação. Esta versão não foi testada em um PS3 físico.

## Compilação e instalação

Reutilizei a instalação PSL1GHT, o RPCS3 0.0.44-20769, OpenGL, Xvfb, PulseAudio e FFmpeg. Compilação PPU sem avisos ou erros no log. SHA-256 do PKG `9b7c5ac545c160c8b0c0dbbb9f4a7c3ed2e36295bf533b71a7dfd02fcd34097e`.

O instalador headless confirmou NMBC00039 versão 01.11 e encerrou com código 134 na saída. O aviso de 379 bytes correspondeu aos metadados e ao alinhamento. Verifiquei as sete entradas, incluindo o diretório USRDIR. PARAM.SFO, ICON0.PNG, impact3911.bin, p111.gz e p121.gz conferiram por SHA-256. O EBOOT.BIN final conferiu byte a byte, sem preenchimento adicional. Os dois treinos iniciaram pelo EBOOT instalado e retornaram ao menu.

[Menu](Menu3911.png) · [Seleção](Selecao3911.png) · [Acerto](Chidori3911.png) · [Guarda](Defesa3911.png)

Os MP4 de treino usam 1280 × 720, H.264 a 30 quadros por segundo e áudio AAC. As legendas mostram amostras da janela do RPCS3. Na comparação, alinhei a primeira caminhada e conferi a ordem dos comandos, preservando o áudio da 01.11. A gravação usa entrada de teclado mapeada pelo emulador. As medições se referem ao emulador nesta máquina.

|Trecho|Amostras|FPS médio|Mínimo|Máximo|
|---|---:|---:|---:|---:|
|Acerto, 26,60 a 45,00 s|18|59,89|58,22|60,31|
|Defesa, 34,17 a 52,57 s|19|59,75|58,00|60,26|

A abertura do vídeo com defesa caiu a 12,20 FPS. As médias de combate não garantem 60 FPS em todas as situações.

## Arquivos alterados

- Motor em ps3/fight.c, fight.h, view.c, tech.h, tech_runtime.h, cue_runtime.h, impact.h, impact_runtime.h, raw_actor.h e raw_impact.h.
- Geração e pacote em ps3/bank_ids.py, bank_ids.h, impact_bank.py, impact_ids.h, capture_pose.py, restore_hurt.py e patch.sh.
- Testes e gravações em ps3/check_identity.sh, check_impact.sh, check_install.py, check_motion.sh, test_impact.c, test_motion.c, capture.sh, video.sh, compare_impact.sh e compare_impact.py.
- Documentação em README.md, ARQUITETURA.md, ps3/README.md e RELATORIO.md.
