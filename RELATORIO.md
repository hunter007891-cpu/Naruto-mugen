# Mugen Battle Clímax para PS3 • Patch cumulativo 0.39.4

**Destino exclusivo da atualização** — base 0.39, ID NMBC00039, APP_VER 01.04. [Patch](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.4.pkg) · [Base](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.pkg) · [Downloads e capturas](https://github.com/hunter007891-cpu/Naruto-mugen/tree/entrega-combate-39) · [Código e compilação](https://github.com/hunter007891-cpu/Naruto-mugen/tree/revisao-cns/ps3)

## Instalação e segurança dos dados

1. Confira o ID. Guarde uma cópia de personagens e configurações personalizados e feche o jogo.
2. Ative o HEN. No Package Manager, instale a base 0.39 somente se ela ainda não estiver instalada. A 0.38 tem outro ID. Aplique em seguida o patch 0.39.4 de 185.367.504 bytes. Pode pular as revisões 0.39.1 a 0.39.3.
3. Para adicionar um lutador, copie a pasta original completa para `/dev_hdd0/game/NMBC00039/USRDIR/chars/`. Reinicie. A seleção mantém 134 na primeira página. R1 e L1 trocam páginas. Há dois extras preparados antes das pastas avulsas.
4. Em treino ou luta, abra Start e escolha Lista de Golpes. Cima e baixo folheiam. Esquerda e direita trocam P1 e P2. Círculo volta. Confira import.log e player1.log ou player2.log em USRDIR para diagnosticar uma pasta.

## O que mudou na 0.39.4

✔️ Foram ativadas **42 entradas de técnicas em 29 perfis** a partir dos controladores e das animações do jogo. Os quatro caminhos adiados na 0.39.3 agora têm testes nos dois sentidos. A tabela mostra o maior dano observado em simulação contra Madara. Os atalhos usam o mapeamento padrão com o adversário à direita. Inverta a direção horizontal quando ele estiver à esquerda.

| Personagem e técnica | Comando | Comportamento verificado no motor | Dano máximo |
|---|---|---|---|
| Naruto Rikudou, Fuuma Shuriken | ↓↙← + □ | O projétil pode confirmar contato mesmo com dano inicial zero. Sequência 1300 → 1301 → 1303 | 214 |
| Minato KCM, Hiraishin Dance | ↓↘→ + □ | O contato da kunai libera a sequência 1215 → 1216 → 1202 | 160 |
| Minato KCM, Hiraishin no Jutsu | ↓↙← + X | 1100 → 1101, captura e recuo | 20 |
| Sasuke Indra, Amaterasu | ↓↘→ + □ | O helper 1250 pode iniciar o 1260 no ponto do contato. Um ponto inicial e mais dez por intervalo de quatro ticks | 231 |

- As cargas suportadas selecionam a continuação pelo tempo em que o botão fica pressionado. O teste inclui a carga máxima do Rasengan do Boruto. Os contra-ataques físicos exigem sobreposição das caixas de ataque na janela ativa. Dois clones em perseguição podem avançar suas animações independentemente.
- O importador aceita cura simples com LifeAdd temporizado, inclusive por pasta. Condições não resolvidas são rejeitadas. No perfil preparado da Sakura, partindo de 100 de vida, as curas recuperaram 200 e 900 com teto de 1.000.
- O comparador manteve as chaves de estado e comando já aceitas e os eventos anteriores. Foram acrescentados 1.130 registros em relação à 0.39.3, incluindo 484 de som e 602 de tremor. São acionamentos, que podem usar o mesmo recurso várias vezes. O comparador de eventos não comprova sincronia audiovisual.
- O jogo mantém os nomes tech393.bin e cues393.bin para substituir os bancos incrementais no mesmo caminho. Os bancos abrangem 53 perfis e o motor carrega os perfis usados na partida. As pastas originais não foram alteradas.

## Testes de desenvolvimento

| Execução em Linux | Resultado |
|---|---|
| Ativação de estado e evolução do combate | 2.376 cenários com 54 variantes, 22 distâncias, ambos os lados e até 1.250 ticks por caso. Cada variante produziu dano ou cura em pelo menos uma distância de cada lado. Foram verificados custo, saída da ação, retorno ao chão, fim da captura e da paralisia |
| Regressão dos caminhos da 0.39.3 | 1.540 cenários. Segunda execução com resultado idêntico ao arquivo patch394.tsv |
| Entradas direcionais e botões simulados no modo treino | 4 técnicas × 134 defensores × 3 distâncias × 2 lados. Os 3.216 comandos iniciaram o estado esperado e 3.210 causaram dano. O Amaterasu não atingiu Gedo Mazou nos seis testes. Falta comparação com o PC |
| Dois botões sucessivos | 641 pares com contato em ambos os sentidos, distribuídos por 120 perfis contra alvo passivo. Ver [BOTOES.md](BOTOES.md) |
| Abertura seguida de especial | De 1.869 pares, 1.478 iniciaram a técnica nos dois sentidos e 1.281 acertaram o alvo passivo nos dois sentidos. Em teste com tentativa de defesa, 837 mantiveram a sequência sem intervalo observado em 106 perfis. Ver [CONEXOES.md](CONEXOES.md) |
| Pastas e cenários | 136 de 137 DEF de personagens e 31 DEF de cenários abriram no teste. O DEF alternativo G6_Naruto_Rikudou_unotag exige arquivos ausentes. O Rikudou regular aparece no vídeo |
| Regressões adicionais | Paginação em 134, 135 e lote de 27, teto de 48 mapas, entradas simultâneas, salto, agachamento, dash, guarda, colisão, pausa, projétil, áudio, transparência e rejeição de arquivos inválidos |

O ZIP do fonte inclui resultados positivos e negativos, os manifestos de compilação, logs de teste e as amostras de FPS. [Código e comandos para reproduzir](https://github.com/hunter007891-cpu/Naruto-mugen/blob/revisao-cns/ps3/README.md) · [Arquitetura](ARQUITETURA.md) · [Especiais e pendências](ESPECIAIS.md)

## Instalação e vídeos do RPCS3

✔️ Compilação PPU com PSL1GHT e pacote gerado por ps3/patch.sh. A única advertência de compilação foi a variável depth_buffer não utilizada no rsxutil do SDK. No RPCS3 0.0.44-20769, a instalação sobre a 01.03 preservou 1.012 dos 1.018 arquivos verificados, incluindo a pasta extra de Iwabe. Mudaram PARAM.SFO, EBOOT.BIN, cancel.bin, guide.bin e os dois bancos incrementais. O ícone é idêntico. check_install.py conferiu seis arquivos por SHA-256 e o executável finalizado por cabeçalho e tamanho. O jogo abriu em 1280×720. Os 442 bytes do aviso do instalador correspondem aos metadados e ao alinhamento das oito entradas do pacote. O conteúdo dos arquivos soma 185.366.646 bytes.

SHA-256 do instalador — `bda65678e61e839d93db9779cfe1ff4cddd9f213ccba351836784e6729785d24`

Gravações reais após a instalação, com entrada automatizada por teclado, OpenGL e captura FFmpeg em H.264 a 30 quadros por segundo com áudio AAC. A legenda usa o FPS reportado pela janela do emulador. A tabela usa as 19 amostras entre 30 e 49 segundos de cada tomada, com aproximação a duas casas. As tomadas incluem seleção, carregamento, treino, lista de golpes e retorno ao menu.

| Gravação | Primeiro comando | FPS médio | Mínimo | Máximo |
|---|---|---|---|---|
| [Naruto Rikudou](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Combate394.mp4) | 28,8 s | 58,19 | 47,77 | 60,33 |
| [Minato KCM](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Minato394.mp4) | 30,9 s | 57,87 | 48,86 | 60,42 |
| [Sasuke Indra contra Madara](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Indra394.mp4) | 34,9 s | 57,26 | 47,84 | 60,88 |
| [Sasuke Indra contra Sasuke Kid](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/IndraKid394.mp4) | 29,6 s | 57,51 | 48,84 | 60,78 |

🟡 O vídeo contra Madara registra 23 acertos do Amaterasu. Na tomada contra Sasuke Kid a ativação é visível, sem confirmação de contato. Em Linux, com a mesma dupla, o teste por direcional e botão registrou 23 acertos nas seis situações. Precisamos comparar entrada, posição e quadro de colisão com o PC e o console.

## Limites e verificação no console

🟡 Há 727 entradas de técnicas nos 134 perfis base e 22 nas formas adicionais. Restam 416 candidatos pendentes. São 350 sem combinação de HitDef e Clsn1 validada, 41 sem quadro ou sprite disponível, 18 sem animação resolvida e sete sem estado. A contagem inclui efeitos e condições. A importação direta tem cobertura menor do que os bancos preparados. Permanecem parciais os controladores condicionais, custos variáveis, IA, helpers, transformações, pausas, cenas e respostas contra projéteis.

❌ A equivalência quadro a quadro ao MUGEN de PC e 60 FPS constantes não foram demonstrados. A versão 01.04 ainda não foi testada em PS3 físico ou DualShock 3 real. Para o teste no Super Slim, confira o ID, a página 2 com uma pasta extra, os quatro comandos dos dois lados, ataque bloqueado e errado, troca de mapa, KO, retorno ao menu e uma segunda partida. O funcionamento de versões anteriores foi relatado pelo jogador.

## Referências analisadas em versões anteriores

O arquivo GameDreamFactory.2026-11-02.patch.zip passou no teste de integridade das 518 entradas. Foi feita leitura estática. Há 102 entradas sob CQJ.Libs, incluindo GameDreamFactory.Core.dll, MonoGame e FFmpeg x64. Nenhuma DLL, APK ou EXE foi executada ou incorporada no PS3. Main.cfg define GameSpeed 60, Life 100 e Time 99. Games/games.cfg tem AutoAdd = 1 para jogos. Isso por si só não confirma descoberta automática de lutadores. data/select.def lista entradas por pasta e por DEF, com ordem e opções próprias. Foram identificados SystemAI.cns na raiz, data/fightfx.air, subpastas coding e file no DEF da Athena e arquivos ST e CONFIG.txt em DuckHunt.

O ZIP é incremental. Não inclui o conjunto de sprites e sons desses lutadores, common1.cns, docs/code.zip, docs/help.zip nem o APK. A transferência de GameDreamFactory.2026-10-13.apk excedeu o limite de 32 MiB da ferramenta. A implementação interna do Android continua sem verificação. Consultei a organização de entradas e compilação do [IKEMEN GO](https://github.com/ikemen-engine/Ikemen-GO/tree/master/src) como referência arquitetural. O patch usa C nativo.

As gravações fornecidas mostram ataques e encontros, sem expor todas as condições CNS. O vídeo longo do Drive foi amostrado. As duas gravações curtas foram usadas para observar o Naruto Kid. Para o Barrage, a correlação do áudio do primeiro vídeo com Naruto.snd encontrou S0,27 a S0,31 aos 19,34, 19,62, 20,04, 20,41 e 20,83 segundos. Na gravação 0.39.3 do RPCS3 os picos de correlação ficaram em 39,214, 39,550, 39,982, 40,312 e 40,766 s. A ordem coincide. Os intervalos diferem. Para repetir com SciPy instalado, use python3 ps3/check_clip.py Combate393.mp4 Naruto.snd 37 44.
