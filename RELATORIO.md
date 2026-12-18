# Mugen Battle Clímax para PS3 • 0.32

**Versão de teste NMBC00032.** O pacote instala separadamente das versões anteriores. As capturas são do RPCS3. A versão ainda não reproduz todo o motor do PC.

## ✔️ Validação realizada

| Verificação | Resultado |
|---|---|
| Compilação | PSL1GHT, ppu-gcc 13.2.0, make e empacotador do SDK. PKG de 97,96 MiB com PARAM.SFO e ICON0.PNG. |
| Instalação | RPCS3 0.0.44-20769, firmware 4.93, OpenGL. O verificador contou 1.001 entradas, confirmou os hashes de 995 arquivos e validou formato e tamanho do EBOOT. |
| Vídeo | Combate.mp4, H.264 e AAC, 1280×720, 30 quadros/s e 70,43 s. Abertura, menu, seleção, VS, Naruto Kid contra Sasuke Kid em Espectador, pausa e retorno ao menu. |
| Desempenho | Entre 36 e 52 s, 16 leituras do título da janela tiveram média de 58,95 FPS, mínima de 50,04 e máxima de 60,35. Na gravação inteira houve 69 leituras positivas, com mediana de 59,99 e mínima de 15,58 durante a abertura. |
| Seleção | 134 na primeira página. Iwabe e Konohamaru na segunda entraram em combate na neve. O teste nativo com pastas de teste cobriu o 135º, lote de 27, página 3, índice inválido, teto de 48 e descarte do 49º mapa. |
| Cenários | 10.440 amostras de câmera em 29 arenas. O leitor de primeiro plano carregou 26 camadas em 10 arenas. Teste adicional com cópia do Training Field alterada no PC, com nome, velocidade e intensidade de luz modificados. O RPCS3 reconheceu e abriu o mapa 30 após reiniciar. A cópia de teste foi retirada e não integra o PKG. |
| Combate | 1.187 posições de ataque e 3.578 pares de limites espelhados. 3.213.856 comparações estáticas de poses entre 134 × 134. Testes nativos de defesa, pausa, KO, queda, empate por tempo e Double KO. |
| Recursos | 3.530 clipes de áudio não vazios, 990 efeitos de impacto para 127 lutadores, 59 projéteis e 210 efeitos temporizados. No Naruto Kid de uma cauda, a comparação da conversão confirmou 76 quadros de corpo e 88 da camada de chakra. |

O aviso de 58.123 bytes do instalador foi reconciliado com a tabela do PKG, nomes e preenchimento. A execução sem interface do instalador abortou na desmontagem depois da confirmação de sucesso. Em processos separados o emulador abriu o EBOOT instalado e executou as partidas. A verificação dos arquivos passou também depois dos testes.

## 🟡 Preservação dos originais

Reutilizei o ambiente Linux com PSL1GHT, zlib, stb, Python, Pillow, NumPy, FFmpeg, Xvfb, PulseAudio e RPCS3 já configurados. Os scripts em tools preparam as dependências. A conversão usou os arquivos extraídos da cópia de PC fornecida anteriormente. Os 48 arquivos de font.zip coincidem byte a byte. data.zip, stages.zip e sound.zip ultrapassaram o limite de transferência de 32 MiB por anexo. Não confirmei se esses três arquivos novos diferem da base disponível.

O conversor agora aproveita espaços vazios para inícios de ataque declarados em CMD e compila condições simples de ChangeState por lutador. A 0.32 não acrescentou sequências de golpes inventadas. No Naruto Kid, o botão B agora abre 300 em vez de usar automaticamente o segundo registro, 210. No perfil inicial dos 134, há 260 regras de abertura humana distribuídas por 75 pastas, 195 de abertura da CPU em 54 e 946 de continuação da CPU em 105. Os totais contam ramos e podem incluir o mesmo destino. O banco separado de contato tem ao menos uma ligação em 121 pastas. A simulação mede acertos contra Madara parado e pode contar sequências interrompíveis.

A câmera aproxima personagens ociosos nos limites e restringe a área visível. A queda avança os quadros de KO durante o impulso e termina no chão. A saída limpa estado, câmera, sons e atlas do mapa. O ELF tem 111.732.608 bytes de BSS, cerca de 106,6 MiB. O número exclui pilha, alocações dinâmicas, bibliotecas e VRAM. Ainda falta medir o pico no console.

## ❌ Ainda pendente

- Interpretar CMD, CNS, AIR e helpers de forma geral, incluindo variáveis, comandos complexos, controle por estado, formas, IA e paletas. Há 13 registros de golpe por perfil. Só 45 perfis da base têm o campo de especial preenchido e 41 o de super. Existem regras antigas específicas de personagens, aproximações de comandos e substituições. A forma ou o ataque podem divergir do PC.
- Preservar a duração integral de todos os clipes, efeitos, vozes e entradas. Completar a interpretação das camadas de fundo e BGCtrl. A maioria das camadas ainda está incorporada ao panorama.
- Aceitar pastas MUGEN brutas diretamente no console. Hoje é preciso converter os extras no computador uma vez. Não se edita TXT.
- Repetir a checklist no Super Slim físico, medir memória e comparar comandos e estados quadro a quadro contra o PC. O resultado de versões anteriores no aparelho não valida esta build.

## Reprodução

Consulte [arquitetura e checklist](ARQUITETURA.md) e [compilação](https://github.com/hunter007891-cpu/Naruto-mugen/blob/revisao-cns/ps3/README.md). Extraia Fonte-0.32.zip e Recursos-0.32.zip na mesma pasta. O primeiro contém os scripts, código C, dependências de código, registros de testes, ai32.tsv, motion32.txt, amostras32.txt e steps32.txt. O segundo contém a árvore release usada na compilação com --reuse. O arquivo de PC original não foi republicado.

[Comandos](GOLPES.md) · [Transições](CONTATOS.md) · [Simulação](COMBOS.md) · [Variantes](VARIANTES.md) · [Seleção](Pagina2.png) · [Neve](Neve.png) · [Mapa extra](Mapa30.png) · [Combate no mapa extra](Extra30.png)
