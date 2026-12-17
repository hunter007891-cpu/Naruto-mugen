> **Desenvolvimento experimental** — consulte [a revisão CNS](REVISAO-CNS.md) antes de compilar. As instruções abaixo são da versão publicada 0.28.

# Mugen Battle Clímax 0.28 para PS3

## Versão 0.28

A primeira página mantém os 134 lutadores da base. Use L1 e R1 para trocar de página quando houver pastas extras preparadas. A compatibilidade com scripts MUGEN ainda é parcial.

[Instalar extras, entender os limites e conferir os testes](ARQUITETURA.md)

Em Arcade e Versus, escolha Solo, Duo ou Team por lado. Duo tem dois integrantes. Team tem três ou quatro, ajustáveis com L1/R1. Os lutadores entram por revezamento após um nocaute.

## Controles da 0.28

- **Defesa** com Círculo. Cinco impactos defendidos com intervalos menores que 180 ticks quebram a guarda. A abertura dura 90 ticks, cerca de 1,5 s na velocidade padrão.
- **Dash** com dois toques na mesma direção em até 12 ticks nas seleções com AIR de corrida. Segure a direção para completar o movimento.
- **Perseguição aérea** com ↑ após um golpe que lança o adversário. Use um ataque no ar quando se aproximar.
- **Cancelamento** após acertar um golpe comum sem defesa, faça ↓ e frente com X, Quadrado ou Triângulo. Depende dos golpes disponíveis e do chakra. A direção se inverte ao trocar de lado.
- **Transformação** com o botão de chakra (R2 por padrão) e Triângulo no chão. Custa 3000 e dura até o fim do round. Disponível para Naruto criança, Naruto, Sasuke criança, Sasuke Hebi, Guy, Jiraiya, Minato Hokage e Tobi.
- **Rasengan** com ↓ e frente + X nos dois Narutos infantis. A versão de uma cauda também tem Odama com ↓ e frente + Triângulo. Para o gancho com clones, use o comando do Barrage abaixo.

## Pausa

Start abre a pausa. A opção amarela está selecionada. Continuar retoma a luta e Sair volta ao menu principal.

O Naruto infantil da segunda casa começa com a cauda ligada. Em Opções, use **Cauda Naruto infantil** para alternar a camada de chakra. A quarta casa mantém a cauda vermelha desenhada no sprite.

Em movimento no chão, o lutador vira para onde anda. Ao soltar o direcional, ele volta a olhar para o adversário. Com Sasuke BTM, use Quadrado de perto para trocar de lado. O teleporte tem intervalo de 90 ticks. ↓↘→ + X inicia o Chidori com energia suficiente. Pule para escapar da investida.

Na primeira linha da seleção, compare Naruto infantil e Naruto infantil de uma cauda nas duas primeiras casas. A quarta casa traz a outra versão de uma cauda. No treino, use cima e baixo para escolher a linha e esquerda e direita para alterar o adversário, o super infinito ou a recuperação de vida.

Em Opções, Rounds permite melhor de 1, 3, 5, 7 ou 9. O padrão é 3. Empates repetem o round. A defesa recebe pelo menos 5% do dano, arredondado para cima.

Protótipo de combate 1 contra 1. Consulte a [tabela dos 134 personagens](GOLPES.md) para ver golpes e custos disponíveis em cada seleção.

[Veja as variantes e os resultados de cada lutador](COMBOS.md). Com Naruto Kurama, perto do centro da arena, acerte X e continue com Quadrado duas vezes durante os impactos para trocar de lado. Para a sequência aérea, pule bem perto do oponente e toque X três vezes, acompanhando os acertos.

No treino, escolha Naruto The Last para testar com energia cheia. Toque X de novo durante o impacto para continuar a sequência. Quadrado usa o segundo ataque. Triângulo e Baixo + Triângulo acionam os ataques adicionais disponíveis. Faça ↓↘→ + X para o especial, ↓↘→ + Triângulo para o super e ↓↘→ + Quadrado para o projétil. Inverta os lados se estiver à direita. O comando aceita baixo e depois frente em até 14 ciclos. Segure R2 para carregar chakra. Para trocar, remapeie “Salto + / Chakra” no controle de cada jogador e salve nas opções. O mesmo botão altera o salto de seleção nos menus.

Na primeira e na segunda casa, ↓↙← + Quadrado chama três clones por 1000 de chakra. Com os Sasuke que usam o Chidori de estado 1000, ↓↙← + X encurta o avanço. Após acertar, tente X → Quadrado ou Quadrado → X. O alcance e a reação do alvo determinam se o segundo golpe conecta. Veja os [testes por personagem](VARIANTES.md).

A abertura usa o desenho original de Hunter. Start pula para o fade de entrada do menu. A tela VS mostra o primeiro lutador de cada lado antes da luta.

No XMB, procure **Mugen Battle Clímax** (NMBC00028). A seleção inclui 134 entradas. Com Chomei, Quadrado usa a animação baixa e o disparo exige ↓↘→ + Quadrado. Com Chomei e Gedo Mazou, toque X logo após acertar Quadrado para continuar pelo alto. Os nove gigantes recuperados usam as animações 3450, 3460, 3465 e 3470 para repouso, caminhada, salto e defesa. Com Shukaku, Saiken ou Gedo Mazou, use Quadrado contra alvos baixos. Com Fuu, teste Quadrado e Triângulo no ar.


- [Baixar PKG](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-28/BattleClimax-0.28.pkg)
- [Baixar vídeo do RPCS3 com FPS](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-28/Combate.mp4)
- [Ver a câmera durante a luta](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-28/Camera.jpg)
- [Ver as 29 arenas testadas no RPCS3 na versão 0.19](https://github.com/hunter007891-cpu/Naruto-mugen/tree/entrega-combate-19/maps19)
- [Código e scripts](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-28/Fonte-0.28.zip) e [recursos convertidos](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-28/Recursos-0.28.zip)
- [Relatório técnico](RELATORIO.md)
- [Controles e compilação](ps3/README.md)

No RPCS3, instale o PKG e execute Mugen Battle Clímax em 720p ou 1080p. A imagem interna de 720p é ampliada pelo RSX em 1080p. Em Versus, confirme os dois personagens, confirme a arena para iniciar a luta diretamente. Com um controle, a CPU assume o segundo lado. X ataca, Quadrado aplica o golpe forte, Círculo defende e Cima pula. Start pausa e Select volta ao menu.

O jogo ainda usa regras próprias de combate. A compatibilidade com MUGEN é parcial. O jogador confirmou que todas as versões até a 0.23 funcionam no PS3 Super Slim. O retorno ao XMB está resolvido. A 0.28 ainda aguarda teste no console físico.

No Super Slim, use um sistema compatível com homebrew. Se o jogo voltar ao menu, confira a última etapa em `/dev_hdd0/game/NMBC00028/USRDIR/startup.txt`, se o arquivo existir.
