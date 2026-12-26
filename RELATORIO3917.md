# Mugen Battle Clímax 0.39.17 | Invocações, ondas e combos

**NMBC00039 · Patch-0.39.17.pkg · 33.019.360 bytes**
Com o jogo fechado e o HEN ativado, instale sobre a 01.16 pelo Package Manager e confira 01.17 no XMB. Preserve a instalação anterior. O README indica a sequência para uma instalação do zero. Não é preciso abrir o multiMAN.

## O que mudou

✔️ O patch habilita oito entradas de especial na base, uma em forma alternativa e quatro estados de combo em três sequências de Kimimaro. O gerador leu os arquivos DEF, CMD, CNS, AIR, SFF e SND das pastas correspondentes. Os arquivos de personagem permaneceram intactos. A tabela de comandos regenerada do PC confere byte a byte com pc_inputs.h.

✔️ A luta já respeita a espera pelo último auxiliar para os padrões de NumHelper identificados. Gaara e Hagoromo produzem ondas nos ticks 30, 95 e 160. A duração inclui os 22 ticks finais do auxiliar após os 120 de atividade. O estado acaba no tick 302. O código também aplica o encolhimento vertical do efeito e a periodicidade de quatro ticks do ataque. Sakura Guerra gera os auxiliares de Katsuyu nos ticks 40 e 45. A lista na pausa mostra as continuações reconhecidas.

## Controle padrão no Treino

M significa baixo, diagonal baixo/trás e trás, em relação ao adversário. Termine com o botão indicado. O mínimo vem da condição de entrada do CMD. O consumo segue o valor do estado CNS e o saldo fica limitado a zero. Os ensaios partiram de 8.000 de chakra. O contato é contado por tentativa, mesmo quando o especial acerta várias vezes.

| Perfil | Estados | Comando | Mínimo | Consumo | Com contato |
|---|---|---|---:|---:|---:|
| Sakura Guerra 23 | 3000 → 3050 e 3051 | ↓ + X | 2000 | 3000 | 60/66 |
| Gaara 42 | 3200 → 3250 → 3251 | ↓ + Triângulo | 3000 | 3000 | 66/66 |
| Kabuto 63 | 1800 → 1850 | ↓ + Triângulo | 1500 | 1500 | 64/66 |
| Kabuto Sennin 64 | 1300 → 1350 | M + X | 1500 | 1500 | 66/66 |
| Orochimaru Guerra 65 | 238 → 239 | M + Quadrado | 1000 | 1000 | 66/66 |
| Konohamaru Sensei 114 | 1100 → 1101 | M + X | 1000 | 1000 | 66/66 |
| Hagoromo 117 | 1300 → 1350 → 1351 | M + Quadrado | 1000 | 3000 | 66/66 |
| Shukaku 122 | 3494 → 34944 | M + Quadrado | 2000 | 2000 | 62/66 |
| Hagoromo Senpo 136 | 13002 → 13502 | M + Quadrado | 1000 | 1500 | 66/66 |

O perfil 136 foi ativado pela troca de banco no simulador. O ensaio não validou o comando de transformação. Em Sakura Guerra, o rótulo do CMD difere da invocação visível. A invocação foi identificada pelos estados e pela gravação.

### Kimimaro, perfil 81

Comece perto e confirme o acerto antes de continuar. O ensaio verificou a saída do atacante. A possibilidade de o defensor reagir entre os golpes ainda depende de testes contra cada adversário.

| Botões | Estados | Condição observada |
|---|---|---|
| X → Triângulo → X | 200 → 410 → 230 | Contato na sequência |
| X → Triângulo → Triângulo → Triângulo | 200 → 410 → 420 → 430 | Acerto do auxiliar 498 e tempo de estado de pelo menos 13 ticks |
| X → Quadrado → Quadrado → Quadrado | 200 → 310 → 320 → 620 | Três acertos do 320 e cancelamento aéreo com MoveHit no tick 14 |

## Verificações e reprodução

- **Simulação nativa com UBSan** — 792 tentativas contra o perfil 100, nos dois sentidos, em 33 separações solicitadas de 100 a 1.700 unidades, sujeitas aos limites da arena. As 594 entradas de especiais ativaram e terminaram. Em 582 houve contato. Nas 132 tentativas com ondas, os três auxiliares atingiram o alvo. Das 198 tentativas de combo, as 18 a 100, 150 ou 200 unidades alcançaram os estados testados. Nas demais o personagem ficou fora do alcance da sequência. Os resultados antes e depois da instalação são idênticos em trials.tsv e installed.tsv. As 360 simulações de aterrissagem repetiram os resultados da 0.39.16.
- **Integridade e regressão** — 134 perfis carregados e 16 registros de outras origens rejeitados em testes negativos. O ensaio de caminhos principais percorreu 778 entradas e 94.532 quadros. Houve 535 contatos a 240 unidades. A auditoria cobriu 1.223 regras de cancelamento em 113 perfis e 5.226 referências de áudio. As 29 panorâmicas conferiram pixel a pixel, com pico de 9.397.249 bytes na área compartilhada de cenários. Passaram as suítes em unit.log, inclusive 65.536 sorteios com 134 personagens e mais 65.536 com 161. Esses sorteios simulam a seleção, sem iniciar uma luta por sorteio.
- **Compilação** — PSL1GHT, executável PPU com seção BSS de 157.942.208 bytes, sem aumento em relação à versão anterior. Este valor não mede o consumo total de RAM e VRAM. O pacote inclui ICON0.PNG, PARAM.SFO, USRDIR/EBOOT.BIN, tech3917.bin, cues3917.bin e guide.bin.
- **Instalação no RPCS3 0.0.44-20769** — o instalador sem interface registrou sucesso e depois abortou com código 134 ao encerrar. O aviso de 383 bytes corresponde a metadados e alinhamento. A verificação independente das sete entradas encontrou um diretório, cinco arquivos idênticos e o executável com 48 bytes adicionais de preenchimento zero. As três partidas foram iniciadas pelo EBOOT instalado.
- **Capturas reais** — Gaara e Sakura Guerra enfrentaram Sasuke Kid no cenário 3. A seleção aleatória iniciou Kiba contra Kakashi Sharingan no cenário 1. A gravação usa comandos simulados no RPCS3. O controle físico e o Super Slim não foram testados.

## Desempenho observado

Vídeos H.264 a 1280 × 720 e 30 quadros por segundo, com áudio AAC estéreo. O indicador de FPS usa o valor da janela do RPCS3, amostrado aproximadamente a cada segundo. No intervalo de 33 a 47 segundos de cada captura, com OpenGL por software em llvmpipe, foram observados os valores abaixo.

| Arquivo | Amostras | Mínimo | Mediana | Máximo |
|---|---:|---:|---:|---:|
| Gaara3917.mp4 | 13 | 40,21 | 56,46 | 60,48 |
| Katsuyu3917.mp4 | 13 | 47,56 | 59,37 | 60,65 |
| Sorteado3917.mp4 | 14 | 35,57 | 59,94 | 60,39 |

A máquina também executou testes durante parte das gravações. O ZIP inclui as amostras completas. A taxa variou e não há garantia de 60 FPS em hardware.

## Limites conhecidos

- 🟡 Os novos quadros usam limites de textura de 32 a 160 pixels por perfil para caber no banco. O limite de 32 em Kabuto pode reduzir a nitidez. Faltaram quatro amostras no SND consultado. Orochimaru Guerra pede S220,0, Hagoromo pede S0,2 e Senpo pede S0,16 e S5,56. Não foram inseridas vozes de outros personagens.
- 🟡 O auxiliar 498 sai no contato sem executar a animação de giro 499. Sua duração máxima é de 480 ticks frente aos 500 previstos no original. A reentrada opcional de Shukaku no estado 3431 não foi verificada. A geração seleciona estados revisados da base e não cobre todos os scripts de personagens importados.
- ❌ Restam 294 de 1.076 candidatos a especial e 37 continuações da base. São 284 percursos sem HitDef e Clsn1 reconhecidos, 27 com quadro ou sprite indisponível, 13 sem animação reconhecida e sete com estado ausente. Há mais 23 entradas de formas alternativas. pending3917.tsv inclui as 354 linhas, inclusive comandos condicionais ou repetidos. Ainda falta comparação integral quadro a quadro com o PC e validação do carregamento em hardware real.

## Arquivos alterados

Em ps3/, add_helpers.py, helper_timing.py e techniques.py compilam os estados. bank_ids.py e bank_ids.h verificam a origem. branch_runtime.h, branches.h, cue_runtime.h, fight.c, tech.h, tech_runtime.h e view.c executam os efeitos, comandos e transições. guide_render.h e move_guide.h exibem a lista. main.c e patch.sh versionam e empacotam. check_identity.sh, test_tech.c, test_helper_paths.c e test_helper_timing.py verificam a implementação. capture.sh e video.sh reproduzem as gravações. README.md, ps3/README.md, ARQUITETURA.md e RELATORIO.md documentam a entrega. O arquivo COMMIT identifica a revisão e alterados3917.txt lista os caminhos.

SHA-256 do PKG

    a50972433960e617232ce8e8acca077360858d225dfbf3e50bbfac07b6078c48
