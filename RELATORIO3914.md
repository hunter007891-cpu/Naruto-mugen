# Mugen Battle Clímax para PS3 HEN | 0.39.14

**[Baixar Patch-0.39.14.pkg](https://media.githubusercontent.com/media/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Patch-0.39.14.pkg)** · [Fonte e registros](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Fonte-0.39.14.zip) · [Projeto](https://github.com/hunter007891-cpu/Naruto-mugen/tree/revisao-cns)

## Instalação e diagnóstico no Super Slim

O relato foi de travamento em Carregando após Random na atualização anterior. A combinação de personagens e mapa era desconhecida. Esta atualização reduz a memória necessária nessa passagem, trata erros de leitura e registra onde a carga parou. Não foi possível reproduzir o travamento do console físico no emulador.

1. Confira no XMB se o jogo NMBC00039 está na versão **01.12 ou 01.13**. Nesse caso feche o jogo, ative o HEN, instale somente o novo PKG e confira **01.14**. Preserve a instalação e as pastas de jogadores. Para começar do zero consulte a sequência no README.
2. Abra Treinamento e use Random. Se a seleção reaparecer com erro de imagem, escolha outro mapa. O jogo mantém os lutadores.
3. Se travar, assim que puder acessar os arquivos, fotografe ou copie `/dev_hdd0/game/NMBC00039/USRDIR/loading.txt` **antes de tentar outra luta**. O próximo carregamento substitui o registro. Se o arquivo faltar ou ainda indicar outra versão, informe isso e confira `startup.txt` na mesma pasta.

O arquivo registra a etapa mais recente, o mapa e os dois jogadores já sorteados. Por exemplo, `01.14 | mapa=9 | P1=104 | P2=18 | luta iniciada` significa que o motor enviou o primeiro quadro da luta. A etapa indica onde investigar, sem provar a causa. Uma leitura do HDD que deixe de responder ainda pode bloquear o carregamento síncrono.

## O que mudou

- **Carregamento**. Em main.c, fight.c e view.c o motor verifica câmera, jogadores e imagem antes de iniciar áudio e apresentação da luta. Fecha o arquivo de diagnóstico a cada etapa. Se a imagem falhar, limpa a partida e reabre a seleção de mapa.
- **Memória**. O ELF PowerPC passou de 169.598.016 para 157.942.144 bytes de BSS em relação à 01.13, uma redução de 11.655.872 bytes (11,12 MiB). Bancos temporários de entrada, personagens e imagens usam a mesma área em momentos distintos. A reserva dos efeitos passou de 24 para 16 milhões de bytes para um atlas de 15.828.244 bytes. Em jpeg.c a decodificação reutiliza 10 MiB, com pico medido de 9.397.249 bytes nos testes nativos. A queda de BSS não mede o consumo total de RAM nem a VRAM.
- **Cenários e cor**. sff.h lê PCX grande por fluxo, inclusive nos cenários Bridge e Tsukuyomi Battle. foreground.h e air_color.h corrigem recorte e composição aditiva. A seleção continua limitada a 48 mapas, independente das páginas de 134 personagens.
- **Pastas de PC**. raw_actor.h, raw_forms.h, raw_overlay.h e bound_layer.h interpretam atribuições literais no início, deslocamentos de forma e uma camada Explod aditiva ligada ao lutador com LoopStart. O HUD usa o retrato 9000,95 quando disponível. A comparação de quatro retratos passou.
- **Comandos**. MugenCombatAnalyzer.h, MugenStateVM.h, mugen_cmd.h e raw_tech.h ampliam alternativas de comando, destinos de solo e ar, intervalos, IfElse, Abs, Min, Max e um caso de Helper preso à origem do pai. O teste de Obito 2200/2205 registrou um contato no tick 5 nos dois sentidos. Nenhum golpe novo foi escrito para substituir os originais. A lista pré-compilada da 01.13 continua a mesma.

## Testes do pacote

Compilação PSL1GHT sem avisos no registro build3914.log. O pacote tem 25.900.912 bytes e contém PARAM.SFO, ICON0.PNG, USRDIR/EBOOT.BIN e os bancos tech3913.bin, cues3913.bin e guide.bin da versão anterior. O SHA-256 do PKG está abaixo.

`e5c503236d1d2de2bfecd49f2ac4709d4dffc30031922d4619291783d35276d7`

RPCS3 0.0.44-20769, firmware 4.93, OpenGL por software llvmpipe, 1280×720. O instalador registrou sucesso e depois abortou ao encerrar com código 134. O aviso de 378 bytes correspondeu ao tamanho dos metadados e do alinhamento. check_install.py verificou as sete entradas e comparou os seis arquivos instalados, inclusive o EBOOT, com a compilação. As gravações vieram da execução posterior do EBOOT instalado.

| Captura com som e FPS | Resultado | Trecho medido | Média | Mínimo |
|---|---|---|---:|---:|
| [Random](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Sorteio3914.mp4) | Kushina (104) e Sasuke da Guerra (18), Amegakure (9). Entrou em combate. | 38,20 a 54,78 s | 55,13 | 39,83 |
| [Mapa incompleto e nova escolha](https://raw.githubusercontent.com/hunter007891-cpu/Naruto-mugen/entrega-combate-39/Retorno3914.mp4) | O SFF truncado do mapa 33 gerou erro por volta de 34 s. Naruto Kid Uma Cauda (137) e Sasuke Kid (11) passaram para Bridge (31) sem reiniciar. | 50,48 a 67,22 s | 55,45 | 37,55 |

Foram 16 amostras da janela do emulador por trecho. As capturas H.264 a 30 quadros/s têm áudio AAC. O mapa inválido foi criado em perfil de teste e ficou fora do pacote. Os tempos, teclas e registros estão no ZIP.

## Cobertura e limites

- ✔️ Foram 65.536 sorteios com 134 lutadores e 29 mapas, mais 65.536 com 161 e 48. Nenhum usou a casa Random como lutador. São testes de índices. Houve uma luta sorteada gravada.
- ✔️ No computador, o leitor abriu 31 de 31 mapas da pasta de PC. Os 29 panoramas JPEG da base coincidiram pixel a pixel. Arquivos ausentes e com dimensões incorretas foram rejeitados. Passaram 48 comparações de desenho, 25 testes Python e os testes nativos registrados. Foram reavaliadas 6.432 simulações de invocações e 12 casos de identificação de forma.
- 🟡 O leitor abriu 136 de 137 DEF de personagens. A variante adicional G6_Naruto_Rikudou_unotag.def não encontrou Naruto.cmd, IA.cns e tag_system.cns nos caminhos indicados. O perfil principal abriu. Ler os arquivos não valida todos os golpes.
- 🟡 A leitura de formas cobre inicializações literais e parte das expressões. Ainda faltam combinações de helpers, a saída 2206, IA, transformações e outros controladores. Para Shino 15215 faltam S6,0 e S5,0 na auditoria anterior. Para Naruto KCM2 1100 falta o helper 15002.
- ❌ Das 1.076 candidatas dos 134 perfis, 310 seguem sem confirmação na auditoria anterior. Não há comparação completa quadro a quadro com o PC, garantia de 60 FPS ou confirmação em PS3 físico desta revisão.

## Reprodução

[Alterações de importação](https://github.com/hunter007891-cpu/Naruto-mugen/commit/1b42a82) · [Alterações de carregamento](https://github.com/hunter007891-cpu/Naruto-mugen/commit/3b086bb). O arquivo alterados3914.txt lista a diferença desde 44d5731. O ZIP inclui a árvore integrada em upstream, licenças, testes, tabelas e registros. Consulte ps3/README.md para os recursos de compilação, a instalação em RPCS3 e o teste com SFF incompleto. Os recursos de compilação são separados do código. Para jogar sobre 01.13 basta o PKG.
