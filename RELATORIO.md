# Mugen Battle Clímax 0.29 | Demonstração para PS3

[Vídeo com áudio e FPS](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-29/Combate.mp4) · [Pacote e arquivos de desenvolvimento](https://github.com/hunter007891-cpu/Naruto-mugen/tree/entrega-combate-29)

## Demonstração

O vídeo registra uma execução do EBOOT instalado a partir do PKG no RPCS3. No modo Espectador, a CPU controla Naruto Kid e Sasuke Kid. O roteiro envia comandos de menu e pausa. Não envia golpes durante o combate.

| Tempo aproximado | O que conferir |
|---|---|
| 0–17 s | Inicialização e abertura |
| 17–30 s | Espectador, nível 8, personagens e mapa |
| 30–36 s | Carregamento e entradas |
| 36–57 s | Luta, colisões, movimentos e contador de golpes |
| 58–62 s | Continuar e Sair |
| 63–75 s | Retomada do combate |
| 75–78 s | Saída e retorno ao menu |

O vídeo não mostra uma partida completa até a vitória. A captura é H.264 1280 × 720 a 30 quadros/s com áudio AAC. As legendas usam amostras do título da janela do RPCS3 0.0.44-20769 em OpenGL. Os intervalos de 36 a 57 s e 63 a 75 s somaram 33 leituras com média de 59,81 FPS, mínimo de 55,89 e máximo de 60,59. A medição exclui a inicialização, o carregamento e a pausa. Não mede o PS3 físico.

## Compilação e instalação

Foi reutilizado o ambiente com PSL1GHT, compilador PPU, zlib, stb_image, stb_vorbis, Python, Pillow, NumPy, FFmpeg, Xvfb, PulseAudio e RPCS3. A base gráfica de menus e cenários vem da 0.28. Os bancos de movimento, arte de combate, eventos, clipes, efeitos e projéteis foram reconvertidos. O build usou bash ps3/build.sh --reuse com esses recursos atualizados. O pacote contém PARAM.SFO, ICON0.PNG e USRDIR. O ID é NMBC00029. O campo de versão do instalador PSL1GHT permanece 01.00.

O instalador registrou aviso de diferença de 55.067 bytes. check_install.py confirmou que esse valor corresponde a metadados e alinhamento. O resultado foi de 966 arquivos idênticos, com 100.474.629 bytes de conteúdo. O log startup.txt confirmou execução em 1280 × 720. O ZIP Fonte inclui os logs de testes, teclas e amostras de FPS. Os recursos convertidos estão no segundo ZIP. SHA256SUMS permite verificar os downloads.

## Fidelidade e cobertura

✔️ Foram retiradas as continuações universais, a aproximação forçada para conectar combos, bônus de dano direto e sequências manuais de clones e gancho. Uma alternativa de ChangeState precisa atender ao subconjunto de condições reconhecidas. Os destinos de acerto e de defesa são independentes. Os originais permaneceram intactos.

✔️ A reconversão comparou os registros de movimento e animação dos 134 lutadores byte a byte. Os 36 elementos vazios do manifesto têm grupo negativo nos AIR. O teste aceita apenas os vazios registrados e confere transparência. A contagem não exclui outros problemas de renderização.

✔️ Testes no computador cobriram 10.440 amostras de câmera em 29 arenas, 1.155 registros de golpes, 3.466 pares de limites espelhados e 3.125.952 comparações de poses. Os bancos contêm 3.435 clipes não vazios, 59 projéteis e 207 efeitos temporizados para 84 personagens. A simulação de contatos não substitui a validação visual de cada luta.

🟡 Em 117 das 134 pastas, o conversor identificou ao menos uma transição de contato. Nas outras 17, não conseguiu confirmar ligações compatíveis. A tabela de 1.272 destinos conta acerto e defesa separadamente. Não equivale a 1.272 combos. Apenas o confronto gravado foi demonstrado nesta instalação.

🟡 O motor ainda escolhe parte dos golpes e comandos por regras do port. Tem limite de 13 registros de ataques por lutador. A interpretação de variáveis, IA, helpers, transformações, vozes, efeitos, especiais e condições temporais é parcial. A retirada de sequências manuais pode deixar ataques indisponíveis. Os mapas usam panoramas e amostras de luminosidade. A preparação de pastas extras ocorre no computador. O desempenho e a memória no Super Slim continuam sem medição nesta versão.

O próximo passo é comparar comandos, transições e tempos quadro a quadro com a referência, priorizando os 17 casos sem ligações e os estados dependentes de helpers. Consulte [a revisão](REVISAO-CNS.md) e [a tabela](CONTATOS.md).
