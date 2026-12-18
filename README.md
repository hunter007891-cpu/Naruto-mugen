# Mugen Battle Clímax | PS3 0.32

[Baixar o PKG](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-32/BattleClimax-0.32.pkg) · [Assistir ao vídeo com FPS](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-32/Combate.mp4) · [Relatório](RELATORIO.md)

![Página 2 com Iwabe e Konohamaru](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-32/Pagina2.png)

## Usar a seleção

Esta é uma versão de teste. A interpretação dos personagens é parcial. Confira [o que foi validado](RELATORIO.md) antes de instalar.

Instale o PKG em um PS3 compatível com homebrew ou no RPCS3. A instalação NMBC00032 mantém a anterior. Na tela de seleção, use **R1** para ir à página 2 e **L1** para voltar. Com o controle padrão, X confirma e Círculo desfaz. Cada lado escolhe sua página. A indicação na parte inferior mostra jogador, página, posição e nome.

A página 1 mantém os 134 lutadores. Na página 2, Iwabe é o nº 135. Pressione direita para Konohamaru, nº 136. Ambos já estão no PKG. A casa de sorteio continua no canto inferior direito. A terceira página aparece quando o total chega a 269.

## Adicionar um lote

1. Extraia [Fonte](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-32/Fonte-0.32.zip) e [Recursos](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-32/Recursos-0.32.zip) juntos no computador. Use Python 3.11, Pillow e NumPy.
2. Coloque cada pasta em `extras/chars/Nome/Nome.def` com seus arquivos. Inclua `extras/data/common1.cns` e `extras/data/common.snd` se o projeto os utilizar. Preserve os arquivos especiais citados no DEF, inclusive .reb1.
3. Execute `python3 -B ps3/mods.py extras release/USRDIR --chars-only`. Um único comando aceita 27 pastas ou outros tamanhos de lote. Verifique as mensagens de falha.
4. Com o jogo fechado, mescle as pastas convertidas de `release/USRDIR/mods/chars/` com `/dev_hdd0/game/NMBC00032/USRDIR/mods/chars/`. Preserve os diretórios existentes. Reinicie o jogo. Não é necessário editar TXT ou gerar outro PKG.

A ordem dos extras segue as chaves das pastas e pode mudar após novos lotes. O console ainda precisa dos recursos preparados no computador. Veja [a arquitetura](ARQUITETURA.md) e [as instruções de compilação](https://github.com/hunter007891-cpu/Naruto-mugen/blob/revisao-cns/ps3/README.md).

## Mapas

Para converter também mapas extras em `extras/stages`, retire `--chars-only` do comando e mescle a pasta `mods/stages` gerada. O menu aceita 48 mapas ao todo. A versão 0.32 separa 26 camadas de primeiro plano em 10 dos mapas de fábrica.

[Comandos](GOLPES.md) · [Transições por personagem](CONTATOS.md) · [Combos testados](COMBOS.md) · [Variantes](VARIANTES.md) · [Arquitetura e testes](ARQUITETURA.md)
