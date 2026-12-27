# 0.39.23 | Montaria de Jiraiya e teste de entrada na luta

**Versão do XMB 01.23 · NMBC00039**. O [pacote completo](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.23.pkg) serve para instalar do zero ou recuperar uma instalação anterior. Use o [patch menor](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.23.pkg) apenas se a 01.22 completa já estiver instalada. Ative o HEN, feche o jogo e instale um dos dois pelo Package Manager do XMB. Não precisa apagar dados nem abrir o multiMAN.

## Alterações de combate

O estado 3001 do Jiraiya normal consulta três comandos que a 01.22 não executava na montaria. O exportador confirma a sequência e o limite de 15 quadros no CMD da pasta G6_Jiraiya e verifica as transições no CNS. A leitura usa a direção do Gamaken. Agora o comando especial tem prioridade sobre o ataque simples do mesmo botão. Se faltar chakra, o ataque simples continua disponível sem debitar o especial.

No Treino, use ↓ + X com 2.000 de chakra. Espere o Gamaken ficar pronto, pule sobre ele e aperte R3 no ar. Após montar, segure R2 no mapeamento padrão ou R3 para recarregar. Para descer, use ↓ + R3. Os rótulos abaixo descrevem os efeitos. A lista na pausa exibe o número de estado, o comando e o custo.

| Estado | Entrada com o personagem olhando para a direita | Custo | Verificação no simulador nativo |
|---|---|---:|---|
| 504 | Manter R2 ou R3 | 0 | 10 unidades por atualização até 3.000, saída após soltar |
| 3008 | ↓ ↘ → + X | 2.000 | Sequência de fogo, 14 efeitos de chão, 280 de dano no alvo de teste |
| 3009 | ↓ ↘ → + Quadrado | 2.000 | 12 sapos, com queda e impacto separados, 128 de dano no ensaio com semente 120 |
| 3010 | ↓ ↘ → + Triângulo | 3.000 | Rasengan com saída da montaria, 130 de dano e posição final no chão |

Os valores de dano são resultados de uma simulação nos dois sentidos contra o índice 100. A distância inicial foi de 880 unidades internas para fogo e 560 para os outros ataques. A distância, a defesa e a posição dos sapos afetam o resultado. Não usei esses totais para definir o dano dos ataques. Os arquivos do PC permaneceram intactos.

O exportador preserva as técnicas anteriores do registro 47. Somente esse índice abre os dois bancos adicionais. A validação de identidade verifica o CRC antes da descompressão. O código de auxiliares também limpa os dados de vida da montaria ao reutilizar uma entidade. O carregamento por etapas da 01.22 continua ativo. Não há correção nova confirmada para um bloqueio do HDD físico.

## Testes e medições

Compilei com PSL1GHT sem avisos do compilador. Usei o RPCS3 0.0.44-20769 com firmware 4.93 e OpenGL por software llvmpipe. O controle virtual do emulador recebeu as entradas pelo teclado. As gravações de 1280 × 720, H.264 a 30 quadros por segundo e áudio AAC estéreo mostram o EBOOT instalado, com o contador de FPS do emulador. A taxa de gravação é independente da velocidade do jogo.

- [Jiraiya contra Sasuke Kid](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Montaria3923.mp4) — instalei a 01.22 em uma pasta limpa e apliquei o patch. O vídeo de 69,7 s mostra seleção, mapa 3, entrada na luta, montaria, chuva de sapos a partir de 37 s, fogo aos 43 s, Rasengan aos 48 s, pausa e menu. Entre 33 e 54 s, 21 amostras tiveram mediana de 52,19 FPS e mínimo de 23,96. O fogo aparece à frente de Sasuke nessa posição. O teste de contato a maior distância foi separado.
- [Random contra Random](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Sorteio3923.mp4) — instalei o pacote completo em outra pasta limpa. O sorteio escolheu Konohamaru (114), Hinata (40) e o mapa 0. A gravação de 67,2 s mostra combate, pausa, lista e retorno ao menu. Entre 33 e 54 s, 20 amostras tiveram mediana de 60,03 FPS e mínimo de 53,90.
- O diagnóstico PPU separado usa os mesmos objetos de jogo com uma entrada de teste. Carregou e desenhou o primeiro quadro de 68 duplas, com os 134 personagens base e dois extras distribuídos pelos 29 mapas. Nenhuma falhou. Mediana de 321 ms e máximo de 495 ms em armazenamento na memória do host. A medição exclui a apresentação do confronto e não prevê o tempo no disco do PS3.
- A suíte nativa passou. Os 16 novos casos de montaria cobrem ambos os lados, carga, energia suficiente e insuficiente. As tabelas anteriores de 1.742 ensaios de comandos e 132 finalizações permaneceram idênticas. Os 16 casos anteriores de montaria e névoa também foram preservados. O teste de identidade rejeitou dez trocas de registro entre personagens. Os testes de sorteio executaram 65.536 seleções em cada um dos catálogos de 134 e 161 personagens.

## Integridade dos pacotes

O instalador sem interface do RPCS3 registrou sucesso e encerrou com código 134 ao finalizar o processo nas duas instalações. Os avisos de diferença de tamanho correspondem a 330 e 58.811 bytes de metadados e alinhamento. A verificação independente conferiu 4 arquivos idênticos no patch e 1.006 no pacote completo, além do EBOOT com 48 bytes finais de preenchimento zero em ambos. As duas instalações abriram em sessões novas. Os downloads dos dois PKGs e dos bancos no GitHub coincidiram byte a byte com as saídas locais.

| Arquivo | Bytes | SHA-256 |
|---|---:|---|
| Patch-0.39.23.pkg | 5.555.888 | bbb6b9adeadc5686b99739cac32700c0554e114cbc5648a5a406307b85c208f4 |
| BattleClimax-0.39.23.pkg | 587.122.880 | 5b8d5b22e971bdebbe39cb8bb6398eabac850a94982ecf29fe25ae3352924cd1 |

O executável tem 835.348 bytes de código, 17.496 de dados e 160.122.944 de BSS. O aumento de 1.460.032 bytes no BSS comporta os novos registros para os dois lados. Os limites por jogador são 9.450.000 bytes para técnicas e 3.640.000 para recursos de efeitos e som. A memória total em uso e a VRAM no hardware físico ainda não foram medidas.

O [ZIP de fonte](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.23.zip) inclui o código, alterados3923.txt, COMMIT, a árvore integrada upstream, os testes, as amostras de FPS e os registros. As instruções de compilação estão em ps3/README.md. Os [dois bancos de atualização](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Recursos-Patch-0.39.23.zip) são opcionais para desenvolvimento e já estão nos pacotes.

## Limitações

- O teste de entrada cobre o RPCS3. Aguardam confirmação no Super Slim o carregamento com Random, o DualShock 3 real e a estabilidade em partidas prolongadas. Se o carregamento parar, uma foto da última etapa com P1, P2 e mapa permite identificar a operação sem abrir o gerenciador de arquivos.
- O estado 3009 solicita S5,15 no terceiro tick. O banco Jiraiya.snd fornecido não contém essa amostra. Não substituí por um som de outro personagem.
- Os testes não demonstram equivalência quadro a quadro com o PC. Continuam sem comprovação a fidelidade de todos os efeitos e interações com IA, a correção das piscadas de cor de Jiraiya e Zabuza e a cobertura completa dos outros especiais, incluindo o estado 9023. A importação de pastas externas ainda não executa todos os controladores CNS.
