# 0.39.26 | Caminhada, salto e trajes na importação

## Instalação pelo XMB

Com o jogo fechado e o HEN ativo, escolha um dos dois pacotes no Package Manager. Confira o título NMBC00039 e a versão 01.26. Não é necessário apagar a instalação, mudar arquivos pelo multiMAN nem instalar atualizações intermediárias.

| Instalação atual | Download |
|---|---|
| Base completa 01.22 a 01.25 | [Patch cumulativo de 8,1 MB](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.26.pkg) |
| Primeira instalação, base anterior ou incompleta | [Jogo completo de 590 MB](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.26.pkg) |

O pacote inclui a correção da onda e a opção de brilho da névoa da 01.25. A seleção aleatória, a apresentação clássica do confronto e os comandos de ataque foram mantidos.

## O que mudou no controle

- **Andar de volta.** Segure o direcional contrário ao rival. O jogo usa a ação AIR 21 da forma atual ou a 3461 nos doze perfis gigantes. A inversão horizontal vem do arquivo do personagem. A animação, a velocidade walk.back e as caixas Clsn2 acompanham o recuo.
- **Backdash.** Dois toques separados para trás continuam acionando a esquiva dos perfis com essa técnica. Segurar para trás não dispara a esquiva. A caminhada comum tem uma pista de animação própria.
- **Pular.** Use cima junto com a direção desejada. Ao soltar o direcional depois da saída do chão, o impulso horizontal do salto continua. Ele usa jump.fwd e jump.back do CNS ou os VelSet do estado 3440 dos gigantes. O sinal é fixado no espaço do cenário no início do salto. Golpes, impacto, aterrissagem e dash encerram o impulso.
- **Mecha Naruto.** Os pés nas duas caminhadas foram alinhados ao repouso. Na carga do perfil, o novo cálculo usa o eixo do recuo desse personagem e evita ler o corpo que ocupava a memória antes dele.

## Importação por pasta

Ao comparar o jogo instalado com as pastas originais, encontrei seis diferenças de imagem no recuo. Em cinco casos, o importador dava preferência ao estado 191 e podia ativar variáveis de outro traje antes do início da luta. Corrigi a escolha da entrada para Minato, Pain, Konan, Nagato e Danzō com uma regra comum de inicialização pelo 190. A escolha é compartilhada pela leitura de variáveis, animação e voz.

O sexto caso envolvia Sakura da Guerra. O VarSet do estado −3 seleciona a família de imagens por uma expressão condicional aninhada. O leitor rejeitava a expressão e deixava o deslocamento em zero. Agora o avaliador resolve o seletor de movimento. Com as variáveis de início da pasta, a ação 21 passa para 2021. O código não troca a pasta de origem nem grava alterações no DEF, CNS, AIR ou SFF.

## Memória e implementação

O arquivo steps3926.bin contém 139 registros, um para cada posição base ou perfil alternativo. São 48.367 bytes comprimidos incluindo a tabela. O leitor valida o CRC específico de cada perfil, os limites da memória, os índices e os tempos. Em 133 registros os pixels já estavam no banco de poses ou no corpo do próprio personagem. Os outros seis usam a folga existente no espaço reservado às poses. O maior acréscimo de textura é 116.668 bytes em um perfil. Os gigantes reutilizam a imagem do corpo sem uma segunda cópia integral.

A compilação PSL1GHT gerou um ELF com 837.668 bytes de código, 17.480 de dados e 160.152.960 de BSS, aumento de 30.016 bytes de BSS sobre a 01.25. Isso mede a reserva estática. Não mede o pico real de XDR e VRAM na luta.

## Verificações locais

| Verificação | Evidência |
|---|---|
| Arquivos originais carregados diretamente | As 134 pastas abriram no teste de recuo com o carregador nativo compilado no computador. A comparação com o banco instalado percorreu 796 quadros. As 134 sequências tiveram o mesmo CRC dos pixels RGBA visíveis, a mesma quantidade de quadros, duração total e velocidades horizontais de salto |
| Controle nos dois lados | 139 perfis, 834 quadros de caminhada de recuo e 278 combinações de perfil e lado. O teste percorreu dois ciclos por caminhada, conferiu as caixas de defesa presentes e testou os saltos para frente e para trás com soltura antecipada |
| Toque duplo | 106 personagens base tinham um perfil de backdash. O teste verificou a entrada na esquiva após o segundo toque. Os outros 28 não ganharam uma esquiva artificial |
| Segurança | 134 posições base aprovadas e doze substituições de dados de outro perfil rejeitadas, incluindo o novo banco de movimento |
| Cenários | 29 panoramas coincidiram com a decodificação de referência. Pico temporário de 9.397.249 bytes. Arquivos ausentes e incompatíveis recusados |
| Importação e estados | Entrada primária, seleção de traje com ifelse aninhado, falha segura de expressão inválida, paletas, animação LoopStart, paginação, comandos e testes de colisão aprovados |

Os ensaios comparam o leitor do port com os dados empacotados. A comparação de pixels não verifica o quadro final composto com a câmera e os efeitos, nem executa a versão Windows. O teste de abertura de uma pasta não garante que todos os seus ataques sejam interpretados.

Os 1.742 ensaios de comandos, os 132 casos de finalização e os 26 registros de montaria e névoa produziram as mesmas tabelas da 01.25. O teste de imagens corporais confirmou 326 quadros e mais 127 quadros de movimento e carga nos perfis auditados. Não acrescentei sequências de ataque nem alterei o custo ou o dano de especiais nesta atualização.

## Instalações e execução

O patch foi instalado sobre a versão completa 01.25 no RPCS3 0.0.44-20769 com firmware 4.93. O verificador comparou seis arquivos e conferiu o EBOOT com 48 bytes de preenchimento zero. Os manifestos SHA-256 dos 1.002 recursos da base e quatro arquivos de atualização passaram. O instalador indicou sucesso e o título apareceu como NMBC00039, versão 01.26.

### Integridade dos downloads

| Arquivo | Bytes | SHA-256 |
|---|---:|---|
| Patch-0.39.26.pkg | 8.109.904 | `998a6d1b62c5646dbdecd1ec9891b578b6d5a73f71b097fdb8eff67a01b88709` |
| BattleClimax-0.39.26.pkg | 589.676.896 | `f1eb5bed2296458cb560da8212ba2a285c9c976d2c200c37263907d2bb018005` |

## Teste do pacote completo e do patch

Também instalei o pacote completo em um diretório limpo. O verificador confirmou 1.008 arquivos idênticos e o EBOOT com 48 bytes de preenchimento zero. Os avisos de tamanho do RPCS3 correspondem aos metadados e ao preenchimento dos pacotes, 472 bytes no patch e 58.953 no completo. Nos dois casos, o instalador sem interface registrou sucesso e depois abortou ao encerrar o processo, com código 134. Conferi os arquivos instalados e executei o jogo em um novo processo. Os logs de instalação e verificação estão no ZIP.

Na instalação completa, uma compilação de diagnóstico para PPU carregou 68 duplas em 29 mapas até o primeiro quadro. Foram 134 posições base e duas entradas adicionais, sem falhas. O tempo medido por dupla variou de 119,79 a 497,02 ms, com mediana de 332,03 ms. Esse ensaio não mede toda a transição da seleção à luta nem simula partidas completas.

## Vídeo e desempenho

O [vídeo de 1 min 35 s](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Duelo3926.mp4) mostra o EBOOT do patch no RPCS3, com controle emulado, renderização OpenGL por software em llvmpipe, áudio estéreo e medição de FPS. O arquivo foi gravado em 1280 × 720 a 30 quadros por segundo. A partir de 00:49, observe a caminhada de Zabuza, os saltos com soltura do direcional e o toque duplo para trás contra Jiraiya. A partir de 00:58, aparecem os ataques. Depois da pausa, a gravação mostra a lista de golpes e a saída para o menu.

| Trecho | Amostras | FPS mínimo | Mediana | Máximo |
|---|---:|---:|---:|---:|
| Movimento | 9 | 41,61 | 53,59 | 59,63 |
| Ataques e efeitos | 24 | 29,35 | 55,60 | 60,08 |
| Do início do movimento à pausa | 33 | 29,35 | 53,82 | 60,08 |

Não houve 60 FPS constantes. Os números do emulador não permitem prever o desempenho do RSX no console. A versão 01.26 ainda não foi testada em um Super Slim com DualShock 3 físico. A interpretação dos controladores CNS, entradas e ataques complexos continua parcial. Falta comparar as partidas quadro a quadro com o executável de PC para afirmar equivalência de comportamento.

## Reprodução

O [código e os testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.26.zip) incluem a revisão em `COMMIT`, a lista de mudanças em `alterados3926.txt`, os bancos em `banks3926`, a base de compilação em `upstream` e as instruções em `ps3/README.md`. A tabela `load-test.tsv` registra os pares e tempos do ensaio PPU. Os arquivos `measurement.log`, `moves.jpg` e `duelo.jpg` resumem a captura.
