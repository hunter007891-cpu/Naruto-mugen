# Demo 0.1 para PS3

Menu e seleção a 720p, sem combate ou som. Código em main, commit df1a49d. Baixe todas as partes antes de juntar. No Linux use os comandos abaixo.

    cat BattleClimax.pkg.part* > BattleClimax-Menu-0.1.pkg
    cat Source.zip.part* > Source-0.1.zip
    sha256sum -c SHA256SUMS

No Windows, abra o Prompt de Comando na pasta e execute:

    copy /b BattleClimax.pkg.part* BattleClimax-Menu-0.1.pkg
    copy /b Source.zip.part* Source-0.1.zip
    certutil -hashfile BattleClimax-Menu-0.1.pkg SHA256

Compare com SHA256SUMS. Use apenas o arquivo remontado no RPCS3. Leia RELATORIO.md antes da instalação.
