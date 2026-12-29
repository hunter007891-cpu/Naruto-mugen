# Mugen Battle Clímax para PS3 HEN | 0.39.32

**Escolha um único arquivo** conforme a versão nas informações do jogo no XMB.

| Versão instalada | Download |
|---|---|
| 01.22 a 01.31 completa | [Patch 01.32 · 8,5 MB](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.32.pkg) |
| Versão anterior ou primeira instalação | [Jogo completo 01.32 · 590 MB](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.32.pkg) |

Feche o jogo, ative o HEN e instale pelo Package Manager do XMB. Confira **01.32** e **NMBC00039**. Pode instalar o completo por cima da instalação anterior. Não precisa apagar o jogo, usar multiMAN ou instalar os patches antigos.

## Como testar a 01.32

Comandos no controle padrão com o adversário à direita. Espelhe as direções quando ele passar para a esquerda. Use o Treino para repetir a sequência com chakra infinito. Para medir o custo, desative essa opção.

| Personagem | Especial | Comando | O que observar |
|---|---|---|---|
| Kankuro | Haha | ↓ ↘ → + X | A marionete avança e gira após o contato |
| Chiyo | Haha to Chichi | ↓ ↘ → + X | As duas marionetes partem de posições diferentes e encadeiam ataques |
| Sasori | Katon no Jutsu | ↓ ↙ ← + X | A chama fica à frente do personagem. Teste a média distância |
| Minato KCM | Bijuudama, estado 1800 | ↓ + △ | A kunai precisa acertar para iniciar a sequência |
| Obito Rikudou | Shinra Tensei | ↓ + △ | A esfera precisa acertar antes da segunda parte. Teste de perto e de longe |

Minato KCM e Obito Rikudou precisam de 3.000 de chakra. O início consome 1.000. O jogo desconta os 2.000 restantes na transição por acerto. Para conferir, repita com o oponente segurando ○.

[Gameplay no RPCS3](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Chiyo3932.mp4) · [Relatório](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/RELATORIO3932.md) · [Fonte e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.32.zip) · [SHA-256](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/SHA256SUMS)

## Comparação com a versão 01.31

Os cinco especiais que antes iniciavam sem produzir um acerto agora causaram dano em simulação contra os seis defensores testados. Os comandos da tabela são os do port no controle padrão. A comparação usa os arquivos do PC fornecidos pelo usuário e a versão anterior do port.

### Causas e correções

- **Kankuro e Chiyo.** O banco anterior marcava os disparos com sentido invertido. Agora as marionetes saem para a frente. A posição inicial vem dos deslocamentos de criação da Haha e da Chichi nos arquivos de cada pasta. Cada marionete tem seu próprio relógio de movimento, histórico e pausa. O contato, inclusive com guarda, permite a transição do CNS. O estado 4310 de Kankuro mantém o giro e a saída. Em Chiyo, os dois caminhos de três estados usam o atrito da personagem após o impulso. Sem a desaceleração, a primeira marionete ultrapassava o alvo e não entrava em 4303 contra Madara. O teste final observou 4301 a 4303 e 1961 a 1963.
- **Sasori.** O fogo do ajudante 1150 tinha origem em (0, 0). A posição de BindToRoot no arquivo original é (260, −87). A animação repete a partir do ponto LoopStart. O histórico de dano não reinicia junto com o laço visual.
- **Minato KCM e Obito Rikudou.** O exportador antigo descartou as caixas ofensivas de duas aberturas de dano zero. O banco adicional recupera Clsn1 das ações 1250 e 2625. O motor verifica o contato de 1250 ou 3250, respectivamente, antes de liberar 1801 ou 3201. Em Minato, o ajudante 1811 mede a distância no ciclo 5 e repete a animação nos ciclos 27, 47, 67 e 87. Em Obito, a etapa 3201 mantém a subida sem aplicar gravidade durante o estado de física neutra.

### Ensaios de contato no motor nativo

Foram 3.120 tentativas específicas com entradas simuladas. Cada combinação de técnica e defensor usou 26 distâncias de 40 a 1.040 unidades internas, dos dois lados, com e sem guarda. A tabela mostra tentativas com dano entre as **52 sem guarda** em cada célula. A variação de alcance faz parte da medição. O teste não exige que um golpe alcance todas as distâncias.

| Defensor | Kankuro | Minato KCM | Sasori | Chiyo | Obito Rikudou |
|---|---:|---:|---:|---:|---:|
| Madara | 52 | 52 | 46 | 52 | 22 |
| Sasuke Kid | 52 | 52 | 44 | 52 | 20 |
| Sakura da Guerra | 52 | 52 | 46 | 52 | 26 |
| Jiraiya Sennin | 52 | 52 | 52 | 52 | 30 |
| Zabuza | 52 | 52 | 46 | 52 | 24 |
| Kurama | 52 | 52 | 52 | 52 | 32 |

✔️ Nas 1.248 tentativas de Minato KCM e Obito, houve 466 transições por acerto, 468 contatos com a guarda e 314 tentativas sem contato. Só as 466 transições consumiram os 3.000 pontos de chakra. Nas demais, o gasto ficou em 1.000. Contra Madara parado, a abertura de Obito conectou de 120 a 520 unidades nas distâncias amostradas. Na prova de Minato contra alvo parado, a kunai alcançou todas as distâncias testadas.

## Compilação e instalação

O PSL1GHT gerou os dois PKGs para NMBC00039, versão 01.32. O registro de compilação do jogo não contém avisos. O ELF principal apresenta 862.412 bytes de código, 17.608 de dados e 160.253.504 de BSS. Essa última medida ficou igual à da 01.31 e não mede a RAM total em uso. O novo banco comprimido contact3932.bin ocupa 45.941 bytes. O carregador usa a memória do livro de técnicas já reservado para o lutador selecionado. Os seis bancos cumulativos anteriores foram preservados.

🟡 RPCS3 0.0.44-20769, firmware 4.93. O instalador sem interface informou sucesso para o patch sobre uma instalação completa da 01.31 e para o jogo completo em diretório limpo. Em ambos os casos, o instalador abortou ao encerrar com código 134. Os registros indicaram uma diferença no tamanho dos arquivos somados. O verificador conferiu os dados e contabilizou os metadados e o preenchimento, incluindo 48 bytes de zeros no EBOOT. O executável instalado nas duas modalidades teve o mesmo SHA-256, diferente do da 01.31.

## Cobertura da regressão

✔️ Em 20.436 tentativas com os 134 lutadores contra Madara parado, o total de rotas que causaram dano passou de 717 para 722. As outras 781 rotas deram os mesmos resultados da 01.31 nesse teste. A simulação continuou após o fim do movimento para acompanhar disparos soltos. Em 48 rotas houve ao menos um primeiro acerto tardio.

✔️ Os 3.150 ensaios de resposta identificaram outras 60 rotas com efeito, incluindo 21 contra-ataques, 15 curas, 23 reações sem dano e uma névoa. Em 5.616 tentativas contra o alvo em movimento, agachado ou saltando, mais quatro técnicas acertaram. O conjunto soma 786 rotas com algum efeito observado. A varredura separada com alvo simplificado a 240 unidades contou 547 contatos em 97.214 quadros. A diferença vem das posições, defensores e condições de execução usados em cada teste.

✔️ Os testes de identidade recusaram 15 trocas de dados entre perfis. Os quatro perfis com registro próprio em contact3932.bin rejeitaram todos os 12 casos de arquivo ausente, truncado ou alterado. O teste verificou o retorno do carregador e a limpeza das tabelas. Os arquivos corrompidos só foram usados em uma cópia temporária. A regeneração do banco com os originais de PC produziu os mesmos bytes do arquivo instalado.

✔️ Passaram os testes de entradas, direção, recuperação, combos e formas incluídos no ZIP. A recuperação registrou 1.668 contatos e 762 saídas aéreas. Os 29 panoramas foram conferidos pixel a pixel. No RPCS3, o ELF de diagnóstico da instalação limpa carregou e desenhou a abertura de 68 confrontos em 29 mapas sem falhas. Essa última medição cobre o início da luta.

## Vídeo e desempenho

O vídeo de 76,2 segundos foi gravado a partir do executável instalado pelo patch. Mostra abertura, menu, seleção, carregamento, Chiyo contra Sasuke Kid, pausa, lista de golpes e retorno ao menu. As marionetes entram em ação por volta de 38 segundos. A gravação é H.264 a 1280 × 720 e 30 quadros por segundo, com áudio AAC estéreo e amostras de FPS do emulador. O RPCS3 usou OpenGL em software com llvmpipe. Do primeiro comando de especial à pausa, 25 leituras variaram de 51,49 a 60,83 FPS, com mediana de 59,70 FPS. A gravação não mede o desempenho do console físico.

## Como auditar e interpretar os resultados

O arquivo de fontes inclui COMMIT e alterados3932.txt, os sete bancos cumulativos, o código usado na compilação, instruções em ps3/README.md e as saídas dos testes. Os pares before.tsv e after-range.tsv, response-before.tsv e response.tsv, moving-before.tsv e moving.tsv permitem comparar versões. Os arquivos links.tsv e rivals/ registram as tentativas de contato e defesa. Consulte ranges.log, identity.log, load-test.tsv, measurement.log e os registros de instalação para os resultados detalhados.

🟡 A posição das marionetes ao iniciar o especial usa os deslocamentos originais de criação. O teste não valida o histórico de uma marionete autônoma que já tenha se afastado do dono em outra ação. As caixas, animações e regras adicionais são específicas das pastas compiladas. Ainda há cinco referências de ajudantes de combos sem caminho confirmado em excluded.tsv, independentes dos cinco especiais desta revisão. Observar dano ou uma reação não garante que toda a animação, sequência, voz, efeito visual e janela de cancelamento coincidam com o PC.

❌ Não houve teste desta versão em PS3 físico com DualShock 3 nem comparação sincronizada quadro a quadro com o executável de PC. O ensaio de 786 rotas cobre o banco de comandos direcionais do port. A compatibilidade universal com scripts externos e a fidelidade de todos os golpes do jogo permanecem sem comprovação.
