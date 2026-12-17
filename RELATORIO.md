# Mugen Battle Clímax 0.30 | PS3

[Gravação no RPCS3](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-30/Combate.mp4) · [Instalador e arquivos](https://github.com/hunter007891-cpu/Naruto-mugen/tree/entrega-combate-30)

## Compatibilidade

A revisão partiu dos 17 lutadores sem transição de contato na versão 0.29. O conversor agora reconhece alternativas entre comandos a, b e c, inclusive com parênteses, e valores mínimos de Time. O motor verifica o tempo do estado antes de aceitar a entrada, separando acerto de defesa. Os dois tempos ocupam os bytes superiores do registro existente. Essa alteração não aumenta o espaço por lutador. O novo formato rejeita o cache antigo. Reconverta também as pastas extras.

| Lutador | Condição verificada no motor com dados convertidos |
|---|---|
| Kankuro | 600 → 610 com a, b ou c após contato, inclusive na defesa |
| Orochimaru da Guerra | 200 → 201 com a após acerto. Defesa não autoriza a troca |
| Madara Rikudou | 210 → 211 com a. Recusa no tempo 20 e aceita no 21 |
| Konohamaru Sensei | 200 → 201 com a. Recusa no tempo 6 e aceita no 7 |

No CMD de Orochimaru há atribuições de Var(59) controladas por AILevel. O conversor reconhece esse padrão para o ramo humano. Ainda não executa variáveis gerais ou a IA MUGEN. As provas acima consultam diretamente o destino no código C. Elas não demonstram que cada golpe acertou no vídeo.

A [tabela completa](CONTATOS.md) registra 2.256 destinos distribuídos entre 121 dos 134 lutadores. Cada botão e resultado conta separadamente. Há 16 personagens com pelo menos uma condição de tempo compilada. Permanecem 13 sem ligações confirmadas. Os comandos de Momoshiki dependem de variáveis e estados adicionais. Nos 12 gigantes, a análise não encontrou continuações por comando nos estados de ataque convertidos. Não foram criadas ligações para preencher essas lacunas.

## Conversão e testes

A compilação com PSL1GHT reutilizou a toolchain PPU, zlib, stb_image, stb_vorbis, Python, Pillow e NumPy. Foram reconvertidos os movimentos e imagens de combate dos 134 lutadores e da forma adicional do Tobi. A comparação dos registros com a 0.29 confirmou que só mudaram a versão do formato e os campos de ligação. Sons, mapas, apresentação e efeitos foram reaproveitados. A reconversão independente dos 134 confirmou os dados e os 36 quadros vazios do manifesto AIR.

Os testes nativos verificaram 3.125.952 comparações de poses, 3.466 pares de limites espelhados em 1.155 posições de ataque e 10.440 amostras de câmera em 29 arenas. O arquivo Fonte inclui os registros testes.txt e mixed30.txt, o código e instruções em ps3/README.md. Extraia Recursos junto com Fonte para recompilar com --reuse.

O PKG contém PARAM.SFO, ICON0.PNG e USRDIR. O RPCS3 instalou NMBC00030 separadamente da versão anterior. A versão interna do instalador PSL1GHT aparece como 01.00. O aviso de diferença de 55.067 bytes corresponde a metadados e alinhamento. check_install.py comparou os 966 arquivos instalados e confirmou 100.474.629 bytes idênticos.

## Limitações

Ainda faltam expressões e variáveis gerais, comandos completos, helpers, transformações, sincronização individual de vozes e efeitos, paralaxe e leitura direta de pastas brutas no PS3. O motor guarda um destino por botão e resultado, com limite de tempo mínimo de 127 ciclos e até 13 registros de ataque por lutador. Não foram validados todos os confrontos no emulador nem o desempenho no PS3 físico.

## Demonstração

O vídeo registra a execução do EBOOT instalado pelo PKG no RPCS3 0.0.44-20769 com OpenGL. A seleção de Konohamaru Sensei e Orochimaru da Guerra no modo Espectador é seguida de carregamento, luta na Training Field, pausa, retomada e saída ao menu. A CPU controla os dois personagens. A gravação termina antes do resultado final.

A captura com FFmpeg, Xvfb e PulseAudio tem 75,2 segundos em H.264, 1280 × 720 a 30 quadros/s com som AAC. As legendas registram amostras da janela do emulador. Entre 40 e 56 s e entre 63 e 71 s, as 23 leituras tiveram média de 58,03 FPS, mínima de 49,28 e máxima de 60,36. São trechos de uma luta, com quedas abaixo da meta de 60 FPS. As amostras e teclas estão no ZIP de fontes.
