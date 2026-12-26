# Mugen Battle Clímax 0.39.18 | Sakura Guerra e Obito Rikudou

**Patch HEN para NMBC00039** — 23.981.648 bytes. Sobre a versão 01.17, feche o jogo, ative o HEN e instale pelo Package Manager. Confira 01.18 no XMB. Mantenha a instalação anterior e os outros bancos de dados. O README traz a ordem de instalação do zero. Não é necessária nenhuma operação pelo multiMAN.

## Diagnóstico

A pasta correta pode conter várias formas. Na 01.17 o carregador conferia a identidade do banco, mas o gerador podia escolher a ação AIR da forma inicial mesmo quando o estado negativo do personagem fixava outra aparência. O problema afetava também as reações ao dano, as entradas e os golpes cujo dano vinha de uma entidade auxiliar.

A análise percorreu 134 pastas da base. O arquivo costumes.tsv registra as famílias de animações encontradas e as condições de inicialização reconhecidas. O patch aplica uma tabela de oito perfis revisados. Os recursos sempre vêm da pasta do lutador. Não houve edição dos arquivos do PC. Uma transformação condicional por vida, paleta ou invocação exige avaliação própria.

## Correções e como testar

- **Sakura Guerra, perfil 23.** O estado -3 ativa var(14) quando var(2) vale zero. Para o uniforme de guerra, var(11) desloca as ações em 2.000 e var(10) desloca as reações em 1.000. A entrada usa 2190, o recuo usa 2105 e 2115. A troca de aparência nos estados 1000, 1100 e 415 usa 21000, 21100 e 2415. Teste na mesma luta o salto, a guarda, o recuo, os ataques e a invocação com ↓ + X.
- **Obito Rikudou, perfil 93.** O estado -3 fixa var(2) em 1. O CMD desse modo abre os estados 2200, 2300 e 2400 no chão e 2600 no ar. O ataque de cada esfera usa o helper e as caixas da própria ação. Os estados 2210, 2310, 2220, 2320 e 2610 foram adicionados às continuações. Os seis especiais ativos da versão anterior conservaram suas assinaturas de conteúdo. As três continuações do Obito comum deixaram de ser escolhidas no perfil Rikudou. A entrada 2190 inclui a transição de aparência prevista no PC. A ação 2220 começa com cinco ticks sem sprite, conforme a linha -1,-1 do AIR.
- **Outras formas.** Os bancos de movimento, entrada e corpo foram revistos para Kakashi Sharingan, Guy Oito Portões, Jiraiya Sennin, Minato Jounin, Naruto Quatro Caudas e Naruto KCM2. A revisão inclui 37 quadros de técnicas do Minato e cinco do Kakashi. O deslocamento de movimento do Naruto Quatro Caudas e do KCM2 é 15.000. O deslocamento dos ataques correspondentes é 11.000.

### Obito no Treino

Use os controles padrão perto do oponente e confirme o contato do auxiliar antes de pressionar o botão seguinte.

| Entrada | Início | Continuação observada |
|---|---:|---:|
| X → X | 2200 | 2210 |
| Quadrado → Quadrado | 2300 | 2310 |
| Triângulo → X | 2400 | 2210 |
| Salto e dois toques em X, Quadrado ou Triângulo | 2600 | 2610 |

## Verificação

✔️ **Pacote instalado** — check_costumes.py conferiu pixels, dimensões e eixos dos quadros visíveis contra os SFF e AIR. Também conferiu o quadro transparente e sua duração. O teste considera a redução de tamanho usada no banco de técnicas. O total foi de 538 quadros, com 126 da Sakura, 122 do Obito e 290 distribuídos pelos seis outros perfis. O arquivo fullpixels.log discrimina o resultado. A amostra não cobre toda a duração de todos os especiais.

✔️ **Combate nativo com UBSan** — 312 tentativas contra o perfil 100, em dois sentidos, seis entradas por personagem e 13 distâncias de 120 a 600 unidades. Todas saíram do ataque e voltaram ao chão. Nas 62 tentativas de Obito que acertaram, o próximo comando ativou a continuação. As demais 94 ficaram sem continuação. Os resultados em trials.tsv e installed.tsv são idênticos. Os 792 ensaios de helpers da 01.17 foram repetidos sem divergência.

✔️ **Integridade** — 134 perfis carregaram e 18 substituições deliberadas de registros foram rejeitadas. A varredura de comandos principais leu 94.532 quadros em 778 caminhos. Houve 535 acertos a 240 unidades. O teste de cancelamento leu 1.223 regras e o de áudio comparou 5.226 referências. A geração das novas rotas do Obito não relatou amostra ausente. A reutilização de pixels idênticos dos efeitos permitiu manter o limite de três milhões de bytes no banco de eventos.

✔️ **PSL1GHT e RPCS3** — compilação sem diagnósticos de erro ou aviso no build.log. O BSS permaneceu em 157.942.208 bytes. Esse valor não mede toda a memória em execução. O RPCS3 0.0.44-20769 registrou instalação bem-sucedida e abortou com código 134 ao encerrar o instalador sem interface. O aviso de 978 bytes confere com os metadados e o alinhamento. As 17 entradas incluem um diretório, 15 arquivos idênticos e o EBOOT com 32 bytes de preenchimento zero. As duas partidas iniciaram pelo executável instalado contra o perfil 11 no mapa 3.

## Gravações e desempenho

OpenGL por software em llvmpipe, H.264 em 1280 × 720 a 30 quadros por segundo, áudio AAC estéreo. O indicador usa a taxa da janela do RPCS3. O intervalo de 36 a 49 segundos cobre combate nos dois vídeos. A máquina também executava testes durante a gravação.

| Vídeo | Amostras | Mínimo | Mediana | Máximo |
|---|---:|---:|---:|---:|
| Guerra3918.mp4 | 13 | 21,64 | 55,53 | 60,07 |
| Rikudou3918.mp4 | 13 | 26,56 | 53,14 | 58,77 |

## Limites

🟡 A troca de arte dos especiais já existentes mantém as durações e colisões compiladas na versão anterior. Há diferenças de timing em relação a algumas ações alternativas do PC, inclusive a 21000 da Sakura. Os novos ataques do Obito usam limite de 72 pixels por textura, com escala de exibição compensada. A lista de golpes pode rotular uma entrada de CMD como transição do estado zero.

🟡 O ensaio de combate confirma as quatro sequências acima. Ainda não há reprodução integral das extensões de auxiliares com mudanças condicionais durante o golpe, como a cadeia 2410 → 2420 e a finalização aérea 2620. A auditoria das demais pastas identifica candidatos e condições de inicialização. Não comprova ausência de trocas em todos os especiais, retratos, efeitos e transformações.

❌ Sem teste físico no Super Slim, comparação integral quadro a quadro com o executável do PC ou garantia de 60 FPS. A instalação e as gravações foram feitas no emulador com entrada simulada. A compatibilidade universal de personagens importados continua em desenvolvimento.

## Código e conteúdo

O ZIP de fonte inclui a revisão em COMMIT, a lista exata de arquivos em alterados3918.txt, os testes, os registros da instalação e instruções em ps3/README.md. Os módulos appearance.py, add_costumes.py e costume_tracks.py fazem a geração. combat_assets.py, movement.py, entrances.py e retreat.py recebem a aparência selecionada. add_summons.py reutiliza pixels e normal_routes.py reconhece condições de helper com parênteses. fight.c, branches.h, tech_runtime.h e cue_runtime.h executam as rotas e carregam os bancos. bank_ids.py e bank_ids.h verificam a origem. check_costumes.py, test_costumes.c e check_identity.sh validam a atualização. main.c, patch.sh, capture.sh e video.sh identificam, empacotam e gravam a versão.

O PKG contém ICON0.PNG, PARAM.SFO, EBOOT.BIN, oito corpos pN.gz, poses.bin, retreat.bin, entries.bin, tech3918.bin e cues3918.bin.

SHA-256 do PKG

    272b7f41dc931a976d6a6960698b97804e7b07a7c7487dcd19b1889af39ad46a
