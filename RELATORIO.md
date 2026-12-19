# Mugen Battle Clímax 0.38 para PS3

[Pacote](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-38/BattleClimax-0.38.pkg) · [Gravação](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-38/Combate.mp4) · [Botões](BOTOES.md) · [Cancelamentos](CONEXOES.md) · [Especiais](ESPECIAIS.md) · [Arquivos](https://github.com/hunter007891-cpu/Naruto-mugen/tree/entrega-combate-38)

## Resultado

O pacote NMBC00038 instala separadamente da 0.37. A versão segue em teste. O importador usa os dados enviados do jogo de PC. O motor ainda executa um subconjunto do MUGEN. A inclusão de um estado no banco não comprova fidelidade de todos os seus eventos.

### Como jogar com Naruto Kid

No Treinamento, escolha Sasuke Kid como oponente e ative chakra infinito. Para testar os custos, desative essa opção. As direções abaixo consideram o adversário à direita.

| Técnica | Comando | Verificação |
|---|---|---|
| Kage Bunshin | ↓↙← + X | 1.000 de chakra. Invoca três clones. |
| Shuriken Henge | Repita ↓↙← + X enquanto houver clones | 500 adicionais. A mudança acontece no oitavo tick. Com 499 a segunda etapa é recusada. |
| Uzumaki Barrage | ↓↘→ + □ e △ juntos, ou ↓ + □ | 2.500. A abertura precisa pegar. Deixe um pequeno espaço entre os lutadores. |
| Kage Bunshin Assault | ↓↙← + △ | O gancho tem caixa de ataque. O teste acerta o alvo parado no tick 38 e erra nas duas situações de evasão. |
| Naruto Ittai Rendan | ↓↘→ + X e △ juntos, ou ↓ + △ | 3.000. O teste registrou 108 invocações ao longo do golpe. |

### Correções de combate

- O segundo comando de Naruto Kid, Naruto, Sennin e The Last usa os dados de transformação dos arquivos de IA. A fumaça, o som e os estados de voo e ricochete pertencem ao banco local. Os testes em ambos os lados verificam três transformações e o custo. O total de dano pode variar conforme a posição e as decisões dos clones.
- No Barrage, o alvo podia recuperar o controle no ar e usar as caixas de salto antes do golpe final. A leitura de Fall.Recover e Fall.Damage agora mantém a queda indicada no CNS e aplica o dano de impacto. O teste contra Sasuke Kid percorreu 22 distâncias por lado. De 140 a 280, em passos de dez, os três auxiliares e o final 3104 fizeram 290 de dano mais 10 no chão. De 110 a 130 saíram 150 e de 290 a 320 o ataque errou. São unidades internas. A equivalência dessas distâncias com o PC ainda requer comparação.
- A conversão passou a ler múltiplos disparos por condição, intervalos relativos a quadros e colisões de filhos ligados ao dono. Entre as novas rotas estão Fuuton Balls, Katon, Sempou Rasengan, Gatsuga e os ratos e pássaros de Sai. Não foram desenhadas caixas para substituir colisões ausentes.
- Na composição aditiva, a PPU reutiliza linhas ampliadas e usa VMX para grupos opacos. A composição escalar cobre transparência parcial. A reserva é de 40 entidades por lado com imagens compartilhadas. Não houve medição de pico de RAM ou VRAM no PS3.

### Cobertura e limitações

| Dados do importador | 0.37 | 0.38 | Candidatos ainda pendentes |
|---|---:|---:|---:|
| Especiais dos 134 perfis | 617 | 651 | 425 |
| Especiais das cinco formas adicionais | 21 | 22 | 23 |
| Ramificações de ataques normais | 289 | 297 | 45 |

Nenhum par de pasta e estado de especial já importado saiu da lista. Das 493 pendências, 415 ficaram sem combinação reconhecida de HitDef e Clsn1, 46 sem quadro ou sprite acessível, 25 sem animação acessível e sete sem estado. Algumas podem representar efeitos ou rotas condicionais. O arquivo tech38.tsv contém os motivos. Não há confirmação de todas as variantes, vozes, gatilhos, efeitos e decisões aleatórias. Shuriken Henge ainda fica fora dos perfis naruto_1_cola, quatro caudas e KCM2.

- O teste direto percorreu 647 rotas base e 81.487 quadros. As quatro transformações condicionais são exercitadas separadamente. Das rotas diretas, 493 tiveram contato a 240 unidades. A distância fixa não serve para classificar todos os golpes.
- Foram observados 640 pares de botões com contato em 120 perfis. Das 1.302 entradas de especial após uma abertura, 1.163 acertaram o alvo passivo nos dois sentidos e 807 mantiveram a reação sem intervalo de defesa observado em 105 perfis. O alvo usado foi o perfil 100. As tabelas mostram as distâncias de teste.
- O leitor de pastas no console agora admite técnicas terrestres diretas além dos dois espaços antigos. No teste local com o mesmo leitor em C, 136 de 137 DEF abriram e 29 comandos adicionais foram carregados em 20 DEF. A variante G6_Naruto_Rikudou_unotag.def aponta para arquivos ausentes. O DEF normal abre. Os mecanismos complexos de helpers ainda dependem da preparação do banco.
- Os testes de auxiliares não registraram dano em três combinações de perfil e distância, nos dois sentidos. Verificar Yamato a 500, Itachi a 300 e Deidara Edo a 500 antes de concluir se é erro ou alcance natural.

## Compilação e instalação

Reutilizei PSL1GHT, compilador PPU, zlib, stb, dr_mp3, Python com Pillow e NumPy, RPCS3 0.0.44-20769 com OpenGL, firmware 4.93, Xvfb, PulseAudio e FFmpeg. O ZIP de fonte inclui scripts, dependências de apoio, tabelas e registros. Para recompilar, extraia os dois ZIPs juntos e siga ps3/README.md. Para jogar basta o PKG.

O RPCS3 instalou o PKG. O verificador comparou os 998 arquivos instalados e encontrou todos idênticos aos da compilação. A diferença de 58.295 bytes indicada pelo instalador corresponde a metadados e preenchimento. O vídeo foi capturado da instalação com teclado mapeado como controle. Não houve teste desta versão em console físico.

## Gravação e desempenho

O vídeo principal tem 97,7 s em 1280 × 720, H.264 a 30 quadros por segundo e áudio AAC. A legenda mostra as leituras da janela do RPCS3. Entre 40 e 90 segundos houve 49 amostras com média de **58,07 FPS**, mínimo de **46,90** e máximo de **60,58**. Na fase de ondas, entre 60 e 66 s, o mínimo amostrado foi 49,16 FPS. A gravação anterior teve mínimo de 22,70 na luta. O roteiro e a duração mudaram, portanto esta comparação não isola a contribuição do VMX. Ainda há quedas durante efeitos e vários sprites de fumaça se sobrepõem.

| Trecho do vídeo principal | O que conferir |
|---|---|
| 00:04 a 00:31 | Menu, treino, seleção e carregamento |
| 00:42 a 00:48 | Abertura do Barrage, clones, lançamento e golpe aéreo. O HUD reinicia a contagem entre partes. A trajetória foi confirmada no teste C, mas a sequência sem janela de defesa não foi comprovada. |
| 00:53 a 00:59 | Movimento, salto e golpes |
| 01:00 a 01:06 | Ondas de clones |
| 01:33 até o fim | Pausa e retorno ao menu |

No [vídeo complementar](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-38/Shuriken.mp4) de 61,67 s, confira os três clones entre 00:41 e 00:43, a transformação em voo em 00:43 e o contador de 14 acertos em 00:44. O gancho lança Sasuke em 00:47. A segunda invocação começa em 00:51 com outra distância. O número de acertos depende da sobreposição dos projéteis com o alvo.

## Verificações adicionais

✔️ Os testes de troca de página entre 134 e 135, lote de 27, terceira página, recusa do 49º mapa, agachamento, dash por toque duplo, guarda e limpeza de projéteis passaram no host. A verificação de recursos encontrou 29 mapas, 134 retratos e 3.530 clipes de áudio com dados. Passaram 10.440 amostras de câmera e os testes de 26 camadas em dez mapas.

🟡 Comparar as caixas e as janelas de defesa quadro a quadro com o PC, sobretudo a transição entre os clones e o golpe aéreo. Revisar a sobreposição de fumaça, as três combinações de alcance e as quedas de FPS.

❌ A interpretação integral do CNS, os candidatos pendentes da tabela e a validação desta versão no Super Slim continuam em aberto. A confirmação do funcionamento de versões anteriores no console foi mantida como histórico.
