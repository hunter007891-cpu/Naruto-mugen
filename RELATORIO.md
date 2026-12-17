# PS3 0.31 | Seleção e páginas

[PKG, vídeo, imagens e código](https://github.com/hunter007891-cpu/Naruto-mugen/tree/entrega-combate-31) · [Instalação e controles](README.md)

## ✔️ Pacote publicado

A primeira página mantém os 134 personagens da 0.30. O conversor percorreu a árvore original e encontrou duas pastas adicionais fora da escalação. Iwabe e Konohamaru ocupam a segunda página. A entrada Konohamaru é independente de Konohamaru Sensei da primeira página. O pacote tem 136 lutadores e 29 mapas. Não foram incluídas duplicatas de teste.

O catálogo verifica o cabeçalho e a versão do movimento antes de aceitar uma pasta. Os retratos pequenos são lidos ao mudar de página. O cursor pula casas vazias e o sorteio continua acessível. Ao desfazer uma escolha, a seleção recupera a página e o cursor daquele jogador. Os números 135 e 136 correspondem à instalação limpa. A ordenação dos extras pode mudar com novos lotes.

O ID NMBC00031 permite instalar ao lado da 0.30. O projeto reutilizou PSL1GHT, toolchain PPU, zlib, stb_image, stb_vorbis, Python, Pillow e NumPy. O conversor reconstruiu os dois extras a partir dos DEF, AIR, SFF, CNS, CMD e SND disponíveis. Os recursos da primeira página vieram da 0.30. O pacote inclui PARAM.SFO, ICON0.PNG e USRDIR. O RPCS3 registrou instalação bem-sucedida. A verificação confirmou 992 arquivos idênticos e conferiu separadamente a assinatura e o tamanho do EBOOT. Os 57.906 bytes do aviso do instalador correspondem a metadados e alinhamento.

## ✔️ Evidências

- Combate.mp4 mostra a execução do PKG instalado, sem lotes de teste. A partir de 24 s, P1 alterna entre as páginas. Aos 32 s, P2 seleciona Konohamaru. Seguem carregamento, luta no modo Espectador, pausa e saída ao menu. A CPU controla os dois lutadores.
- A gravação com Xvfb, PulseAudio e FFmpeg tem 78 segundos, H.264 a 1280 × 720 e 30 quadros/s com som AAC. No RPCS3 0.0.44-20769 com OpenGL, 25 amostras entre 44 e 60 s e entre 66 e 75 s deram média de 59,86 FPS, mínima de 58,60 e máxima de 60,32. A medição exclui carregamento e pausa.
- No teste separado, o importador processou 27 pastas da base. Uma delas exigia add004basic.reb1 e o common1.cns compartilhado, recuperados do arquivo original. O importador agora procura esse arquivo comum em data/ quando falta a cópia local.
- Para testar o limite no RPCS3, foram adicionadas temporariamente essas 27 pastas e 106 cópias de teste aos 136 instalados. LoteTeste.png mostra a página 2 cheia. Pagina3Teste.png mostra a entrada 269 na terceira página. LutaTeste.png registra o combate contra um personagem da primeira página. A instalação foi restaurada e comparada com a pasta mods do pacote.
- Os testes nativos verificaram os limites de página, confirmação de ambos os lados, retorno à escolha anterior, lote de 27, terceira página e teto de mapas. A suíte da base conferiu 10.440 amostras de câmera, 1.155 posições de ataque e 3.466 pares de limites espelhados. Os registros estão em testes.txt no ZIP de fontes.

## 🟡 Limitações

O PS3 lê as pastas convertidas ao iniciar. Ainda não lê arquivos MUGEN brutos. A validação inicial não garante que todos os recursos de uma pasta estejam completos. A interpretação de scripts, helpers, formas e efeitos continua parcial. Os extras não usam todos os efeitos globais de impacto da base. As tabelas de golpes da 0.30 cobrem apenas os 134 iniciais. Esta revisão não adiciona golpes. Falta validar no Super Slim físico e testar lotes inéditos de terceiros.
