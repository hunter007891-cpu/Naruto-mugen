# Mugen Battle Clímax para PS3 HEN | 0.39.30

**Escolha um único arquivo** conforme a versão nas informações do jogo no XMB.

| Versão instalada | Download |
|---|---|
| 01.22 a 01.29 completa | [Patch 01.30 · 8,5 MB](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.30.pkg) |
| Versão anterior ou primeira instalação | [Jogo completo 01.30 · 590 MB](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.30.pkg) |

Feche o jogo, ative o HEN e instale pelo Package Manager do XMB. Confira **01.30** e **NMBC00039**. Pode instalar o completo por cima da instalação anterior. Não precisa apagar o jogo, usar multiMAN ou instalar os patches antigos.

## Resultado da revisão de recuperação

✔️ A 01.29 reconhecia a defesa aérea em 105 perfis. A 01.30 reconhece **127 perfis**, divididos entre 122 personagens base e cinco formas. Os 12 gigantes restantes têm um desvio incondicional no início do estado 5050 que vai ao 170 antes de consultar o comando de recuperação. O compilador detecta essa condição e mantém desativada a defesa comum, inclusive quando a pasta também contém a arte de outro tamanho de lutador. O teste verifica a exclusão. Não verifica toda a encenação do estado 170.

| Grupo verificado | Resultado |
|---|---|
| 14 perfis adicionais com velocidades literais | A reação usa o conjunto declarado nos estados de dano, independente do conjunto de caminhada. O CNS local prevalece sobre stcommon. |
| Oito perfis adicionais com Const | O impulso usa os valores padrão de airrecover. Os controladores Null do comportamento antigo ficam inativos. |
| Camadas de Naruto Kid de uma cauda | AIR 5200 e 5210 para o corpo, 6200 e 6210 para a cauda. A camada aditiva começa um ciclo depois, em escala 1,2. Só o corpo fornece as caixas. |
| Sakura da Guerra e Obito Rikudou | Ações 6200 e 6210 das respectivas pastas. |
| Jiraiya Sennin, Minato Jonin e as duas marcas de Sasuke | Ações 16200 e 16210 das respectivas pastas. |
| Ashura | Ações 14200 e 14210. |
| Boruto e Jogan | Ações 5200 e 5210 na base, 15200 e 15210 em Jogan. O único par de recuperação do CMD é x+y, L1 + R1 no controle padrão. |

O arquivo recovery.tsv lista pasta, máscara de botões, número de quadros, família, AIR e os 212 pares de estado e atraso explícito lidos dos HitDefs. O gerador rejeita quadros ausentes e constantes personalizadas que não consegue interpretar. O banco mantém o caminho recovery3929.bin para substituir o anterior. A atualização não edita os arquivos PC. A seleção aleatória permaneceu inalterada.

## Ensaios de combate com controles simulados

✔️ **1.668 tentativas do clone**. O teste recovery_roster executa a sequência de Naruto Kid com os dois lados, três distâncias iniciais e dois instantes de entrada para cada um dos 139 perfis. As 762 entradas elegíveis no ciclo 40 iniciaram o estado 5210 e conferiram 15 ciclos de proteção. As 762 entradas antecipadas no ciclo 39 foram rejeitadas. Os 144 ensaios contra gigantes não habilitaram a recuperação comum. O teste observou o retorno ao solo nos casos habilitados. Consulte launch.tsv.

✔️ **3.004 recuperações isoladas**. O teste recovery_profiles também verificou os pares não aceitos, os dois lados, duas alturas, os quadros válidos, a camada da cauda e a velocidade no quarto ciclo. Somente as recuperações permitidas entram na contagem. O teste começa com uma queda em andamento. Em Versus, para experimentar a defesa contra o clone, aperte X + □ juntos na descida com Sakura da Guerra. Segurar o par antes da janela não gera nova entrada.

✔️ **Rasengan contra Sasuke Kid**. As 144 linhas de window.tsv coincidiram com a 01.29, sem recuperação espontânea antes do contato. A revisão de dano confirmou 8 por pulso no estado 1050 e 24 na finalização 1051. Em rasengan.tsv, com atraso zero, os oito pulsos e a finalização somam 88. Com atraso de 17 ciclos, dez pulsos e a finalização somam 104. O contato inicial do especial ocorreu no ciclo 122 da simulação nos dois casos. O especial estava em tempos diferentes da animação. O resultado depende da quantidade de pulsos que ainda colidem. Não elevamos o dano para compensar essa diferença. A medição exclui o primeiro golpe e o clone.

✔️ Os testes de continuidade compararam 1.742 sequências de Jiraiya Sennin e Obito Rikudou com a 01.29, sem diferenças. A suíte de comandos verificou 1.608 padrões de entrada. Os scripts e resultados constam no ZIP.

## Compilação e instalação

✔️ PSL1GHT gerou o patch de 8.473.104 bytes e o pacote completo de 590.040.096 bytes. O ELF tem 854.036 bytes de texto, 17.536 de dados e 160.226.048 de BSS. O acréscimo de BSS foi de 35.456 bytes. As camadas reutilizam o atlas por lutador. BSS não mede o pico de XDR nem o uso de memória do RSX. A lista de arquivos alterados está em alterados3930.txt. Consulte ps3/README.md para recompilar. O ZIP traz os bancos compilados, o código do port, o motor usado na compilação, os testes e os registros de medição.

🟡 No RPCS3 0.0.44-20769 com firmware 4.93, instalamos a atualização sobre a 01.29 e o completo em ambiente limpo. Os dois instaladores sem interface informaram sucesso e abortaram ao encerrar, com código 134. A conferência independente validou sete arquivos do patch e 1.009 do completo, além do EBOOT.BIN com 16 bytes de preenchimento nulo em ambos. As diferenças de 546 e 59.027 bytes correspondem aos metadados e ao preenchimento. Consulte os registros installer-*, install-* e verified-*.

✔️ **Teste de carga PPU no RPCS3.** Um ELF de diagnóstico reutilizou os objetos do jogo e trocou o ponto de entrada. Os 68 pares cobriram 134 personagens base, dois extras e 29 mapas. Todos chegaram ao primeiro quadro. A duração por par foi de 113 a 906 ms, com mediana de 424 ms. O teste não cobre 68 lutas completas. Consulte load-test.tsv. A verificação de identidade rejeitou 13 trocas artificiais de recursos entre pastas.

## Gravações e desempenho

Abrimos separadamente o EBOOT de cada instalação. As gravações usam 1280 × 720, 30 quadros/s, áudio AAC estéreo e legendas com amostras da janela do RPCS3. O renderizador é OpenGL por software, llvmpipe. Os dados de FPS representam o emulador. O intervalo medido começa na primeira aproximação e termina ao pausar.

- [Patch sobre a 01.29](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Luta3930.mp4) · 82,9 s. A luta contra Sakura da Guerra ocorreu com outras tarefas de validação em andamento. Entre 35,434 e 70,692 s, as 33 amostras variaram de 7,70 a 60,58 FPS, mediana 41,33. A mediana geral foi 36,29 FPS. Os dados desta execução ficam em patch-take no ZIP.
- [Pacote completo em instalação limpa](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Clone3930.mp4) · 79,3 s. O treino mostra a seleção, a luta de Naruto Kid contra Sakura da Guerra, o Rasengan, os clones e a lista de golpes. Sem compilação ou testes de combate concorrentes, entre 34,199 e 67,118 s, as 32 amostras variaram de 14,72 a 60,42 FPS, mediana 53,39. A mediana geral foi 52,86 FPS. A diferença de carga e de entradas impede atribuir essa diferença ao tipo de pacote.

## Limites para comparar com o PC

🟡 A varredura geral percorreu 786 rotas e 97.168 quadros dos 134 lutadores. Houve 541 contatos à distância de 240 unidades. As outras 245 rotas exigem medições em outras distâncias e posições antes de concluir se há falha. As cinco referências de ajudantes apontadas em excluded.tsv continuam sem um caminho de ataque confirmado.

❌ Não houve teste em PS3 físico com DualShock 3 nem reprodução sincronizada do executável de PC nesta revisão. A igualdade quadro a quadro, o suporte a todos os scripts externos e os 60 FPS constantes não estão demonstrados. As gravações ilustram a execução. Os ensaios de comandos foram realizados por simulação e os números de cobertura se referem às sequências testadas.

[Código-fonte, bancos e resultados de teste](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.30.zip) · [Somas de verificação](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/SHA256SUMS)
