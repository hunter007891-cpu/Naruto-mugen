# Mugen Battle Clímax 0.36 para PS3

[Pacote](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-36/BattleClimax-0.36.pkg) · [Gravação](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-36/Combate.mp4) · [Botões](BOTOES.md) · [Cancelamentos](CONEXOES.md) · [Especiais](ESPECIAIS.md) · [Arquivos](https://github.com/hunter007891-cpu/Naruto-mugen/tree/entrega-combate-36)

## Controle e animação

A repetição de direção do menu acionava o dash durante a caminhada. Agora manter a direção pressionada continua a caminhada. O dash exige dois toques para a frente com passagem por neutro. No ar o jogo aceita um dash por pulo, usando a corrida como adaptação visual. Os testes também cobrem carga e soltura, a mudança da área vulnerável ao agachar e os três sentidos de salto.

Nos 134 perfis principais, a extração confirmou 120 conjuntos de ações de agachamento, 120 saltos para frente e para trás, 130 saltos neutros, 128 caminhadas, 117 corridas, 117 cargas e 116 finais de carga. A cobertura varia nas formas gigantes e nas versões com IDs deslocados. Os arquivos poses36.tsv e gen36log no ZIP permitem conferir cada perfil. A ordem das colunas está em movement.py.

As poses adicionais usam os pixels recortados do SFF sem redução. Para as técnicas, 69 perfis usaram limite de 160 pixels no lado maior, 41 usaram 112, 21 usaram 80 e três usaram 56. O limite anterior era 112. A escolha é feita por perfil dentro de 9 milhões de bytes para imagens e áudio das técnicas. Alguns ainda precisam de redução. Efeitos ampliados podem apresentar pixels grandes.

## Combos e especiais

| Medição no port | 0.35 | 0.36 |
|---|---:|---:|
| Técnicas terrestres da base | 577 | 600 |
| Perfis com ao menos uma técnica | 134 | 134 |
| Combinações que conectam contra alvo parado nos dois sentidos | 1.065 | 1.109 |
| Combinações contínuas contra tentativa de guarda | 744 | 757 |
| Perfis com alguma ligação contínua testada | 102 | 103 |

O compilador também produziu 21 técnicas para cinco formas alternativas. As 270 continuações extras da base, em 97 perfis, são trechos de combos. Não entram na contagem de especiais. O teste dos botões usou o alvo 100, distâncias de 100 a 380 em passos de 20, as nove combinações de dois botões e os dois lados. Confirmou 637 pares em 120 perfis, dos quais 278 começaram com X, 196 com □ e 163 com △. A tabela de botões mede contato em alvo passivo. O teste com defesa é separado e está descrito em CONEXOES.md.

No Naruto Kid, a sequência △ → △ → △ passou pelos estados 400 e 410, pelo auxiliar 415 e pelo golpe 420. O teste confirmou o último acerto nos dois lados a 100 unidades. O terceiro comando depende do acerto do clone. Foram usados o Turn do auxiliar e a velocidade condicional de subida do CNS. Abrir e encerrar os cinco bancos alternativos também passou no teste em C.

O banco principal apresentou 73.080 quadros de técnicas no teste de leitura. 468 técnicas acertaram o alvo a 240 unidades enquanto o atacante estava na ação. O teste de cancelamentos encontrou 1.206 regras em 113 perfis principais. A simulação das ligações com especiais começou 1.213 pares em ambos os lados e observou continuidade em 757 deles, com 312 técnicas distintas. Esses testes não cobrem todas as duplas, distâncias ou defesas do executável de PC.

## Compatibilidade e pendências

- Das 12 entradas perdidas entre as versões 0.34 e 0.35, dez voltaram ao banco, incluindo os estados 3000 e 3100 do Sasuke The Last e os seis estados condicionais de Hagoromo. As outras duas vinham de Hiruzen.cmd na pasta de Kawaki. O DEF do Kawaki referencia kawaki.cmd e add004basic.reb1. Restaurar a mistura faria o lutador usar dados de outro personagem.
- O estado 3800 da Kaguya perdeu o atalho da versão anterior para o 3700. Ambos exigem condições distintas de dimensão e compartilham o mesmo comando. O port não executa a troca completa de dimensões. Em relação à 0.35, o saldo do conjunto principal e das novas formas foi de 45 entradas adicionadas e uma retirada por pasta e estado.
- A lista atual tem 476 candidatas pendentes na base. Em 413 faltou uma cadeia executável com HitDef e Clsn1, em 35 houve recurso ou quadro incompatível, em 21 faltou animação resolvida e em sete faltou o estado. Há ainda 24 candidatas nas formas novas. O escopo da busca mudou. Algumas ações não causam dano direto no original e exigem suporte específico.
- A leitura direta no computador abriu 136 de 137 DEF. O DEF adicional G6_Naruto_Rikudou_unotag pede Naruto.cmd e IA.cns em uma subpasta ausente do RAR. O DEF principal funciona. Abrir o DEF não confirma todos os golpes. A leitura direta reconhece mais entradas direcionais e de agachamento e conserva os limites de slots do leitor C.
- Restam scripts avançados de transformação, parceiros, comandos aéreos, agarrões, projéteis dependentes de outros estados, vozes e efeitos. A troca de forma usa os atalhos e custos descritos no README. O Jogan adapta o requisito de fvar(23) para a barra de chakra. As quatro formas do Hagoromo custam 3.000 no port. A execução integral de variáveis e a troca de todos os sprites normais não estão concluídas.

## Instalação, vídeo e desempenho

Compilei com GCC PPU e PSL1GHT, usando o ambiente já configurado com zlib, stb, dr_mp3, FFmpeg, PulseAudio e RPCS3 0.0.44-20769, firmware 4.93 e OpenGL. Reaproveitei os recursos compatíveis da base e gerei os bancos de técnicas, poses e cancelamentos pelos arquivos do PC. O compilador avisou que depth_buffer não é usado no exemplo adaptado do PSL1GHT.

Instalei NMBC00036 pelo PKG no RPCS3. O aviso de 58.300 bytes no progresso corresponde à tabela, nomes e preenchimento. check_install.py confirmou 1.004 entradas e 998 arquivos iguais e verificou o formato e o comprimento do executável. O jogo abriu a partir dessa instalação em 1280 × 720.

Na primeira execução, testei Sasuke The Last, o agachamento, a carga e ↓ + □. O golpe exibiu o efeito de tela e sete acertos na captura EspecialSasuke.png. Na gravação seguinte, usei o treino com Naruto Kid e Sasuke Kid. Combate.mp4 tem 92,77 segundos em 1280 × 720, H.264 a 30 FPS e áudio AAC. A partir de 40 s aparecem agachamento, pulos, carga e corrida. Em torno de 50 s aparecem o clone e a continuação aérea. Também há especiais, pausa e retorno ao menu.

O contador foi legendado com as amostras do título da janela. De 40 a 68 segundos, 28 amostras ficaram entre 48,35 e 60,48 FPS e a média foi de 58,04 FPS. As medições não garantem 60 FPS constantes. Os registros amostras36.txt e steps36.txt estão no fonte. Falta validar esta versão no PS3 físico, medir pico de memória e comparar cada estado quadro a quadro com o executável do PC.

Para conferir o fonte, extraia Fonte-0.36.zip e Recursos-0.36.zip na mesma pasta e siga ps3/README.md. Para jogar, basta o PKG. As capturas e os dados de teste estão na [pasta da versão](https://github.com/hunter007891-cpu/Naruto-mugen/tree/entrega-combate-36).
