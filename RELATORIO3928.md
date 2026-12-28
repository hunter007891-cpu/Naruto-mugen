# Mugen Battle Clímax para PS3 HEN | 0.39.28

**Escolha um único arquivo** conforme a versão nas informações do jogo no XMB.

| Versão instalada | Download |
|---|---|
| 01.22 a 01.27 completa | [Patch 01.28 · 8,1 MB](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.28.pkg) |
| Versão anterior ou primeira instalação | [Jogo completo 01.28 · 590 MB](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.28.pkg) |

Feche o jogo, ative o HEN e instale pelo Package Manager do XMB. Confira **01.28** e **NMBC00039**. Pode instalar o completo por cima da instalação anterior. Não precisa apagar o jogo, usar multiMAN ou instalar os patches antigos.
## O que mudou

O erro afetava a passagem de uma sequência de golpes para um especial. O contato de um ajudante podia chegar depois que o lutador já havia voltado ao repouso. Em outro caso, o ajudante aparecia na posição errada. A revisão c61773f usa a posição, os elementos da animação e os gatilhos dos arquivos de PC. Mantive os comandos, custos, danos e caixas de ataque dos bancos originais.

[Vídeo da partida no RPCS3](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Enma3928.mp4) · [Código, testes e registros](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.28.zip)

## Quatro sequências desde o primeiro botão

Use os botões padrão de perto, com o adversário à direita. Inverta as direções se trocar de lado. Pressione cada botão após o contato anterior. A coluna de dano mede a perda de vida do alvo desde a entrada no especial até o retorno do atacante ao repouso.

| Personagem | Sequência testada | Destino CMD | Dano observado |
|---|---|---|---:|
| Shino | X, △, depois ↓ ↘ → + X | 1000 · Mushitama | 180 |
| Hashirama | X, X, □, depois ↓ ↘ → + □ | 1200 · Mokuton Mokuryu no Jutsu | 135 |
| Tobirama | X, X, X, depois ↓ ↘ → + X | 1000 · Suiton Suiryudan no Jutsu | 128 |
| Hiruzen | X, X, X, depois ↓ ↘ → + X | 1000 · Katon Karyu Endan | 160 |

O teste helper_inputs simula os botões pelo ciclo de combate, em Versus contra Madara. Nas oito tentativas da 01.28, quatro lutadores em dois sentidos, a transição ocorreu com distância inicial de 80 unidades internas e consumo de 1.000 de chakra. Com a 01.27, o mesmo teste procurou uma distância válida de 80 até 320 em passos de oito e não conseguiu completar nenhuma das oito rotas. Os registros estão em helper-inputs.tsv, inputs-before.tsv e input27.log. Zero na coluna third de Shino indica que a sequência só usa dois ataques antes do especial.

- **Shino** usa a distância entre os corpos no nascimento do clone, mais 75 unidades do CNS. O clone e as nuvens de entrada e saída conservam o ponto registrado mesmo quando o rival se move. No teste o rival recua durante seis ciclos para entrar no alcance. O clone pode errar se o alvo se afastar.
- **Hashirama** mantém a pose da AIR 230 enquanto o ajudante está em 325. O cancelamento exige mais de 20 ciclos desse ajudante.
- **Tobirama** exige mais de 30 ciclos do pilar. A pose do lutador acompanha a vida do ajudante inclusive na saída 226.
- **Hiruzen** mantém o estado 220 durante o salto do Enma. A velocidade muda no ciclo 10. A gravidade do lutador e o limite vertical do CNS determinam o pouso. Extraí os três quadros originais da AIR 226 e do SFF de Hiruzen para a aterrissagem de 11 ciclos sem ataque.

O ensaio helper_lifetime conferiu 18 execuções sem cancelamento, incluindo outras sequências de Hashirama, Hashirama Sennin, Hiruzen e Yagura. Verificou o retorno ao repouso, a imobilidade da origem de Shino e os quadros sem colisão ofensiva do pouso. Em lifetime.tsv as colunas são perfil, estado, lado, início e fim da repetição, posição na AIR, ciclos de aterrissagem e duração.

## Auditoria das nove regras da 01.27

O gerador percorreu os 134 perfis. Das 25 condições candidatas da revisão anterior, 16 já funcionavam no ensaio isolado. Quatro passaram a funcionar nesta revisão. Agora há 20 transições com contato e entrada no destino em 12 perfis, todas nos dois sentidos. O ensaio helper_roster inicia diretamente a técnica de origem e busca uma distância viável de 40 a 640 unidades. Ele não prova a sequência completa de botões de todas as 20 rotas. Consulte roster-before.tsv e helper-roster.tsv.

Cinco referências foram separadas em excluded.tsv. Nos scripts vinculados ao DEF faltam os estados 415 de Kakashi, Kabuto e Konan e 2415 de Kabuto. No Mecha Naruto, o 410 não cria o 415. Esse ajudante aparece em outros estados como efeito sem HitDef. Essas referências não autorizam um cancelamento por contato nessa tabela. Nenhum comando foi apagado do CMD. Não há prova de cinco golpes adicionais executáveis por essas regras.

## Contagem de Naruto Kid

A medição antiga registrava o contador no primeiro dano após o cancelamento. O vídeo mostrava o pico posterior. O teste clone_window variou Versus e Treino, câmera fixa e parâmetros de y3, posição inicial e aproximação andando, além de 18 instantes de entrada contra Sasuke Kid. As 144 linhas foram idênticas nas versões 01.27 e 01.28. Consulte clone-probe.tsv e window.tsv.

| Espera a partir do contato | Pico do contador | Perda de vida após a entrada |
|---|---:|---:|
| 0 a 12 ciclos | 13 | 120 |
| 13 a 15 ciclos | 14 | 128 |
| 16 a 17 ciclos | 15 | 136 |

O alvo saiu do estado de reação antes do primeiro dano do especial nas 144 simulações. Um pico de 15 é reproduzível. A contagem não comprova que a sequência inteira seja inescapável. Não alterei a duração da reação para forçar o resultado. O teste helper_cancel passou nos 62 casos contra Madara, incluindo falta de energia, defesa, erro e ausência de comando. Também houve 14 entradas positivas contra Sasuke Kid. Em continuity.tsv e sasuke-continuity.tsv as colunas são lado, distância, ciclos até o dano, dano total, contador no primeiro dano, recuperação prévia do alvo, retorno ao repouso e pico.

## Compilação, regressões e RPCS3

- Compilação PSL1GHT concluída sem avisos do compilador. O ELF tem 849.188 bytes de texto, 17.496 de dados e 160.154.944 de BSS. O acréscimo em BSS foi de 1.920 bytes. Esses números não medem o pico total de RAM ou VRAM.
- ps3/check.sh passou, inclusive 1.608 padrões de comando. Os 1.742 ensaios de entrada dos perfis 48 e 93, 132 finalizações, 26 registros de modos e 139 perfis de movimento ficaram iguais à 01.27. O teste de identidade conferiu 134 posições e rejeitou 12 trocas de recursos.
- No RPCS3 0.0.44-20769, firmware 4.93, instalei o patch por cima da 01.27 e o pacote completo em outro diretório limpo. O instalador sem interface informou sucesso nos dois casos e abortou ao encerrar com código 134. A conferência posterior validou os seis arquivos do patch e os 1.008 do completo, além do EBOOT com 48 bytes de preenchimento zero em cada pacote. Os avisos de tamanho de 472 e 58.953 bytes correspondem aos metadados e ao preenchimento.
- Um ELF de diagnóstico com os objetos PPU da versão carregou e desenhou o primeiro quadro de 68 duplas na instalação limpa. Foram 134 posições da base, duas entradas extras e 29 mapas, sem falha. A mediana foi 263,20 ms por dupla, com variação de 91,07 a 363,37 ms. Não são 68 lutas completas.
- A gravação de 80 segundos usa o EBOOT instalado pelo patch e controle emulado por teclado. Mostra abertura, menu, seleção, VS, treino contra Sasuke Kid, pausa, lista de golpes e retorno ao menu. Veja o salto e o pouso de Enma a partir de 00:35 e a passagem para o Katon por volta de 00:47. A gravação também inclui tentativas que não acionaram o especial. O arquivo é H.264 a 1280 × 720 e 30 quadros por segundo, com áudio AAC estéreo.
- Entre 34,243 e 68,212 segundos, as 34 leituras do RPCS3 tiveram mínimo de 50,87 FPS, mediana de 59,77 e máximo de 60,42. O renderizador foi OpenGL por software em llvmpipe. A primeira amostra da abertura foi de 10,18 FPS. Não testei em PS3 ou DualShock 3 físicos. Não há comprovação de 60 FPS constantes nem comparação quadro a quadro de todo o elenco com o PC.

## Arquivos e reprodução

O ZIP inclui COMMIT, alterados3928.txt, instruções em ps3/README.md, fontes do motor, bancos cumulativos e registros de testes. A base completa fornece os demais recursos para recompilar o pacote integral. Os arquivos de PC são necessários para extrair novamente a arte e as regras.

| Grupo | Arquivos em ps3/ |
|---|---|
| Leitura e geração | helper_cancels.py, helper_gates.h, helper_landing.py, helper_landing.h |
| Motor | fight.c, branches.h, tech.h, tech_runtime.h, helper_tracks.h |
| Ensaios | test_clone_window.c, test_helper_cancel.c, test_helper_inputs.c, test_helper_lifetime.c, test_helper_roster.c |
| Versão, compilação e vídeo | main.c, patch.sh, test_load_ppu.sh, capture.sh, video.sh |

| Pacote | Bytes | SHA-256 |
|---|---:|---|
| Patch-0.39.28.pkg | 8.118.352 | `e0485c44b30488fabd66a0d81ef792e3b2f26b63034e32fb0330ad56aa6f5841` |
| BattleClimax-0.39.28.pkg | 589.685.344 | `3abd99701ff1d0806248fd07d9c729a614e07896590c6e02123c1954dc10bdbc` |
