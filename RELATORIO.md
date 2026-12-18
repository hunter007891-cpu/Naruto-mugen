# Teste do port 0.33

## Originais e comparação

O RAR do PC fornecido pelo usuário contém 13 SFF de interface e efeitos em data, incluindo systemHD, Main_Menu, fightHD, painéis VP e fightfx. Interface-PC.zip preserva esses arquivos, 34 DEF e fightfx.air. Combate-PC.zip preserva as pastas com 816 CNS, 138 CMD, 138 AIR, 138 DEF e quatro REB1, além dos textos, data/common1.cns e data/fightfx.air. Os arquivos têm a codificação do PC. Para reproduzir o índice execute python3 ps3/index_pc.py DIRETORIO_DOS_ZIPS tech33.tsv > ESPECIAIS.md. Susanoos.tsv localiza 463 declarações em 18 CNS cujo nome contém Susan. Pode haver outras nos scripts gerais.

Os três envios adicionais de som, cenários e fontes coincidiram com os 34, 62 e 48 arquivos verificados do PC. O primeiro link adicional respondeu 404. A interface veio diretamente do RAR. As capturas são quadros da gravação do port em 1280×720 antes da legenda, aos 16, 25, 40, 44,2 e 45 segundos. Há compressão de vídeo. A arte dos ZIPs vem dos arquivos originais.

## Execução

PSL1GHT, GCC PPU, zlib, stb, dr_mp3 e FFmpeg. O primeiro teste falhou na reserva do RSX. Após reduzir a área de trabalho e reservar 8 MiB para o host RSX, a execução abriu em 720p. O instalador headless do RPCS3 abortou ao encerrar após registrar sucesso. check_install.py comparou os 996 arquivos instalados, todos idênticos. Os 58.180 bytes apontados no aviso correspondem a metadados e alinhamento.

RPCS3 0.0.44-20769, OpenGL, EBOOT instalado de NMBC00033. Vídeo H.264 e AAC de 75 segundos a 30 quadros por segundo. Em 22 leituras da janela entre 36 e 58 segundos, média de 57,27 FPS, mínimo 39,01 e máximo 60,41. Treino com Sasuke War e Naruto Kid, chakra infinito, flecha, pausa e saída. A contagem chegou a 22. O console físico ainda precisa de teste nesta versão.

## Cobertura e pendências

Os testes locais com UBSan leram 136 de 137 definições candidatas e 31 de 31 mapas. Uma variante do Naruto Rikudou aponta para um CMD ausente. No PKG há 134 personagens na primeira página e dois na segunda, com 29 mapas. A cópia direta por pasta ainda precisa de validação no console. Conferir páginas com 135 e 269 entradas, lote de 27, excesso de 48 mapas e repetição de lutas com áudio.

Dos 1047 candidatos registrados, 391 entraram no banco em 111 perfis. O teste percorreu 20405 quadros e registrou contato em 287 trajetórias a 240 unidades. O alcance varia. O Rasengan Kid consumiu 500 e a flecha War consumiu 3000 no teste local. A flecha War usa estado 3200 e auxiliares 3250 e 3260. Taka e Indra têm rotas importadas, The Last permanece pendente. As 656 candidatas restantes e variantes fora da análise exigem interpretação adicional. O banco é uma aproximação parcial. Ainda faltam triggers, helpers, cancelamentos, transformações, vozes e paralaxe completos. Testar também introduções com voz, trocas de lado, guarda, KO simultâneo, tempo, queda decisiva e retorno ao menu com cada perfil antes de afirmar fidelidade.
