# Mugen Battle Clímax para PS3 HEN | 0.39.32

**Escolha um único arquivo** conforme a versão nas informações do jogo no XMB.

| Versão instalada | Download |
|---|---|
| 01.22 a 01.31 completa | [Patch 01.32 · 8,5 MB](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.32.pkg) |
| Versão anterior ou primeira instalação | [Jogo completo 01.32 · 590 MB](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.32.pkg) |

Feche o jogo, ative o HEN e instale pelo Package Manager do XMB. Confira **01.32** e **NMBC00039**. Pode instalar o completo por cima da instalação anterior. Não precisa apagar o jogo, usar multiMAN ou instalar os patches antigos.

## Como testar a 01.32

Comandos no controle padrão com o adversário à direita. Espelhe as direções quando ele passar para a esquerda. Use o Treino para repetir a sequência com chakra infinito. Para medir o custo, desative essa opção.

| Personagem | Especial | Comando | O que observar |
|---|---|---|---|
| Kankuro | Haha | ↓ ↘ → + X | A marionete avança e gira após o contato |
| Chiyo | Haha to Chichi | ↓ ↘ → + X | As duas marionetes partem de posições diferentes e encadeiam ataques |
| Sasori | Katon no Jutsu | ↓ ↙ ← + X | A chama fica à frente do personagem. Teste a média distância |
| Minato KCM | Bijuudama, estado 1800 | ↓ + △ | A kunai precisa acertar para iniciar a sequência |
| Obito Rikudou | Shinra Tensei | ↓ + △ | A esfera precisa acertar antes da segunda parte. Teste de perto e de longe |

Minato KCM e Obito Rikudou precisam de 3.000 de chakra. O início consome 1.000. O jogo desconta os 2.000 restantes na transição por acerto. Para conferir, repita com o oponente segurando ○.

[Gameplay no RPCS3](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Chiyo3932.mp4) · [Relatório](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3932.md) · [Fonte e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.32.zip) · [SHA-256](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/SHA256SUMS)

## Como testar a 01.31

- No Treino, com o adversário à direita, use **↓ ↘ → + △** com Sakura normal ou Sarada. O Shaanaro! custa 1.000 de chakra. Chegue perto e observe a preparação, o impacto e a reação do adversário. No vídeo, o primeiro acerto aparece por volta de **35 segundos**.
- Com Minato ou Minato Jonin, use **↓ ↘ → + □** a média distância com 500 de chakra. Agora os projéteis continuam em cena até a janela de acerto. Inverta as direções quando o rival estiver à sua esquerda.

A revisão recuperou dano em 11 especiais de nove personagens. Cinco das 786 rotas testadas seguem sem dano ou efeito confirmado. O relatório identifica cada uma.

[Vídeo do patch no RPCS3](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Sakura3931.mp4) · [Relatório técnico](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3931.md) · [Fontes, bancos e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.31.zip) · [SHA-256](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/SHA256SUMS)

## Como testar a 01.30

Em Versus, escolha Naruto Kid e Sakura da Guerra. No controle padrão, chegue perto e aperte △ duas vezes, com o segundo toque no contato. Com o segundo controle, tente X + □ juntos quando a Sakura estiver descendo. Compare com outra tentativa sem apertar nada. O comando precisa de uma nova pressão após os 40 ciclos ativos da queda do clone. A recuperação usa os quadros da Sakura da Guerra.

Também vale testar Sasuke com a marca, Obito Rikudou, Jiraiya Sennin e Minato Jonin. Em Boruto e na forma Jogan, use L1 + R1. Os 12 gigantes desviam da recuperação comum no código original.

[Vídeo do pacote completo](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Clone3930.mp4) · [Luta pelo patch](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Luta3930.mp4) · [Relatório e limites dos testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3930.md) · [Fonte e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.30.zip)

## Como testar a 01.29

- **Naruto Kid**. No Treino, de perto e com pelo menos 500 de chakra, aperte △ e repita △ no primeiro contato. Assim que o clone acertar, faça ↓ ↘ → + X com o rival à direita. Inverta a direção se estiver à esquerda. O alvo sem comando de recuperação continua em reação até o primeiro dano do Rasengan nos ensaios contra Sasuke Kid.
- **Defesa no ar**. Em Versus com Sasuke Kid, experimente X + □ juntos, na descida. Contra esse clone, a janela abre no ciclo 40 da queda. O relógio para nas pausas. Segurar os dois botões desde o início não gera uma nova entrada. O Rasengan ainda pode acertar depois da proteção.
- **Jiraiya Sennin**. Comece de perto, com X, △, □ nos contatos. Observe o deslocamento para o outro lado e a virada antes do terceiro golpe. A sequência também foi verificada espelhada.

[Gravação da 01.29](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Clone3929.mp4) · [Relatório e limites dos testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3929.md) · [Fonte e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.29.zip)

## Como testar a 01.28

No Treinamento, comece perto do adversário. Aperte cada botão de novo quando o golpe anterior conectar. Espere o ajudante acertar antes de fazer o especial. Os comandos abaixo usam o controle padrão, com o oponente à direita e pelo menos 1.000 de chakra. Inverta esquerda e direita se mudar de lado.

| Lutador | Ataques | Especial | O que observar |
|---|---|---|---|
| Shino | X, △ | ↓ ↘ → + X | O clone fica no ponto de criação. No teste, o rival recua para dentro da área do clone. |
| Hashirama | X, X, □ | ↓ ↘ → + □ | Aguarde o ajudante passar de 20 ciclos. |
| Tobirama | X, X, X | ↓ ↘ → + X | Espere a continuação do segundo golpe e mais de 30 ciclos do pilar. |
| Hiruzen | X, X, X | ↓ ↘ → + X | Enma salta e acerta na descida. Sem cancelar, dá para ver o pouso. |

As quatro sequências chegaram ao especial no simulador de combate em ambos os lados. A entrada no especial não garante que o adversário fique sem defesa até o fim.

[Vídeo da 01.28](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Enma3928.mp4) · [Relatório e limites dos testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3928.md) · [Fonte e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.28.zip)

## Como testar o cancelamento do clone na 01.27

No treinamento, selecione Naruto Kid na forma normal e tenha pelo menos 500 de chakra. De perto, aperte **△** e aperte **△** de novo quando o primeiro golpe conectar. Quando o clone acertar, faça **↓ ↘ → + X** se o rival estiver à direita. Inverta a direção se ele estiver à esquerda. É possível completar o comando durante a pausa de impacto. O Rasengan entra quando a ação retoma. Um clone defendido não libera esse cancelamento.

[Vídeo da 01.27](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Clone3927.mp4) · [Relatório e limitações](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3927.md) · [Fonte e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.27.zip)

## Histórico da 01.26

Segure a direção oposta ao rival para usar a animação original de recuo. O toque duplo para trás continua reservado ao backdash dos perfis que têm essa técnica. Para um salto direcional, pressione cima junto com esquerda ou direita. O impulso continua ao soltar a direção. A versão inclui os 134 personagens base e mantém a seleção aleatória, a tela VS e a opção de brilho da 01.25.

[Vídeo da 01.26](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Duelo3926.mp4) · [Relatório da 01.26](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3926.md) · [Fonte e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.26.zip)

## Histórico da 01.25

O especial de água do Zabuza agora usa a inclinação do arquivo do PC e reduz a luz no final da onda. Para enxergar melhor durante a luta, abra **Opções → Brilho da névoa** e escolha **25%, 50%, 75% ou 100%**. O padrão é 100%. Se quiser manter o ajuste entre partidas futuras, escolha **Salvar**. O vídeo usa 25%. O sorteio e a tela VS clássica continuam como na 01.24.

[Vídeo de Zabuza contra Jiraiya](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Duelo3925.mp4) · [Relatório da 01.25](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3925.md) · [Fonte e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.25.zip)

## Jiraiya normal em cima do Gamaken

No treino, use **↓ + X** com 2.000 de chakra. Espere o sapo aparecer e ficar pronto. Pule sobre ele e aperte **R3** no ar. Após montar, segure **R2** no padrão ou **R3** para recuperar até 3.000 de chakra. **↓ + R3** desmonta.

| Comando olhando para a direita | Chakra | Efeito |
|---|---:|---|
| ↓ ↘ → + X | 2.000 | Fogo em sequência |
| ↓ ↘ → + Quadrado | 2.000 | Chuva de 12 sapos |
| ↓ ↘ → + Triângulo | 3.000 | Rasengan com saída da montaria |

Inverta o direcional olhando para a esquerda. Complete o movimento em até 15 quadros de jogo. Sem chakra suficiente sai o ataque normal do botão. As entradas aparecem em **Pausa → Lista de Golpes**. A versão Sennin tem outro conjunto de estados.

Histórico da 01.23 · [Vídeo dos especiais](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Montaria3923.mp4) · [Partida com Random](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Sorteio3923.mp4) · [Relatório](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3923.md) · [Fonte e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.23.zip)

## Histórico da 01.22

**[Baixar o jogo completo para PS3 · 582.057.632 bytes](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.22.pkg)**

1. Feche o jogo e ative o HEN.
2. Instale o PKG pelo Package Manager do XMB. A versão 01.22 usa o mesmo ID NMBC00039. Pode instalar direto ou por cima da versão anterior, sem apagar o jogo, usar multiMAN ou instalar a sequência de patches.
3. Confira a versão **01.22** nas informações do jogo. No Treino, experimente sortear os dois lutadores e o cenário.

[Partida com Random no RPCS3](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Sorteio3922.mp4) · [Relatório](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3922.md) · [Fonte e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.22.zip)

## Incluído da 01.21

- **Jiraiya normal** — use **↓ + X** com 2.000 de chakra. Espere o Gamaken aparecer e ficar pronto. Pule sobre ele e pressione **R3** no ar. Use **X**, **Quadrado** ou **Triângulo**. Para descer, use **↓ + R3**.
- **Zabuza** — use **↓ + Quadrado** com 2.500 de chakra. Depois da ativação da névoa, toque duas vezes para frente ou para trás. **↓ + X** ativa o jutsu de água.

[Gamaken](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Gamaken3921.mp4) · [Névoa](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Mist3921.mp4) · [Gamarinshou](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Ondas3921.mp4) · [Relatório](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3921.md) · [Fonte](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.21.zip)

## Histórico

As instruções incrementais abaixo são para versões antigas. A 01.22 já contém os recursos necessários.

## 0.39.20

No Treino, com **Jiraiya Sennin**, comece com 3.000 de chakra e segure **↓ + Quadrado** até a finalização. Com **Obito Rikudou**, salte perto do adversário e aperte **X** a cada acerto da esfera. Com **Jiraiya normal**, use **↓ ↙ ← + Triângulo** olhando à direita ou **↓ + Triângulo**. Com **Zabuza**, use **↓ + X**.

[Jiraiya Sennin](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Canto3920.mp4) · [Obito Rikudou](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Esfera3920.mp4) · [Relatório e limitações](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3920.md) · [Fonte e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.20.zip)


## 0.39.19

[Zabuza](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Nevoa3919.mp4) · [Jiraiya Sennin](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Eremita3919.mp4) · [Relatório](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3919.md) · [Fonte e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.19.zip) · [Recursos para recompilar](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Recursos-Patch-0.39.19.zip)


## 0.39.18

**[Baixar Patch-0.39.18.pkg](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.18.pkg)** · 23.981.648 bytes · NMBC00039

Se o XMB mostra **01.17**, feche o jogo, ative o HEN e instale só esse arquivo pelo Package Manager. Confira **01.18** no XMB. Mantenha a base e os patches anteriores. O multiMAN não é necessário.

No Treino, confira o uniforme da Sakura Guerra ao andar, recuar, atacar e invocar Katsuyu com **↓ + X**. Com Obito Rikudou, teste **X → X**, **Quadrado → Quadrado** e **Triângulo → X** perto do oponente. Pressione o segundo botão ao acertar. Teste também os ataques durante o salto.

[Sakura Guerra](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Guerra3918.mp4) · [Obito Rikudou](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Rikudou3918.mp4) · [Relatório](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3918.md) · [Fonte e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.18.zip) · [Recursos para recompilar](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Recursos-Patch-0.39.18.zip)


## 0.39.17

**[Baixar Patch-0.39.17.pkg](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.17.pkg)** · 33.019.360 bytes · NMBC00039

Se o XMB mostra **01.16**, feche o jogo, ative o HEN e instale só esse arquivo pelo Package Manager. Confira **01.17** no XMB. Mantenha a base e os patches anteriores. O multiMAN não é necessário.

No Treino, com três barras, use **↓ + Triângulo** com Gaara para ver as três ondas ou **↓ + X** com Sakura Guerra para chamar Katsuyu. Com Kimimaro, comece perto e use **X → Triângulo → Triângulo → Triângulo**, confirmando os impactos.

[Gaara](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Gaara3917.mp4) · [Sakura Guerra](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Katsuyu3917.mp4) · [Sorteio](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Sorteado3917.mp4) · [Relatório e comandos](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3917.md) · [Fonte e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.17.zip) · [Recursos para recompilar](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Recursos-Patch-0.39.17.zip)

## 0.39.16

**[Baixar Patch-0.39.16.pkg](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.16.pkg)** · 37.187.968 bytes · NMBC00039

Se o XMB mostra **01.15**, feche o jogo, ative o HEN e instale somente esse PKG pelo Package Manager. Confira **01.16** no XMB. O pacote também aceita 01.13 e 01.14 com os bancos completos. Nenhum passo exige multiMAN. Mantenha a instalação anterior.

A atualização recupera oito especiais e duas continuações de combo em nove lutadores. Para testar, escolha Sakura no Treino e aperte **↓ + X** com dois níveis de chakra. O salto inicia o movimento e o golpe acerta ao cair. A lista de golpes na pausa identifica as rotas de aterrissagem pelo estado de origem e pelo destino. Os comandos usam o mapeamento atual do controle.

[Gravação da Sakura](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Sakura3916.mp4) · [Tsunade](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Tsunade3916.mp4) · [Sorteio](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Aleatorio3916.mp4) · [Relatório e comandos](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3916.md) · [Fonte e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.16.zip) · [Recursos para recompilar](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Recursos-Patch-0.39.16.zip)

## 0.39.15

**[Patch-0.39.15.pkg](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.15.pkg)** · 477.456 bytes · NMBC00039

Se o XMB mostrar **01.13 ou 01.14**, feche o jogo, ative o HEN e instale somente este PKG pelo Package Manager. Confira **01.15**. Os bancos de dados instalados permanecem no lugar. A atualização não exige abrir o multiMAN, copiar pastas ou editar configurações.

Durante o carregamento, a tela mostra os dois IDs sorteados, o cenário e a etapa de leitura. **Círculo** volta entre etapas com o mapeamento padrão. Se a imagem estiver incompleta, troque o mapa pela própria seleção. Se uma leitura travar, uma foto da tela mostra a última etapa indicada.

Os comandos direcionais dos perfis da base usam as sequências e janelas extraídas dos CMD. Em Pausa → Lista de Golpes, D significa baixo, F frente e B trás em relação ao adversário. DF e DB são diagonais. O sinal ~ pede soltar a direção. A indicação “segurar” vem do modificador / do CMD.

[Random no RPCS3](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Random3915.mp4) · [Mapa incompleto e recuperação](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Carga3915.mp4) · [Relatório](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3915.md) · [Código e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.15.zip)

Para instalar do zero, siga a ordem [base 0.39](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.pkg) → [0.39.8](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.8.pkg) → [0.39.9](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.9.pkg) → [0.39.10](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.10.pkg) → [0.39.11](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.11.pkg) → [0.39.12](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.12.pkg) → [0.39.14](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.14.pkg) → [Patch-0.39.15.pkg](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.15.pkg).

## Histórico

## 0.39.14

**[Baixar o patch 0.39.14 · 25.900.912 bytes](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.14.pkg)**

Se o XMB indica **01.12 ou 01.13** em NMBC00039, feche o jogo, ative o HEN e instale o PKG. Confira **01.14**. Para instalar do zero, siga a ordem [base 0.39](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.pkg) → [0.39.8](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.8.pkg) → [0.39.9](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.9.pkg) → [0.39.10](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.10.pkg) → [0.39.11](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.11.pkg) → [0.39.12](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.12.pkg) → [0.39.14](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.14.pkg).

Este patch corrige a leitura de formas, comandos alternativos e cenários grandes nas pastas de PC. Ele reduz a memória usada no carregamento, devolve o controle à seleção se a imagem do mapa falhar e repõe os três arquivos de dados da 01.13. A lista de golpes pré-compilados da 01.13 permanece a mesma.

[Random no RPCS3](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Sorteio3914.mp4) · [Mapa incompleto e recuperação](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Retorno3914.mp4) · [Relatório](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3914.md) · [Código e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.14.zip)

Com o jogo fechado, copie a pasta completa do lutador para `/dev_hdd0/game/NMBC00039/USRDIR/chars/`. Coloque o DEF e o SFF do cenário juntos em uma subpasta de `USRDIR/stages/`. Abra a seleção. Os extras ficam a partir da página 2. Os cenários usam uma lista separada com até 48 entradas. Consulte `USRDIR/import.log` e `player1.log` ou `player2.log` para diagnosticar pastas sem perfil pronto.

**Somente na 01.14, se ficar em Carregando**, veja `/dev_hdd0/game/NMBC00039/USRDIR/loading.txt`. Esse registro guarda os números sorteados do mapa e dos dois lutadores e a última etapa alcançada. Tire uma foto antes de tentar outra luta. Se não aparecer nem o menu, o arquivo relevante é `startup.txt` na mesma pasta.



## 0.39.13

**[Baixar o patch 0.39.13 · 25.888.944 bytes](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.13.pkg)**

Se o XMB indica **01.12** em NMBC00039, feche o jogo, ative o HEN e instale somente o patch acima. Confira a versão **01.13** no XMB. Faça backup de personalizações. Para instalar do zero, siga a ordem [base 0.39](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.pkg) → [0.39.8](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.8.pkg) → [0.39.9](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.9.pkg) → [0.39.10](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.10.pkg) → [0.39.11](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.11.pkg) → [0.39.12](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.12.pkg) → [0.39.13](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.13.pkg).

A atualização acrescenta oito técnicas ao elenco instalado. No Treino, com o alvo à direita, faça **↓↘→ + X** com Sai para invocar os leões de tinta. Com Naruto KCM2, use **↓ + X** para a onda de clones. A lista completa está no relatório.

[Antes e depois com Sai](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Comparacao3913.mp4) · [Treino de Sai](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Sai3913.mp4) · [Treino de Naruto KCM2](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Onda3913.mp4) · [Relatório](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3913.md) · [Código e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.13.zip) · [Dados de compilação](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Recursos-Patch-0.39.13.zip)

A instalação foi verificada no RPCS3. A equivalência completa com o PC continua em avaliação.

## Histórico

### 0.39.12

**[Baixar a atualização 0.39.12 · 614.144 bytes](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.12.pkg)**

Se o XMB já mostra **01.11** em NMBC00039, feche o jogo, ative o HEN e instale o PKG pelo gerenciador de pacotes. Confira **01.12** no XMB. Guarde uma cópia de personalizações locais. Para uma instalação nova, siga a ordem [base 0.39](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.pkg) → [0.39.8](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.8.pkg) → [0.39.9](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.9.pkg) → [0.39.10](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.10.pkg) → [0.39.11](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.11.pkg) → [0.39.12](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.12.pkg).

**Teste rápido** — Selecione Treino, Raikage Ay e Sasuke Kid. Com 1.000 de chakra e o alvo à direita, use **↓↘→ + X**. O segundo contato do Lariat aciona o efeito elétrico e lança o adversário. Com Kimimaro, aproxime-se e use **↓↙← + X**. Inverta as direções se mudar de lado.

[Antes e depois no RPCS3](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Comparacao3912.mp4) · [Treino de Ay](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Ay3912.mp4) · [Treino de Kimimaro](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Kimimaro3912.mp4) · [Captura do segundo impacto](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Lariat3912.png) · [Relatório e limitações](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3912.md) · [Fonte e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.12.zip) · [Dados para compilar](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Recursos-Patch-0.39.12.zip)

O pacote aplica 51 momentos de impacto em 12 estados de nove perfis e amplia a leitura direta de CNS. Há comandos e efeitos ainda sem equivalência confirmada no PC. Esta revisão foi testada no emulador.


### 0.39.11

No treino com Sasuke Kid, use **↓↘→ + X** com o alvo à direita e 500 de chakra. Inverta a direção se mudar de lado. A sequência agora repete os contatos enquanto as caixas se cruzam e lança o alvo no final. Kawaki e Momoshiki recuperaram o quadro de reação e as caixas da ação 5000.

[Vídeo lado a lado das duas versões do port](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Comparacao3911.mp4) · [Acerto](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Impact3911.mp4) · [Defesa](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Block3911.mp4) · [Relatório e limitações](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3911.md) · [Fonte e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.11.zip) · [Recursos de compilação](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Recursos-Patch-0.39.11.zip)


### 0.39.10

**[Baixar o patch 0.39.10 para PS3 HEN · 18,24 MB](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.10.pkg)**

Instale sobre a 0.39.9, ID NMBC00039. Feche o jogo, ative o HEN e use o gerenciador de pacotes. Confira a versão 01.10 no XMB. Para instalar do zero, siga a ordem [base 0.39](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.pkg) → [0.39.8](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.8.pkg) → [0.39.9](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.9.pkg) → [0.39.10](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.10.pkg). Quem já tem a 01.09 só precisa do último arquivo. Preserve uma cópia de personalizações locais.

[Vídeo lado a lado, 01.09 e 01.10](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Comparacao3910.mp4) · [Treino com Minato](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Minato3910.mp4) · [Treino com Mei](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Mei3910.mp4) · [Relatório](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3910.md) · [Fonte e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.10.zip) · [Bancos de compilação](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Recursos-Patch-0.39.10.zip)

Com o oponente à direita, faça ↓↘→ + X para o Rasengan do Minato base ou ↓↘→ + △ para o Rasenrengan. Para o Mizurappa de Mei, Utakata, Yahiko e Gyūki, faça ↓↙← + X. Inverta as direções horizontais ao mudar de lado. Com Gyūki, deixe espaço à frente para o jato alcançar o adversário.

Os vídeos mostram o pacote instalado no RPCS3. A comparação usa duas versões do port. Ainda há diferenças em relação ao PC. [Lista de especiais e custos](ESPECIAIS.md).


### 0.39.9

[Comparação com a 0.39.8](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Comparacao399.mp4) · [Treino completo com Obito](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Obito399.mp4) · [Resultado por pasta](https://github.com/hunter007891-cpu/Naruto-mugen/blob/entrega-combate-39/compare399.tsv) · [Relatório 0.39.9](https://github.com/hunter007891-cpu/Naruto-mugen/blob/entrega-combate-39/RELATORIO399.md)

**[Patch 0.39.9 • 5,88 MB • XMB 01.09](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.9.pkg)**. Requer a 0.39.8 instalada. Ative o HEN, feche o jogo e faça uma cópia das suas personalizações. Se a instalação ainda estiver na 0.39 até 0.39.7, instale antes a [0.39.8 cumulativa](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.8.pkg). Para começar do zero instale a [base 0.39](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.pkg), a 0.39.8 e depois a 0.39.9. Confira o ID NMBC00039.

O teste das pastas originais do RAR passou de 10 para 134 correspondências exatas com o índice. O recuo passou de 91 para 106 perfis. Para conferir com Obito no treino, deixe o oponente à direita. Toque ← ← soltando entre os toques para recuar. Faça ↓↙← + X para Katon Bakufu Ranbu com pelo menos 1.500 de chakra. A captura usa uma cópia da pasta G6_Obito em chars/ selecionada na página 2. A instalação normal não duplica personagens.

[Recursos de compilação 0.39.9](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Recursos-Patch-0.39.9.zip) · [Instruções](https://github.com/hunter007891-cpu/Naruto-mugen/blob/revisao-cns/ps3/README.md)

[PKG base 0.39](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.pkg) · [Downloads](https://github.com/hunter007891-cpu/Naruto-mugen/tree/entrega-combate-39) · [Gedo Mazo](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Recuo398.mp4) · [Puente Kannabi](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Ponte398.mp4) · [Itachi 0.39.7](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Itachi397.mp4) · [Sasuke Indra](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/IndraKid397.mp4) · [Chidori Negro](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Chidori397.mp4) · [Fonte](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.9.zip) · [Recursos](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Recursos-0.39.zip)

**0.39.8 • versão de teste.** No treino com Naruto Kid ou Sasuke Kid CS2, toque duas vezes para trás em até 10 ticks, soltando a direção entre os toques. O recuo foi validado em simulação para 91 dos 134 perfis. A revisão confere a identidade dos bancos, muda a origem dos disparos e inclui Gedo Mazo e Puente Kannabi com música. Ainda há diferenças de efeitos, golpes e desempenho frente ao PC. Veja o [relatório da versão](RELATORIO.md).

Recursos das versões anteriores para testes — [0.39.7](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Recursos-Patch-0.39.7.zip) e [0.39.8](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Recursos-Patch-0.39.8.zip). Use a ordem de instalação descrita no início desta página.

**0.39.7** • Dez técnicas em nove perfis. No treino com Itachi, aproxime-se e pressione ↓ + □ para o Tsukuyomi. Com Sasuke Indra à esquerda, faça ↓↘→ + X e compare soltar X com segurá-lo por mais de um segundo. Com Sasuke Kid CS2, use ↓ + □ para o Chidori Negro. Veja os custos, testes e limites no [relatório](RELATORIO.md).

Há 391 candidatos pendentes, incluindo estados auxiliares.

Para acrescentar um lutador, copie a pasta completa para `/dev_hdd0/game/NMBC00039/USRDIR/chars/`. Abra a seleção e use R1 para a próxima página. No treino ou na luta, pressione Start, escolha Lista de Golpes e confirme com X. Use cima/baixo para folhear, esquerda/direita para trocar de jogador e círculo para voltar. Os comandos seguem o mapeamento escolhido. A importação aceita um subconjunto do MUGEN.

Versão de teste com interpretação parcial do MUGEN. Use L1 e R1 para trocar páginas. No treino, selecione Sasuke War com chakra infinito. Com o adversário à direita, faça ↓↘→ e pressione X e Triângulo juntos para a flecha do Susanoo. Custa 3000. Para carregar, segure R2.

[Combos de X, □ e △](BOTOES.md) · [Combos com especiais](CONEXOES.md) · [Comandos por personagem](ESPECIAIS.md) · [Relatório](RELATORIO.md) · [Arquitetura](ARQUITETURA.md) · [Fonte no GitHub](https://github.com/hunter007891-cpu/Naruto-mugen/tree/revisao-cns/ps3)

| Ação | Controle padrão |
|---|---|
| Caminhar | Segure uma direção |
| Recuar | Dois toques para trás em até 10 ticks nos perfis compatíveis |
| Dash | Toque duas vezes para a frente. Solte a direção entre os toques. Também funciona uma vez no ar quando há animação compatível |
| Agachar | Segure ↓. Os comandos ↓ + botão são lidos antes da movimentação |
| Salto neutro, para frente ou para trás | ↑, ↗ ou ↖ com o adversário à direita |
| Tenten, Chain Trap | ↓↙← + □ • 1.000 |
| Suigetsu, Kisame ou Zabuza, Suirou no Jutsu | ↓↘→ + △ • 1.000 • comece perto |
| Naruto Kid 1 Tail, Kyubi Counter | ↓↙← + □ • 1.000 • receba o ataque na janela de resposta |
| Naruto Rikudou, Fuuma Shuriken | ↓↙← + □ • 1.000 |
| Minato KCM, Hiraishin Dance | ↓↘→ + □ • 1.000 |
| Minato KCM, Hiraishin no Jutsu | ↓↙← + X • 1.000 |
| Sasuke Indra, Amaterasu | ↓↘→ + □ • 1.500 |
| Naruto Kid, combo com clone | △, depois △ no contato, depois △ quando o clone acertar. Comece bem perto |
| Naruto Kid, Kage Bunshin | ↓↙← + X • 1.000 de chakra |
| Naruto Kid, Shuriken Henge | Repita ↓↙← + X enquanto os clones estiverem ativos • mais 500 |
| Naruto Kid, gancho do clone | ↓↙← + △ • 1.000 |
| Naruto Kid, Sexy Jutsu | ↓↙← + □ • 500 • imobiliza sem dano |
| Naruto Kid 1 Tail, Kyubi Catch | ↓↘→ + △ • 1.000 • puxa só se acertar |
| Sasuke Kid, Genjutsu Sharingan | ↓↙← + △ • 500 • imobiliza sem dano |
| Naruto Kid, Uzumaki Barrage | ↓ + □ • 2.500 • comece perto |
| Naruto Kid, Naruto Ittai Rendan | ↓ + △ • 3.000 |
| Sasuke The Last | ↓ + □ para o estado 3100, custa 2.500 |
| Hagoromo | ↓ + X, □, △ ou ○ para Mangekyo, Rinnegan, Senpo ou Jinchuuriki. Custo de 3.000. Use ↓ + ○ na forma ativa para voltar |
| Boruto time skip | ↓ + ○ para Jogan, com custo adaptado de 500. Repita para voltar. Na forma ativa, ↓↙← + □ executa Cortes de Raiton |

Foram importadas 752 entradas de técnicas nos 134 perfis iniciais e 22 nas cinco formas novas. Consulte as pendências no relatório. NMBC00039 permite manter a 0.38 instalada.

[Baixar fonte](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.9.zip) · [Recursos](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Recursos-0.39.zip) · [Instruções de compilação](https://github.com/hunter007891-cpu/Naruto-mugen/blob/revisao-cns/ps3/README.md)
