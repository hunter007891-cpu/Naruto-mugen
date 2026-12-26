# Mugen Battle Clímax 0.39.19 para PS3 HEN

**NMBC00039 · 01.19 · 19.099.216 bytes**. Este pacote incremental requer a instalação 01.18. Feche o jogo, ative o HEN e instale [Patch-0.39.19.pkg](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.19.pkg) pelo Package Manager. Mantenha a base e os patches anteriores. A ordem completa está no [README](https://github.com/hunter007891-cpu/Naruto-mugen/blob/entrega-combate-39/README.md). Dispensa multiMAN.

SHA-256 do PKG `6243db4428869ed8e0e5ffe53f38a20aec2a00a13aaeff59bca1224fd5e39e66`

## ✔️ Cores e uniformes

Na animação de repouso do Zabuza, o quadro (0,4) dura 9 de 40 ticks. Ele compartilha os índices da imagem (0,0), mas pede a paleta 3. A leitura antiga aplicava a 0. Corrigi o vínculo no conversor e na leitura direta do SFF2. O SFF1 mantém sua regra de paletas PCX. A regressão testa duas referências sucessivas, ciclo e índice inválido.

A auditoria percorreu as 134 pastas. O arquivo linked.tsv registra 132 referências usadas em AIR com diferença de pixels em 24 pastas. Uma referência também pode ser um efeito ou pertencer a um estado inativo. Nos quatro bancos de corpo recompilados, só seis quadros de repouso mudaram. A estrutura, as durações e as caixas desses bancos ficaram idênticas.

| Perfil | Quadros de repouso alterados, a partir de zero | Ciclo conferido |
|---|---|---|
| 82 Zabuza | 0 | 40 ticks |
| 57 Rin | 1 e 3 | 43 ticks |
| 89 Homem Mascarado | 0 | 36 ticks |
| 92 Obito | 1 e 5 | 54 ticks |
| 47 Jiraiya normal | Nenhum | 56 ticks |
| 48 Jiraiya Sennin | Nenhum na ação inicial 15000 | 48 ticks |

check_linked.py verificou os pixels RGBA dos 32 quadros instalados desses seis ciclos contra o DEF, SFF e AIR do PC. A paleta divergente (0,1) do Sennin pertence às ações 0 e 3001. A ação inicial instalada já era a 15000. O erro de forma estava também nos comandos e no recuo.

check_costumes.py comparou 733 quadros em oito perfis, incluindo 213 do Jiraiya Sennin, 148 do Obito Rikudou e 126 da Sakura Guerra. Os testes incluem eixos e pixels depois da escala aplicada pelo compilador. Os conjuntos se sobrepõem, por isso os totais não devem ser somados.

## ✔️ Combate

**Jiraiya Sennin.** O estado negativo fixa var(2) em 1. A seleção de comandos agora usa essa condição. O recuo por dois toques para trás usa o estado 2070 e AIR 15105. Os 12 estados de combo têm quatro entradas CMD e 20 transições CNS. O guia da pausa separa os inícios no solo e no ar das continuações condicionadas ao contato.

No Treino, tente **X → Quadrado → X** de perto ou três toques de ataque no ar. As entradas dependem de contato. O estado 15310 só aceita X e Quadrado como terceiro comando. O teste confirmou essa restrição para os três inícios, sem acrescentar uma sequência de Triângulo ausente no PC.

| Especial do perfil 48 | Controle padrão, olhando à direita | Estado | Energia exigida no CMD | Ensaios com dano de 26 |
|---|---|---:|---:|---:|
| Sempo Rasengan | ↓ ↘ → + X | 17000 | 500 | 16 |
| Katon Gokakyu no Jutsu | ↓ ↘ → + Quadrado | 17200 | 1000 | 26 |
| Katon Endan | ↓ ↙ ← + X | 1100 | 1500 | 26 |
| Senpo Kebari Senbon | ↓ ↙ ← + Quadrado | 17300 | 1000 | 26 |
| Fukasaku Zessenzan | ↓ ↙ ← + Triângulo | 17500 | 1000 | 26 |
| Senpo Goemon | ↓ + X | 18000 | 2000 | 26 |
| Senpo Cho Rasengan | ↓ + Triângulo | 18200 | 3000 | 22 |

A janela dos seis movimentos em quarto de círculo é de 15 ticks. Inverta esquerda e direita ao trocar de lado. Nos dois Rasengans, o primeiro ensaio registrou zero dano em todas as distâncias. O compilador agora lê a parada por P2BodyDist no caminho de corrida, os PosAdd do salto, os intervalos de VelSet e a repetição de elementos condicionada ao helper. As colisões usam o AIR. A tabela registra dano em alvo neutro em 13 distâncias, de 80 a 560 unidades, nos dois sentidos. Não é uma taxa de sucesso contra um jogador.

**Obito Rikudou.** Triângulo → Triângulo → Triângulo → Triângulo percorreu 2400 → 2410 → 2420 → 2430 em 16 dos 26 ensaios. Pressione após o contato e espere o auxiliar da terceira fase passar do tick 15 antes do último toque. As transições carregam a posição de repouso da esfera e consideram o estado atual para o contato. A compactação eliminou dados sem referência e preservou os hashes lógicos dos 15 golpes anteriores. Com os três estados adicionais o banco ocupa 7.809.988 bytes descomprimidos, abaixo do limite de 9.000.000.

**Sakura Guerra.** O estado 1000 usa os oito elementos da ação 21000. As durações passaram de 66 para 112 ticks no total, com as caixas de defesa específicas do uniforme verificadas no AIR. O teste não mede o tempo de toda a sequência de auxiliares.

## ✔️ Compilação, instalação e ensaios

Reutilizei PSL1GHT, o compilador PPU, as ferramentas de empacotamento, RPCS3 0.0.44-20769 com firmware 4.93, Xvfb, PulseAudio e FFmpeg. A compilação terminou sem avisos ou erros no build.log. O BSS permaneceu em 157.942.208 bytes. O valor não mede o pico de RAM ou VRAM. O PKG contém PARAM.SFO, ICON0.PNG, EBOOT.BIN e oito arquivos de dados. O relatório verified.log registra dez arquivos idênticos e EBOOT com 16 bytes de preenchimento zero. O instalador headless anunciou sucesso, avisou sobre 652 bytes de metadados e preenchimento e terminou com status 134. O verificador conferiu o conteúdo e o jogo instalado iniciou duas lutas em processos separados.

| Gravação real do RPCS3 | P1 / P2 / mapa | Amostras entre 36 e 49 s | FPS mínimo / mediana / máximo |
|---|---|---:|---|
| [Zabuza](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Nevoa3919.mp4) | 82 / 11 / 3 | 13 | 39,60 / 54,58 / 59,75 |
| [Jiraiya Sennin](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Eremita3919.mp4) | 48 / 80 / 13 | 12 | 33,08 / 44,08 / 55,65 |

Os vídeos mostram menu, seleção, carregamento, luta e lista de golpes. O indicador mostra amostras do título da janela do RPCS3. O vídeo é H.264 1280 × 720 a 30 fps com AAC estéreo. A máquina usou OpenGL por software em llvmpipe com captura e testes concorrentes. Os números não estimam o desempenho do console.

A simulação com entradas e colisões do port percorreu 1.742 tentativas. Do perfil 48, 24 sequências terrestres de três toques e três entradas aéreas atingiram o terceiro estado com dano em ao menos uma distância de cada lado. Isso não demonstra que cada impacto da sequência seja inevitável ou que o hitstun reproduza o PC. Os testes de integridade carregaram os 134 perfis e rejeitaram 19 substituições de bancos. A varredura percorreu 780 caminhos e 94.899 quadros. Houve contato em 538 caminhos a uma distância fixa de 240. O leitor de pastas abriu 136 de 137 DEF e os 31 mapas. Abrir o arquivo não comprova todas as mecânicas.

## 🟡 Limites observados

- A piscada do Jiraiya normal fora do repouso não foi isolada. O pacote não regenera todos os efeitos antigos das 24 pastas. O teto de 80 pixels no maior lado das novas texturas de golpes pode reduzir detalhes no zoom.
- O Gamarinshou 18100 usa uma sequência de até 700 ticks, controles durante a execução e auxiliares recorrentes. O compilador limita a duração de uma trilha a 480 ticks. Não foi publicado um substituto.
- A finalização aérea 2620 do Obito depende da captura pelos estados 2628 e 2629. O caminho alternativo de 2420 sem auxiliar também não foi habilitado. O teste confirma a rota por contato.
- G6_Naruto_Rikudou_unotag.def aponta para uma subpasta ausente com Naruto.cmd, IA.cns e tag_system.cns. O DEF principal do Naruto Rikudou abriu. O importador recusa a variante incompleta para evitar misturar scripts.

## ❌ Sem validação

Sem teste físico no Super Slim, garantia de 60 FPS, comparação de todos os golpes quadro a quadro com o executável do PC ou compatibilidade universal comprovada.

## Arquivos e reprodução

O [ZIP de fonte](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.19.zip) inclui alterados3919.txt, COMMIT, logs, entradas, tabelas e instruções em ps3/README.md. Os [recursos de compilação](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Recursos-Patch-0.39.19.zip) são opcionais para quem recompila. O jogador só precisa do PKG sobre 01.18.
