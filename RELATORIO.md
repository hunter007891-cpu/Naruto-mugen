# Mugen Battle Clímax para PS3 HEN | 0.39.29

**Escolha um único arquivo** conforme a versão nas informações do jogo no XMB.

| Versão instalada | Download |
|---|---|
| 01.22 a 01.28 completa | [Patch 01.29 · 8,4 MB](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.29.pkg) |
| Versão anterior ou primeira instalação | [Jogo completo 01.29 · 590 MB](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/BattleClimax-0.39.29.pkg) |

Feche o jogo, ative o HEN e instale pelo Package Manager do XMB. Confira **01.29** e **NMBC00039**. Pode instalar o completo por cima da instalação anterior. Não precisa apagar o jogo, usar multiMAN ou instalar os patches antigos.

## O que mudou da 01.28 para a 01.29

✔️ **Naruto Kid e Sasuke Kid**. O alvo do clone podia sair da reação no ar após o tempo de impacto de chão, mesmo sem receber comando. O golpe 415 declara 40 ciclos para permitir recuperação. A nova leitura distingue essa espera dos 15 ciclos de reação no chão. Os 40 ciclos avançam fora das pausas. Na luta com o rival à direita, experimente △, △ no contato e ↓ ↘ → + X quando o clone acertar. São necessários 500 de chakra para o Rasengan.

| Ensaio repetido com as mesmas entradas | 01.28 | 01.29 |
|---|---:|---:|
| Saídas da reação antes do primeiro dano do Rasengan, sem entrada de P2 | 144/144 | 0/144 |
| Dano medido desde o início do especial | 120–136 | 88–104 |
| Pico do contador nesses ensaios | 13–15 | 11–13 |

**O dano total medido caiu.** A trajetória mudou, o contato ocorre mais tarde e sobram menos ciclos de acerto. Não alteramos o dano por impacto nem ampliamos as caixas. A continuidade melhorou pelo critério de reação. O valor exato do PC ainda requer comparação. Os arquivos window-before.tsv e window.tsv reproduzem Treino e Versus, duas configurações de câmera, aproximação andando ou distância inicial de 120 unidades e 18 atrasos. A captura com entradas em tempo real usa outro ritmo e mostra inclusive 15 no contador da primeira sequência.

✔️ **Defesa**. Contra esse clone, na descida, tente X + □. Nos 108 testes de Versus com dois controles simulados, 36 sem entrada e 36 com a entrada no ciclo 39 tiveram o mesmo resultado. Nas 36 entradas no ciclo 40, Sasuke recuperou e ainda tomou 32–48 de dano. O contato seguinte mais cedo veio 34 ciclos após a recuperação. Veja escape.tsv. A proteção no estado aéreo 5210 dura 15 ciclos. O controle volta aos 20 se o lutador ainda estiver no ar. Segurar os botões durante a pausa não produz novo comando ao sair dela.

✔️ **Jiraiya Sennin**. Perto do oponente, use X, △, □ nos contatos. No estado 15320 o deslocamento usa a distância entre os corpos mais 100 em X e -30 em Y no ciclo 1. A virada ocorre no 5 e o impulso vertical de -3 no 6. A leitura dos controladores PosAdd, Turn, StateTypeSet e VelSet recuperou 24 contatos perdidos na versão intermediária e acrescentou 88 em relação à 01.28. Em 1.742 ensaios com Jiraiya Sennin e Obito Rikudou, 88 linhas mudaram frente à 01.28, todas com dano de sequência passando de 30 para 50 pelo terceiro contato. As outras 1.654 permaneceram iguais. Veja profiles-before.tsv, before-chase.tsv e actual-installed.tsv.

## Cobertura e limites

🟡 A geração isolou 212 pares de estado e espera em 139 perfis. Só entram quedas recuperáveis com um HitDef inequívoco e tempo literal. A gravidade usada nessa trajetória é 0,35. Do lado do defensor, **101 de 134 perfis base e 4 de 5 formas** têm o novo caminho. Os outros 34 mantêm o comportamento anterior. Há gigantes, variações com constantes externas e quadros sem dados suficientes. A exportação mantém caixas e eixos das próprias animações, inclusive na inversão vertical. Nenhum lutador recebe poses emprestadas. Os perfis ativos não equivalem a personagens integralmente validados.

✔️ O teste isolado executou 2.520 casos iniciados na janela de recuperação, com 105 perfis, seis pares, duas direções e duas alturas. Houve ainda 60 casos pela sequência do clone contra Sasuke. Pares possíveis no padrão, quando declarados no CMD, são X + □, X + △, □ + △, L1 + R1, L1 + L2 e R1 + L2. O remapeamento local continua valendo. Veja recovery.tsv, recovery-profiles.tsv e recovery-inputs.tsv.

✔️ O teste de identidade verificou 134 posições e rejeitou 13 substituições de bancos. Passaram as cinco entradas e saídas de formas, as 12 pastas PC testadas, o contato único do ajudante 2205 de Obito em ambos os lados e a rota 400 → 410 → 415 → 420. Para Pain, corrigimos a expectativa do teste sobre o estado inicial, sem editar recursos do personagem. A seleção aleatória não mudou.

🟡 O teste de 786 rotas dos 134 lutadores percorreu 97.168 quadros. Houve contato em 541 rotas a 240 unidades. Uma única distância não permite classificar as outras 245. As referências de ajudantes em excluded.tsv continuam fora da ativação automática. Faltam estados nos arquivos declarados de Kakashi, Konan e Kabuto (duas referências). No Mecha Naruto o estado 410 não cria o ajudante 415. Não foi introduzido golpe substituto.

## Compilação, instalação e medição

✔️ Compilação com PSL1GHT e empacotamento para NMBC00039. O ELF tem 853.116 bytes de texto, 17.528 de dados e 160.190.592 em BSS, acréscimo de 35.648 bytes de BSS. O leitor reaproveita o espaço de descompressão e o atlas. Esse número não mede o pico de RAM nem a VRAM do RSX. Instruções em ps3/README.md, lista completa em alterados3929.txt no ZIP e integridade em SHA256SUMS. A geração dos bancos a partir dos originais exige a pasta PC para desenvolvimento.

🟡 RPCS3 0.0.44-20769, firmware 4.93. Testamos a instalação completa limpa e o patch sobre a 01.28. O instalador sem interface confirmou sucesso, registrou diferenças de tamanho de 59.024 e 543 bytes e abortou ao encerrar o processo com código 134 em ambas as instalações. A conferência independente contabilizou metadados e preenchimento, validou 1.009 arquivos do completo e sete do patch idênticos aos originais da compilação, além de EBOOT.BIN com 48 bytes nulos adicionais em ambos. Consulte installer-*, install-* e verified-* no ZIP.

✔️ Abrimos o EBOOT instalado pelo patch no RPCS3. O vídeo de 76,9 s inclui abertura, menu, seleção, carregamento, treino, lista e retorno ao menu. H.264, 1280 × 720, 30 quadros/s, áudio AAC estéreo. Com OpenGL por software (llvmpipe), as 32 amostras do RPCS3 entre a primeira aproximação e a pausa, de 32,276 a 64,977 s, ficaram entre 35,72 e 60,53 FPS, mediana 56,56. A mediana da captura inteira foi 51,33 FPS. Isso não comprova 60 FPS constantes no console.

✔️ Na instalação completa, um ELF de diagnóstico separado reutilizou os objetos do jogo com outra função de entrada. Os 68 pares chegaram ao primeiro quadro, cobrindo os 134 lutadores base, dois extras e 29 mapas, sem falhas registradas. A duração por par foi de 116 a 671 ms, mediana de 342 ms nesse ambiente. O teste não executa 68 lutas inteiras nem todas as combinações de personagens e mapas. Dados em load-test.tsv.

❌ Não houve ensaio em PS3 físico com DualShock 3 nem execução do MUGEN do PC quadro a quadro nesta revisão. Ainda não estão demonstradas a igualdade de todas as janelas, a reprodução integral dos estados personalizados e a recuperação dos 34 perfis restantes.

[Vídeo da execução](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Clone3929.mp4) · [Código, bancos, testes e medições](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.29.zip)
