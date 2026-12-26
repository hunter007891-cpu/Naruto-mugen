# Mugen Battle Clímax 0.39.20 para PS3 HEN

**NMBC00039 · 01.20 · 17.407.456 bytes**. O [PKG incremental](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.20.pkg) requer a versão 01.19 instalada. Feche o jogo, ative o HEN e instale o PKG no Package Manager do XMB. Mantenha os dados anteriores. Não precisa de multiMAN.

SHA-256 do PKG `06930f2015bb5fa549ed261364dafeab7b62b44b8bb1c799be1e689e4081f691`

## ✔️ Como testar no Treino

Use os controles padrão. Inverta a horizontal olhando para a esquerda. As direções da tabela mostram a entrada aceita pelo port. O guia de pausa indica atalhos e comandos lidos do CMD.

| Personagem | Entrada no port | Estados do PC | Resultado observado na simulação |
|---|---|---|---|
| Jiraiya Sennin | Segure ↓ + Quadrado com 3.000 de chakra | Gamarinshou 18100 → 18190 | Entrada custa 2.500. Finalização custa mais 500, retira 1.000 de chakra do alvo atingido e termina com recuo |
| Obito Rikudou | No ar, perto do adversário, pressione X a cada acerto. Também aceita Quadrado ou Triângulo | 2600 → 2610 → 2620 | Esfera 2625 inicia a captura. 2628 acompanha o alvo por 20 ticks antes do impacto de 50. A sequência somou 100 |
| Jiraiya normal | ↓ ↙ ← + Triângulo | Doton Yomi Numa 1500 → 1550 | 1.000 de chakra. Captura no chão, pausa de 20 ticks, 180 de dano no tick 40 de 1551 e soltura no 65 |
| Jiraiya normal | ↓ + Triângulo | Cho Oodama Rasengan 3200 → 3201 → 3202 | 3.000 de chakra. 80 de dano a 160, 280 e 400 unidades no teste contra o perfil 100. Errou a 520, 640 e 760 |
| Zabuza | ↓ + X | Suiton Goshokuzame 3000 → 2771 → 2770 | 2.000 de chakra. O auxiliar verifica contato a cada 4 ticks de 20 a 130. O alvo de teste recebeu 28 impactos de 10 |

O Gamarinshou testa a continuação nos ticks 300 a 699 com o adversário em reação ao golpe. Nos 12 ensaios com carga completa e botões mantidos, a continuação entrou no tick 300. O dano total variou de 256 a 285. Com 2.500 de chakra ou ao soltar antes da janela, a segunda parte não entrou. O treino com defesa permitiu quebra de guarda e também chegou à segunda parte.

A esfera do Obito entrou em 12 de 36 tentativas do teste específico, nas duas menores distâncias. Nas outras 24 o primeiro golpe errou. O teste do encadeamento terrestre de 2420 confirmou que X e Triângulo podem continuar após a expiração do auxiliar. Quadrado não liberou essa saída.

## ✔️ O que foi medido

- **Build e instalação.** PSL1GHT sem avisos do compilador. O PKG leva PARAM.SFO, ICON0.PNG, USRDIR/EBOOT.BIN, tech3920.bin, cues3920.bin e guide.bin. RPCS3 0.0.44-20769, firmware 4.93, Linux e OpenGL por llvmpipe. O instalador registrou sucesso, avisou sobre 385 bytes e encerrou com código 134. check_install.py conferiu o EBOOT, cinco arquivos idênticos e 385 bytes de metadados e alinhamento. O jogo iniciou em 1280×720 e abriu as duas lutas no mapa 3 contra o perfil 11. A regeneração dos três bancos a partir dos dados 01.19 coincidiu byte por byte com a instalação.
- **Simulação nativa com dados instalados.** 1.742 ensaios de entradas e mais 132 de finalizações, consumo, dano e recuperação. Os testes usam a mesma atualização de combate do jogo. O conjunto maior chegou a 2620 em 36 sequências aéreas. Os dois conjuntos usam distâncias diferentes. Os ensaios de regressão passaram com 134 perfis, 784 caminhos, 96.756 quadros de simulação e 541 caminhos com contato a 240 unidades. O teste de integridade rejeitou 20 substituições por dados de outros perfis.
- **Cores.** A reexportação dos corpos conferiu eixos, colisões, tempos e RGBA de 82 quadros do Jiraiya, 67 do Sennin, 63 do Zabuza e 114 do Obito Rikudou. O teste separado de repouso conferiu os 32 quadros de seis ciclos contra AIR e SFF. O teste de uniformes conferiu 733 quadros em oito perfis, incluindo Sakura Guerra. Há sobreposição entre esses testes. Mantive a correção de paleta de 01.19 e os quatro arquivos de corpo sem alterações.
- **Memória.** O ELF tem 819.308 bytes de texto, 17.512 de dados e 157.942.208 de BSS. O maior registro novo de técnicas descomprimido ocupa 8.582.005 de 9.000.000 bytes disponíveis por lutador. O maior de sons e efeitos ocupa 2.994.384 bytes. Os auxiliares recorrentes reutilizam posições fixas. Essas medidas não incluem toda a memória dinâmica nem a VRAM.

## Gravações reais do PKG

Os vídeos têm 1280×720, H.264 a 30 quadros por segundo e áudio AAC estéreo. A legenda mostra amostras do contador do RPCS3. As medições abaixo cobrem os intervalos de ação indicados. Não representam desempenho no console.

| Captura | Trecho | Amostras | FPS mínimo | Mediana |
|---|---|---:|---:|---:|
| [Jiraiya Sennin](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Canto3920.mp4) | 34 a 51 s | 16 | 24,29 | 55,52 |
| [Obito Rikudou](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Esfera3920.mp4) | 43 a 61 s | 17 | 48,83 | 59,96 |

## 🟡 Limites conhecidos

- Há queda de desempenho durante o canto. O efeito 9023 referenciado pelo Sennin não está no AIR da pasta. O exportador registra a ausência. O port ainda não reproduz toda a câmera e a câmera lenta da sequência.
- A posição horizontal da água usa o centro dos lutadores como referência da tela local. O limite do mapa pode deslocar essa origem. A escala é aplicada, mas falta a rotação de −25°. A textura de água usa até 70 pixels no maior lado. A saída visual da esfera que erra também não reproduz toda a dissipação do PC.
- A comparação dos arquivos de corpo não cobre os efeitos sobrepostos, iluminação e todas as paletas em movimento. Não isolei uma piscada adicional do Jiraiya. A névoa 3100 de Zabuza e o Gamaken 3000 do Jiraiya normal ainda não têm toda a lógica do PC.
- A variante opcional G6_Naruto_Rikudou_unotag continua sem a subpasta com Naruto.cmd, IA.cns e tag_system.cns. O DEF principal é independente dessa variante.

## ❌ Validação ausente

Não houve teste físico desta atualização, medição de pico da memória no Super Slim nem comparação quadro a quadro de todo o elenco contra o executável de PC. A versão não comprova fidelidade integral, suporte universal de scripts ou 60 FPS constantes.

## Código e reprodução

O [fonte completo](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.20.zip) inclui alterados3920.txt, COMMIT, logs, relatórios TSV e instruções em ps3/README.md. Os [bancos da atualização](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Recursos-Patch-0.39.20.zip) servem para recompilar. Para jogar basta o PKG sobre 01.19.
