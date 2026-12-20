# Mugen Battle Clímax para PS3 • Patch cumulativo 0.39.2

**Destino exclusivo da atualização** — base 0.39, ID NMBC00039, APP_VER 01.02. [Patch](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.2.pkg) · [Base](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.pkg) · [Downloads e capturas](https://github.com/hunter007891-cpu/Naruto-mugen/tree/entrega-combate-39) · [Código e compilação](https://github.com/hunter007891-cpu/Naruto-mugen/tree/revisao-cns/ps3)

## Instalação e segurança dos dados

1. Confira o ID. Guarde uma cópia de personagens e configurações personalizados e feche o jogo.
2. Ative o HEN. No Package Manager, instale a base 0.39 somente se ela ainda não estiver instalada. A 0.38 tem outro ID. Aplique em seguida o patch 0.39.2 de 421.520 bytes. Dispense a revisão intermediária 0.39.1.
3. Para adicionar um lutador, copie a pasta original completa para `/dev_hdd0/game/NMBC00039/USRDIR/chars/`. Reinicie. A seleção mantém 134 na primeira página. R1 e L1 trocam páginas. Há dois extras preparados antes das pastas avulsas.
4. Em treino ou luta, abra Start e escolha Lista de Golpes. Cima e baixo folheiam. Esquerda e direita trocam P1 e P2. Círculo volta. Confira import.log e player1.log ou player2.log em USRDIR para diagnosticar uma pasta.

O patch contém EBOOT.BIN, PARAM.SFO e o mesmo ICON0.PNG exigido pelo fluxo de empacotamento PSL1GHT. Não distribui personagens, cenários, música ou configurações no instalador incremental. O pacote integral da base continua necessário para os bancos preparados. A instalação foi verificada no RPCS3 sobre uma instalação 01.00 com Iwabe já copiado. Dos 1.016 arquivos pré-existentes, 1.014 conservaram o SHA-256, incluindo o ícone e os originais do Iwabe. As únicas alterações foram PARAM.SFO e USRDIR/EBOOT.BIN.

O instalador informou 194 bytes de diferença. check_install.py confirmou a contabilidade dos quatro registros, incluindo a pasta, 420.910 bytes de conteúdo e 194 de metadados e alinhamento. O instalador headless desta máquina por vezes encerra com sinal após registrar sucesso. Os arquivos instalados foram conferidos e o EBOOT instalado foi iniciado separadamente. Os testes não provam execução no Super Slim.

## O que mudou

| Diagnóstico | Alteração |
|---|---|
| Comando expirava enquanto os personagens estavam congelados pelo impacto | O leitor guarda a conclusão durante o impacto até o primeiro ciclo jogável. Mantém a janela de formação do movimento. |
| Direção final e dois botões no mesmo quadro podiam falhar | O leitor aceita bordas diferentes na mesma amostra. F,F e a,a continuam exigindo dois toques. |
| Remap do personagem ignorado | O módulo lê o mapeamento do CMD antes da configuração do DualShock. Diferencia B, direção para trás, de b, botão de ataque. |
| Regras com OR podiam contornar outra linha obrigatória | Cada linha de trigger ganha parênteses. A VM testa o conjunto antes da transição. Alternativas de mesmo nome são consumidas juntas. O caminho direto com grafo evita os atalhos antigos de especiais. |
| Três arquivos CMD de referência atingiam 128 transições | O limite subiu para 384 por jogador. Foram lidas 174 para Daimon, 253 para Athena e 218 para Takuma. |
| Escolha de ataque no ar favorecia A | B e C usam o respectivo estado aéreo disponível. O guia consulta as regras de entrada em vez de deduzir o botão pela posição interna. |
| Seis DEF de bijuus falhavam após carregar estados comuns | Um ataque ausente não consulta mais o estado compartilhado 0 como se fosse um ataque inicial. Os seis arquivos abriram no teste direto. |
| Iwabe tinha fundo azul | O leitor SFF 2.01 usa o alfa original, inclusive no índice 246 da paleta 710. Preserva o tratamento de paletas antigas com byte reservado. [Antes](https://github.com/hunter007891-cpu/Naruto-mugen/blob/entrega-combate-39/IwabeAntes.png) e [depois](https://github.com/hunter007891-cpu/Naruto-mugen/blob/entrega-combate-39/IwabeDepois.png). |

O código de referência da base é f2ed9a0. As mudanças anteriores da 0.39 já incluíam o banco de sons, pausas separadas dos clones e a retirada do contato inicial sem dano da contagem do Barrage. O patch conserva esse banco e as tabelas preparadas de golpes. Não se editou nenhum CMD, CNS, AIR ou SFF do jogador.

## Android e referências do PC

O arquivo GameDreamFactory.2026-11-02.patch.zip passou no teste de integridade das 518 entradas. Foi feita leitura estática. Há 102 entradas sob CQJ.Libs, incluindo GameDreamFactory.Core.dll, MonoGame e FFmpeg x64. Nenhuma DLL, APK ou EXE foi executada ou incorporada no PS3. Main.cfg define GameSpeed 60, Life 100 e Time 99. Games/games.cfg tem AutoAdd = 1 para jogos. Isso por si só não confirma descoberta automática de lutadores. data/select.def lista entradas por pasta e por DEF, com ordem e opções próprias. Foram identificados SystemAI.cns na raiz, data/fightfx.air, subpastas coding e file no DEF da Athena e arquivos ST e CONFIG.txt em DuckHunt.

O ZIP é incremental. Não inclui o conjunto de sprites e sons desses lutadores, common1.cns, docs/code.zip, docs/help.zip nem o APK. A transferência de GameDreamFactory.2026-10-13.apk excedeu o limite de 32 MiB da ferramenta. A implementação interna do Android continua sem verificação. Consultei a organização de entradas e compilação do [IKEMEN GO](https://github.com/ikemen-engine/Ikemen-GO/tree/master/src) como referência arquitetural. O patch usa C nativo.

As gravações fornecidas mostram ataques e encontros, sem expor todas as condições CNS. O vídeo longo do Drive foi amostrado. As duas gravações curtas foram usadas para observar o Naruto Kid. Para o Barrage, a correlação do áudio do primeiro vídeo com Naruto.snd encontrou S0,27 a S0,31 aos 19,34, 19,62, 20,04, 20,41 e 20,83 segundos. Na gravação do RPCS3 a mesma ordem aparece aos 41,10, 41,49, 41,90, 42,24 e 42,69 segundos. A última amostra tem 1,08 segundo. A diferença entre os intervalos impede declarar igualdade quadro a quadro.

## Testes e limites

✔️ PSL1GHT, compilador PPU, zlib, stb, dr_mp3, Python, FFmpeg e RPCS3 0.0.44-20769 com firmware 4.93 e OpenGL. As duas gravações são H.264 1280×720 a 30 fps com áudio AAC. O texto de FPS usa amostras do título da janela do RPCS3 aproximadamente uma vez por segundo.

| Vídeo do patch | Faixa de combate medida | Média | Mínimo e máximo |
|---|---|---:|---:|
| [Naruto Kid](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Combate.mp4) | 29 a 59 s, 30 amostras | 59,63 | 55,48 e 60,44 |
| [Iwabe importado](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Iwabe.mp4) | 32 a 53 s, 21 amostras | 59,22 | 54,29 e 60,54 |

✔️ Na segunda gravação, Iwabe ocupa o slot 137, após os dois extras. A leitura direta identificou 136 estados, 85 comandos e 56 transições, das quais 24 tinham destino associado. A pasta declara 1.act ausente. Foi usada a paleta interna SFF. A gravação demonstra seleção, combate, lista e saída. Não certifica os 85 comandos.

✔️ Em Linux, testes em C com UBSan e testes Python cobriram troca de páginas, rejeição de SFF inválido, controle de pastas, carga e soltura, meia-lua, duplo toque, duas direções de ataque, remapeamento, ativação com 500 de energia e rejeição com 499, guarda, pausas e efeitos. O leitor abriu 136 de 137 DEF locais e associou 385 técnicas adicionais em 93 arquivos além dos atalhos tradicionais. A variante Naruto_Rikudou_unotag aponta para dependências ausentes. O DEF regular abriu.

✔️ A simulação dos 134 perfis percorreu 647 rotas diretas e 81.487 quadros. Houve contato em 493 rotas a distância fixa de 240 unidades. Foram observados 640 pares de botões com contato em 120 perfis. De 1.302 tentativas de abertura seguida de especial, 1.163 acertaram o alvo passivo nos dois sentidos e 805 mantiveram a reação contra defesa em 105 perfis. Veja [BOTOES.md](BOTOES.md), [CONEXOES.md](CONEXOES.md) e [ESPECIAIS.md](ESPECIAIS.md). Esses valores dependem do alvo e da distância.

✔️ No teste espelhado do Naruto Kid a 220 unidades, o Rasengan marcou 15 acertos e 136 de dano, Gamabunta um acerto e 260 de dano, e o Barrage cinco acertos e 300 de dano. Os três mantiveram áudio após a animação. A base carrega 19.605 eventos sonoros nos 139 perfis e formas. Eventos não equivalem a arquivos sonoros distintos.

🟡 O Barrage contra Sasuke Kid ainda registra quatro acertos entre 110 e 130 unidades em vez de cinco, embora gere 300 de dano. Entre 140 e 280 unidades o teste marcou cinco nas duas orientações. O menu pode repetir comandos com condições alternativas e encurtar gatilhos extensos. O símbolo s fica em R3. O botão Start físico pausa.

🟡 O banco preparado contém 651 especiais da base e 22 de cinco formas. Restam 493 candidatos, incluindo 45 ramificações normais. O diagnóstico registrou 415 sem combinação reconhecida de HitDef e Clsn1, 46 sem quadro ou sprite, 25 sem animação acessível e sete sem estado. São hipóteses de importação. Algumas representam efeitos, não golpes. O patch não preencheu essas lacunas com ataques genéricos.

❌ A VM ainda não executa integralmente todos os controladores, redirecionamentos, IA, estados personalizados, transformações, helpers, projéteis e cenas. O contador NumHelper usa os auxiliares ativos rastreados pelo port e seus IDs de parte. Há casos em que o ID do helper e seu estado divergem. O diagnóstico de expressões é parcial. Faltam validação em PS3 físico com DualShock 3 real e comparação quadro a quadro com o PC para todo o elenco.
