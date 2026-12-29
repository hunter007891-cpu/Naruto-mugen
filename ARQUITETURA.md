# 0.39.32 | Contato de ajudantes e transições

O compilador contact_tracks.py parte dos arquivos DEF, CNS, AIR e SFF de cada pasta. Compila os quadros de abertura e os próximos estados das marionetes em contact3932.bin, com índices e CRC por perfil em contact_rules.h. O vínculo no carregamento confere o estado pai, o tamanho do livro original, os limites de memória, o CRC e a geometria. O livro selecionado recebe os dados após a descompressão. Os bancos das versões anteriores permanecem intactos.

No motor, link_runtime.h distingue o HitDef com dano zero de um efeito puramente visual. O contato de 1250 e 3250 registra o ajudante responsável e o tipo de contato. A condição MoveHit libera os estados 1801 e 3201 e a segunda parcela de PowerAdd. Um bloqueio não libera essa transição. As marionetes usam MoveContact, que também aceita defesa. Cada uma tem seu próprio histórico, posição, direção, pausa e velocidade no conjunto fixo de entidades da luta. A mudança de estado reinicia o histórico da marionete que mudou.

A chama de Sasori usa BindToRoot e repete o trecho AIR após LoopStart. O relógio de dano continua independente do relógio visual. As sequências de Minato KCM e Obito usam os estados do perfil selecionado. As regras se aplicam aos perfis compilados identificados. Um personagem externo com o mesmo número de estado não recebe essas regras.

O teste --links usa entradas direcionais do motor, registra o primeiro contato, a transição, o primeiro dano, o custo inicial e máximo e os estados das marionetes. Os bits 1 a 3 representam 4301 a 4303 e os bits 4 a 6 representam 1961 a 1963. O bit 0 identifica 4310 de Kankuro. As trilhas guardam a entrada em cada estado e o dano total. O teste não atribui o dano individualmente a cada braço da sequência.

# 0.39.31 | Animação, tempo de vida e contato

A duração de um ciclo AIR pode ser menor que o tempo de vida de um ajudante. O carregador mantém os 41 campos de cada registro antigo e inicializa dois campos locais de 16 bits após a leitura. A regra é selecionada pela combinação de pasta indexada, estado e ajudante. A geometria repete o ciclo da animação enquanto os testes de ativação, deslocamento e descarte continuam usando a idade real.

O script timing_tracks.py verifica as condições dos estados nos arquivos fornecidos e monta timing3931.bin. Os dois registros de animação de Sakura e Sarada são independentes. O código em timing_runtime.h confere CRC, tamanho, índices e duração, reaproveita a área de descompressão e acrescenta a sequência ao livro de técnicas do lutador selecionado. Os valores dos outros perfis permanecem no banco anterior. Os oito pares de estado e ajudante verificados pelo gerador ficam em timing_rules.h. A regra vertical do estado 18000 de Naruto Kid Uma Cauda é local ao perfil 1.

O ciclo de combate reserva até 64 disparos independentes por lado, sem alocação dinâmica por quadro. Cada disparo guarda posição de origem, direção, tempo, velocidade e histórico de contatos. Colisão e desenho consultam as mesmas coordenadas. Os limites seguem as regras implementadas para contato, chão, borda e idade. É uma tradução explícita de trechos do CNS para esses perfis. Scripts externos continuam dependendo do suporte do interpretador.

O teste test_ranges.c percorre o reconhecimento de comandos e a atualização da luta. Depois da saída do estado do atacante, acompanha os disparos ainda vivos. A verificação de regressão separa dano, reação, cura, contra-ataque e névoa. O teste isolado de 240 unidades segue separado, com outra metodologia.

# 0.39.30 | Recuperação por forma e precedência dos estados

O gerador recovery_tracks.py consulta os estados 5050, 5201 e 5210 nos arquivos ST/CNS locais antes de consultar stcommon. Se o primeiro controlador do 5050 manda incondicionalmente ao 170, a máscara fica em zero. Esse caso cobre os 12 gigantes e evita que ações 5200 e 5210 residuais ativem uma defesa que o CNS desvia. A exportação registra a decisão em recovery.tsv. A interpretação completa dos efeitos do estado 170 está fora desta verificação.

O deslocamento da reação vem de var(10) na forma inicial revisada. Boruto usa ChangeAnim com var(7) e resolve 15200 e 15210 em Jogan. O modo exact do gerador de movimentos não procura outra animação quando a declarada falta. O gerador para se um quadro necessário não puder ser lido. A compatibilidade descrita aqui é dos bancos do elenco fornecido.

O banco atualizado mantém o caminho recovery3929.bin para substituir o arquivo anterior durante a instalação. O CRC de cada registro acompanha o EBOOT. Os seis bits inferiores do primeiro byte representam os pares de botões do CMD. O bit 6 indica o uso das constantes padrão de airrecover. O leitor valida os comprimentos e mantém quatro sequências dentro do mesmo atlas por jogador. As duas primeiras fornecem corpo e colisão. As duas últimas são opcionais, usadas pela camada aditiva da cauda com atraso de um ciclo e escala 1,2. A configuração de aura continua valendo.

Para os oito perfis que usam Const na recuperação, a velocidade horizontal é multiplicada por 0,5 e a vertical por 0,2, com adição vertical de -4,5 antes das entradas direcionais e da gravidade. Valores padrão conferidos na implementação de referência [IKEMEN GO, char.go](https://github.com/ikemen-engine/Ikemen-GO/blob/develop/src/char.go). O gerador sinaliza substituições de constantes sem suporte. O caminho legado conserva os controladores VelMul e VelAdd originais. Nenhuma biblioteca externa entra no executável para resolver essas regras.

# 0.39.29 | Recuperação de quedas e perseguição aérea

O extrator recovery_tracks.py separa o tempo de recuperação indicado pelo HitDef do atacante e a reação do defensor. Só registra tempo literal em estado com um HitDef inequívoco e queda recuperável. O comando vem das combinações de um ciclo chamadas recovery no CMD do defensor. A máscara usa a ordem a+b, a+c, b+c, x+y, x+z, y+z. A conversão para o controle respeita o remapeamento local.

Cada registro de recovery3929.bin tem índice e tamanho no diretório de 139 perfis, verificação de CRC, máscara, pares de estado e tempo e as duas animações próprias com suas caixas. O leitor reaproveita o espaço de descompressão e o atlas de poses. A inversão vertical de quadros VH é feita na exportação com correção do eixo. As poses só são habilitadas em conjunto. Uma forma que não fornece os dois recursos mantém o comportamento anterior. O gerador separa os perfis gigantes e a família de estados que depende de constantes externas.

A colisão registra a espera em arm_recovery. O defensor acompanha a queda, respeitando as pausas e os limites de altura e velocidade. recovery_tick testa o comando a cada ciclo válido. No ar o estado 5210 tem proteção por 15 ciclos e libera controle aos 20 se o personagem ainda estiver no ar. Perto do chão o caminho 5200 passa por 5201. A proteção remove as caixas de vulnerabilidade do teste de contato pelo período do estado. Este caminho cobre um subconjunto do common1.cns. A simulação do contato com o chão continua limitada pela física do port.

aerial_chase.py exige uma sequência identificável de PosAdd, Turn, StateTypeSet e VelSet. Para 15320, o deslocamento usa a distância entre os corpos no ciclo 1. A virada ocorre no ciclo 5 e a velocidade vertical de -3 no 6. A mesma posição alimenta a renderização e a colisão. Não se expandem as caixas da AIR.

# 0.39.28 | Posição, duração e pouso dos ajudantes

O gerador helper_cancels.py cruza o Helper 700 com o estado que cria cada ajudante e com o HitDef da parte. Quando o próprio ajudante muda de estado, o gerador considera a transição literal condicionada ao estado do dono. A saída de diagnóstico registra referências sem comprovação. A ausência de uma transição nessa tabela não remove entradas do CMD do personagem.

Ao carregar o lutador ou trocar o banco, prepare_helpers seleciona o perfil e encontra a parte pelo estado. Para ChangeAnim repetido, soma os tempos dos elementos anteriores da AIR. body_age aplica o reinício somente ao relógio da pose. A animação visível e as caixas defensivas usam a mesma posição. Os relógios do dono e do ajudante continuam independentes. A condição Helper,StateNo termina na troca de estado. NumHelper inclui a continuação identificada até DestroySelf. only_projectiles mantém o corpo até terminar a recuperação.

Para a instrução P2BodyDist, place_helpers registra a posição uma vez, usando a largura dos dois corpos, a direção e o deslocamento do CNS. As trilhas de aparição e saída usam a mesma origem. Para o pouso de Enma, helper_landing.py extrai os três quadros do estado 226 do DEF de Hiruzen. A descompressão acrescenta 68.172 bytes ao espaço já reservado do lutador. O estado aéreo usa a gravidade local, reinicia a velocidade no VelSet e termina quando Pos Y alcança o limite do CNS. A aterrissagem não tem caixa ofensiva. O compilador PPU registrou 1.920 bytes a mais em BSS para os dois livros de técnicas.

A implementação cobre expressões reconhecidas nos perfis da base. Não executa expressões arbitrárias de todos os personagens externos. Os testes helper_inputs, helper_roster e helper_lifetime separam a sequência desde o primeiro botão, o cancelamento isolado e a recuperação sem cancelar.

# 0.39.27 | Cancelamentos após contato de ajudantes

O gerador `ps3/helper_cancels.py` percorre os 134 DEF da base. Os controladores de criação do Helper 700 delimitam as condições de conexão. Cada alternativa completa produz um registro em `helper_gates.h` com o perfil, estado do lutador, ID do ajudante, tipo de contato, tempos mínimos e estado de colisão. A outra tabela lista os destinos com uma alternativa literal de NumHelper(700)>0 no CMD. A geração conserva apenas o subconjunto de condições reconhecido. Para o Obito Rikudou, por exemplo, o ID 2405 permanece válido quando ChangeState troca a animação do ajudante para o estado 2415 ao entrar em 2410.

O jogo não aloca um novo objeto para o Helper 700. A tabela autoriza o cancelamento enquanto o registro de colisão da parte ativa ainda é válido. `contact_parts` guarda o índice da parte que atingiu o rival. `action` limpa esse índice, a identidade e o tipo do contato. A validação em `helper_cancel.h` distingue MoveHit de MoveContact, confere os relógios do ator e da parte, rejeita projéteis já destacados e restringe a transição ao destino compilado para aquele perfil. O filtro de custo e os bloqueios de `start_tech` permanecem ativos. O leitor de pastas soltas e os bancos das transformações não recebem regras de outros perfis.

Esse caminho não emula toda a vida independente do Helper 700. Ele não estende a janela após o fim da parte nem executa expressões de redirecionamento arbitrárias. Os testes distinguem um comando aceito de uma sequência de dano contínua.

# 0.39.26 | Caminhada de recuo e salto direcional

O arquivo steps3926.bin complementa poses.bin e retreat.bin. O exportador direction_tracks.py usa os mesmos perfis e trajes de movement.py. Para cada perfil, lê a ação 21 com o deslocamento da forma ou a 3461 do estado 3421 dos gigantes. A tabela guarda a direção original de cada imagem, o ponto de repetição, eixo, duração e Clsn2. O índice tem 139 entradas com posição e tamanho em big endian. O CRC de cada registro comprimido é verificado antes de interpretar os campos.

Ao exportar, os pixels coincidentes são referenciados no próprio atlas do lutador. Gigantes usam o banco de corpo completo, que já contém as imagens de 3460. Os outros perfis usam o banco de poses, com índices absolutos válidos apenas para a combinação dos bancos verificados. O jogo carrega primeiro a geometria e depois o corpo. A correção dos pés do Mecha Naruto toma o eixo da caminhada de recuo já validada, sem consultar o corpo da luta anterior. Nenhuma leitura do disco é feita durante a troca de direção.

Em pastas novas, raw_actor.h procura a ação no AIR do próprio DEF e reutiliza a textura decodificada no banco privado de corpo. Para as formas com seletor de ação explícito vale a variável inicial do personagem. Na falta do recuo, a animação disponível de caminhada continua orientada na direção do deslocamento.

Em raw_forms.h o estado 190 tem precedência sobre o 191 no início da importação. A mesma escolha alimenta a inicialização, a arte e o som. A existência de 191 não autoriza seus VarSet na entrada padrão. Para o seletor de movimento var(11), o avaliador de MugenStateVM.h admite valores inteiros calculados com ifelse, inclusive aninhados. A expressão deve ser válida por inteiro e produzir um deslocamento entre zero e um milhão. A mudança não executa todos os desvios de entrada dependentes do rival, de aleatoriedade ou de paleta.

O movimento comum usa walk.back e a pose WALK_BACK. Um segundo toque para trás ainda passa pelo controlador de retreat.h se o perfil o possui. A pose do recuo comum não é a pose da esquiva. No salto direcional, jumpTravel conserva a velocidade horizontal inicial e o sentido no mundo. Um ataque, aterrissagem, dano ou dash encerra esse impulso. A leitura de comandos continua relativa ao adversário. O código não implementa todas as condições de todos os controladores VelSet.

# 0.39.25 | Efeitos de Zabuza

O exportador wave_tracks.py lê a ação 3250, o estado 2770 e os sprites do diretório G6_Zabuza. Usa a mesma rotação em torno do eixo que ride_tracks.py aplica à montaria de Jiraiya. A nova imagem substitui apenas a referência gráfica da onda na técnica 3000. O processo compara as caixas e os tempos dos 61 elementos, compacta o atlas e confere o resumo de cada técnica. A tabela de rotas e as outras dez técnicas permanecem equivalentes. A nova textura usa até 82 pixels no maior eixo, antes eram 70. A rotação é calculada durante a exportação.

Ao carregar o lutador 82, tech_runtime.h confere o registro de tech3925.bin e o CRC antes de abrir o atlas. O registro ocupa o mesmo buffer fixo usado pelos demais lutadores. Uma troca de dados entre pastas ou um fluxo corrompido impede o carregamento. O teste check_identity.sh substitui esse registro por outro fluxo válido e exige a recusa do perfil.

No desenho, view.c usa a idade local do auxiliar. Antes do tick 140, a fonte entra com peso 256. A partir desse quadro o peso vale 256 menos a idade. O fundo permanece com peso 256. O código de air_color.h multiplica as cores antes da soma saturada. A cobertura da borda só se aplica depois. A névoa 6577 usa seu próprio fator, controlado separadamente pelo jogador. O efeito defensivo, o tempo de vida e as colisões não leem essa configuração.

additive_rows.h expande cada linha de textura uma vez e agrupa trechos de quatro pixels alinhados. A PPU pula intervalos vazios e usa adição vetorial saturada em intervalos opacos. Nas bordas semitransparentes cada canal recebe a cobertura específica do pixel. O mapa de intervalos tem 640 bytes na pilha para 1280 colunas. Não há alocação dinâmica por quadro para esse processamento.

O leitor de menu.cfg aceita MBC4 de 36 bytes ou MBC5 de 37, valida tamanho, soma XOR, faixa das opções e as duas permutações de botões. Na leitura de MBC4 ele conserva as 15 opções e os dois controles e inicia a névoa no brilho integral. Salvar gera MBC5. Uma versão mais antiga do executável não lê esse formato.

# 0.39.24 | Apresentação do confronto e animações AIR

Enquanto READY está ativo, a rotina versus desenha a apresentação da 01.13 e o controle permite voltar. No fim das 120 atualizações, start_match prepara os jogadores e a imagem do mapa em uma chamada e só publica FIGHT após a validação. O reinício da luta reutiliza o cenário residente. Um arquivo inválido devolve o jogador à seleção e libera os dados parciais. O jogo não grava loading.txt nem altera o sorteio. Os bancos consolidados da 01.22 e os dois registros da 01.23 continuam sendo validados pelos mesmos CRCs.

O importador conserva o índice de LoopStart em cada pose de movimento e em cada animação básica do jogador. Quadros finais de duração negativa permanecem no último elemento de poses repetitivas. Os ataques conservam o encerramento de estado. A névoa da ação 6577 usa os oito elementos iniciais uma vez por instância. O auxiliar 991 e o Explod possuem idades distintas. Cada repetição continua do elemento 9 até o 30.

No SFF2, o último registro de cada par grupo e imagem tem prioridade na consulta por nome, seguindo o exportador deste projeto. Vínculos numéricos continuam apontando para o registro exato. A leitura de PNG indexado desfaz os filtros em bytes antes de expandir índices de 1, 2 ou 4 bits de trás para a frente. As imagens indexadas maiores que o buffer RGBA passam direto do plano de índices para o recorte visível no atlas do jogador, dentro do limite de cinco milhões de pixels. A renderização aditiva ignora margens sem contribuição de cor antes de processar as repetições verticais.

## Histórico técnico

# 0.39.23 | Estados da montaria de Jiraiya

O exportador ride_tracks.py consulta a pasta G6_Jiraiya e confere os três comandos do estado 3001 em Jiraiya.cmd. Os estados 504, 3008, 3009 e 3010 entram no registro 47. A geração verifica que as técnicas antigas permanecem no registro. O loader usa tech3923.bin e cues3923.bin apenas para esse índice, com CRC próprio para cada registro. As demais posições usam os bancos da 01.22. Os dois arquivos novos fazem parte tanto do patch quanto do pacote completo.

A cada atualização da montaria, ride_input consulta player_motion na orientação do Gamaken antes dos ataques simples. O custo é verificado antes do débito. Em 504, o ganho é de dez unidades por atualização até 3.000. O ataque de fogo usa o auxiliar 3350 e a proteção 3510. Em 3009, as entidades 431 e 432 têm relógios e coordenadas próprios. A gravidade continua depois que o estado principal termina. Em 3010, a execução passa à sequência de captura e volta ao chão. A reutilização de uma entidade limpa os dados de vida da montaria anterior.

Os estados e efeitos são compilados para o formato do port. A rotação de AngleDraw é aplicada à arte durante a exportação, mantendo as caixas AIR no seu sistema de coordenadas. Essa adaptação é específica do conteúdo fornecido. A compilação de CNS arbitrário diretamente no console ainda tem cobertura limitada.

# 0.39.22 | Entrada na luta

A etapa offline em ps3/consolidate.py lê uma árvore instalada da 01.21 ou 01.22. Ela escolhe o fluxo zlib cujo CRC coincide com a posição em bank_ids.h, confere a descompressão e copia os bytes comprimidos sem alterar a técnica. Os 139 registros de cada banco incluem 134 lutadores e cinco entradas de formas. O manifesto SHA-256 limita a distribuição aos 1.002 arquivos de dados da versão. A instalação do jogador recebe tudo preparado.

A PPU consulta diretamente tech.bin e cues.bin. Arquivos tech39*.bin e cues39*.bin residuais de instalações anteriores não participam dessa busca. As tabelas de impacto, janelas, recuo, poses, nomes e comandos continuam com verificação independente. Os diretórios de personagens e mapas externos continuam separados.

A sequência READY dura 120 atualizações do menu, além da espera por I/O e descompressão. As cinco fases são câmera, jogador 1, jogador 2, cenário e introdução. Cada fase de lutador divide 24 atualizações em oito operações. A seleção resolvida e o próximo índice ficam no Menu. A rotina não conserva arquivos abertos nem endereços do espaço temporário entre operações. Um salto de etapa é recusado. O botão de voltar, o áudio e a tela são atualizados entre leituras. Transformações e substituições de equipe chamam a mesma sequência em modo síncrono.

O jogo só muda para FIGHT após a preparação dos dois atores e do mapa. Voltar ou receber erro libera a cena e limpa a luta parcial. A tela informa o recurso ou a etapa de erro. As leituras individuais e a decodificação do mapa ainda são síncronas. Não há cancelamento de uma chamada de disco bloqueada no sistema operacional.

# 0.39.21 | Invocação, montaria e névoa

O exportador mist_tracks.py lê a instalação 01.20 e os arquivos do PC. A nova camada contém os perfis 47 e 82. Cada registro inclui as técnicas anteriores daquele perfil. O verificador compara hashes após a reorganização do atlas. Os demais índices continuam buscando a camada anterior. O movimento 3000 do Zabuza recebe a rotação constante durante a exportação. Os retângulos de colisão mantêm as coordenadas do AIR.

## Ciclos independentes

- A invocação de Jiraiya ocupa uma posição do conjunto de auxiliares da partida. A entrada marcada pelo exportador mantém sua própria vida, direção, estado e relógio. O projétil da montaria recebe o identificador do invocador mesmo se o jogador já estiver em outro estado.
- R3 corresponde ao comando s. A montagem depende de posição horizontal, salto, estado do auxiliar e contato com o chão. O usuário controla a montaria pelos estados 3001, 3005, 3006 e 3007. O fim de round limpa auxiliares e montaria.
- A névoa guarda a posição da invocação, expande durante a vida de 991 e passa ao efeito fixo da tela. A vida de 1550 é independente da animação do lutador. A esquiva passa pelo teste de contato antes de substituir a reação ao golpe.
- O importador de pastas mantém as chaves de técnicas diretas de 34 a 57. Os estados internos de névoa e montaria usam 64 a 70 e não aparecem como golpes independentes na lista.
- A soma de cores com cobertura parcial satura antes da interpolação. O teste de cor compara a operação otimizada com a referência em 16.777.216 combinações. O escurecimento do cenário usa subtração saturada AltiVec no PPU.

As implementações traduzem os estados específicos verificados nos arquivos fornecidos. O conjunto de controladores MUGEN suportados ainda é limitado.

# 0.39.20 | Auxiliares e finalizações

O exportador finish_tracks.py lê os arquivos dos perfis 47, 48, 82 e 93. A tabela tech3920.bin contém somente esses registros, incorporando suas técnicas anteriores. Antes da escrita, o exportador compara os dados de cada técnica já presente. A seleção usa a tabela mais nova disponível para aquele índice. bank_ids.h protege os vínculos de comandos, sprites, estados e áudio. A atualização não reescreve os arquivos do PC.

O estado 18100 do Sennin usa uma janela de 700 ticks para o corpo. Os auxiliares de 103 ticks usam 11 posições por sentido a cada 10 ticks. Cada nova geração zera os marcadores de contato da posição reutilizada. A transição para 18190 exige que o alvo esteja em reação e que haja chakra suficiente. O controle manual testa os botões mantidos. A saída expirada ignora a segunda parte. A saída da finalização reaproveita o recuo 2070.

O estado aéreo 2620 só entra pela rota interna de 2610. O auxiliar 2625 fixa a origem de 2628 no contato. A posição do oponente acompanha o auxiliar durante o vínculo. A rota terrestre de 2420 tem verificações separadas para contato e expiração do auxiliar. A lista de pausa exibe a condição adicional.

O estado 1550 ancora o pântano na posição do alvo. A contagem de 1551 começa após a pausa do alvo. O auxiliar 2770 usa uma âncora orientada pela tela, independente do sentido de P1. A janela periódica mede a idade do auxiliar. Os eventos usam os vetores já alocados por lutador, com limite de 128 trilhas por técnica. A animação auxiliar continua limitada a 480 ticks.

# 0.39.19 | Paletas e continuidade de estados

O leitor SFF2 segue os links apenas para localizar os índices de cor, o formato e as dimensões. O registro solicitado determina a paleta e o eixo. O importador em C e o gerador Python usam a mesma regra. A auditoria compara a interpretação antiga e a atual por referência presente no AIR. O teste check_linked.py lê os pixels já instalados.

A seleção de forma do Jiraiya Sennin segue o valor inicial de var(2). O compilador extrai os inícios do CMD e expande as transições do CNS. As rotas com origem zero substituem os inícios da forma comum na lista de golpes. Na luta, cada continuação exige contato e o botão autorizado. A validação aérea acompanha também a continuação imediata de um início aéreo.

A geração dos especiais interpreta blocos específicos de PosAdd com dois trigger1, a parada por distância, janelas de VelSet e repetições de ChangeAnim condicionadas ao estado de um auxiliar. O runtime verifica os limites das operações antes de aceitá-las. O port ainda trabalha com trilhas compiladas para o elenco base.

Para o Obito Rikudou, linked_routes.py só transporta a posição quando o auxiliar com física N já tem velocidade zero no primeiro quadro ativo. Ele verifica a mudança por Root,StateNo, integra os VelSet até a parada e associa os contatos seguintes ao novo estado. A compactação elimina dados sem referência e compara o hash lógico de cada golpe antigo antes e depois. O espaço para texturas e sons de técnicas continua limitado a 9.000.000 bytes por lutador. O custo de cada luta depende apenas dos perfis selecionados.

O patch troca quatro corpos e os bancos de guia e recuo, adiciona duas tabelas esparsas e atualiza o executável. A busca testa 3919 antes de 3918 e valida o CRC esperado para cada perfil. A base completa e as versões anteriores continuam necessárias.

# 0.39.18 | Aparência inicial e ataques por auxiliares

O compilador confere a pasta, a família AIR e a condição inicial do estado negativo antes de aplicar um perfil revisado. appearance.py separa o deslocamento de movimento, a reação ao dano e a entrada. add_costumes.py gera os corpos e as tabelas de movimento, recuo e entrada. Mantém os registros comprimidos dos demais perfis. O manifesto de 134 pastas está em costumes.tsv.

O gerador costume_tracks.py reaproveita os estados, os sons e as caixas das técnicas já instaladas. Nas mudanças de uniforme confirmadas, troca os pixels e o eixo de cada quadro compatível. As durações dos golpes anteriormente compilados são preservadas. A atualização não regrava os arquivos de PC.

Quando o CMD da forma determina que o ataque pertence a um auxiliar, o registro com origem zero identifica a entrada por botão. O destino é um estado compilado do CNS. A máscara de botões e a condição de solo ou ar se aplicam antes de consultar as continuações. Os demais registros exigem contato do auxiliar indicado. A atualização usa o mesmo espaço de técnicas, áudio e poses reservado no executável anterior.

# 0.39.17 | Duração dos auxiliares e confirmação de acerto

A partir do manifesto 3916, add_helpers.py localiza cada estado na pasta do respectivo DEF. A seleção de estados para este patch é explícita. O compilador verifica a origem, o comando e o espaço antes de unir o novo registro ao banco anterior. O perfil 136 é a forma de Hagoromo. Não é uma célula extra na seleção. O carregamento verifica o identificador do perfil antes de utilizar os recursos e recua para bancos anteriores nas posições vazias do patch.

helper_timing.py acompanha ChangeState até DestroySelf. Rejeita ciclos e limita a visita a oito estados. Para NumHelper igual a zero, considera os nascimentos até o primeiro instante permitido em que nenhum auxiliar permanece ativo. As três ondas começam nos ticks 30, 95 e 160. Cada uma dura 120 + 22 ticks. O estado termina em 302. O renderizador usa a redução de escala vertical do AngleDraw quando reconhecida.

O combate registra qual auxiliar atingiu o alvo. As transições distinguem o instante exato de um tempo mínimo e verificam contato antes de abrir a continuação. A lista na pausa mostra os destinos associados à rota. test_helper_paths.c percorre os dois sentidos usando os arquivos da instalação e o ciclo de atualização do combate. A cobertura de extração continua restrita aos padrões identificados.

# 0.39.16 | Do salto ao impacto

A compilação usa o DEF da pasta original e os estados CNS, comandos CMD, quadros AIR, imagens SFF e amostras SND já referenciados. add_landings.py seleciona dez raízes auditadas na lista de pendências. A geração exige um comando reconhecido ou uma transição anterior real. Exige também ChangeState com condição de altura, lançamento por VelSet e PosSet em zero no destino. O binário usa a mesma estrutura Part e o mesmo espaço reservado em Book.

O primeiro estado controla o salto. A gravidade vem do perfil. O teste de altura ocorre na descida antes de integrar o próximo deslocamento. Uma transição inicia o relógio do estado de impacto e zera a coordenada e a velocidade verticais. O limite de 120 ticks protege contra trajetória sem saída. O teste nativo exige que cada pouso aconteça antes desse limite. A colisão usa os retângulos do quadro AIR ativo. PlayerPush desativado libera sobreposição sem retirar os limites laterais.

As rotas partem do corpo ativo no pouso e respeitam MoveHit ou MoveContact. O custo de entrada pode diferir da alteração de energia que o CNS aplica. A interface mostra os dois valores quando necessário.

O carregamento confere o CRC do registro escolhido antes da descompressão. A geração verifica o conteúdo das técnicas anteriores independentemente dos deslocamentos do atlas. A tabela de áudio pode crescer sem deslocar o prefixo original. Quando a tabela de impactos possui áudio próprio, o tamanho base ainda precisa coincidir exatamente. O teste de identidade troca registros entre perfis de propósito para verificar a rejeição.

# 0.39.15 | Da seleção ao primeiro quadro

A tela READY mantém cinco etapas de 24 quadros. main.c apresenta cada etapa antes de executar a leitura correspondente e consulta o controle entre leituras. A preparação de câmera também inicializa a partida. P1 e P2 ocupam estruturas separadas. prepare_stage só usa a área temporária depois que ambos terminam. LOAD_START publica FIGHT, que aciona áudio e primeiro quadro. O próximo round reaproveita o cenário. Nenhuma leitura bloqueante individual pode ser interrompida no meio.

O estado de erro fica visível na seleção. O erro identifica câmera, imagem ou lado e grupo de arquivos do lutador. A saída descarta o estado da partida e o cache visual. O registro loading.txt guarda o resultado para testes automáticos. Na 01.15, a etapa em andamento é mostrada diretamente na tela. O arquivo deixou de ser uma fonte confiável para diagnosticar um congelamento no meio da leitura.

Os seis padrões direcionais de cada perfil original e a janela F,F são lidos do CMD apontado pelo DEF e deduplicados em pc_inputs.h. Os perfis usam a área de comandos do próprio ator. O leitor de pastas mantém precedência para conteúdo novo. A rotina player_motion encaminha o comando ao banco de técnicas existente, que ainda aplica energia, condição de contato e janelas de cancelamento. Os atalhos de combinação de botões e os comandos de agachar são separados dessas seis sequências.

O leitor de áudio só reutiliza amostras com o mesmo comprimento e deslocamento no mesmo banco aberto para o ator atual. O ganho e os cursores permanecem individuais. A verificação test_voices.c compara cada referência com a leitura direta.

## Histórico

# 0.39.14 | Importação de formas e cenários do PC

O cache identifica os arquivos completos antes de usar um dos 134 perfis. Uma alteração no DEF ou nas dependências aciona o leitor de pasta. O catálogo mantém 134 lutadores por página e limita os cenários a 48. Apenas a seleção ativa entra no carregamento de AIR, SFF e SND. Os originais permanecem em modo de leitura.

## Da pasta ao controle

1. `raw_actor.h` e `raw_forms.h` coletam até 64 atribuições inteiras literais de inicialização em -3, -2 e 190 ou 191. A avaliação simula a entrada e o primeiro instante em pé. As variáveis pertencem ao ator. A escolha da animação usa os deslocamentos declarados nos estados e no arquivo compartilhado. Esta etapa não simula uma introdução inteira.
2. `MugenCombatAnalyzer.h` cria uma ligação para cada comando positivo de uma condição, preservando a expressão completa. Se o destino é a escolha literal entre ar e solo, cria duas ligações com condições excludentes. Há até 384 regras e 192 comandos por ator.
3. `MugenStateVM.h` interpreta expressões inteiras com profundidade limitada, intervalos abertos e fechados, IfElse, Abs, Min e Max. Acesso a sysvar é limitado aos cinco índices inteiros. NumPartner vale zero nos combates de um ator por lado. Scripts de troca simultânea e escritas de sysvar não estão implementados. O interpretador rejeita sintaxe desconhecida.
4. `raw_tech.h` codifica o corpo e um Helper com BindToRoot no mesmo banco de quadros. Para a configuração suportada, o Helper começa na origem do pai, se liga à posição explícita e ativa a colisão entre os dois StateTypeSet. Falha em qualquer trilha descarta a operação. O caso de teste é 2200 e 2205. Os efeitos de saída após a mudança para 2206 ainda não são reproduzidos.
5. `raw_overlay.h` identifica Explod aditivo vinculado a P1, com duração e vínculo indefinidos, prioridade superior e um identificador protegido por NumExplod. `bound_layer.h` desenha o AIR na escala declarada, com relógio e LoopStart próprios. O atlas é o do lutador. A troca de estado interrompe o desenho da camada anterior. Cada pose ou ataque normal tem uma camada de até 24 quadros. O leitor mantém até 96 regras visuais durante a carga.

## Fluxo de carregamento e recuperação

A transição READY lê câmera, P1, P2 e imagem antes de atualizar o áudio e desenhar o primeiro quadro de luta. A função fight_checkpoint fecha loading.txt após cada gravação. Ela guarda os índices sorteados e a etapa atual. A checagem funciona mesmo se o usuário não souber quais personagens o modo Random resolveu. Falhas detectadas retornam a STAGE com os lutadores selecionados. O arquivo startup.txt informa a etapa anterior à entrada no menu.

O leitor JPEG toma emprestada a área plane depois que os dois lutadores terminam de usar o SFF. A imagem vira o panorama de 1920×1080 antes de liberar essa área. As cargas de casts e entradas também compartilham os buffers temporários, sem leituras concorrentes. O atlas sparks.gz de 15.828.244 bytes tem reserva de 16.000.000. A soma de capacidades de buffers físicos no RSX não se altera. O fluxo ainda executa leituras síncronas do HDD.

## Cenário e custo

O decodificador PCX de SFF1 processa pares RLE mesmo quando o marcador e a cor caem em blocos diferentes de 64 KiB. Ele descarta o preenchimento no fim da linha. Para imagens grandes conserva índices de paleta nos 10 MiB de plane e depois nos 5 MiB de packed, reservando o primeiro bloco para entrada. Índices de um cenário são consumidos antes da próxima decodificação. Não há um segundo panorama em RGBA para essa operação.

O primeiro plano agrupa amostras contíguas que leem a mesma coordenada e recorta bordas sem repetição. O teste de referência compara os 921.600 pixels depois de cada uma das 48 composições. O custo de mistura ainda depende da área visível de cada camada.

# 0.39.13 | Invocações com estados próprios

O gerador add_summons.py usa oito registros de diagnóstico de summons.tsv para encontrar técnicas antes rejeitadas. O arquivo delimita a atualização dos bancos instalados. A descoberta de pastas no console continua independente. O processo lê os arquivos do DirectX em modo de leitura, recompila uma técnica de cada vez e reloca os índices de AIR, pixels e áudio ao anexá-la. O verificador compara a assinatura dos comandos existentes, inclusive caixas, eixos e pixels, e verifica as amostras anteriores. Um comando com chave já ocupada interrompe a geração.

summon_rules.py extrai horários de Helper, índice inicial de ChangeAnim, estados de saída, alternativas de Random, condição de distância, freio e ParentVarSet. O ramo de entrada escolhe a próxima ação pela condição do autor. Os campos near e far da entrada guardam a escolha aleatória quando existe, period guarda a vida inicial e rx, ry e rv do estado parado codificam distância de caminhada, probabilidade e o instante de parada. Em ASSIST, rv guarda o limite de ataque. Os demais tipos de trilha mantêm o significado anterior.

Cada instância ocupa uma das 40 posições por lado. A colisão e o desenho usam o mesmo referencial. O estado de reação impede que múltiplas caixas da mesma colisão descontem vida repetidamente. O fim de round zera as instâncias. A reprodução de amostras opcionais usa uma sequência pseudoaleatória separada da escolha de movimentos. O custo de carregar a tabela se limita aos lutadores selecionados.

Os arquivos tech3913.bin e cues3913.bin têm índices esparsos por perfil com validação de CRC. O pacote também atualiza guide.bin para listar os novos comandos durante a pausa. O suporte a estas famílias de helpers foi implementado na compilação dos bancos da base. O importador CNS direto ainda não interpreta todas essas transições.

# 0.39.12 | Vários impactos por estado

O gerador element_hits.py lê os estados das trilhas em tech3910.tsv, reutiliza os recursos de cada pasta e compila os HitDef com condições AnimElem explícitas, inclusive alternativas com || ou grupos de trigger consecutivos. Cada par estado e elemento precisa ser único. Os registros de windows3912.bin usam inteiros big-endian, compressão zlib e CRC individual. A tabela de índices preserva as 139 posições anteriores. Só nove registros contêm dados. O áudio PCM existente é reutilizado por posição e tamanho. Somente amostras ausentes são anexadas.

window_runtime.h carrega os dados após a validação de sons e impactos. Cada Book possui até 64 ativações ordenadas. A consulta binária encontra o elemento mais recente do estado. Cada trilha consome uma ativação por contato e uma nova ativação pode rearmar o golpe. A falta de colisão mantém a ativação disponível enquanto a trilha permitir. A câmera e os comandos continuam no caminho anterior. O custo por passo não inclui leitura de arquivos nem alocação da tabela.

contact_follow.py extrai um subconjunto de TargetState, P2StateNo, VelSet, ChangeState, LifeAdd e SelfState. contact_runtime.h calcula a saída por distância, borda ou relógio. O motor limpa o rebote ao interromper a reação e ao concluir o round. Os dois emissores por jogador usam os limites de tempo e as animações locais do helper compatível. Apenas contato sem guarda ativa as faíscas sobre o alvo.

O leitor de pastas raw_windows.h valida números inteiros e aceita até quatro grupos alternativos, com elementos de 1 a 64 e limite adicional da animação lida. Rejeita a tabela inteira da técnica diante de condições ambíguas, referências fora da animação ou gatilhos incompatíveis. O caminho anterior continua disponível e o contador de regras ignoradas registra a limitação. Os pares SND são locais à pasta e a resolução ocorre na etapa de áudio. A falta de SND não deixa índices de grupo sendo interpretados como offsets.

Os testes check_windows.sh e check_motion.sh com argumento windows exercitam o leitor, os bancos, o controle e a simulação. compare_windows.py compara chaves de cenário, entrada e saída de cada técnica, incluindo perdas de dano. Consulte RELATORIO.md para o alcance e os resultados.

# 0.39.11 | Reação ao golpe e efeitos de contato

O compilador impact_bank.py usa os estados de movimento das tabelas m e os IDs das trilhas de tech3910.tsv. Para cada perfil, resolve as dependências do DEF, consulta os controles de HitDef e Explod e grava somente os estados com regras utilizáveis. Cada registro comprimido tem CRC próprio. O leitor valida o perfil, tamanhos, sequências de quadros e limites de pixels antes de publicar as regras. Os índices e durações são big-endian.

A simulação avalia Clsn1 contra Clsn2. Para HitDef incondicional com o mesmo seletor temporal de queda nas velocidades aérea e terrestre, permite novo contato no próximo tick ativo da trilha. A defesa processa a pausa própria e a do alvo. PalFX pertence à vítima. Uma faísca de defesa usa a frente da vítima e a altura da origem do golpe. Um Explod vinculado a P2 segue o eixo da vítima, com limite de uma instância por ID local. A tabela de seno inteira evita trigonometria por pixel.

O motor reutiliza os buffers de descompressão e mantém até 2 MiB de pixels, 128 regras, 512 elementos AIR e oito instâncias de impacto por jogador. A entrada de um personagem limpa as regras e a cor anterior. O encerramento do round invalida as instâncias e a cor. O leitor direto de CNS aceita vetores literais e sinaliza expressões não suportadas. Ele não consulta as texturas de outra pasta.

O módulo capture_pose.py verifica os seletores de ChangeAnim, AngleDraw e SelfState da vítima e associa o TargetBind ao helper da captura. A estrutura do perfil mantém o relógio do atacante separado dos dados da vítima. A função captured_pose consulta o mesmo elemento de AIR na colisão e na renderização.

O reparo restore_hurt.py identifica lacunas no índice HURT da base. Usa o AIR declarado e a primeira entrada do SFF para uma chave repetida. Insere os metadados da ação 5000 e anexa os pixels, mantendo todos os registros e pixels anteriores. A impressão do corpo é recalculada por bank_ids.py. A revisão não implementa toda a seleção de variantes de GetHitVar.

# 0.39.10 | Efeitos vinculados e colisões por quadro

A seleção consulta os registros big-endian de tech3910.bin e cues3910.bin antes dos bancos 393 e dos bancos da base. A tabela gerada por bank_ids.py contém apenas uma impressão CRC esperada por perfil e recurso. Um registro ausente pode usar uma versão anterior somente quando o conteúdo confere. Os dois novos arquivos contêm cinco perfis, com 139 entradas de índice. O carregador reutiliza os buffers de descompressão por lutador. Os 134 slots, os cinco índices de formas e as pastas de importação continuam independentes.

O compilador lê a forma inicial do pai e resolve seletores numéricos de var(2) em helpers vinculados. A animação de colisão continua no seu próprio eixo. O efeito aditivo usa escala, ângulo e origem do SFF, com reutilização das fases de rotação. A compilação ocorre fora da luta. O console percorre o banco resultante sem rotacionar bitmaps na CPU a cada quadro.

O evento PULSE usa o tempo do pai para trocar o impulso, a queda e a pausa da vítima. A pausa do helper de colisão deixa o pai e a imagem vinculada em movimento. MISS verifica o contador do helper na janela de saída antecipada. Uma defesa conta como contato nessa verificação. BODY_MIN aplica PosAdd somente se P2BodyDist satisfizer o mínimo. WINDOW limita os períodos de um HitDef temporizado e aplica Pause em MoveHit. A duração visual do helper pode ultrapassar a janela de ataque.

O AIR de técnicas suporta 64 caixas de ataque e 64 de defesa. A leitura verifica os limites do bloco antes de copiar coordenadas. A reserva local de Clsn1 passa de 256 para 1.024 bytes em cada função de consulta. Os limites de 9.000.000 bytes de arte e 3.000.000 bytes de eventos por banco continuam iguais. O leitor de pastas inéditas ainda tem suporte menor que o compilador. Esta atualização cobre os perfis indicados em gains3910.tsv.

# 0.39.9 | Correspondência de pastas e recuo com dois efeitos

O índice profiles.bin identifica a definição e o conjunto de recursos locais, incluindo pal1 e stcommon. O empacotamento anterior deixava os ACT fora da extração. Agora a extração preserva esses arquivos e inclui o common1.cns da pasta data do PC. O leitor procura primeiro um estado na pasta do lutador, depois em data/ e por último o common1.cns incluído em pc399/. Assim uma instalação não sobrescreve o arquivo compartilhado do usuário. Ao selecionar um DEF que confere por inteiro, enter usa o perfil pré-processado do próprio personagem. Alterações de conteúdo impedem a reutilização e mantêm o caminho de importação local. A correspondência não certifica que o compilador do perfil implementou todo o script.

O formato de retreat.bin usa 22 inteiros de 32 bits big-endian no cabeçalho descompactado de cada registro. Os dois efeitos têm relógios separados, deslocamentos próprios e variação horizontal por estado aéreo. O compilador aceita padrões específicos de AngleDraw com escala e rotação lineares, tempo limitado por DestroySelf e mistura aditiva ou subtrativa. Ele pré-calcula os quadros com o sprite e eixo da própria pasta. O jogo usa o buffer de poses do personagem. Os recuos com PosAdd aplicam o deslocamento uma vez. Os impulsos definidos por AnimElem usam os tempos do AIR. O verificador compara os 364 ensaios anteriores e os 60 adicionais sem confundir descoberta de um perfil com execução de todos os seus golpes.

# 0.39.8 | Identidade dos perfis, recuo e cenários

1. A seleção mantém 134 posições iniciais na ordem de data/selectHD.def. O índice da pasta importada e o número de uma forma são espaços diferentes. bank_ids.py associa as linhas de slots e tech397.tsv ao CRC32 de cada registro instalado. Para as técnicas e efeitos escolhe o registro incremental quando há dados. Os números de 134 a 137 na tabela de formas pertencem ao perfil 117, e o número 138 ao perfil 110. A rotina switch_bank verifica o dono antes de limpar a tabela. A posição de Tobi recebe tratamento separado. A verificação de conteúdo detecta trocas em relação à referência da compilação. Não autentica a origem artística nem identifica trocas já contidas nessa referência.
2. retreat.py segue o comando BB, o destino ChangeState, os eventos do CNS, as sequências AIR e os recursos SFF e SND. Aceita dois padrões de deslocamento. Um recupera controle com CtrlSet e resolve a queda pela posição vertical. O outro temporiza o impulso pelo elemento AIR e usa atrito. O conversor verifica o espaço restante para pixels. O arquivo retreat.bin tem 134 entradas de 12 bytes em big-endian, com deslocamento, tamanho e CRC32. Uma entrada vazia indica que o perfil não ganhou recuo. A explicação está em retreat398.tsv no ZIP do fonte.
3. stance.h abre somente a entrada escolhida e anexa as poses e o efeito ao buffer do lutador. retreat.h separa o intervalo entre toques da idade da animação. Cada jogador guarda direção, deslocamento fracionário, velocidade, efeito e áudio. O renderizador preserva a orientação do efeito no ponto de partida ou acompanha o lutador conforme o vínculo suportado. A colisão usa Clsn2 do quadro de recuo, inclusive se vazio. A saída por dano ou KO encerra o recuo e o efeito.
4. O motor registra as coordenadas de criação de cada parte voadora. A função de colisão e o desenho compartilham essa origem. A cópia independente continua a integrar os eventos VelSet no tempo local se o criador já saiu do golpe. O teste de trajetória e o de comandos completos cobrem situações diferentes.
5. Os 29 cenários pré-processados continuam separados dos DEF adicionais. Os dois cenários novos seguem o leitor local da pasta stages/PC398. O fundo é composto uma vez ao carregar. Há limites para planos com animação independente. camera.h restringe as linhas amostradas à área útil. O catálogo permanece limitado a 48 mapas ao todo. A seleção de palco não altera as páginas de lutadores.

Veja [testes e limites](RELATORIO.md) e [compilação](https://github.com/hunter007891-cpu/Naruto-mugen/blob/revisao-cns/ps3/README.md).

# 0.39.7 | Capturas, saltos e sons

O processo de compilação incremental em ps3/extend_patch.py mantém os registros dos perfis sem mudanças. Para as pastas recalculadas, verifica as técnicas anteriores e compara o número de ocorrências de cada evento. Se os efeitos não couberem, tenta reduzir a resolução interna de textura sem mudar as coordenadas de colisão. A compilação falha se continuar faltando um evento anterior. O PS3 abre os bancos pela tabela de offsets em big-endian. O pacote permanece compatível com NMBC00039.

- ps3/capture_states.py analisa o estado inicial, os estados de P1 e P2 vinculados por HitDef, a duração do fundo, os Explod e as condições de saída. A cena exige fundo de duração definida e sinalizadores de música e HUD. A interpretação é parcial. Um estado sem as condições reconhecidas fica fora dessa rota.
- ps3/techniques.py compila o tempo de espera pelo helper, o quadro AIR mantido, a velocidade de lançamento, o limite de altura e a transição da aterrissagem. O motor lê a posição real durante a simulação. O limite defensivo da fase aérea é 120 ticks.
- ps3/tech.h e ps3/branch_runtime.h controlam o vínculo, o dano atrasado, o custo e o retorno. A identificação da cena requer vínculo ativo e fundo dentro da janela. ps3/view.c salva câmera, centro e chão, desenha fundo, vítima e efeitos e restaura os valores. O fundo cobre a tela conservando a proporção, com possível corte nas bordas. ps3/sound.c baixa a música a zero durante a cena e mantém os efeitos ativos.
- ps3/raw_actor.h trata as pastas adicionais no console. PlaySnd admite grupos literais alternativos e TimeMod com limite explícito, até 96 eventos por controlador e horizonte de 480 ticks. A validação ocorre antes de inserir os eventos. Condições complexas fora desse subconjunto podem ficar sem reprodução. Os novos estados pré-compilados não equivalem a suporte universal a essas cenas em qualquer pasta.
- ps3/check_motion.sh em modo captures testa os comandos pela entrada de jogo. ps3/check_inputs.py confere contra a varredura de estados, exige o elenco inteiro e calcula divergências por sentido. ps3/audit_pending.py relaciona os casos restantes com o trecho de trigger1 e o destino encontrado. O resumo de um trigger isolado não prova uma transição.

# 0.39.6 | Duração de efeitos e consumo de chakra

O compilador separa a duração do desenho AIR da permanência do Explod da captura. Quando existe RemoveExplod temporizado do mesmo ID, o efeito passivo pode repetir o ciclo até o instante declarado. O campo near da parte visual guarda o período. A função art_tick só aplica o ciclo ao desenho. Colisões e tempos de execução continuam no relógio da técnica.

O custo total continua sendo o requisito de entrada. Se as parcelas negativas dos dois StateDefs somam o custo declarado, o compilador emite DEFER_COST_OP. O início desconta a primeira parcela. A segunda só é cobrada no início do estado de confirmação. O leitor rejeita parcelas repetidas e valores inválidos. VICTIM_POWER_OP aplica o PowerAdd negativo do estado da vítima apenas durante a captura. Um bloqueio já ativo, um erro de alcance ou o fim do vínculo impedem novos descontos.

O manifesto do lote de técnicas continua manifest395.tsv. Os relatórios e resultados da versão 01.06 usam o sufixo 396. As correções dos efeitos temporizados e do custo dividido desta revisão são do compilador da base. O importador direto de pastas ainda não interpreta esses padrões completos.

# 0.39.5 | Colisões e efeitos

- O código de importação direta em raw_actor.h e raw_tech.h distingue reativações literais por TimeMod e por elementos AIR alternativos. O relógio começa na ação. Cada janela só aceita um contato. Não deslocamos o próximo disparo se o primeiro acerto ocorreu tarde. As referências repetidas aos pixels SFF usam a mesma cópia no lutador carregado.
- No compilador de bancos, branch_tracks.py separa HitOverride, que responde ao contato com Clsn2, de ReversalDef, que intercepta Clsn1. O motor aplica as restrições reconhecidas de tempo, distância e tipo. Para Kurenai e Killer Bee, o ajuste de P2BodyDist usa as larguras dos dois lutadores e os limites do cenário.
- Depois de uma captura bem-sucedida, o motor lê os eventos temporizados de TargetBind, LifeAdd e liberação do alvo. Um erro de alcance não arma a sequência. O dano não letal respeita o mínimo de um ponto. As operações ficam em partes limitadas da técnica, sem alocação por quadro.
- Em tech_runtime.h, o projétil móvel com continuação no impacto ganha posição, lado, idade e histórico de acertos próprios ao nascer. O sinal released evita renderizar ou aplicar a mesma colisão duas vezes. Os outros projéteis elegíveis se separam na recuperação da ação. test_flight.c e test_import.c exercitam esses caminhos.
- O patch cumulativo usa tech395.tsv, gains395.tsv e manifest395.tsv para auditoria. Os nomes binários permanecem compatíveis com a base. O catálogo da seleção e o leitor de pastas funcionam sem os TSV no console.

# 0.39.4 | Carregamento, luta e testes

## Sequências condicionais

O compilador em `branch_tracks.py` reconhece padrões nos controladores originais e emite operações temporizadas em partes invisíveis de cada técnica. As operações compartilham o limite de partes e passam pela validação de `tech.h` e `branch_runtime.h`. O interpretador trabalha com os dois lutadores já carregados, sem leitura de texto ou alocação a cada quadro. As condições suportadas incluem contato, estado de origem, soltura do botão e janelas de resposta física.

- Um projétil de dano zero pode confirmar o contato. A continuação que exige acerto consulta o resultado guardado para aquele estado. Os deslocamentos relativos usam a posição do adversário e os limites da fase.
- A resposta física exige a janela do ReversalDef e interseção das caixas Clsn1. No fim da janela sem disparo, o personagem volta ao controle normal.
- Para as cargas reconhecidas, a quantidade de quadros segurando o botão escolhe o ramo. A cura usa LifeAdd com teto na vida máxima. Na pasta direta, o leitor aceita cura temporizada simples e rejeita a cura quando a condição excede o suporte.
- Os novos caminhos de perseguição dos helpers podem avançar até a próxima animação de forma independente. O código de eventos e a memória da técnica pertencem ao lutador que iniciou a sequência.

O reconhecimento de padrões cobre um subconjunto da linguagem. Os bancos incrementais carregam os casos mais complexos comprovados na base. A cópia direta para chars/ não executa o compilador Python nem exige conversão do usuário. Sua cobertura de expressões, helpers e transições é menor.

## Caminho dos dados do patch

1. O compilador de perfis da base lê CMD, CNS, AIR, SFF e SND. Em `patch_banks.py` uma revisão só entra quando mantém as chaves de estado e comando antes aceitas e acrescenta pelo menos uma. As chaves da 0.39.3 são verificadas por perfil. Os relatórios atuais ficam em tech394.tsv e gains394.tsv. Os quatro caminhos antes adiados passaram pelo teste de simulação.
2. Cada um dos dois bancos incrementais começa com 139 pares de posição e tamanho em big-endian. Cada registro zlib representa um perfil completo, pois seus quadros e sons usam posições locais. Isso permite manter tech.bin e cues.bin para os demais. A leitura reaproveita os buffers de descompressão. O descritor é fechado depois da leitura. O teto do banco de eventos passa de 2.400.000 para 3.000.000 bytes por jogador, mais 1,2 MB para o par em XDR. Não há cópia desses bancos completos no RSX.
3. Durante a luta, o corpo acompanha a linha de tempo da técnica. Os clones independentes do Barrage usam o contador próprio e suas pausas de impacto para imagem, áudio e colisão. O avanço por distância não pula os mesmos quadros nos clones.
4. Um HitDef de captura requer contato. No acerto, a entrada p1stateno ativa a continuação, que executa os deslocamentos literais de TargetBind nos elementos AIR. No erro a continuação termina sem puxar. A troca de ação cancela a captura. Os efeitos de paralisia reconhecidos usam a pausa ou o tempo de saída do estado de destino. Não se emula todo o estado personalizado do adversário.
5. Para pastas originais, raw_actor.h registra PlaySnd com tempo ou elemento literal. raw_tech.h monta eventos por jogador, reaproveita PCM idêntico dentro da mesma pasta e entrega ao mixer de 12 vozes. O carregamento aceita até 2.048 eventos e até 48 mil amostras mono a 16 kHz por clipe nesse caminho. Os especiais diretos respeitam o primeiro elemento ou instante de ativação suportado e pausas distintas do atacante e da vítima. O interpretador ainda tem limitações com expressões compostas, sons condicionais e múltiplos HitDefs por estado.

Os dados preparados e a importação direta têm coberturas diferentes. O teste de carregamento de uma pasta confirma leitura, sem atestar que toda a lógica CNS foi executada.

## Importação e combate da 0.39.2

`menu.c` chama `AutoCharDiscovery.h` no início e na entrada do modo. Os 134 primeiros perfis ficam na primeira página. `mods/chars` e depois `chars` ocupam as páginas seguintes, com até 4.096 extras e no máximo quatro níveis de subpastas. A célula aleatória fica fora das 134 vagas. Os mapas têm um catálogo separado com 29 na base e teto de 48.

`UniversalCharLoader.h` usa `def.h` para resolver arquivos locais sem nomes fixos, com separadores do Windows, diferenças de caixa, BOM UTF-8 e uma alternativa limitada para nomes em Latin-1. Rejeita caminhos absolutos e travessia por '..'. O leitor tenta o stcommon na pasta e em USRDIR/data. O scanner lê metadados e confere o cabeçalho SFF. O carregamento completo ainda pode falhar. O catálogo continua disponível para outra escolha.

`profile_cache.h` verifica o DEF e os tamanhos e CRC32 dos arquivos relevantes ao entrar numa luta. Uma correspondência única permite reutilizar a conversão instalada. CRC32 é uma otimização de cache. Use apenas pacotes confiáveis. Na falta de correspondência, `raw_actor.h`, `raw_tech.h` e `sff.h` interpretam os originais no console. Cada lado tem memória de combate, entradas de controle, sons, retratos, índice de estados e texturas próprios. A área de trabalho temporária é reutilizada entre as duas cargas. A luta usa simulação a 60 ciclos por segundo com até quatro ciclos de recuperação por atualização.

| Módulo | Escopo efetivo |
|---|---|
| mugen_cmd.h | Até 192 definições, 20 passos cada, carga, soltura, simultâneos, direção relativa, tempos e buffer. A janela de entrada continua durante o impacto. O comando completo fica guardado para o primeiro ciclo disponível. |
| MugenCombatAnalyzer.h | Lê Remap e Defaults, preserva maiúsculas dos direcionais, indexa até 384 transições com comando, grupos triggerall e trigger1 a trigger4. O grafo inclui candidatos sem destino executável. |
| MugenStateVM.h | Subconjunto inteiro com lógica, comparações, aritmética, var, vida, poder, controle, contato, contagem de auxiliares ativos pelo ID da parte e estado. Verifica -3, -2, -1 e estado corrente. Sintaxe desconhecida reprova a condição. |
| raw_actor.h | Até 24 arquivos de estados locais, mais o compartilhado, 1.536 estados, 13 posições de ataque e até 24 técnicas diretas. A leitura de HitDef, velocidade e som é parcial. |
| move_guide.h e guide_render.h | Start pausa. Lista de Golpes começa pelo lado que pausou. Mostra o custo ou requisito quando disponível, comando ou atalho do port e trechos de condições. Rotas previstas são hipóteses. Uma condição longa pode ficar abreviada e grupos diferentes podem repetir o nome. |
| cues.h e cue_runtime.h | Sons da base preparados por combat_cues.py. O misturador mantém o fim das falas após a animação e dispara efeitos de contato separadamente. O leitor direto tem limites próprios para clipes. |

Os botões padrão para a, b, c, x, y e z são X, quadrado, triângulo, L1, R1 e L2. O símbolo s está em R3. Start físico pausa, círculo defende e R2 carrega. A tela de configuração permite remapear os oito botões principais. O símbolo s continua fixo. Não há configuração livre de Start.

Os arquivos importados permanecem intactos. `USRDIR/import.log` lista as últimas pastas e dependências. `player1.log` e `player2.log` descrevem a última leitura direta do lado respectivo, incluindo SEM_CONTROLADOR, SEM_DESTINO e CANDIDATO. A presença de um candidato indica uma ligação estática. Os testes de contato e defesa comparam sequências executadas no núcleo C. Nenhum desses sinais comprova equivalência com o PC.

## Pastas diretas no PS3

Com o jogo fechado, copie os originais completos para /dev_hdd0/game/NMBC00039/USRDIR/. Use chars/Nome/Nome.def com os arquivos referenciados, stages/Arena.def com o SFF e sound/ para músicas. Reinicie. Os ZIPs da versão trazem os recursos convertidos. Para adicionar personagens por pasta use os arquivos originais completos.

menu.c varre até quatro subdiretórios, ordena primeiro os extras preparados e depois os DEF por caminho. def.h resolve as referências locais. raw_actor.h e sff.h decodificam um subconjunto de CMD, CNS, AIR, SND e SFF na entrada da luta. raw_stage.h compõe o mapa selecionado. MP3 usa dr_mp3. A validação em máquina local não garante que todo arquivo caiba no console.

A base recebe também tech.bin. techniques.py segue mudanças de estado e partes de Helper e Explod e armazena até nove técnicas por lutador. tech_runtime.h lê apenas o perfil selecionado, com até 9 milhões de bytes por lado. A janela direcional usa 15 ciclos desde baixo e 5 desde a direção final. Os botões devem estar juntos quando um deles for pressionado. O atalho tem prioridade sobre os comandos antigos. As pastas novas não recebem esse banco automaticamente. A conversão é opcional para o subconjunto direto.

## Conversão opcional no PC

O jogo instalado inclui 134 lutadores na primeira página, dois na segunda e 29 arenas. Para jogar com a base, basta instalar o PKG. Para converter extras no computador, extraia Fonte e Recursos juntos. Use Python 3.11 com Pillow, NumPy, FFmpeg e GCC. Use apenas arquivos de origem confiável.

1. Organize os acréscimos em `extras/chars/Nome/Nome.def` com os arquivos do personagem na mesma pasta ou subpastas. Coloque mapas em `extras/stages`, com o SFF ao lado do DEF. Coloque músicas referenciadas por sound/ em `extras/sound`. Se disponível, inclua `extras/data/common.snd`.
2. Na pasta do código execute `python3 -B ps3/mods.py extras release/USRDIR`. Uma chamada aceita vários personagens, inclusive lotes de 27. Verifique os erros impressos. O programa continua com os demais arquivos após uma falha.
3. Com o jogo fechado, mescle o conteúdo da pasta gerada `release/USRDIR/mods` com a pasta mods em `/dev_hdd0/game/NMBC00039/USRDIR/` no PS3 ou o caminho equivalente no RPCS3. Preserve os dois níveis `mods/chars` e `mods/stages`. Reinicie. Use L1 e R1 na seleção. Os cenários continuam em lista separada. O PKG base não precisa mudar.
4. Use caminhos relativos distintos entre lotes. O identificador é derivado do caminho do DEF. Uma segunda execução pula destinos existentes. Para atualizar, gere numa saída nova e substitua só a pasta convertida correspondente após guardar a anterior.

## Ponte e limites

- O instalador inclui a base pré-convertida. Ao receber a árvore original completa, o conversor consulta selectHD.def existente via src/roster.c para reconhecer os 134 diretórios e os 29 mapas embutidos. Não edita esse arquivo. Em lotes avulsos procura DEF recursivamente. Cada DEF de lutador fora dos diretórios da base é uma entrada. Arquivos com referências quebradas podem falhar.
- mods.py lê os arquivos declarados no DEF em uma pasta temporária própria. Resolve diferenças de maiúsculas e rejeita travessia de diretórios e links simbólicos entre lutadores. Os originais ficam intactos. A pasta pronta recebe info.bin com assinatura CHR1 ou MAP1 e nome. O PS3 verifica também a versão de m.bin e indexa esses cabeçalhos durante o início. A leitura direta de DEF usa outro caminho, descrito acima.
- menu.c e catalog.h reservam a célula 134, contando do zero, para sorteio. Em combate o identificador interno 134 já pertence à forma do Tobi. O primeiro extra usa 135 internamente, na primeira célula da página 2. Páginas comportam 134 lutadores. Até 4096 extras cabem no índice. A ordenação usa a chave da pasta. Casas vazias não confirmam. Cada lado guarda sua página.
- fight.c abre os bancos do lutador escolhido. Cada Actor tem seus próprios quadros, caixas, estado de movimento, projétil e clipes. Os arquivos AIR, SFF, CNS, CMD e SND alimentam conversores estáticos. O formato atual limita a 13 registros de golpe, 36 quadros por ação comum, 24 na entrada, 16 caixas por tipo, áudio de evento de até 1,5 s e clipes curtos de golpe. A entrada considera a duração dos quadros e da voz importada. O código legado ainda aplica regras por personagem e substituições de estados. Não existe uma máquina virtual completa de triggers, variáveis, helpers, paletas, cancels ou transformações. Um recurso disponível no original pode ficar ausente na luta.
- camera_assets.py gera o panorama e os limites. Para o fundo composto, stage_motion.py amostra os instantes 0, 6, 12, 18 e 24 e guarda diferenças de luminosidade. Isso aproxima movimento e perde parte da animação, cor, temporização e paralaxe. O teto é 48 mapas, incluindo 19 extras. O menu avisa o excedente e mantém as primeiras chaves ordenadas.
- view.c reutiliza um panorama e um conjunto de diferenças por vez. sound.c fecha o fluxo anterior na troca de música. Na saída, main.c limpa a partida e a imagem de combate. Os buffers estáticos continuam reservados. Há atlas e efeitos comuns residentes. Não foi medido consumo máximo no hardware.

## Fluxo

Menu → modo e regras → seleção por lado e página → cenário → VS e carregamento → entradas → round → luta → resultado. Start abre Continuar ou Sair. Sair volta ao menu do jogo. A opção de encerrar o jogo fica no menu principal.

O padrão é melhor de três. O tempo usa 60 passos por segundo na velocidade padrão. A pausa suspende a simulação. O encerramento interrompe projéteis e invocações, mantém o contador final e registra KO, Double KO ou Time Over. Vidas iguais exibem Draw e repetem o round sem ponto. A queda por KO usa impulso horizontal e vertical, gravidade e fixação no chão até o último quadro disponível. Também ocorre nos KOs intermediários. É uma aproximação física. O placar sobrevive ao recarregamento. Na vitória decisiva, a tela usa retratos e frases disponíveis na base. Para extras há identificação por nome. X ou Start após a transição retorna ao menu, com retorno automático após a espera.

## Integração C com PSL1GHT

Os arquivos estão em [ps3 no GitHub](https://github.com/hunter007891-cpu/Naruto-mugen/tree/revisao-cns/ps3) e no ZIP de fontes. O executável usa o mesmo núcleo C que os testes nativos.

| Etapa | Código | Contrato |
|---|---|---|
| Instalação | paths.h, build.sh | ROOT aponta para /dev_hdd0/game/NMBC00039/USRDIR/. PARAM.SFO, ICON0.PNG e EBOOT.BIN são empacotados pelo PSL1GHT. |
| Catálogo | catalog.h, menu.c | scan_catalog no início. pages, page_size e fighter_at validam a seleção. map_count tem contagem independente. |
| Entrada | main.c, menu.c | ioPad lê os dois controles. move_menu recebe toques. timed_fight recebe toques, botões mantidos e microssegundos. |
| Regras | controllers.py, controller.h, contact_rules.py | Compilação no PC de condições reconhecidas. Execução por ator e por tick sem interpretar texto no combate. |
| Luta | fight.c, fight.h | begin_fight carrega dados. timed_fight mantém relógio fixo e limita recuperação a quatro ticks após atraso. update movimenta, verifica contato, guarda e dano. round_end resolve a queda e o placar. |
| Saída de vídeo | camera.h, foreground.h, view.c, main.c | follow_fighters e backdrop calculam o quadro. render compõe em 1280×720. present usa transferência e escala linear no RSX com buffers alternados. |
| Áudio | sound.c | sound_update troca o fluxo Vorbis, consome eventos por lado e mistura clipes no porto de áudio. sound_end encerra o dispositivo. |
| Saída da partida | main.c, view.c | Ao deixar FIGHT, release_battle invalida páginas, retratos e câmera e limpa imagens. O programa zera Fight e o relógio, troca a música e reinicia os cursores de áudio. |

### Do CMD ao contato

1. O conversor localiza os ChangeState dos estados negativos e dos ataques representáveis em cada pasta. Separa grupos de trigger e descarta os que não sabe ler. O arquivo controllers.bin contém até 128 regras de 16 bytes por perfil. O destino é um índice local com estado CNS identificado em m.bin. Não há tabela global de comandos por nome do golpe.
2. Cada lado lê 2 KiB de regras para o próprio Actor. O controle humano considera A, B e C, chão ou ar e as condições que o conversor reconheceu. A CPU também consulta distância, tempo, chance e altura quando disponíveis. O estado 300 do lado 1 não referencia os sprites do lado 2. O código não implementa todas as variáveis do MUGEN.
3. Exemplo reproduzível no Naruto Kid em repouso com controles padrão. X, Quadrado e Triângulo iniciam 200, 300 e 400. No ar os três iniciam 600. Após 200, o segundo toque de X pode abrir 210 por contato e o próximo 220 por acerto. O teste confere os destinos iniciais e a simulação mede os contatos separadamente.
4. A ponte distingue MoveHit de MoveContact nas ligações suportadas e respeita limites de tempo compilados. Ao trocar de ação, action redefine o índice de animação, velocidade horizontal e fila de comandos. Dano e KO cancelam a conjuração e a decisão pendente da CPU. A velocidade vertical de uma trajetória legítima pode continuar.
5. O início do round aguarda o maior tempo entre animação e áudio importados e reserva 76 ticks para o aviso. A voz do segundo lado começa mais tarde. A preservação depende do que coube no banco convertido. As regras antigas de escolha de golpes, de IA e de formas ainda são usadas em casos sem cobertura. Há condições tratadas apenas na forma inicial, como var(2) igual a zero. Isso impede garantir que um especial pertence à forma certa em todos os casos.

### Cenários e memória

O conversor stage_layers.py separa um conjunto consecutivo de camadas finais com layerno igual a 1. As partes compatíveis levam ação, duração, LoopStart, posição, delta, velocidade, seno, repetição e transparência para o bloco BG11 ao fim do fluxo comprimido. O painel de fundo é gerado sem essas camadas para evitar duplicação. O leitor valida índices, tamanhos e limites antes de desenhar. O primeiro plano é composto após os lutadores e antes do HUD, com no máximo oito camadas, 64 quadros por camada e um atlas de 2 MiB. As imagens são reduzidas. O algoritmo não interpreta todos os BGCtrl, efeitos de escala e interpolação. As demais camadas mantêm o panorama com as cinco amostras.

A câmera acompanha o centro entre as extremidades dos corpos e considera altura, piso e limites do panorama. Se a distância superar o enquadramento calculado com o zoom mínimo, keep_in_frame aproxima em até 12 unidades por tick quem está ocioso no chão. Não aplica essa correção a saltos, ataques ou queda. O port ainda amplia horizontalmente alguns limites em relação ao DEF original.

A troca de cenário reutiliza o mesmo espaço de memória. O menu lê cabeçalhos e arte de seleção, sem descomprimir o elenco inteiro. Há memória estática para dois atores, cenário, HUD e efeitos compartilhados. Não há descarte dessas reservas para o sistema a cada luta. A saída final fecha áudio, vídeo e controles e libera o buffer mapeado. O trabalho de composição é majoritariamente na PPU. A versão não distribui a simulação para SPUs.

## Testes para repetir no Super Slim

- [ ] Selecionar o nº 134, trocar com R1, escolher 135 e 136, desfazer e confirmar de novo. Repetir com 27 pastas e testar a página 3 após completar a segunda.
- [ ] Comparar com o PC a voz e o último quadro da entrada. Testar o mesmo lutador nos dois lados, os comandos do Naruto Kid, a defesa e os especiais de cada forma.
- [ ] Alternar Training Field, neve e um DEF modificado. Conferir paralaxe, limites, música e o aviso ao adicionar o 49º mapa.
- [ ] Provocar KO no ar e no canto, Time Over com e sem empate e Double KO. Conferir contador final, chão, pose, placar e ausência de projéteis no próximo round.
- [ ] Pausar com cada controle, continuar, sair e voltar à seleção. Repetir 20 partidas medindo memória, áudio e tempo de quadro. Encerrar pelo menu principal e confirmar o retorno ao XMB.

## Conexões e efeitos da 0.37

cancels.py lê os arquivos indicados no DEF. Combina os comandos do CMD que consultam NumHelper(700) com os gatilhos de criação desse auxiliar no CNS. Também aceita alternativas diretas de tempo e contato. cancel.bin contém 640 bytes por lutador, com até 64 registros de estado, evento, intervalo e máscara de comandos. Apenas a fatia do personagem é lida. Os estados referenciados podem estar ausentes do banco executável.

tech_runtime.h mantém o último contato do estado separado do consumo da caixa de ataque. Durante a pausa de impacto, guarda uma entrada autorizada até a simulação continuar. Revalida estado, chão e chakra antes da troca e apaga o contato ao mudar de estado. A janela é uma aproximação. A duração e a destruição de um Helper 700 real, condições de outros auxiliares, variações de forma, múltiplos parceiros e comandos aéreos não são simuladas integralmente.

techniques.py lê a ordem dos quadros AIR e anota o campo de espelhamento com os modos A, A1, S e dois equivalentes AS. view.c separa o bit de espelhamento e aplica soma saturada, soma com fundo atenuado ou subtração. A imagem original do lutador permanece intacta.

### Tempo e caixas de colisão

A 0.37 altera o formato de tech.bin. Use o conversor e o executável da mesma versão. O utilitário histórico air_blend.py fica fora do processo de compilação. A extração das técnicas já grava o modo de composição.

- techniques.py percorre as fontes do DEF e conserva a primeira definição de cada estado. Para perfis gigantes, também procura os comandos humanos nos arquivos de IA. A análise cobre condições específicas de forma.
- tech_timing.py trata um subconjunto dos gatilhos de tempo, inclusive repetição limitada de auxiliares e alterações temporizadas de velocidade. Os dados compilados distinguem pausa do atacante, reação do alvo e SuperPause com movetime.
- tech_runtime.h e fight.c coordenam a pausa e as caixas do quadro atual. O deslocamento aplicado às caixas também entra no desenho em view.c. O ciclo de combate usa buffers de capacidade fixa. A conversão pode reduzir os sprites das técnicas para caber no limite individual.
- test_pause.c testa o congelamento, a reação e o relógio. test_chains.c simula um alvo passivo ou que tenta defender depois do primeiro golpe. report_guard.py cruza os dois sentidos de ataque.

## Movimento, variantes e combos da 0.37

movement.py empacota as ações AIR 10, 11, 12, 40, 41, 42, 43, 44, 47, 100, 500, 501, 20, 110, 7015 e a pose neutra das variantes. poses.bin contém offsets e comprimentos por perfil. Cada lado tem uma área de 1,5 MB para pixels e até 32 quadros por ação. Os frames usam a resolução nativa recortada, com eixo e Clsn2 do AIR. O decodificador verifica comprimentos, dimensões e índices. As pastas extras usam o leitor C de AIR e SFF para montar a mesma estrutura com um subconjunto de ações. O agachamento é uma pose de repouso combinada com a leitura de ↓. Ainda faltam algumas regras de guarda baixa e restrições de StateType.

main.c restringe repetição automática de setas aos menus. fight.c usa a passagem por neutro entre os toques, uma janela de 12 ciclos e uma corrida de até 10 ciclos enquanto a direção continua pressionada. O dash aéreo usa a animação de corrida enquanto o salto conserva a gravidade. A pose de carga começa do zero e repete o trecho indicado por LoopStart, com saída AIR 501 onde disponível. O alvo usa a pose que está sendo desenhada. Sem caixas na pose suplementar, o jogo mantém as caixas do estado básico.

normal_routes.py registra estado de origem e destino, botão, contato exigido, tempo mínimo e auxiliar. branches.h consulta essas regras no instante do cancelamento. O banco inclui até 12 continuações extras por perfil. Os índices 134 a 138 de tech.bin são internos ao banco, independentes das páginas da seleção. Uma troca de forma recarrega a parte correspondente de tech.bin, cancel.bin e poses.bin sem trocar o índice de seleção, a vida ou a posição. A leitura é síncrona e pode produzir uma pausa. O mecanismo cobre apenas as formas descritas em form_rules.py.

Partes com Turn inicial invertem velocidade, imagem e colisão. Helpers com postype P2 capturam a posição do adversário ao nascer. Até 16 auxiliares ofensivos com deslocamento horizontal podem continuar a trajetória depois que o corpo termina a técnica ou recebe um golpe. A posição e a direção ficam separadas das do dono. O limite de duração vem dos dados compilados. A troca de personagem e o fim de round limpam a lista.

## Clones e movimentos da 0.37

- O leitor de SFF v2 resolve os vínculos pelo índice físico do quadro, preservando o eixo da entrada. Isso permite usar sprites duplicados no próprio arquivo, como os quadros 9007 da ação 7015, sem criar ciclos por nome.
- O dash lê os dois toques reais. O estado comum 60 usa AIR 100 no chão, AIR 110 no ar quando disponível e o efeito aditivo 7015 no segundo tick. O impulso passa pela gravidade do perfil. A posição do efeito fica no ponto de partida, mesmo ao cancelar a animação.
- Em techniques.py, PosAdd com p2dist x usa uma cópia da posição horizontal do adversário no nascimento do helper. A altura independe da do alvo. tech_x e tech_y aplicam eventos de velocidade ao desenho e às caixas. Um HitDef de dano zero pode habilitar uma mudança condicional por MoveHit. A rota 3100 do Naruto Kid termina cedo se a abertura errar ou for defendida. No acerto, os auxiliares 3111 a 3113 guardam a posição de origem e o contato do 3113 libera 3104.
- helper_bank.py interpreta um subconjunto dos estados compartilhados de KageBunshin. Os tipos 64 a 68 do banco representam os estados de movimento, entrada, fumaça, ataque e onda. Fornecem modelos locais ao lutador. Nenhum modelo adiciona uma caixa ao dono ou prolonga sua animação.
- helpers.h usa 40 posições fixas por lado para entidades independentes, inclusive projéteis. Cada uma possui direção, idade, posição, pausa e contatos próprios. Os modelos compartilham texturas do banco do lutador. As ondas usam a janela e a cadência do estado 3200. Os estados 15000, 15020, 15040, 15105 e 15106 cobrem espera, caminhada, salto e recuo. A escolha de ataques usa os intervalos Random reconhecidos. A reação a golpes normais e a técnicas com caixas usa Clsn2 do próprio clone. Ao sair do round ou trocar de banco, todas as instâncias são invalidadas.
- O conversor reconhece padrões específicos do CNS. A sequência de sorteios, a câmera usada como referência de entrada, a física e alguns gatilhos de som e efeitos continuam aproximados. O leitor de pastas extras no console importa as novas poses, mas ainda não compila esses modelos de helpers complexos.

Para repetir os testes, use ps3/check_routes.sh com o diretório USRDIR da 0.38 e o argumento helpers. A saída fica em helpers38.tsv no ZIP do fonte.

## Técnicas e colisões da 0.38

- O leitor local em raw_actor.h e raw_tech.h consulta o AIR e o SFF da própria pasta durante a carga do lutador. Codifica golpes terrestres com dano, quadros ativos e comando reconhecidos no mesmo formato binário do banco. Há nove atalhos por perfil. Os dois atalhos antigos ficam reservados quando já usados. Helpers complexos exigem o conversor.
- tech_timing.py separa alternativas literais de Time e AnimElem. Para sequências com intervalo, calcula as fronteiras de AnimElemTime. O conversor usa as caixas do AIR dos filhos ligados ao dono, inclusive quando o quadro de colisão tem duração zero. Os dados ficam locais ao perfil.
- helper_bank.py lê a transformação de clones pelo segundo comando. helpers.h troca os clones ativos por projéteis com contadores de contato próprios. O estado 1255 admite até seis contatos com intervalo de dois ticks. O 1256 cuida do ricochete. O comando condicional não ocupa outro botão.
- tech_runtime.h mantém a reação aérea quando Fall.Recover impede recuperação, aplica o atrito no solo e cobra Fall.Damage no contato com o chão. O teste barrage percorre ambas as orientações contra o perfil 11 em passos de dez unidades. O teste helpers verifica invocação, gasto, mudança de estado e acertos.
- view.c reutiliza a linha expandida da imagem quando a ampliação repete uma linha da origem. Na composição aditiva, a PPU soma grupos de quatro pixels opacos com saturação por byte via VMX. A via escalar trata as bordas e a transparência parcial. A reserva de 40 entidades é por lado, compartilhada por clones e projéteis.

Para validar o banco extraído, execute na raiz do fonte, com a pasta release ao lado de ps3.

    bash ps3/check.sh
    bash ps3/check_direct.sh release/USRDIR
    bash ps3/check_routes.sh release/USRDIR helpers
    bash ps3/check_routes.sh release/USRDIR barrage
    bash ps3/check_routes.sh release/USRDIR buttons
    bash ps3/check_chains.sh release/USRDIR guard
