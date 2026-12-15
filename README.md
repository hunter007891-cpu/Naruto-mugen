# Battle Climax 0.2 • menus e preparação para PS3

Build para 720p, testada no RPCS3 com firmware 4.93. Inclui as onze opções de menu, música, seleção, equipes e configurações. Termina no resumo, sem luta. Consulte [o relatório](RELATORIO.md) e as [instruções de controles](https://github.com/hunter007891-cpu/Naruto-mugen/blob/2256d12/ps3/README.md).

O vídeo mostra a execução do pacote instalado. Ative a faixa de legendas para ver as leituras de FPS do emulador. O ZIP contém código e recursos convertidos.

Baixe esta branch por inteiro e descompacte o arquivo do GitHub. Na pasta dos arquivos, use Linux ou macOS:

    cat BattleClimax.pkg.part* > BattleClimax-Menu-0.2.pkg
    cat Source.zip.part* > Source-0.2.zip
    sha256sum -c SHA256SUMS

No macOS, use shasum -a 256 -c SHA256SUMS no último passo. No Windows use o Prompt de Comando:

    copy /b BattleClimax.pkg.part* BattleClimax-Menu-0.2.pkg
    copy /b Source.zip.part* Source-0.2.zip
    certutil -hashfile BattleClimax-Menu-0.2.pkg SHA256
    certutil -hashfile Source-0.2.zip SHA256

Compare com SHA256SUMS. Instale apenas o pacote remontado. O aplicativo usa o identificador NMBC00002.
