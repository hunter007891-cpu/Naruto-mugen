# Mugen Battle Clímax para PS3 HEN · 0.39.13

**Oito técnicas de invocação passaram a responder aos comandos do controle.** A comparação do Sai mostra a diferença com os mesmos botões. A contagem dos 134 perfis passou de 758 para 766 entradas aceitas entre 1.076 candidatas das chaves 1 a 9. A referência para os estados é o arquivo DirectX do PC fornecido no projeto. Ainda falta validar a execução quadro a quadro no PC.

[Patch 0.39.13](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.13.pkg) · [Comparação das versões](Comparacao3913.mp4) · [Treino com Sai](Sai3913.mp4) · [Treino com Naruto KCM2](Onda3913.mp4) · [Fonte e testes](Fonte-0.39.13.zip)

## Instalação

Requer a versão **01.12 de NMBC00039**. Feche o jogo, ative o HEN e instale o PKG pelo gerenciador de pacotes. Confira 01.13 no XMB. Para começar do zero, siga a [ordem dos pacotes](README.md). O arquivo tem 25.888.944 bytes. SHA-256 `eead55567339067c0fc1fd03164e6c5da363f8eba664284bd4f7a2cf50d7a4b3`.

O pacote contém ICON0.PNG, PARAM.SFO, USRDIR/EBOOT.BIN, USRDIR/guide.bin, USRDIR/tech3913.bin e USRDIR/cues3913.bin. Reutiliza a base instalada. Não substitui as pastas de personagens.

## Comandos e resultados

Ative o treino com o alvo à direita e o controle padrão. Inverta esquerda e direita quando trocar de lado. O número indica o estado de entrada, que também identifica a técnica quando o CMD traz um rótulo genérico. Os instantes contam passos da técnica, a partir do zero.

| Perfil | Estado | Comando | Chakra | Primeira invocação | Instâncias |
|---|---:|---|---:|---:|---|
| Naruto KCM2 | 3000 | ↓ + X | 2.000 | 30 | 108 ao longo da técnica |
| Sai | 1200 | ↓↘→ + X | 1.000 | 31 | 3, nos passos 31, 32 e 33 |
| Shino | 1100 | ↓↙← + X | 1.000 | 50 | 1 |
| Kisame | 1100 | ↓↙← + X | 1.000 | 35 | 2 |
| Zabuza | 1100 | ↓↙← + X | 1.000 | 35 | 2 |
| Kaguya | 1400 | ↓↘→ + △ | 1.000 | 35 | 1 |
| Mitsuki | 1500 | ↓↙← + △ | 1.000 | 35 | 1 |
| Inojin | 1200 | ↓↘→ + X | 1.000 | 31 | 2, nos passos 31 e 32 |

**Onde conferir no vídeo.** Em Comparacao3913.mp4, observe a partir de 3 s. As duas versões do port recebem a mesma sequência de botões. A caminhada inicial serve para sincronizar as gravações. O som é da 01.13. Nos vídeos completos, a primeira execução de Sai começa perto de 39 s e a de Naruto perto de 37 s. Há capturas de [menu](Menu3913.jpg), [seleção](Selecao3913.jpg), [leões](Leoes3913.jpg) e [clones](Clones3913.jpg).

## Mudanças verificadas

✔️ O compilador lê a sequência de estados do próprio personagem, inclusive o elemento de entrada do AIR, as alternativas de tempo e de Random, o deslocamento e o limite de distância. Cada técnica nova é anexada depois de checar que a combinação de estado e comando está livre. O código confere dados e assinaturas contra as tabelas anteriores.

✔️ Os oito perfis mantiveram 52 caminhos de movimento anteriores e 1.800 eventos de áudio, efeito ou contato. Foram incluídos 166 eventos. A verificação em verify_summons.py cobre os registros e os dados de mídia existentes, além de conferir as entradas do teste. A guia da pausa recebeu as oito entradas. O leitor rejeitou 12 trocas intencionais de dados entre perfis.

✔️ Em Naruto KCM2, a onda dispara dos dois lados a cada cinco passos entre os instantes 30 e 299. Os 108 disparos são distribuídos no tempo. O pico observado foi 14 ativos. A ação do corpo fica invisível de 40 a 309 e retorna na ação 500, elemento 3, em 310. O teste encontrou 12 opções sonoras condicionais. A fumaça de entrada vem do Explod da própria invocação.

✔️ Shino, Kaguya e Mitsuki usam 120, 100 e 100 pontos de vida para as invocações testadas. O teste atingiu cada uma duas vezes durante a mesma reação e conferiu que o dano não era duplicado. O estado de saída também foi exercitado. As regras de movimento do Shino mantêm a velocidade ao terminar a caminhada e aplicam o freio do CNS. Com esse ajuste, a execução de desenvolvimento passou de 528 para 804 casos com dano nos mesmos 804 testes. O limite de ataque permaneceu em 20 unidades do CNS.

## Testes nativos e desempenho

Cada uma das oito entradas foi exercitada contra 134 alvos parados, em dois sentidos e com separações de 200, 400 e 600 unidades internas. Foram 850 passos por tentativa. Os 6.432 casos iniciaram e encerraram a técnica e registraram ao menos um contato com dano. O teste de fim de round verificou a limpeza das entidades e da pausa de impacto. O custo e a rejeição com chakra insuficiente foram testados separadamente. O resultado não comprova a eficácia contra defesa, salto, IA ou todos os cancelamentos.

Os 4.824 casos anteriores de múltiplos impactos reproduziram exatamente o TSV da 01.12. Passaram 25 testes Python, a bateria nativa de check.sh e os testes de identidade, impactos, janelas, invocações e assistência. A auditoria percorreu 762 técnicas de chaves 1 a 9 e 92.587 quadros das trilhas. A métrica estática de contato a 240 unidades continua em 523. O ensaio de invocações executa também o deslocamento independente de cada entidade.

A compilação PSL1GHT gerou ELF, SELF e PKG sem avisos do compilador. O BSS passou de 169.597.376 para 169.598.016 bytes, aumento de 640 bytes. Os limites continuam em 40 entidades móveis por lado, 9.000.000 de bytes por banco de técnicas e 3.000.000 por banco de eventos de cada lutador. O gerador reduziu o limite de dimensão das texturas da nova técnica de Mitsuki para 80 pixels para caber no banco. Os sprites anteriores foram preservados. BSS não mede o consumo de pico de XDR nem o uso da VRAM.

## Instalação real no RPCS3 e capturas

O RPCS3 0.0.44-20769, com firmware 4.93, confirmou a instalação do pacote 01.13. O processo de instalação headless registrou aviso de 378 bytes e terminou com código 134 durante o encerramento do emulador. O verificador identificou os 378 bytes como metadados e alinhamento, conferiu cinco arquivos idênticos e confirmou o EBOOT com 48 bytes de preenchimento zero. O jogo abriu em processos separados, iniciou o treino e retornou ao menu nos dois vídeos completos.

As capturas foram feitas em OpenGL, a 1280×720, com som AAC e vídeo H.264 a 30 quadros por segundo. As legendas mostram as leituras da janela do emulador. A média considera os 13 segundos após a primeira caminhada. As capturas de antes e depois foram feitas em sessões distintas da nuvem. A comparação visual não mede ganho de velocidade entre as versões.

| Treino | Duração | Amostras na janela | Média | Mínimo na janela | Mínimo da gravação |
|---|---:|---:|---:|---:|---:|
| Sai | 64,70 s | 13 | 56,17 FPS | 38,53 FPS | 26,09 FPS |
| Naruto KCM2 | 63,20 s | 12 | 57,47 FPS | 51,33 FPS | 21,98 FPS |

## Limites conhecidos

- 🟡 As oito técnicas usam os bancos preparados da base. A importação offline de pastas novas ainda não interpreta todos esses comandos de Helper, variáveis, reações, transformações e IA. O comportamento de variantes condicionadas a outras formas permanece sem validação. Não há garantia de paridade de dano, colisão e timing.
- 🟡 O estado 15215 de Shino referencia S6,0 e S5,0, que o gerador não encontrou no SND. Nenhum som de outro lutador foi inserido. O estado 1100 do Naruto KCM2 pede o helper 15002 ausente nos estados declarados nessa pasta. A onda do estado 3000 usa o 3050 e é uma técnica distinta.
- ❌ Sobram 310 candidatas entre os 134 perfis principais. A auditoria aponta 263 sem caminho confirmado até HitDef e Clsn1, 30 sem quadro ou sprite disponível, dez sem animação e sete sem estado. A lista pending3913.tsv inclui também rotas extras e formas. Persistem os limites de importação da variante UnoTag, Bridge e Tsukuyomi Battle. Não houve teste desta revisão em PS3 físico nem comparação sincronizada com o executável original de PC.

## Código e reprodução

A revisão do motor está no [commit bb19e93](https://github.com/hunter007891-cpu/Naruto-mugen/commit/bb19e93). A fonte inclui registros, tabelas, instruções em ps3/README.md e a árvore integrada em upstream. Os módulos centrais modificados são add_summons.py, summon_rules.py, techniques.py, helper_bank.py, combat_cues.py, bank_ids.py, bank_ids.h, helpers.h, cues.h, cue_runtime.h, tech.h, tech_runtime.h e fight.c. Os demais arquivos de compilação, captura e teste constam em alterados3913.txt.
