> Histórico do carregador da 0.28. Para a 0.29, use NMBC00029 e prepare os extras novamente com os conversores atuais. Os testes desta versão estão no [relatório](RELATORIO.md).

# 0.28 | Carregamento, luta e testes

## Adicionar pastas

O jogo instalado inclui 134 lutadores e 29 arenas. Para jogar com a base, basta instalar o PKG. Para converter extras no computador, extraia Fonte e Recursos juntos. Use Python 3.11 com Pillow, NumPy, FFmpeg e GCC. Use apenas arquivos de origem confiável.

1. Organize os acréscimos em `extras/chars/Nome/Nome.def` com os arquivos do personagem na mesma pasta ou subpastas. Coloque mapas em `extras/stages`, com o SFF ao lado do DEF. Coloque músicas referenciadas por sound/ em `extras/sound`. Se disponível, inclua `extras/data/common.snd`.
2. Na pasta do código execute `python3 -B ps3/mods.py extras release/USRDIR`. Uma chamada aceita vários personagens, inclusive lotes de 27. Verifique os erros impressos. O programa continua com os demais arquivos após uma falha.
3. Com o jogo fechado, copie a pasta gerada `release/USRDIR/mods` para `/dev_hdd0/game/NMBC00028/USRDIR/` no PS3 ou o caminho equivalente no RPCS3. Preserve os dois níveis `mods/chars` e `mods/stages`. Reinicie. Use L1 e R1 na seleção. Os cenários continuam em lista separada. O PKG base não precisa mudar.
4. Use caminhos relativos distintos entre lotes. O identificador é derivado do caminho do DEF. Uma segunda execução pula destinos existentes. Para atualizar, gere numa saída nova e substitua só a pasta convertida correspondente após guardar a anterior.

## Ponte e limites

- O instalador inclui a base pré-convertida. Ao receber a árvore original completa, o conversor consulta selectHD.def existente via src/roster.c para reconhecer os 134 diretórios e os 29 mapas embutidos. Não edita esse arquivo. Em lotes avulsos procura DEF recursivamente. Cada DEF de lutador é uma entrada. Arquivos com referências quebradas podem falhar.
- mods.py lê os arquivos declarados no DEF em uma pasta temporária própria. Resolve diferenças de maiúsculas e rejeita travessia de diretórios e links simbólicos entre lutadores. Os originais ficam intactos. A pasta pronta recebe info.bin com assinatura CHR1 ou MAP1 e nome. O PS3 indexa esses cabeçalhos durante o início. Não interpreta DEF bruto no console.
- menu.c e catalog.h reservam a célula 134, contando do zero, para sorteio. Em combate o identificador interno 134 já pertence à forma do Tobi. O primeiro extra usa 135 internamente, na primeira célula da página 2. Páginas comportam 134 lutadores. Até 4096 extras cabem no índice. A ordenação usa a chave da pasta. Casas vazias não confirmam. Cada lado guarda sua página.
- fight.c abre os bancos do lutador escolhido. Cada Actor tem seus próprios quadros, caixas, estado de movimento, projétil e clipes. Os arquivos AIR, SFF, CNS, CMD e SND alimentam conversores estáticos. O formato atual limita a 13 registros de golpe, 36 quadros por ação comum, 24 na entrada, 16 caixas por tipo, áudio de evento de até 1,5 s e clipes curtos de golpe. A entrada considera a duração dos quadros e da voz importada. O código legado ainda aplica regras por personagem e substituições de estados. Não existe uma máquina virtual completa de triggers, variáveis, helpers, paletas, cancels ou transformações. Um recurso disponível no original pode ficar ausente na luta.
- camera_assets.py gera o panorama e os limites. stage_motion.py amostra os instantes 0, 6, 12, 18 e 24 e guarda diferenças de luminosidade. Isso aproxima movimento e perde parte da animação, cor, temporização e paralaxe. O teto é 48 mapas, incluindo 19 extras. O menu avisa o excedente e mantém as primeiras chaves ordenadas.
- view.c reutiliza um panorama e um conjunto de diferenças por vez. sound.c fecha o fluxo anterior na troca de música. Na saída, main.c limpa a partida e a imagem de combate. Os buffers estáticos continuam reservados. Há atlas e efeitos comuns residentes. Não foi medido consumo máximo no hardware.

## Fluxo

Menu → modo e regras → seleção por lado e página → cenário → VS e carregamento → entradas → round → luta → resultado. Start abre Continuar ou Sair. Sair volta ao menu do jogo. A opção de encerrar o jogo fica no menu principal.

O padrão é melhor de três. O tempo usa 60 passos por segundo na velocidade padrão. A pausa suspende a simulação. O encerramento interrompe projéteis e invocações, mantém o contador final e registra KO, Double KO ou Time Over. Vidas iguais exibem Draw e repetem o round sem ponto. A queda por KO usa impulso horizontal e vertical, gravidade e fixação no chão até o último quadro disponível. Também ocorre nos KOs intermediários. É uma aproximação física. O placar sobrevive ao recarregamento. Na vitória decisiva, a tela usa retratos e frases disponíveis na base. Para extras há identificação por nome. X ou Start após a transição retorna ao menu, com retorno automático após a espera.

## Checklist reproduzível

| Estado | Cenário | Evidência ou verificação pendente |
|---|---|---|
| ✔️ | 134, 135, lote de 27, terceira página, célula vazia | bash ps3/check.sh, test_catalog.c |
| ✔️ | 49º mapa, assinatura inválida | Mesmo teste, 48 disponíveis e um excedente |
| ✔️ | Extra em luta no RPCS3 | Cópia isolada de Naruto Kid contra Sasuke e cópia de Training Field. Pagina2.png e Extra.png |
| ✔️ | Pausa, continuar, combo e saída | Combate.mp4 e Pausa.png |
| ✔️ | KO, queda, Double KO, relógio esgotado, contador e limpeza de projétil | test_flow.c no computador, estados preparados diretamente |
| 🟡 | Entradas, vozes, golpes únicos e efeitos | Comparar cada personagem e duração com a execução original |
| 🟡 | Cenário modificado com animação própria | Conferir mapa inédito, loops e paralaxe em paralelo com o original |
| 🟡 | Placar, Draw, vitória e retorno | Falta gravar todos os desfechos no RPCS3 e repetir trocas de mapa no PS3 físico |
| ❌ | Compatibilidade integral MUGEN e leitura direta de diretórios brutos no console | Requer execução de scripts e carregadores adicionais |
