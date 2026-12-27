# Mugen Battle Clímax 0.39.21 | Relatório técnico

**NMBC00039 · XMB 01.21 · atualização incremental da 01.20**
[Patch para PS3 HEN](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.21.pkg) · [Código, testes e registros](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.21.zip) · [Bancos da atualização](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Recursos-Patch-0.39.21.zip)

Com o jogo fechado e a **01.20 já instalada**, ative o HEN e instale o PKG pelo Package Manager do XMB. Mantenha os dados anteriores. Confira 01.21 nas informações do jogo. O README contém a sequência para instalação do zero. Os ZIPs são para desenvolvimento. Não é preciso usar multiMAN.

- Tamanho do PKG em bytes — 8.635.680
- SHA-256 — `bf7c49f45d15550877cc382bb2fa64b4c00de545c8a4984a95061028a7829ae5`
- Conteúdo — ICON0.PNG, PARAM.SFO e, em USRDIR, EBOOT.BIN, tech3921.bin, cues3921.bin e guide.bin.

## O que mudou e como reproduzir no Treino

### Jiraiya normal, posição interna 47

**↓ + X** consome 2.000 de chakra. O estado 3000 chama o auxiliar 3400 no tick 35. Aguarde os 60 ticks de entrada até 3401. Salte sobre Gamaken e aperte **R3** no ar. Com ele pronto, use **X**, **Quadrado** ou **Triângulo**. Depois do ataque, use **↓ + R3** para descer.

Gamaken tem 400 de vida, relógio próprio de 1.000 ticks, colisões e decisões por distância e altura do oponente. A montaria liga 3005–3007 a 3430, 3432 e 3433. O projétil 3437 mantém a identidade do dono após a transição. As trilhas de imagem e som vêm dos arquivos do personagem. O teste local mediu respectivamente 40, 50 e 50 de dano nas duas direções. Sem montar, o auxiliar causou 500 de dano por ensaio no alvo de treino, com distância inicial de 560 unidades. Isso depende da posição e da reação do alvo.

### Zabuza, posição interna 82

**↓ + Quadrado** consome 2.500 de chakra. O estado 3100 cria 991 no tick 30. O modo ativa 100 ticks depois e dura 1.150 ticks de simulação. A névoa expande e passa a cobrir a tela. Enquanto ativa, dois toques para frente ou para trás acionam 2060 ou 2070 no chão e no ar. A esquiva condicional usa 3005. O teste forçou a condição de esquiva para conferir a reação. Não aferiu sua frequência contra o PC. Uma nova ativação durante o efeito é bloqueada sem descontar chakra.

**↓ + X** consome 2.000 de chakra. Ajustei a origem do jutsu de água 3000 em relação à câmera e a orientação da animação 2770 em −25 graus. Mantive as caixas do AIR. O contato contínuo alcançou 28 acertos no treino. A sobreposição aditiva da água com a névoa ainda pode clarear muito a tela.

### Renderização, identidade e memória

A nova camada de técnicas e áudio substitui apenas os registros 47 e 82. Os outros 132 continuam nos bancos anteriores. O importador de pastas mantém os índices 34–57 para comandos diretos. Os estados auxiliares usam 64–70 para evitar colisões com esses comandos. A lista de golpes oculta os auxiliares internos.

Otimizei a mistura aditiva com alfa parcial e o escurecimento de fundo com AltiVec no PPU. O Gamarinshou de Jiraiya Sennin usa a mesma cronologia da 01.20. A comparação da operação de cor com a referência cobriu 16.777.216 combinações. Não apliquei troca global de paleta. Os quadros comparados de Jiraiya e Zabuza coincidiram com os recursos de origem, mas a causa de toda piscada relatada em combate continua sem confirmação.

O limite de áudio por lutador passou de 3.000.000 para 3.360.000 bytes para comportar as vozes. Os registros de áudio medem 3.317.234 e 2.216.224 bytes para Jiraiya e Zabuza. As técnicas usam 8.205.998 e 8.861.645 bytes, abaixo do limite de 9.000.000 por lutador. O ELF tem 830.460 bytes de texto, 17.560 de dados e 158.662.912 de BSS, aumento de 720.704 no BSS. Esses números não medem o pico de XDR nem o uso de VRAM no console.

## Compilação e regressão

O ambiente reaproveitou PSL1GHT, compilador PPU, Python, Pillow, NumPy, zlib, RPCS3 e FFmpeg. As instruções estão em ps3/README.md. O ZIP inclui o identificador do commit, a lista completa de arquivos alterados desde 85293ca, os fontes, os relatórios TSV e as amostras das capturas. Os módulos principais são mount_tracks.py, mist_tracks.py, mount_runtime.h, branch_runtime.h, tech_runtime.h, fight.c, view.c, camera.h, air_color.h e os testes test_modes.c e test_air_color.c.

| Verificação local | Resultado |
|---|---|
| Compilação PSL1GHT e conferência da instalação | Sem avisos de compilador. Cinco arquivos idênticos e EBOOT com 48 bytes de preenchimento zero |
| Identidade | 134 posições verificadas, 22 tentativas de troca de registro rejeitadas |
| Comandos e seleção | 1.608 padrões espelhados, 65.536 escolhas aleatórias em catálogo de teste com 161 lutadores e 48 mapas |
| Caminhos de ataque | 786 caminhos em 134 perfis, 97.168 quadros simulados e 541 contatos à distância fixa de 240 unidades |
| Cancelamentos | 1.223 regras em 113 perfis e 2.996 transições candidatas. Uma transição candidata não comprova um combo |
| Regressões anteriores | 1.742 entradas e 132 casos adicionais com resultados iguais aos da 01.20 |
| Novos modos | 16 casos, incluindo duas invocações autônomas, seis ataques montados e oito dashes na névoa. Verificados expiração, bloqueio de reativação e limpeza de round |
| Dados visuais e áudio | 733 quadros de variantes, 326 de corpo, 127 de movimento e carga, 32 de repouso e 5.226 referências de áudio conferidas |

## Execução do pacote no RPCS3

RPCS3 0.0.44-20769, firmware 4.93, OpenGL com llvmpipe por software. O instalador sem interface registrou sucesso na versão 01.21 e encerrou com código 134 depois da instalação. O aviso de 397 bytes corresponde a metadados e alinhamento verificados por check_install.py. Conferi a instalação e iniciei as três lutas no mapa 3 contra o perfil 11. As gravações mostram menu, seleção, transição e luta. Vídeos H.264 em 1280 × 720 a 30 quadros por segundo, com som AAC estéreo. Os FPS indicados vêm das leituras do emulador.

| Captura | Trecho | Amostras | FPS mínimo | Mediana |
|---|---|---:|---:|---:|
| [Gamaken](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Gamaken3921.mp4) | 34–51 s | 17 | 38,69 | 56,26 |
| [Névoa e água](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Mist3921.mp4) | 42–64 s | 22 | 45,98 | 59,73 |
| [Gamarinshou](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Ondas3921.mp4) | 34–51 s | 17 | 44,96 | 58,25 |
| Gamarinshou na 01.20 | 34–51 s | 16 | 24,29 | 55,52 |

Na primeira execução do Gamaken com testes concorrentes, o mínimo foi 11,23 e a mediana 38,09 FPS em 16 amostras. A gravação publicada repete a luta isolada. As cargas do host variaram entre capturas. Uma comparação de trechos não estabelece ganho garantido nem 60 FPS fixos.

## Limites de compatibilidade

- Ainda faltam os estados montados 3008–3010, a carga 504 e a validação completa da IA e das interações com outros auxiliares. Os efeitos de água e névoa usam versões reduzidas no atlas.
- A animação AIR 9023 de Sennin e dependências opcionais UnoTag de Naruto Rikudou não foram localizadas no material disponível. A câmera lenta cinematográfica integral ainda não está validada.
- Os caminhos exercitados pelo simulador cobrem parte da lógica do elenco. A importação de pastas ainda depende dos controladores implementados. Não houve comparação quadro a quadro de todos os golpes contra o PC nem teste desta versão no Super Slim físico.
