# 0.39.24 | Confronto clássico, animações e importação por pasta

O relato de travamento com Random pertencia a outro jogo. O sorteio do Battle Clímax continua inalterado. Removi os indicadores de diagnóstico do confronto e a gravação de loading.txt. Uma cópia antiga desse arquivo pode permanecer no disco. O jogo não a consulta.

## Instalação

Feche o jogo e ative o HEN. Use o Package Manager do XMB para instalar **um** dos arquivos. Confira o ID NMBC00039 e a versão 01.24. Não precisa apagar o jogo nem usar multiMAN.

| Requisito | Download | Bytes |
|---|---|---:|
| Instalação completa 01.22 ou 01.23 | [Patch](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.24.pkg) | 5.555.120 |
| Qualquer versão ou instalação nova | [Jogo completo](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.24.pkg) | 587.122.112 |

- SHA-256 do patch `25eed4560ac53fa43e00f3def1b4c411042cf7072b1a1c3f7bb22a54f512c336`
- SHA-256 do pacote completo `d0bd4440d7f1082dd54ddd55e2ab5a54cbfa37fe3d279bcca9c201f298c9d81c`

## Mudanças

A referência foi a versão 0.39.13, commit 44d5731, anterior às alterações motivadas pelo relato. A tela VS mostra as duas ilustrações, o fade e “Carregando...” por 120 atualizações. É possível voltar durante a apresentação. Ao final, o jogo prepara o confronto em uma única chamada. A validação dos lutadores e do cenário continua obrigatória e uma falha devolve o jogador à seleção de mapa. O tempo real inclui a leitura dos arquivos. A apresentação não tenta indicar o andamento de uma leitura síncrona.

Mantive os bancos consolidados e os especiais do Gamaken. Comparei os 1.002 recursos da 01.22 e os dois bancos da 01.23 na instalação atualizada com os manifestos SHA-256. Os 1.004 arquivos conferem. Nenhum ajuste de dano, custo, comando, tempo de ataque ou trilha foi introduzido.

**Zabuza.** A ação 6577 tem 30 elementos de oito ticks. A marca LoopStart vem depois do oitavo. A névoa reiniciava do primeiro elemento a cada 240 ticks, repetindo a entrada. Agora o auxiliar e o efeito posterior começam no elemento 1 uma vez cada. A repetição segue do 9 ao 30. O teste confere o elemento desenhado em cada um dos 1.250 ticks para oito combinações de lado, direção e posição no chão ou no ar. A duração do modo defensivo permanece igual.

**Importação por pasta.** A leitura de animações básicas e poses conserva LoopStart e o último quadro de duração negativa. O carregador SFF2 agora resolve chaves duplicadas como o exportador do projeto, mantendo os vínculos numéricos e as paletas próprios de cada registro. Nas duas versões de Jiraiya, os pares 5071,10 e 16071,10 tinham imagens divergentes conforme a escolha do primeiro ou do último registro. Os pacotes já exportados usavam o último. A mudança afeta personagens carregados por pasta.

O decodificador também aceita PNG indexado de 1, 2 e 4 bits por pixel. Imagens indexadas grandes podem ser recortadas diretamente no atlas do personagem, sem alocar outra cópia RGBA integral. O desenho aditivo evita processar margens sem contribuição de cor nas linhas repetidas. A compilação PSL1GHT não apresentou avisos. O executável tem 833.548 bytes de código, 17.408 de dados e 160.122.944 de BSS. O BSS permaneceu igual ao da 01.23.

## Testes

| Teste | Resultado |
|---|---|
| Comparação do leitor nativo com o exportador do projeto | 1.493 sprites de Jiraiya, 1.439 de Jiraiya Sennin e 770 de Zabuza com eixos, dimensões e pixels visíveis coincidentes, incluindo 27 imagens grandes |
| Integridade das tabelas | 134 posições base verificadas e dez substituições indevidas de dados recusadas |
| Controles e apresentação | Testes locais de comandos, poses, guardas, rounds, importação, transparência, PNG e paginação aprovados |
| Regressão de combate | Os 1.742 ensaios de comandos, as 132 finalizações e os resultados anteriores de montaria e névoa coincidiram com os registros da 01.23. Conferi ainda 326 quadros corporais e 127 quadros de movimento e carga em quatro perfis |
| Cenários | Os 29 panoramas coincidiram pixel a pixel com a referência de decodificação. Pico de 9.397.249 bytes no espaço temporário compartilhado. Arquivos incorretos e ausentes foram recusados |
| Diagnóstico separado no RPCS3 | 68 duplas com os 134 lutadores base e dois extras em 29 mapas. Abertura e primeiro quadro confirmados. Mediana de 440 ms e máximo de 749 ms em memória no host, sem contar a apresentação VS |

**RPCS3 0.0.44-20769, firmware 4.93 e OpenGL llvmpipe.** Recompilei a 01.23 a partir de 60d1dee, instalei essa base em um perfil separado e apliquei a 01.24. O [vídeo](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Duelo3924.mp4) usa o EBOOT do patch com comandos de teclado mapeados no controle virtual. A gravação de 74,7 s usa H.264 a 30 quadros por segundo em 1280 × 720 e áudio AAC estéreo. Mostra o menu, Zabuza contra Jiraiya, a apresentação do confronto, o especial de névoa, a pausa e a volta ao menu. Entre o comando da névoa e a pausa, as 24 amostras do contador do emulador tiveram mediana de 50,92 FPS e mínimo de 23,86 FPS. A névoa ainda fica muito clara em alguns quadros. As tentativas iniciais de captura perderam a tela virtual e foram descartadas.

O instalador em modo sem interface registrou sucesso e depois encerrou com código 134 durante a finalização do processo nas duas instalações. O verificador independente conferiu 4 arquivos no patch e 1.006 no pacote completo, além do EBOOT com 32 e 32 bytes de preenchimento zero, respectivamente. Os avisos de 330 e 58.811 bytes são de metadados e alinhamento. Testei o patch instalado e usei os objetos da mesma compilação no ELF de diagnóstico sobre a instalação completa limpa.

## Limites

A auditoria de pixels compara o leitor nativo e o exportador sobre os arquivos fornecidos. Ela não compara a saída de um executável Windows quadro a quadro. A correção do ciclo da névoa e das chaves duplicadas não demonstra que todas as piscadas relatadas tenham a mesma causa. O hardware Super Slim, o DualShock 3 físico e os 60 FPS sustentados continuam sem medição nesta versão. Ainda há controladores CNS e especiais sem cobertura completa.

A ação AIR 9023 não consta nos arquivos das duas versões de Jiraiya verificados e Jiraiya.snd não traz S5,15. Os dados originais não foram preenchidos com material de outro personagem.

O [ZIP de código e testes](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.24.zip) inclui alterados3924.txt, COMMIT, o código integrado em upstream, os resultados e as instruções de compilação em ps3/README.md.
