# Mugen Battle Clímax | Atualização 0.39.15 para PS3 HEN

**[Baixar o patch](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.15.pkg)** · [Código e registros](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.15.zip) · [Alterações do motor](https://github.com/hunter007891-cpu/Naruto-mugen/commit/49ac0a8)

## Instalação pelo XMB

Com NMBC00039 em **01.13 ou 01.14**, feche o jogo, ative o HEN, instale o PKG pelo Package Manager e confira **01.15**. O patch depende dos bancos já instalados. A sequência para versões antigas está no README. Não é necessário abrir o multiMAN.

O PKG contém PARAM.SFO, ICON0.PNG e USRDIR/EBOOT.BIN. O tamanho é 477.456 bytes. O SHA-256 é `b42235cc36dd2ffd8241e155d76f441e769a5bbb34c54bb83ea734af3cb79437`.

## Carregamento e diagnóstico

✔️ A espera fixa da tela de confronto passou a intercalar as leituras de câmera, P1, P2, imagem do mapa e início da partida. Cada fase fica visível antes da leitura. A tela mostra os IDs sorteados, o mapa e a tecla de voltar do primeiro controle. Círculo é o padrão. Se o leitor detectar uma falha, a seleção mostra o recurso afetado e permite nova escolha. O arquivo de diagnóstico fica disponível para testes automáticos.

✔️ Teste com SFF incompleto. Cancelei uma carga pelo controle e tentei o mapa 31 com a imagem truncada de propósito. A seleção informou a falha e manteve Naruto Kid e Sasuke Kid. Troquei para ZoneOfTheFirstOrb e a luta começou. A pasta inválida ficou fora do pacote. [Ver o teste a partir do menu](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Carga3915.mp4). O cancelamento ocorre perto de 19 s, o erro em 25 s e a nova carga em 31 s.

✔️ O leitor de vozes consultou 5.226 referências em 134 perfis. Fez 1.166 leituras de amostras, reutilizou 2.364 repetições e ignorou 1.696 entradas vazias. O teste comparou todas as amostras não vazias com a leitura direta do mesmo arquivo. Nenhum banco foi substituído. O BSS do executável ocupa 157.942.208 bytes, 64 bytes a mais que na 01.14. Isso não inclui heap, pilha e memória RSX.

## Comparação com os arquivos do PC

- ✔️ pc_inputs.py seguiu a referência CMD em cada DEF dos 134 perfis da base. Foram extraídas 804 sequências direcionais de seis tipos e 134 janelas de toque duplo para a frente. O arquivo commands.tsv registra cada padrão e o tempo. Os dados se agrupam em cinco perfis de entrada. O jogo usa a área reservada aos comandos de cada ator. Personagens importados continuam usando os seus próprios CMD.
- ✔️ Os especiais com diagonal exigem a passagem pela diagonal. O comando de soltura simples e o que aceita diagonais são diferenciados. No Naruto Kid, ~D,DF,F,a tem 15 quadros. No Orochimaru da Guerra, D,F,a tem 25. A lista de golpes mostra a sequência e o tempo para as técnicas mapeadas. Os atalhos adicionais do port continuam separados.
- ✔️ Foram verificadas 1.608 entradas nos dois sentidos, incluindo os limites de tempo, a exigência de soltar ou manter o botão e a rejeição de diagonais ausentes. São verificações do leitor, não 1.608 técnicas diferentes.
- ✔️ O teste dos bancos selecionou 762 rotas por comando e verificou energia, estado de destino, término e 92.587 registros de quadros. Houve 523 contatos com o alvo de teste a uma distância fixa de 240 unidades. Uma técnica sem contato nessa distância precisa de avaliação nas condições próprias. As quatro variantes de clones dos perfis 0, 2, 5 e 9 foram verificadas nos dois sentidos com clones ativos e gasto de 500.
- ✔️ A auditoria encontrou 1.223 regras de cancelamento em 113 perfis. O teste do Naruto Kid, estado 200 para 1000, cobriu contato, defesa, erro, energia e reinício nos dois sentidos. As 6.432 simulações de invocações deram o mesmo resultado da 01.14. Também passaram 25 testes Python, 131.072 sorteios de índices, 48 comparações de desenho, validação de identidade e 29 panoramas da base.

## Execução do pacote

Compilação PSL1GHT sem avisos no registro build.log. A instalação foi exercitada sobre o perfil do RPCS3 que tinha a 01.14. Após ajustar o painel visual reinstalei a 01.15. O instalador headless do RPCS3 confirmou sucesso e abortou ao encerrar com código 134. A verificação das quatro entradas encontrou os dois arquivos de interface idênticos e EBOOT.BIN idêntico com 16 bytes de alinhamento. Os 194 bytes do aviso de instalação correspondem a metadados e alinhamento. Os vídeos vieram do EBOOT instalado após essa conferência.

RPCS3 0.0.44-20769, firmware 4.93, OpenGL por software llvmpipe, 1280×720. Capturas H.264 a 30 quadros/s, com áudio AAC. Os FPS sobrepostos vêm da janela do emulador. A medição considera o intervalo entre a primeira caminhada programada e a pausa. Os arquivos steps, amostras e fps no ZIP permitem conferir os tempos.

| Vídeo do pacote final | Trecho | Amostras | Média | Mínimo |
|---|---|---:|---:|---:|
| [Cancelamento, mapa incompleto e troca para ZoneOfTheFirstOrb](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Carga3915.mp4) | 41,15 a 55,03 s | 14 | 60,07 FPS | 59,15 FPS |
| [Random com Naruto Kid e Naruto em Bridge Samurai - Upper](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Random3915.mp4) | 37,15 a 53,82 s | 16 | 58,35 FPS | 51,93 FPS |

O segundo vídeo tem P1 0, P2 2 e mapa 10. Antes do ajuste de tamanho do painel, um sorteio adicional carregou Zabuza e Matatabi em Oro. As medições são amostras curtas do emulador, sujeitas a pequenas oscilações em torno de 60. Não medem o desempenho do Super Slim.

## Limites e reprodução

- 🟡 O carregamento continua síncrono dentro de cada etapa. O controle responde entre as leituras. Se o HDD deixar de responder no meio de uma chamada, o jogo pode ficar parado na última tela. Não houve confirmação da causa do congelamento no Super Slim nem teste físico desta atualização.
- 🟡 As 804 entradas não representam 804 especiais exclusivos. A alteração corrige a leitura dos comandos e o tempo de toque duplo para a frente. Não adiciona estados ao banco nem confirma a fidelidade de cada golpe. Os testes de 12 formas, 51 elementos de colisão e 139 registros de impacto têm alcance limitado. Continuam sem cobertura completa a IA, transformações, helpers e sequências cinematográficas.
- ❌ A auditoria da 01.13 ainda registra 310 candidatas sem confirmação entre 1.076 nos perfis principais. Não houve comparação completa quadro a quadro com o executável de PC.

O arquivo alterados3915.txt lista a diferença desde 9080733. Consulte ps3/README.md para compilação, requisitos, regeneração da tabela a partir do PC e roteiros de teste. O ZIP traz a árvore integrada para PSL1GHT, licenças, comandos, tabelas de referência e registros. A pasta de cenário truncado e o material de captura intermediário não fazem parte da distribuição.
