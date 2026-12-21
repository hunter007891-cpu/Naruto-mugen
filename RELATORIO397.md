# Mugen Battle Clímax para PS3 • Patch cumulativo 0.39.7

**Destino exclusivo da atualização** — base 0.39, ID NMBC00039, APP_VER 01.07. [Patch](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.7.pkg) · [Base](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.pkg) · [Downloads e capturas](https://github.com/hunter007891-cpu/Naruto-mugen/tree/entrega-combate-39) · [Código e compilação](https://github.com/hunter007891-cpu/Naruto-mugen/tree/revisao-cns/ps3)

## Instalação e segurança dos dados

1. Confira o ID. Guarde uma cópia de personagens e configurações personalizados e feche o jogo.
2. Ative o HEN. No Package Manager, instale a base 0.39 somente se ela ainda não estiver instalada. A 0.38 tem outro ID. Aplique em seguida o patch 0.39.7 de 222.007.424 bytes. Pode pular as revisões 0.39.1 a 0.39.6.
3. Para adicionar um lutador, copie a pasta original completa para `/dev_hdd0/game/NMBC00039/USRDIR/chars/`. Reinicie. A seleção mantém 134 na primeira página. R1 e L1 trocam páginas. Há dois extras preparados antes das pastas avulsas.
4. Em treino ou luta, abra Start e escolha Lista de Golpes. Cima e baixo folheiam. Esquerda e direita trocam P1 e P2. Círculo volta. Confira import.log e player1.log ou player2.log em USRDIR para diagnosticar uma pasta.

## Técnicas da revisão 0.39.7

O compilador aproveitou dez técnicas em nove perfis. As entradas vêm dos arquivos do projeto. A tabela usa o controle padrão com o adversário à direita. Inverta os direcionais ao trocar de lado. O dano é o pico medido em Linux contra o perfil 100 com vida ampliada. Veja [os comandos](ESPECIAIS.md) e [a versão anterior](https://github.com/hunter007891-cpu/Naruto-mugen/blob/entrega-combate-39/RELATORIO396.md).

|Perfil|Estado e nome de origem|Atalho|Chakra|Dano|
|---|---|---|---|---|
|Naruto Bijuu|1300 kurama hunt|↓↘→ □|1000|160|
|Naruto Bijuu|17300 super 1|↓ X|2000|211|
|Sasuke Kid CS2 e Hebi CS2|18100 black chidori true|↓ □|2500|252|
|Sasuke Akatsuki e Itachi|3100 tsukuyomi|↓ □|2500|350|
|Sasuke Indra|1000 chidori(hold)|↓↘→ X, solte ou mantenha|1000|160 ou 280|
|Minato KCM|1400 rasenrangan|↓ X|2000|220|
|Nagato|1100 kyukon no jutsu|↓↙← X|1000|160|
|Shisui|3200 kuchiyose gedo mazo|↓ △|3000|400|

✔️ Foram ligados estados de captura, eventos no estado da vítima, quadros de espera por helpers e aterrissagem do Chidori Negro. O Tsukuyomi cobra 500 ao iniciar e 2.000 ao capturar. O dano chega no tick 390 da cena de 400 ticks. O estado 3200 de Shisui cobra 1.000 e 2.000, com dano no tick 300 de 380. O nome da invocação vem do CMD. A reprodução de todas as camadas não foi demonstrada. No Chidori do Indra, soltar no tick 30 e no 61 deu 10 e 20 acertos.

✔️ Os 63 perfis incrementais conservam os eventos do banco anterior. São mais 159 registros de som, 238 de tremor, cinco de animação e cinco de contagem de acertos. São ativações, incluindo repetições. A escala interna de texturas de impacto do perfil 7 passou de 0,65 para 0,59 para preservar os eventos no espaço disponível. Os eixos de colisão permanecem independentes. A leitura direta de PlaySnd passou a aceitar alternativas literais e TimeMod limitado. Veja [arquitetura](ARQUITETURA.md).

## Testes de desenvolvimento

- Os 484 testes dos estados novos cobriram 22 distâncias e dois lados. Seis casos de defesa prévia impediram a cena e a cobrança final. Os resumos de 1.540, 2.376 e 660 cenários anteriores permaneceram iguais aos usados na 0.39.6.
- O teste de controle simulado em inputs397.tsv enviou 11 sequências contra 134 defensores nos dois sentidos em três distâncias. Iniciaram 8.844 de 8.844. Houve dano em 6.722. Faltou dano em 68 tentativas a 200 unidades, 800 a 400 e 1.254 a 600. Os 68 casos próximos são do Minato. Não há divergência de dano ou pico de combo entre os lados em 4.422 pares. Alcance e casos sem dano requerem comparação com o PC.
- Em [CONEXOES.md](CONEXOES.md), dos 1.944 pares de abertura e especial, 1.530 iniciaram, 1.320 atingiram o alvo passivo dos dois lados e 850 mantiveram a sequência contra tentativa de guarda. Kurama Hunt e Chidori do Indra conectaram após X, □ ou △ a 140 unidades. O Tsukuyomi registrou contato sem comprovação de continuidade. [BOTOES.md](BOTOES.md) lista 641 pares em 120 perfis.
- Os resultados de 3.216 entradas anteriores e 2.412 testes com dois botões permaneceram iguais. Os testes de clones, áudio e Barrage passaram. O leitor abriu 136 de 137 DEF e 31 DEF de cenários. O DEF alternativo G6_Naruto_Rikudou_unotag aponta para uma subpasta ausente. O principal abriu. O leitor percorreu 748 comandos diretos nos 134 perfis, com 519 contatos a 240 unidades. As 752 entradas incluem quatro variantes de Shuriken Henge que reutilizam o comando dos clones.

## Compilação e RPCS3

O PSL1GHT emitiu aviso de depth_buffer sem uso em rsxutil. No RPCS3 0.0.44-20769, a instalação sobre 01.06 manteve 1.014 de 1.020 arquivos. Mudaram PARAM.SFO, EBOOT.BIN, guide.bin, cancel.bin, tech393.bin e cues393.bin. O ICON0.PNG incluso permanece igual. O instalador registrou sucesso e abortou no encerramento headless com código 134. check_install.py conferiu seis arquivos por SHA-256 e o EBOOT por cabeçalho e tamanho. O aviso de 454 bytes corresponde à tabela, nomes e alinhamento. Os arquivos somam 222.006.554 bytes. O jogo instalado abriu em processos separados. A instalação na base limpa não foi repetida.

SHA-256 do pacote `b4ec15dbfb070f304900af94e410be1bb73ff526ea7e772d96e403fe2ab0e3bf`

Gravações reais em 720p a 30 quadros/s, com AAC e leitura do título do RPCS3 de 30 a 49 segundos, excluído o segundo 49. O teclado emulou o controle. Houve outras tarefas em execução durante as capturas.

|Vídeo|Amostras|FPS médio|Mínimo|Máximo|
|---|---|---|---|---|
|[Itachi](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Itachi397.mp4)|18|53,16|31,88|60,65|
|[Sasuke Indra](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/IndraKid397.mp4)|18|54,91|40,35|60,45|
|[Chidori Negro](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Chidori397.mp4)|19|54,77|19,64|60,15|

🟡 O efeito do Chidori Negro ocupa grande parte da tela e mostra pixels ampliados. A imagem, a rotação, o brilho e a posição de todas as camadas não foram validados contra o PC. A interpretação de IA, variáveis, novos personagens, helpers, combinações, custos e animações é parcial. Os cinco perfis adicionais têm 22 entradas. Restam 391 candidatos em pending397.tsv, dos quais 347 na tabela de atalhos. São 325 sem HitDef e Clsn1 validados juntos, 41 com quadro ou sprite indisponível, 18 sem animação e sete sem estado. Incluem controles internos e variantes.

❌ Sem validação no PS3 físico, DualShock 3 real, 60 FPS constantes ou equivalência quadro a quadro ao PC. A revisão é experimental.

## Referências analisadas em versões anteriores

O arquivo GameDreamFactory.2026-11-02.patch.zip passou no teste de integridade das 518 entradas. Foi feita leitura estática. Há 102 entradas sob CQJ.Libs, incluindo GameDreamFactory.Core.dll, MonoGame e FFmpeg x64. Nenhuma DLL, APK ou EXE foi executada ou incorporada no PS3. Main.cfg define GameSpeed 60, Life 100 e Time 99. Games/games.cfg tem AutoAdd = 1 para jogos. Isso por si só não confirma descoberta automática de lutadores. data/select.def lista entradas por pasta e por DEF, com ordem e opções próprias. Foram identificados SystemAI.cns na raiz, data/fightfx.air, subpastas coding e file no DEF da Athena e arquivos ST e CONFIG.txt em DuckHunt.

O ZIP é incremental. Não inclui o conjunto de sprites e sons desses lutadores, common1.cns, docs/code.zip, docs/help.zip nem o APK. A transferência de GameDreamFactory.2026-10-13.apk excedeu o limite de 32 MiB da ferramenta. A implementação interna do Android continua sem verificação. Consultei a organização de entradas e compilação do [IKEMEN GO](https://github.com/ikemen-engine/Ikemen-GO/tree/master/src) como referência arquitetural. O patch usa C nativo.

As gravações fornecidas mostram ataques e encontros, sem expor todas as condições CNS. O vídeo longo do Drive foi amostrado. As duas gravações curtas foram usadas para observar o Naruto Kid. Para o Barrage, a correlação do áudio do primeiro vídeo com Naruto.snd encontrou S0,27 a S0,31 aos 19,34, 19,62, 20,04, 20,41 e 20,83 segundos. Na gravação 0.39.3 do RPCS3 os picos de correlação ficaram em 39,214, 39,550, 39,982, 40,312 e 40,766 s. A ordem coincide. Os intervalos diferem. Para repetir com SciPy instalado, use python3 ps3/check_clip.py Combate393.mp4 Naruto.snd 37 44.
