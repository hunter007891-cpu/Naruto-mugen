# PS3 • 0.39.9 • Importação do RAR e recuos

[Comparação no RPCS3](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Comparacao399.mp4) · [Partida completa](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Obito399.mp4) · [Tabela por personagem](https://github.com/hunter007891-cpu/Naruto-mugen/blob/entrega-combate-39/compare399.tsv) · [Fonte e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.9.zip)

## O que mudou em jogo

Na gravação comparativa, **0.39.8 à esquerda e 0.39.9 à direita**, a pasta original G6_Obito foi selecionada na página 2, posição 137, contra Sasuke Kid no treino. Aos 2,34 segundos dá para ver o recuo com o efeito giratório de Kamui na nova versão. Aos 13,56 segundos o Katon Bakufu Ranbu registra cinco acertos. Na tomada antiga os dois comandos não produziram esses resultados. A mudança do efeito de recuo não habilita o super Kamui do estado 3000.

- [Imagem do recuo](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Recuo399.png)
- [Imagem do Katon](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Katon399.png)
- [Seleção de Obito](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Selecao399.png)

O arquivo do MediaFire 5psxrhosy3iz5ks tem 3.741.186.952 bytes. A API informou o SHA-256 c3a96105857516abb3436f18d24ae2c4f15e8a63d92842034d14bfbf4110dd17. Recalculei o hash do RAR local e conferi a igualdade. O teste de integridade do RAR passou. O inventário de 2.617 entradas conferiu com evidencias/inventario.json. Reextraí e comparei 1.463 arquivos de chars, incluindo 226 ACT. O arquivo de origem é idêntico ao da versão anterior.

A extração antiga para gerar os bancos omitia os ACT e o common1.cns compartilhado. Quando a pasta completa aparecia no console, o índice não batia e o jogo usava o leitor direto, com suporte menor a comandos. Agora o índice incorpora essas dependências e o motor reutiliza o banco existente do lutador se o conjunto conferir. Não houve troca dos bancos de ataques da base. Para quem só joga na primeira página, a diferença principal são os 15 recuos adicionais.

## Testes reproduzíveis

| Verificação no computador com os recursos do port | 0.39.8 | 0.39.9 |
|---|---:|---:|
| Pastas originais com correspondência exata no índice | 10/134 | 134/134 |
| Perfis com recuo reconhecido | 91 | 106 |
| Ensaios de recuo em duas direções, no chão e no ar | 364 | 424 |

Os 364 registros comparáveis foram preservados. Os 60 novos ensaios cobrem naruto_1_cola, Naruto Nanadaime, Sasuke The Last, Minato, Raikage Ay, Obito Zetsu, Masked Man, Tobi War, Obito, Obito Rikudou, Shisui, Kaguya, Chocho, Ashura e Indra. O teste verifica a distância nos dois lados, o início da movimentação, efeitos, evento de áudio quando presente, a janela de 10 contra 11 ticks e a interrupção por dano. Há 35 perfis com áudio de recuo extraído. O compilador inclui os dois eventos quando o script dispara duas cópias idênticas do mesmo som.

Em cópia de teste, alterar apenas 1.act invalidou o perfil de naruto_1_cola. As seis trocas intencionais de bancos foram recusadas. As tabelas de 8.844 sequências de comandos e 1.608 entradas de projéteis permaneceram idênticas às anteriores. Consulte compare399.tsv, cache398.tsv, cache399.tsv, retreat399.tsv, back399.tsv, unit399.log e verified399.log no ZIP. A tabela usa índices internos de 0 a 133. O valor -1 em cache398.tsv indica que o leitor não reutilizou o perfil.

## Instalação no PS3 HEN

**Este é um patch incremental para NMBC00039 com 0.39.8 instalada.** Feche o jogo e guarde suas personalizações. Ative o HEN e use o Package Manager. Se o XMB já mostra 01.08, instale apenas o terceiro arquivo.

1. [Base 0.39](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.pkg)
2. [Atualização cumulativa 0.39.8](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.8.pkg)
3. [Atualização incremental 0.39.9](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.9.pkg)

Confirme 01.09 no XMB. O novo PKG tem 5.880.384 bytes e SHA-256 8a2505393fd898e8cc8f9ead2afeb4991b2ebda0501bb3079f6ca00aadd841b0. Inclui ICON0.PNG, PARAM.SFO, USRDIR/EBOOT.BIN, USRDIR/profiles.bin, USRDIR/retreat.bin e USRDIR/pc399/common1.cns. Não inclui uma segunda cópia do elenco nem substitui chars/ ou data/common1.cns.

## Validação e limites

O PSL1GHT gerou ELF, SELF e PKG sem erros nem avisos de compilador no registro rebuild399.log. A BSS do ELF passou de 165.069.440 para 165.087.168 bytes. Não medi o pico de RAM e VRAM no PS3. O RPCS3 0.0.44-20769, firmware 4.93, confirmou a instalação da 01.09 sobre 01.08. O instalador sem interface abortou com código 134 no encerramento. A conta dos 442 bytes apontados no aviso confere com metadados e alinhamento. A conferência encontrou cinco arquivos idênticos por hash, EBOOT com formato e tamanho válidos e dois diretórios. A gravação foi feita executando o EBOOT instalado.

Usei perfis separados para a comparação. O controle de referência usou o EBOOT de empacotamento da 0.39.8 com seus bancos anteriores. Os registros app399.log identificam 01.08 e 01.09. Os 35 passos de entrada coincidiram em ordem. A comparação alinha a primeira caminhada e usa áudio da 0.39.9. As tomadas têm pequenas diferenças de tempo e FPS, portanto não validam igualdade por quadro. A gravação completa tem 1280×720, vídeo a 30 FPS e áudio AAC. Entre 30 e 52 segundos, 21 amostras do título da janela registraram média de 50,03 FPS, mínimo de 35,18 e máximo de 60,34. O controle foi emulado por teclado. Não testei este patch em PS3 físico.

Restam 28 perfis sem recuo validado. O arquivo retreat399.tsv indica os motivos, incluindo estados condicionais, controladores não suportados e sprites ausentes como 15006,1 nos dois Itachi e em Konan. A seleção tem algumas células extras sem miniatura visível. O Obito ainda alterna aparência durante o idle. Não confirmei a fidelidade visual dessa alternância ao PC. A leitura do ACT para identificar o conteúdo não restaura automaticamente as paletas de todos os sprites pré-processados. Continuam os 391 candidatos a estados e variantes não resolvidos da 0.39.8. Não há certificação de 60 FPS, compatibilidade universal ou paridade integral com o PC.

[Relatório anterior](https://github.com/hunter007891-cpu/Naruto-mugen/blob/entrega-combate-39/RELATORIO398.md) · [Instruções do PSL1GHT](https://github.com/hunter007891-cpu/Naruto-mugen/blob/revisao-cns/ps3/README.md)

## Arquivos alterados desde fe6ff5f

```text
ARQUITETURA.md
README.md
RELATORIO.md
ps3/README.md
ps3/UniversalCharLoader.h
ps3/bank_ids.h
ps3/bank_ids.py
ps3/build.sh
ps3/capture.sh
ps3/check_comparison.py
ps3/check_patch.sh
ps3/check_sources.sh
ps3/compare_video.sh
ps3/fight.c
ps3/fight.h
ps3/patch.sh
ps3/retreat.h
ps3/retreat.py
ps3/roster_index.py
ps3/sound.c
ps3/stance.h
ps3/test_retreat.c
ps3/test_sources.c
ps3/video.sh
ps3/view.c
```
