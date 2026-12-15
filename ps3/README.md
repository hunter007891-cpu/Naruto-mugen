# Battle Climax para PS3 · demonstração 0.1

Esta versão permite navegar e escolher dois retratos. Não há combate. Use saída 720p. O identificador do aplicativo é NMBC00001. Instale BattleClimax-Menu-0.1.pkg pelo menu de instalação de pacotes do RPCS3 com firmware 4.93. Abra Battle Climax - Menu Demo.

O direcional muda de opção ou de personagem. X ou Start confirma. Use um controle para as duas escolhas. Círculo desfaz uma etapa ou sai do menu. No teclado padrão do RPCS3 use setas, X, Enter e C. O texto dos botões desenhado no tema original é de PC. Todos os modos exceto Exit levam à mesma grade. Após confirmar os dois retratos, use Círculo para voltar.

## Reprodução no ambiente

No Debian 13 x86-64, com checkout em /workspace/Naruto-mugen e espaço livre em /workspace/scratch, execute na raiz do checkout com Python 3.11+ e Pillow (testado com 13.0.0).

    bash tools/setup.sh
    python3 -B -m unittest discover -s ps3
    bash ps3/build.sh

A conversão completa lê /workspace/scratch/game.bin, o RAR indicado no inventário. Use uma pasta assets vazia na primeira extração. Para recompilar usando o ZIP de fontes e recursos já convertidos, extraia o ZIP em uma pasta nova, entre nela e use após setup.sh:

    mkdir -p /workspace/scratch/port
    cp -r release /workspace/scratch/port/
    bash ps3/build.sh --reuse

O resultado é /workspace/scratch/port/port.gnpdrm.pkg. O script usa o Makefile de padtest e o auxiliar rsxutil de graphics/cairo do PSL1GHT no commit fixado por tools/setup.sh. A cópia de rsxutil.c remove apenas o include não usado do Cairo. O auxiliar possui licença GPLv3. Consulte a pasta upstream no ZIP para as fontes utilizadas e as licenças. A licença dos recursos do jogo continua com seus titulares.

## Gravação opcional

Com o PKG instalado no perfil do RPCS3 em /workspace/scratch e a tela inicial de boas-vindas dispensada, execute:

    bash tools/virtual.sh --no-gui /workspace/scratch/.config/rpcs3/dev_hdd0/game/NMBC00001/USRDIR/EBOOT.BIN

Em outro terminal, com o menu na primeira opção, use bash ps3/capture.sh :N substituindo :N pelo display virtual indicado. O script testa apenas o controle emulado na tela virtual isolada. A captura bruta menu.mp4 e as amostras fps.txt ficam em /workspace/scratch. O vídeo entregue inclui uma faixa de legendas com os valores observados. Ative as legendas se necessário.
