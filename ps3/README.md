# Battle Climax 0.9 para PS3

Protótipo de combate 1 contra 1. Cada download é um arquivo único.

- [Baixar PKG](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-09/BattleClimax-0.9.pkg)
- [Baixar vídeo do RPCS3 com FPS](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-09/Combate.mp4)
- [Ver as 29 arenas testadas no RPCS3 na versão 0.7](https://github.com/hunter007891-cpu/Naruto-mugen/tree/entrega-combate-07/maps07)
- [Baixar fontes e recursos convertidos](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-09/Fonte-0.9.zip)
- [Relatório técnico](../RELATORIO.md)
- [Controles e compilação](README.md)

No RPCS3, instale o PKG e execute Battle Climax - Combate 0.9 em 720p. Em Versus, confirme os dois personagens, confirme a arena para iniciar a luta diretamente. Com um controle, a CPU assume o segundo lado. X ataca, Quadrado aplica o golpe forte, Círculo defende e Cima pula. Start pausa e Select volta ao menu.

O jogo ainda usa regras próprias de combate. A compatibilidade com MUGEN é parcial. Não houve teste em console físico.

## Navegação

| DualShock 3 | Teclado padrão do RPCS3 | Função inicial |
|---|---|---|
| Direcional ou analógico esquerdo | Setas ou WASD | Navegar, alterar valores |
| X | X | Confirmar |
| Círculo | C | Voltar ou pedir saída |
| Quadrado | Z | Sortear modo, personagem ou arena |
| Triângulo | V | Ajuda |
| L1 e R1 | Q e E | Anterior e próximo, tamanho da equipe |
| L2 e R2 | R e T | Saltar três modos, cinco linhas ou arenas, saltar dez ajustes |
| Start | Enter | Confirmar ou sair do remapeamento |
| Select | Espaço | Abrir Opções no início, sair do teste ou voltar da luta ao início |
| L3 e R3 | Conforme perfil | Alternar som e animações |

As legendas originais dentro das imagens podem mencionar botões de PC. A ajuda mostra o mapeamento atual. Nas telas de mapeamento use cima e baixo para escolher a ação, esquerda e direita para trocar atribuições, Start para voltar. As atribuições de X, Quadrado e Círculo também afetam a luta.

## Modos

| Modo | Percurso |
|---|---|
| Arcade | Jogador escolhe, CPU e cenário sorteados |
| Versus | Dois personagens e arena |
| Team Arcade | Define as duas formações, escolhe o primeiro time, sorteia o adversário |
| Team Versus | Define e escolhe ambos os times e a arena |
| Team Co-op | Dois aliados escolhidos em sequência contra a CPU |
| Survival | Escolha das formações e adversário sorteado |
| Survival Co-op | Dois aliados contra a CPU no perfil de sobrevivência |
| Training | Escolha entre parado, guarda, CPU ou controle 2, seguida da dupla e arena |
| Watch | Nível da CPU, dupla e arena para espectador |
| Options | Ajustes, mapeamento, teste, restauração, leitura e gravação |
| Exit | Confirmação de saída |

Em formação, cima e baixo alternam a equipe. Esquerda e direita escolhem individual, simultâneo ou revezamento. L1/R1 selecionam 2 a 4 integrantes para os grupos. A escolha dos personagens é sequencial. Com dois controles ativos, o segundo assume o adversário no Versus e Team Versus ou o segundo aliado no cooperativo. Com um controle, ele faz todas as escolhas. A luta usa um membro por lado, com substituição após derrota. Ainda faltam progressão, simultâneo e cooperação real. Os dois perfis cooperativos compartilham a seleção.

## Configuração

Em Opções, selecione Salvar para persistir em /dev_hdd0/game/NMBC00009/USRDIR/menu.cfg. O início lê esse arquivo automaticamente. Carregar descarta as edições em memória. Restaurar padrões altera somente a sessão até salvar. Vida, dificuldade, tempo e velocidade afetam a luta. Vida 1 vs 2 e derrota ao perder aliado continuam pendentes. Volumes, repetição, analógico, mapeamentos e animações afetam a interface. O seletor de arena oferece 29 referências disponíveis do arquivo original. A arena ausente foi omitida.

## Compilação

No Debian 13 x86-64, use o diretório /workspace/Naruto-mugen. São necessários GCC, zlib1g-dev, Make, Git, FFmpeg, Python 3.11+, Pillow, NumPy e fonte DejaVu Sans Mono Bold. Execute na raiz da cópia de trabalho.

    bash tools/setup.sh
    bash ps3/check.sh
    bash ps3/build.sh

A conversão usa o RAR original /workspace/scratch/game.bin, identificado por evidencias/inventario.json. No ZIP de fontes com os recursos prontos, é possível substituir a última etapa por:

    mkdir -p /workspace/scratch/v9
    cp -r release /workspace/scratch/v9/
    bash ps3/build.sh --reuse

O resultado fica em /workspace/scratch/v9/v9.gnpdrm.pkg. Para gerar apenas os binários sem PKG, use ELF_ONLY=1. Para testes de desenvolvimento use v9/build/v9.elf, processado pelo PSL1GHT, com os recursos instalados no diretório NMBC00009/USRDIR.

O script parte do Makefile de padtest e de rsxutil do exemplo graphics/cairo do PSL1GHT. A cópia de rsxutil.c remove o include não utilizado do Cairo. As fontes de apoio, licenças do SDK, GPLv3 e aviso da fonte de texto estão na pasta upstream do ZIP. Os direitos dos recursos originais permanecem com seus titulares.

## Captura no ambiente virtual

Após instalar o PKG e dispensar a tela inicial do RPCS3, execute em terminais separados:

    bash tools/pulse.sh
    PULSE_SERVER=unix:/workspace/scratch/pa/socket bash tools/virtual.sh --no-gui /workspace/scratch/.config/rpcs3/dev_hdd0/game/NMBC00009/USRDIR/EBOOT.BIN

Com o controle padrão, teclado emulado, perfil de teste e primeiro item ativo, passe a tela Xvfb impressa pelo segundo comando no lugar de :N. O roteiro seleciona Versus com o mapeamento padrão. Use um perfil de teste.

    bash ps3/capture.sh :N
    bash ps3/video.sh

A captura usa a saída isolada Game.monitor do PulseAudio. As amostras de FPS vêm do título da janela, em intervalos de aproximadamente um segundo. A taxa de gravação é separada da taxa de emulação.

## Conferência da versão 0.9

Após a conversão ou cópia dos arquivos do ZIP, execute `python3 ps3/check_assets.py /workspace/scratch/v9/release/USRDIR` com Python 3.12 e Pillow. O teste confere os limites de câmera e as imagens dos 29 mapas, os 125 pares de retratos, o tamanho dos clipes e os parâmetros de abertura de Madara vs 5 Kage.

A conversão completa deve partir do RAR. A opção --reuse consome os dados já convertidos. Não execute visuals.py duas vezes sobre as mesmas faixas, pois a entrada esperada é PCM de 16 bits e a saída usa G.711 µ-law.
