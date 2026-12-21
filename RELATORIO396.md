# Mugen Battle Clímax para PS3 • Patch cumulativo 0.39.6

**Destino exclusivo da atualização** — base 0.39, ID NMBC00039, APP_VER 01.06. [Patch](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.6.pkg) · [Base](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.pkg) · [Downloads e capturas](https://github.com/hunter007891-cpu/Naruto-mugen/tree/entrega-combate-39) · [Código e compilação](https://github.com/hunter007891-cpu/Naruto-mugen/tree/revisao-cns/ps3)

## Instalação e segurança dos dados

1. Confira o ID. Guarde uma cópia de personagens e configurações personalizados e feche o jogo.
2. Ative o HEN. No Package Manager, instale a base 0.39 somente se ela ainda não estiver instalada. A 0.38 tem outro ID. Aplique em seguida o patch 0.39.6 de 215.991.360 bytes. Pode pular as revisões 0.39.1 a 0.39.5.
3. Para adicionar um lutador, copie a pasta original completa para `/dev_hdd0/game/NMBC00039/USRDIR/chars/`. Reinicie. A seleção mantém 134 na primeira página. R1 e L1 trocam páginas. Há dois extras preparados antes das pastas avulsas.
4. Em treino ou luta, abra Start e escolha Lista de Golpes. Cima e baixo folheiam. Esquerda e direita trocam P1 e P2. Círculo volta. Confira import.log e player1.log ou player2.log em USRDIR para diagnosticar uma pasta.

## Correções confirmadas na 0.39.6

✔️ Na gravação da 0.39.5, o desenho da prisão de água desaparecia ao fim de um ciclo AIR. O arquivo Especiales.cns de Zabuza manda remover o efeito 1450 no tick 195. A nova versão repete a animação 831 até esse evento. O vídeo da 0.39.6 mostra duas capturas a partir de 33 e 40 segundos. O alvo perde 11 de chakra a cada dois ticks do 2 ao 190, até 1.045, limitado ao saldo disponível.

✔️ O compilador identificou custo dividido nos estados 1300 de Tenten, Orochimaru, Hiruko e Mitsuki e 1400 de Kisame e Zabuza. Eles exigem 1.000 para começar, gastam 500 no início e 500 ao capturar. Suigetsu gasta os 1.000 no primeiro estado. Os custos e a drenagem foram aferidos na simulação em Linux. A gravação usa treino com chakra infinito.

Foram repetidos os 660 cenários do lote. Mais 18 verificações cobriram a defesa estabelecida antes da pausa do especial, interrupção depois do primeiro desconto e alvo com 20 de vida e 50 de chakra, em ambas as direções nos três lutadores. Apertar defesa só depois que a pausa já começou não impediu a captura no teste. O comportamento exato dessa janela ainda precisa ser comparado com o PC.

## Técnicas incorporadas desde a 0.39.4

✔️ O compilador aproveitou mais 15 técnicas de 14 perfis. A tabela dá o atalho padrão com o oponente à direita. O dano é o maior observado no motor em Linux contra o perfil 100, com 10.000 de vida para evitar KO. A direção horizontal se inverte quando o adversário está à esquerda. Os nomes vêm do jogo. A indicação de estado identifica uma entrada sem nome descritivo.

| Perfil | Técnica ou estado | Atalho | Chakra exigido | Dano |
|---|---|---|---|---|
| Naruto Kid 1 Tail | kyubi counter | ↓↙← □ | 1000 | 170 |
| Sasuke Kid CS2 | cs2 counter | ↓↙← □ | 1000 | 50 |
| Kakashi Kid | raikiri so raising | ↓ □ | 2500 | 122 |
| Kurenai | 3100 | ↓↙← △ | 500 | 100 |
| Tenten | chain trap | ↓↙← □ | 1000 | 160 |
| Orochimaru | snake trhow | ↓↙← □ | 1000 | 160 |
| Orochimaru | fuinjutsu gojuufuin | ↓↙← △ | 1000 | 100 |
| Karin | kawarami no jutsu | ↓↙← □ | 1000 | 160 |
| Suigetsu | suirou no jutsu | ↓↘→ △ | 1000 | 145 |
| Kisame | suirou no jutsu | ↓↘→ △ | 1000 | 145 |
| Hiruko | seishin mode | ↓↙← □ | 1000 | 140 |
| Zabuza | suirou no jutsu | ↓↘→ △ | 1000 | 145 |
| Tobi | michinaru nouryoku | ↓ △ | 3000 | 400 |
| Killer Bee | counter rap | ↓↙← □ | 1000 | 180 |
| Mitsuki | sennen goroshi | ↓↙← □ | 1000 | 140 |


- Sete respostas por HitOverride dependem de receber o golpe nas condições aceitas. Naruto Kid 1 Tail, Sasuke Kid CS2, Kakashi Kid, Kurenai, Karin, Tobi e Killer Bee passaram nos dois sentidos. Os outros oito casos são capturas.
- Suigetsu, Kisame e Zabuza aplicam 95 parcelas de um ponto, sem matar, e 50 de dano no tick 195 da prisão. A liberação usa a velocidade do estado da vítima no tick 199. O teste de interrupção para o desconto depois de quebrar o vínculo.
- O Amaterasu do Sasuke Indra podia desaparecer quando o personagem terminava de lançar. No executável de diagnóstico do RPCS3, dois disparos à distância causaram 231 cada, com 23 acertos cada e vida de 1.000 para 769 e 538. A gravação do PKG mostra o contador. O diagnóstico separado não integra o pacote.
- O importador direto passou nos testes de reativação de HitDef em quatro e três janelas. Os bancos incrementais guardam 62 perfis com 556 eventos a mais que a 0.39.4, incluindo 186 acionamentos de áudio, 354 tremores e 16 animações. O comparador preservou os registros anteriores. A contagem inclui repetições e não certifica sincronia.
- A geração leu os arquivos originais sem alterá-los. O pacote não exige PC para copiar novos lutadores. O interpretador nativo ainda cobre menos casos do que o compilador de bancos da base.

## Testes em Linux

- 660 cenários das 15 técnicas, 22 distâncias, dois lados, até 1.250 ticks. Cada técnica alcançou o alvo em pelo menos uma distância por lado. O teste verifica custo inicial, fim da ação, retorno ao chão e liberação da captura. O teste de resposta inclui ausência de ataque. Iniciar uma técnica diretamente no teste não comprova a entrada pelo controle.
- Dos 2.376 cenários da 0.39.4, a mudança observada no resumo foi em Sakura War, estado 1600, de uma para quatro distâncias com acerto por lado e mesmo máximo de 80. Os 1.540 cenários anteriores mantiveram o resultado de patch394.tsv.
- 3.216 entradas por direcional e botões simulados para quatro técnicas contra 134 defensores. Todas iniciaram e 3.210 causaram dano. O Amaterasu não atingiu Gedo Mazou nas seis tentativas. Falta comparação com o PC.
- [BOTOES.md](BOTOES.md) traz 641 pares com contato em 120 perfis. Em [CONEXOES.md](CONEXOES.md), de 1.914 pares de abertura e especial, 1.508 iniciaram e 1.298 atingiram o alvo passivo dos dois lados. 839 mantiveram a sequência contra tentativa de defesa nas distâncias testadas.
- 136 de 137 DEF de personagens e 31 de cenários abriram. Faltam dependências no DEF alternativo G6_Naruto_Rikudou_unotag. A simulação direta testou 738 caminhos em 134 lutadores, com 515 contatos a 240 unidades. O conjunto inclui paginação, controles, guarda, pausa, áudio, colisão, arquivos inválidos e transparência.

## Pacote e execução no RPCS3

O PSL1GHT gerou o pacote. O compilador avisou sobre depth_buffer sem uso em rsxutil. No RPCS3 0.0.44-20769, a instalação sobre 01.05 manteve 1.017 de 1.020 arquivos verificados, inclusive a pasta de Iwabe. Mudaram PARAM.SFO, EBOOT.BIN e tech393.bin. O pacote inclui também guide.bin, cancel.bin e cues393.bin para atualizar diretamente a base 0.39. A instalação direta em uma base limpa ainda não foi repetida nesta revisão. O ícone permanece igual. O instalador registrou sucesso e depois abortou ao encerrar em modo headless, código 134. check_install.py conferiu seis arquivos por SHA-256 e o EBOOT por cabeçalho e tamanho. O aviso de 444 bytes corresponde à tabela, nomes e alinhamento das oito entradas. Os arquivos somam 215.990.500 bytes. O executável instalado iniciou em processos separados.

SHA-256 do PKG — `fab8a3ee79ef9a33c429d9a5c4e41f533fe776ec9552b2614d4a269e632962c6`

Gravações do pacote instalado em OpenGL, teclado emulando o controle, FFmpeg, 1280×720, H.264 a 30 quadros por segundo e áudio AAC. As legendas usam a janela do RPCS3. Cada média usa 19 amostras de 30 até antes de 49 segundos.

| Vídeo | FPS médio | Mínimo | Máximo |
|---|---|---|---|
| [Zabuza 0.39.6](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Zabuza396.mp4) | 59,39 | 54,53 | 61,02 |
| [Sasuke Indra 0.39.5](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/IndraKid395.mp4) | 54,47 | 45,38 | 59,99 |
| [Zabuza 0.39.5](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Zabuza395.mp4) | 59,36 | 52,96 | 60,75 |
| [Tenten 0.39.5](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Tenten395.mp4) | 58,49 | 53,35 | 60,39 |

## Limites e verificação no console

🟡 Há 742 entradas de técnicas nos 134 perfis base e 22 nas formas adicionais. Restam 401 candidatos pendentes. São 335 sem combinação de HitDef e Clsn1 validada, 41 sem quadro ou sprite disponível, 18 sem animação resolvida e sete sem estado. A contagem inclui efeitos e condições. Dos 401 candidatos, 357 aparecem na tabela de atalhos. Os demais 44 usam índices internos acima de nove. Todos constam em tech396.tsv no ZIP do fonte. A importação direta tem cobertura menor do que os bancos preparados. Permanecem parciais os controladores condicionais, custos variáveis, IA, helpers, transformações, pausas, cenas e respostas contra projéteis.

❌ A equivalência quadro a quadro ao MUGEN de PC e 60 FPS constantes não foram demonstrados. A versão 01.06 ainda não foi testada em PS3 físico ou DualShock 3 real. Para o teste no Super Slim, confira o ID, a página 2 com uma pasta extra, os quatro comandos dos dois lados, ataque bloqueado e errado, troca de mapa, KO, retorno ao menu e uma segunda partida. O funcionamento de versões anteriores foi relatado pelo jogador.

## Referências analisadas em versões anteriores

O arquivo GameDreamFactory.2026-11-02.patch.zip passou no teste de integridade das 518 entradas. Foi feita leitura estática. Há 102 entradas sob CQJ.Libs, incluindo GameDreamFactory.Core.dll, MonoGame e FFmpeg x64. Nenhuma DLL, APK ou EXE foi executada ou incorporada no PS3. Main.cfg define GameSpeed 60, Life 100 e Time 99. Games/games.cfg tem AutoAdd = 1 para jogos. Isso por si só não confirma descoberta automática de lutadores. data/select.def lista entradas por pasta e por DEF, com ordem e opções próprias. Foram identificados SystemAI.cns na raiz, data/fightfx.air, subpastas coding e file no DEF da Athena e arquivos ST e CONFIG.txt em DuckHunt.

O ZIP é incremental. Não inclui o conjunto de sprites e sons desses lutadores, common1.cns, docs/code.zip, docs/help.zip nem o APK. A transferência de GameDreamFactory.2026-10-13.apk excedeu o limite de 32 MiB da ferramenta. A implementação interna do Android continua sem verificação. Consultei a organização de entradas e compilação do [IKEMEN GO](https://github.com/ikemen-engine/Ikemen-GO/tree/master/src) como referência arquitetural. O patch usa C nativo.

As gravações fornecidas mostram ataques e encontros, sem expor todas as condições CNS. O vídeo longo do Drive foi amostrado. As duas gravações curtas foram usadas para observar o Naruto Kid. Para o Barrage, a correlação do áudio do primeiro vídeo com Naruto.snd encontrou S0,27 a S0,31 aos 19,34, 19,62, 20,04, 20,41 e 20,83 segundos. Na gravação 0.39.3 do RPCS3 os picos de correlação ficaram em 39,214, 39,550, 39,982, 40,312 e 40,766 s. A ordem coincide. Os intervalos diferem. Para repetir com SciPy instalado, use python3 ps3/check_clip.py Combate393.mp4 Naruto.snd 37 44.
