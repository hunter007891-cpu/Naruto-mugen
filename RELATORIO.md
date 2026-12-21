# Mugen Battle Clímax para PS3 • Patch cumulativo 0.39.3

**Destino exclusivo da atualização** — base 0.39, ID NMBC00039, APP_VER 01.03. [Patch](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.3.pkg) · [Base](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.pkg) · [Downloads e capturas](https://github.com/hunter007891-cpu/Naruto-mugen/tree/entrega-combate-39) · [Código e compilação](https://github.com/hunter007891-cpu/Naruto-mugen/tree/revisao-cns/ps3)

## Instalação e segurança dos dados

1. Confira o ID. Guarde uma cópia de personagens e configurações personalizados e feche o jogo.
2. Ative o HEN. No Package Manager, instale a base 0.39 somente se ela ainda não estiver instalada. A 0.38 tem outro ID. Aplique em seguida o patch 0.39.3 de 119.378.624 bytes. Pode pular as revisões 0.39.1 e 0.39.2.
3. Para adicionar um lutador, copie a pasta original completa para `/dev_hdd0/game/NMBC00039/USRDIR/chars/`. Reinicie. A seleção mantém 134 na primeira página. R1 e L1 trocam páginas. Há dois extras preparados antes das pastas avulsas.
4. Em treino ou luta, abra Start e escolha Lista de Golpes. Cima e baixo folheiam. Esquerda e direita trocam P1 e P2. Círculo volta. Confira import.log e player1.log ou player2.log em USRDIR para diagnosticar uma pasta.

## Patch cumulativo

✔️ Instalado no RPCS3 sobre a 0.39.2 com Iwabe em chars. Dos 1.016 arquivos anteriores, 1.012 mantiveram o SHA-256. Mudaram EBOOT.BIN, PARAM.SFO, guide.bin e cancel.bin. O instalador inclui o mesmo ICON0.PNG e acrescenta tech393.bin e cues393.bin. Os dois bancos incrementais contêm os 32 perfis alterados, com endereços internos próprios. O aviso de 437 bytes do RPCS3 corresponde aos metadados e alinhamento calculados por check_install.py. Houve oito entradas contando a pasta e 119.377.771 bytes de conteúdo. Seis arquivos foram comparados por SHA-256 com a árvore de empacotamento. O executável finalizado foi conferido por cabeçalho, tamanho e execução.

✔️ Entraram **34 técnicas e uma ramificação de combo** dos arquivos originais em 32 perfis. Foram preservadas todas as chaves de estado e comando anteriormente aceitas. Cada entrada recebeu 22 testes de distância por lado contra Madara, totalizando 1.540 simulações. Todas produziram dano ou reação em pelo menos uma distância de cada lado. Esse teste inicia a técnica diretamente no motor. O reconhecimento de botões tem testes separados.

| Teste | Resultado no motor |
|---|---|
| Naruto Kid, Barrage contra Sasuke Kid | Cinco acertos, três clones detectados e 300 de dano nas 342 combinações de lado e distância de 110 a 280. Nenhum acerto de 300 a 320. A contagem anterior falhava de perto. |
| Naruto Kid 1 Tail, Kyubi Catch | Quatro posições de TargetBind e 170 de dano. A continuação depende de acertar. |
| Sasuke Kid, Genjutsu Sharingan | Zero de dano, 100 ciclos de pausa do alvo e 15 de reação. |
| Naruto Kid, Sexy Jutsu | Imobilização de 45 ciclos sem dano. |
| Naruto, Kuchiyose Gamakichi | O feixe usa a caixa invisível do AIR junto do efeito visível. A janela de ataque termina com a mudança de MoveType. Pico observado de 126 de dano. |
| Asuma, Neji e Hamura | Arte do filho deslocada pelo BindToParent, preservando a caixa do pai. Contato dos dois lados. |

O relógio dos clones acompanha separadamente pausa, imagem, colisão e áudio. O alcance e o dano do Barrage foram mantidos. A comparação dos eventos por perfil conservou os registros anteriores e acrescentou 693 ocorrências, incluindo 249 sonoras, 394 de tremor, 28 de animação e 22 de numhits=0. O mesmo som pode aparecer em vários eventos.

O leitor de pastas ganhou agendamento de PlaySnd por tempo e elemento AIR, reutilização de amostras SND, ativação literal por instante ou elemento do HitDef de especiais diretos e pausas distintas para atacante e vítima. O teto do banco de eventos cresceu 600.000 bytes por jogador. Os bancos são lidos na entrada da luta. O código C e os cabeçalhos foram conferidos contra os usados na compilação PPU.

## Execução e desempenho

RPCS3 0.0.44-20769 com OpenGL e PulseAudio. Captura H.264 a 1280×720, 30 quadros por segundo e áudio AAC. A legenda mostra os FPS do emulador, amostrados no título da janela aproximadamente a cada segundo. Os comandos usaram o teclado mapeado ao controle emulado. Houve quedas abaixo da meta de 60 FPS.

| Gravação | Trecho medido | FPS médio | Mínimo a máximo |
|---|---|---:|---:|
| [Naruto Kid contra Sasuke Kid](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Combate393.mp4) | 29 a 59 s, 30 amostras | 58,09 | 51,60 a 60,29 |
| [Iwabe por pasta contra Naruto Kid](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Iwabe393.mp4) | 33 a 53 s, 20 amostras | 59,19 | 51,76 a 60,53 |

Ambas mostram seleção, carregamento, luta, pausa, lista e retorno ao menu. Iwabe aparece na página 2 após os dois extras. O log aponta 136 estados, 85 comandos, 56 arestas e 40 itens ignorados pelo analisador. A correlação com Iwabe.snd encontrou o trecho S9,33 a 33,764 s, com coeficiente 0,800. As amostras e os diagnósticos ficam no ZIP do fonte.

## Cobertura e pendências

✔️ Os testes Python e C com UBSan passaram, incluindo páginas 134 e 135, lote de 27, página 3, rejeição do mapa 49, caminhos, paleta, carga, soltura, botões simultâneos, hitstop, guarda e cancelamentos. Nos 134 perfis, o teste percorreu 681 rotas diretas e 83.683 quadros. Houve dano em 505 rotas a 240 unidades. A lista preparada totaliza 685 entradas de especiais na base, incluindo variantes, e 22 nas cinco formas.

✔️ Foram observados 640 pares de botões com contato em 120 perfis. Entre 1.746 pares de abertura e especial testados nos dois sentidos, 1.381 iniciaram a técnica, 1.251 atingiram o alvo passivo e 821 mantiveram reação contínua quando o alvo tentou defender, em 106 perfis. Veja [BOTOES.md](BOTOES.md), [CONEXOES.md](CONEXOES.md) e [ESPECIAIS.md](ESPECIAIS.md). O resultado pode variar contra outros adversários.

🟡 Os candidatos pendentes caíram de 493 para **458**. Há 389 sem combinação validada de HitDef e Clsn1, 43 com quadro ou sprite indisponível, 18 sem animação resolvida, sete sem estado e um com sequência rejeitada no perfil atualizado. A contagem inclui efeitos e condições. Ficaram fora a Fuuma Shuriken do Naruto Rikudou e a Hiraishin Dance do Minato KCM que não acertaram, a continuação incompleta do Hiraishin no Jutsu e o Amaterasu do Sasuke Indra que causou só um ponto antes de perder a transição. Não foram criados golpes genéricos para esses casos.

🟡 Abertura de 136 de 137 DEF de personagens e 31 DEF de mapas em Linux. A variante G6_Naruto_Rikudou_unotag.def referencia dependências ausentes. O perfil regular é separado. Abertura de arquivos não comprova fidelidade de todos os movimentos. A lista ainda pode encurtar condições e repetir alternativas.

❌ Faltam equivalência quadro a quadro com o PC, cobertura integral de IA, expressões, helpers, transformações, estados personalizados, sons condicionais e cenas, além de teste da versão 01.03 em PS3 físico com DualShock 3. A confirmação do Super Slim se refere a versões anteriores.

## Verificação no console

1. No treino com chakra infinito, use Naruto Kid contra Sasuke Kid de perto e pressione ↓ + □. Confira cinco acertos e a recuperação dos dois.
2. Com Naruto Kid 1 Tail use ↓↘→ + △ com o alvo à direita. Repita longe e verifique que ele não é puxado no erro. Com Sasuke Kid, teste ↓↙← + △ sem dano.
3. Abra a página 2 com R1 e teste um DEF próprio. Confira a lista em Start, o áudio e a volta ao menu. Troque de cenário e repita dos dois lados.

As instruções de compilação e os caminhos de carga estão em [ps3/README.md](https://github.com/hunter007891-cpu/Naruto-mugen/blob/revisao-cns/ps3/README.md) e [ARQUITETURA.md](ARQUITETURA.md).

## Android e referências do PC

O arquivo GameDreamFactory.2026-11-02.patch.zip passou no teste de integridade das 518 entradas. Foi feita leitura estática. Há 102 entradas sob CQJ.Libs, incluindo GameDreamFactory.Core.dll, MonoGame e FFmpeg x64. Nenhuma DLL, APK ou EXE foi executada ou incorporada no PS3. Main.cfg define GameSpeed 60, Life 100 e Time 99. Games/games.cfg tem AutoAdd = 1 para jogos. Isso por si só não confirma descoberta automática de lutadores. data/select.def lista entradas por pasta e por DEF, com ordem e opções próprias. Foram identificados SystemAI.cns na raiz, data/fightfx.air, subpastas coding e file no DEF da Athena e arquivos ST e CONFIG.txt em DuckHunt.

O ZIP é incremental. Não inclui o conjunto de sprites e sons desses lutadores, common1.cns, docs/code.zip, docs/help.zip nem o APK. A transferência de GameDreamFactory.2026-10-13.apk excedeu o limite de 32 MiB da ferramenta. A implementação interna do Android continua sem verificação. Consultei a organização de entradas e compilação do [IKEMEN GO](https://github.com/ikemen-engine/Ikemen-GO/tree/master/src) como referência arquitetural. O patch usa C nativo.

As gravações fornecidas mostram ataques e encontros, sem expor todas as condições CNS. O vídeo longo do Drive foi amostrado. As duas gravações curtas foram usadas para observar o Naruto Kid. Para o Barrage, a correlação do áudio do primeiro vídeo com Naruto.snd encontrou S0,27 a S0,31 aos 19,34, 19,62, 20,04, 20,41 e 20,83 segundos. Na gravação 0.39.3 do RPCS3 os picos de correlação ficaram em 39,214, 39,550, 39,982, 40,312 e 40,766 s. A ordem coincide. Os intervalos diferem. Para repetir com SciPy instalado, use python3 ps3/check_clip.py Combate393.mp4 Naruto.snd 37 44.
