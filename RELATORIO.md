# Mugen Battle Clímax 0.34 para PS3

[PKG](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/98155823ea461d10873c047e0a9a83e7f25e12e0/BattleClimax-0.34.pkg) · [Vídeo](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-34/Combate.mp4) · [Conexões](CONEXOES.md) · [Arquivos do PC](https://github.com/hunter007891-cpu/Naruto-mugen/tree/entrega-combate-33)

## Mudanças

Na 0.33, o especial exigia que o lutador estivesse livre. A 0.34 aplica parte das permissões de ChangeState encontradas no CMD e nos auxiliares de conexão do CNS. Permite terminar a sequência direcional durante a pausa de impacto. Distingue MoveHit, MoveGuarded e MoveContact e mantém o contato ao armar outra caixa no mesmo estado. A técnica precisa de chakra e de uma condição válida para interromper o ataque. As combinações de dois botões são atalhos do port.

O compilador gerou 1125 regras em 106 perfis da página inicial. O leitor encontrou 493 correspondências com estados terrestres do banco básico. As 1765 combinações possíveis entre essas regras e técnicas são candidatas, sem garantia de alcance ou execução. O banco de técnicas continua com 391 rotas em 111 perfis e 656 candidatas pendentes. Não foram acrescentados golpes fictícios para preencher lacunas.

O primeiro teste mostrou uma área preta no Rasengan. O novo processamento de AIR anotou 13982 quadros em 103 perfis. A renderização agora distingue A, A1 e S e mantém o espelhamento separado. Confira Antes.png e Rasengan.png. O vídeo PrimeiroTeste.mp4 documenta a versão anterior à correção. O pacote disponível na ponta da branch já contém a correção.

## Testes de sequência

Os testes C com UBSan executam a lógica do port com os dados de luta do pacote, o alvo de índice 100, chakra cheio, as três aberturas e distâncias de 100 a 380 em passos de 40. O primeiro contato inicia o comando de especial. Cada tentativa dura até 200 ciclos. Uma linha por lado, botão e técnica. O campo start usa 0 para X, 1 para Quadrado e 2 para Triângulo. O campo target é o estado da técnica. Zero nas colunas de distância significa que o teste não encontrou o evento.

- Transicoes.tsv registra 2232 combinações de lado, abertura e comando. Destas, 1782 iniciaram o especial e 1488 o conectaram em alguma distância com um alvo que não tentou se defender. São 744 pares de abertura e especial em 100 perfis, com contato nos dois sentidos.
- Guarda.tsv repete o teste segurando defesa imediatamente após o primeiro contato. A coluna continuous_gap exige que o alvo continue em HURT, sem defesa registrada e com contador de pelo menos dois golpes. Apenas 11 pares em oito perfis passaram nas duas direções. Uma falha nesse critério não demonstra que a mesma ligação seria garantida no PC.
- Exemplos que passaram incluem Quadrado para Ryusa Bakuryu ou Sabaku Taiso do Gaara, Quadrado para Rashoumon do Orochimaru e Triângulo para Kunai Throw do Danzo. Os nomes vêm dos rótulos do CMD e podem ser reaproveitados pelo autor.
- Naruto Kid, estado 200 para 1000, exige 500 de chakra. A permissão de entrada passou no acerto e na guarda e falhou corretamente no vazio. O Rasengan ainda permite recuperação no teste de guarda. Não foi aumentado o atordoamento artificialmente.

## Instalação e execução

Compilado com GCC PPU e PSL1GHT, zlib, stb e dr_mp3 do ambiente já preparado. Testado com RPCS3 0.0.44-20769, OpenGL e firmware 4.93. A instalação do pacote final NMBC00034 indicou 58249 bytes de diferença nos totais do instalador. check_install.py confirmou padding e metadados e comparou 997 arquivos idênticos. A captura do EBOOT instalado tem 76,73 segundos, 1280 × 720, H.264 a 30 FPS e áudio AAC. Entre 36 e 56 segundos, 19 amostras da janela ficaram entre 42,97 e 60,20 FPS, média de 57,24 FPS. A captura mostra o treino, sem medir a latência de um controle físico.

O primeiro pacote foi testado também com o Naruto Kid copiado diretamente para chars e TrainingField em stages e sound. O RPCS3 abriu os arquivos do PC, o lutador apareceu como 137 na página 2 e a partida ocorreu. A prévia ficou vazia. Pasta.png, Extra.png e pastas.log documentam esse ensaio. As pastas extras foram retiradas antes da gravação do pacote final. No leitor local, 136 de 137 definições e 31 de 31 cenários carregaram. Uma definição alternativa do Naruto Rikudou referencia CMD ausente.

## Limites

A interpretação do Helper 700 é parcial. O compilador aceita condições simples, usa as técnicas disponíveis na base e não reproduz todo o ciclo de vida dos auxiliares. Permanecem pendentes as formas, redirects, condições de parceiros, comandos aéreos, projeções, sons e scripts fora do subconjunto importado. As pastas novas ainda não geram o banco completo de técnicas e cancelamentos. A validação no console Super Slim e a comparação quadro a quadro com o executável do PC continuam em aberto. O teste de guarda é interno ao port e não é uma medida do comportamento do PC.
