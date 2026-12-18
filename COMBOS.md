# Combos e variantes por personagem • 0.32

As duas primeiras colunas de dados mostram pistas nos arquivos originais. A coluna CMD indica chamadas com condição de estado aéreo. A coluna CNS indica estados de ataque com PosAdd positivo em relação ao corpo do oponente e Turn. Podem depender de outras condições. Os números a seguir identificam estados do port.

As últimas colunas mostram **acertos consecutivos máximos em simulação nativa contra Madara parado**. Testei cinco distâncias, nos dois sentidos. Para os gigantes também testei X e Quadrado isolados de 120 a 680 unidades. X inicia as três rotas terrestres. Continue com X, Quadrado ou Triângulo durante o impacto. No ar, testei X, Quadrado e Triângulo com diferentes tempos de entrada. Para ↓↘→ X e ↓↘→ △ testei energia máxima e distâncias de 120 a 680 unidades. ↓↘→ □ mostra quantos sentidos de disparo acertaram entre 120 e 1000 unidades. O traço indica golpe ausente. Zero significa que o teste não conseguiu acertar. Para o giro também testei outras aberturas e até três continuações mistas em três distâncias. O giro requer acerto depois da troca de lado em uma sequência. Não cobre todas as combinações de botões, oponentes ou distâncias.

| Personagem | CMD aéreo | CNS giro | Variantes terrestres | Aéreo no port | Giro no port | X | Quadrado | Triângulo | Ar | Giro acertou | ↓↘→ X | ↓↘→ △ | ↓↘→ □ (sentidos) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| G6_Naruto_Kid | 15600, 600, ifelse(statetype = a,1280,1200) | 15620 | 310, 400, 420 | 600, 610, 620 | — | 3 | 3 | 1 | 3 | — | — | 1 | — |
| G6_Naruto_Kid_1_Tail | 15600, 600, ifelse(statetype = a,1280,1200) | 15620 | 310, 400, 420 | 600, 610, 620 | — | 3 | 3 | 1 | 3 | — | — | 1 | — |
| G6_Naruto | 11600, 600, ifelse(statetype = a,1280,1200), ifelse(statetype = a,330,1000) | 11610, 11620 | 310, 410 | 600, 610, 620 | — | 2 | 2 | 2 | 3 | — | — | — | 2 |
| naruto_1_cola | 11600, 600 | 11610, 11620 | 310, 410, 400 | 600, 610, 620 | — | 3 | 2 | 2 | 3 | — | — | — | 2 |
| G6_Naruto_4_Tails | 11600, 600, ifelse(statetype = a,1280,1200), ifelse(statetype = a,330,1000) | 11610, 11620 | 310, 410 | 600, 610, 620 | — | 3 | 2 | 2 | 3 | — | — | — | — |
| G6_Naruto_Sennin | 1600, 600, ifelse(statetype = a,1280,1200) | — | 310, 320, 410 | 600, 610 | — | 2 | 3 | 2 | 2 | — | — | — | — |
| G6_Naruto_KCM2 | 11600, 330, 600, ifelse(statetype = a,1280,1200), ifelse(statetype = a,1480,1400) | 11210, 11220, 11410, 11610, 11620 | 310, 410 | 600, 610, 620 | — | 2 | 2 | 2 | 3 | — | 1 | — | — |
| G6_Naruto_Bijuu | 600 | 310, 320, 610, 620 | 310, 320, 410, 420 | 600, 610, 620 | 310, 320, 610, 620 | 2 | 3 | 3 | 3 | sim | — | — | — |
| G6_Naruto_Rikudou | 600 | 610, 620, 621 | 310, 415, 410 | 600, 610, 620 | 610, 620 | 2 | 2 | 3 | 3 | sim | 1 | 1 | 2 |
| G6_Naruto_The_Last | 2600, 3301, 600 | 2420, 420 | 410 | 600, 610 | — | 2 | 1 | 2 | 2 | — | 1 | 1 | — |
| Naruto Nanadaime | 1280, 1680, 1780, 2600, 2818, 2830, 2860, 600 | 2220, 2822 | 410, 420 | 600, 610 | — | 1 | 1 | 2 | 2 | — | 1 | 1 | — |
| G6_Sasuke_Kid | 15600, 600, ifelse(statetype = a,1180,1100), ifelse(statetype = a,1380,1300), ifelse(statetype = a,17180,17100), ifelse(statetype = a,17280,17200) | 15220, 17301 | 400, 410, 420 | 600, 610, 620 | — | 3 | 1 | 3 | 2 | — | 1 | 1 | — |
| G6_Sasuke_Kid_CS2 | 15600, 600, ifelse(statetype = a,1180,1100), ifelse(statetype = a,1380,1300), ifelse(statetype = a,17180,17100), ifelse(statetype = a,17280,17200) | 15220, 17301 | 400, 410, 420 | 600, 610, 620 | — | 3 | 1 | 3 | 2 | — | 1 | 1 | — |
| G6_Sasuke_Hebi | 600, ifelse(statetype = a,1180,1100), ifelse(statetype = a,1280,1200) | — | 310, 320, 410, 400 | 600, 610, 620 | — | 3 | 3 | 1 | 3 | — | 1 | — | — |
| G6_Sasuke_Hebi_CS2 | 600, ifelse(statetype = a,1180,1100) | — | 410, 420 | 600, 610, 620 | — | 3 | 1 | 1 | 1 | — | 1 | — | — |
| G6_Sasuke_Hebi_BC | 600, ifelse(statetype = a,1180,1100) | — | 400, 410, 420 | 600, 610, 620 | — | 3 | 1 | 4 | 1 | — | 1 | — | — |
| G6_Sasuke_Akatsuki | 600, ifelse(statetype = a,1180,1100) | — | 420 | 600, 610 | — | 2 | 1 | 1 | 2 | — | 1 | — | — |
| G6_Sasuke_Taka | 600, 630, ifelse(statetype = a,1180,1100) | — | 310, 320, 410, 420 | 600, 610 | — | 3 | 3 | 3 | 2 | — | 1 | — | — |
| G6_Sasuke_War | 600, 630, ifelse(statetype = a,1180,1100) | — | 310, 320 | 600, 610 | — | 3 | 3 | 2 | 2 | — | 1 | — | 2 |
| Sasuke Indra | 600, 630, 640 | 230 | 310, 410, 300 | 600, 610, 620 | 230 | 4 | 2 | 2 | 3 | sim | — | — | — |
| G6_Sasuke_The_Last | 1800, 600, ifelse(statetype = a,1180,1100), ifelse(statetype = a,1470,1400) | 1080, 1800 | 420 | 600, 610 | — | 1 | 1 | 1 | 2 | — | 1 | — | 2 |
| Sasuke_BTM | 600, 620 | 210, 220, 230, 610 | 320, 410, 420 | 600, 610 | 210, 610 | 2 | 1 | 1 | 1 | sim | 1 | — | 2 |
| G6_Sakura | 600, ifelse(statetype = a,1080,1000), ifelse(statetype = a,1280,1200), ifelse(statetype = a,1580,1500) | — | 410, 420 | 600, 610, 620 | — | 3 | 1 | 2 | 3 | — | — | — | — |
| G6_Sakura_War | 600, ifelse(statetype = a,1280,1200), ifelse(statetype = a,1580,1500) | 1601 | 410, 420 | 600, 610, 620 | — | 3 | 1 | 2 | 3 | — | — | — | — |
| G6_Sai | 600, ifelse(statetype = a,1480,1400) | 420 | 400, 410, 420 | 600, 610, 620 | 420 | 3 | 3 | 1 | 3 | sim | — | — | 2 |
| G6_Kakashi_Kid | 600, ifelse(statetype = a,1080,1000) | — | 310, 320, 410, 420 | 600, 610, 620 | — | 2 | 2 | 2 | 3 | — | 1 | 1 | 2 |
| G6_Kakashi_Sharingan | 600 | 1501 | 310, 410 | 600, 610, 620 | — | 3 | 2 | 2 | 2 | — | 1 | 1 | 2 |
| kakashi | 600 | 2101 | 310, 410, 420 | 600, 610, 620 | — | 2 | 2 | 3 | 3 | — | 1 | — | 2 |
| G6_Yamato | 309, ifelse(statetype = a,503,500) | — | — | 309, 310, 311 | — | 3 | 1 | 1 | 3 | — | — | — | — |
| G6_Might_Guy | 15600, 600 | 610, 620, 15310, 15610, 15620 | 410 | 600, 610, 620 | 610, 620 | 4 | 1 | 2 | 3 | sim | 1 | 1 | 2 |
| G6_Might_Guy_8_Gates | 15600, 600 | 610, 620, 15310, 15610, 15620 | 410 | 600, 610, 620 | 610, 620 | 4 | 1 | 2 | 3 | sim | 1 | 1 | 2 |
| G6_Asuma | 600, ifelse(statetype = a,1280,1200) | — | 310, 320, 410, 420 | 600, 610, 620 | — | 3 | 1 | 3 | 3 | — | — | — | — |
| Kurenai | 600, ifelse(statetype = a,1280,1200) | 1801 | 310, 410, 420 | 600, 610, 620 | — | 4 | 1 | 2 | 2 | — | 1 | — | — |
| G6_Rock Lee | 600 | 1500 | 310, 415, 410, 420 | 600, 610, 620 | — | 3 | 2 | 3 | 3 | — | 3 | 1 | 2 |
| Tenten | 1080, 600 | — | 320, 410 | — | — | 1 | 1 | 1 | 0 | — | — | 1 | 2 |
| G6_Neji | 600, ifelse(statetype = a,1080,1000), ifelse(statetype = a,1180,1100), ifelse(statetype = a,1480,1400) | — | 310, 410, 420 | 600, 610 | — | 3 | 1 | 3 | 2 | — | — | 1 | — |
| G6_Shikamaru | 1380, 600 | — | 310, 320, 410, 300 | 600, 610, 620 | — | 4 | 3 | 2 | 3 | — | — | — | 2 |
| G6_Ino | 600, ifelse(statetype = a,1280,1200) | — | 300, 410, 420 | 600, 610, 620 | — | 4 | 1 | 2 | 2 | — | 1 | 1 | — |
| Choji | 1280, 2600, 600 | — | 400, 410, 420 | 600, 610, 620 | — | 3 | 1 | 2 | 3 | — | 1 | 1 | — |
| G6_Kiba | 600 | — | 310, 320, 410 | 600, 610, 620 | — | 2 | 1 | 1 | 2 | — | — | 1 | 2 |
| G6_Hinata | 312, ifelse(statetype = a,503,500), ifelse(statetype = a,509,505), ifelse(statetype = a,518,515), ifelse(statetype = a,525,521), ifelse(statetype = a,561,556), ifelse(statetype = a,571,566) | — | — | 312, 313, 314 | — | 3 | 1 | 1 | 2 | — | — | 1 | — |
| G6_Shino | 600, ifelse(statetype = a,1280,1200) | — | 420 | 600, 610, 620 | — | 3 | 1 | 1 | 3 | — | — | 1 | — |
| G6_Gaara | 600, ifelse(statetype = a,1180,1100), ifelse(statetype = a,1280,1200) | — | 310, 410 | 600, 610, 620 | — | 3 | 2 | 2 | 3 | — | — | — | 2 |
| G6_Temari | 600 | — | — | 600, 610, 620 | — | 2 | 1 | 1 | 3 | — | 1 | — | 2 |
| G6_Kankuro | 600 | — | — | 600, 610, 620 | — | 1 | 1 | 1 | 3 | — | — | — | 2 |
| G6_Orochimaru | 600 | 16400 | 310, 410 | 600, 610, 620 | — | 3 | 2 | 2 | 3 | — | — | — | — |
| G6_Tsunade | 600 | — | 310, 410 | 600, 610, 620 | — | 2 | 2 | 2 | 3 | — | 1 | 1 | — |
| G6_Jiraiya | 15600, 3001, 600 | 15320 | 310, 320, 410 | 600, 610, 620 | — | 3 | 3 | 2 | 3 | — | — | — | 2 |
| G6_Jiraiya_Sennin | 15600, 3001, 600 | 15320 | 310, 320, 410 | 600, 610, 620 | — | 3 | 3 | 2 | 3 | — | — | — | 2 |
| Hashirama | 600, 800, 900 | — | 310, 400, 420 | 600, 610 | — | 2 | 2 | 1 | 2 | — | — | — | — |
| G6_Hashirama_Sennin | 600 | — | 310, 420 | 600, 610 | — | 2 | 2 | 1 | 2 | — | — | — | — |
| G6_Tobirama | 600 | — | 310, 320, 420 | 600, 610, 620 | — | 2 | 2 | 1 | 3 | — | — | — | — |
| Hiruzen | 600 | — | 310, 320, 410 | 600, 610, 620 | — | 2 | 2 | 2 | 3 | — | — | 1 | — |
| Minato | 600 | 215 | 310, 320, 410, 420 | 600, 610 | 215 | 1 | 1 | 1 | 2 | sim | — | — | 2 |
| G6_Minato_Jonin | 600 | 1301, 215, 330 | 310, 320, 410, 420 | 600, 610 | 215 | 1 | 1 | 1 | 2 | sim | — | — | 2 |
| G6_Minato_KCM | 600 | — | 310, 320, 410, 420 | 600, 610, 620 | — | 2 | 2 | 2 | 3 | — | 1 | — | — |
| Obito_Kid | 600, ifelse(statetype = a,1080,1000), ifelse(statetype = a,1180,1100) | — | 310, 410 | 600, 610 | — | 2 | 2 | 2 | 2 | — | — | 1 | 2 |
| C-Rin | 600, ifelse(statetype = a,1280,1200) | — | 310, 400 | 600, 610, 620 | — | 3 | 2 | 1 | 2 | — | — | 1 | 2 |
| G6_Onoki | 600 | — | — | 600 | — | 2 | 1 | 1 | 1 | — | — | 1 | — |
| G6_Mizukage_Mei | 600, ifelse(statetype = a,1280,1200) | — | 310, 320, 400 | 600, 610 | — | 3 | 3 | 1 | 2 | — | — | — | 2 |
| G6_Raikage_Ay | 600, ifelse(statetype = a,1580,1500) | — | 310, 320, 410, 420 | 600, 610, 620 | — | 2 | 2 | 3 | 3 | — | 1 | 1 | 2 |
| Darui | 1080, 600 | — | 310, 410, 400 | 600, 610 | — | 2 | 1 | 1 | 2 | — | — | 1 | 2 |
| G6_Kabuto | 600, ifelse(statetype = a,1280,1200) | 1501, 420, 3210, 3250 | 400, 410, 420 | 600, 610, 620 | 420 | 3 | 1 | 3 | 3 | sim | 1 | — | — |
| Kabuto | 2600, 600 | — | 320, 410 | 600, 610 | — | 1 | 1 | 2 | 2 | — | 1 | — | — |
| G6_Kabuto_Sennin | 600 | — | 310, 410, 420 | 600, 610, 620 | — | 3 | 2 | 3 | 3 | — | — | 1 | — |
| J'War Orochimaru | 221 | — | — | 221, 222, 223 | — | 2 | 1 | 1 | 2 | — | — | — | — |
| G6_Juugo | 600, ifelse(statetype = a,1180,1100), ifelse(statetype = a,1280,1200) | — | 400, 410 | 600, 610, 620 | — | 3 | 1 | 3 | 3 | — | 1 | 1 | — |
| G6_Karin | 600 | — | 300, 410, 400 | 600, 610, 620 | — | 4 | 1 | 1 | 3 | — | 1 | — | 2 |
| G6_Suigetsu | 1580, 600 | — | 300, 410, 420 | 600, 610, 620 | — | 4 | 1 | 3 | 2 | — | — | — | 2 |
| G6_Itachi | 600, ifelse(statetype = a,1180,1100) | 330 | 310, 410 | 600, 610 | — | 2 | 2 | 2 | 2 | — | — | — | — |
| G6_Kisame | 600 | — | 310, 410, 420 | 600, 610, 620 | — | 2 | 2 | 3 | 3 | — | 0 | — | — |
| G6_Deidara | 600 | — | 410 | 600, 610 | — | 2 | 1 | 2 | 2 | — | — | — | 2 |
| G6_Hiruko | 600, ifelse(statetype = a,1580,1500) | 1580 | 310 | 600, 610, 620 | — | 3 | 3 | 1 | 3 | — | — | — | 2 |
| G6_Sasori | 600 | — | — | 600, 610, 620 | — | 3 | 1 | 1 | 3 | — | — | — | — |
| G6_Hidan | 600, ifelse(statetype = a,1180,1100) | — | 410, 420 | 600, 610, 620 | — | 2 | 1 | 3 | 3 | — | 1 | 1 | 2 |
| G6_Kakuzu | 600 | — | 400, 410, 420 | 600, 610 | — | 3 | 1 | 2 | 2 | — | — | — | — |
| G6_Pain | 600, ifelse(statetype = a,1080,1000) | — | 310, 320, 410 | 600, 610, 620 | — | 1 | 2 | 1 | 2 | — | — | — | — |
| G6_Konan | 1480, 600 | — | 400 | 600, 610, 620 | — | 4 | 1 | 1 | 2 | — | — | 1 | 2 |
| G6_Mifune | 600, ifelse(statetype = a,1180,1100), ifelse(statetype = a,1280,1200) | 1300 | 400, 415, 410, 420 | 600, 610, 620 | — | 3 | 1 | 1 | 3 | — | 1 | 1 | 2 |
| G6_Hanzo | 600, ifelse(statetype = a,1280,1200) | 1703, 1704, 320 | 310, 320, 410, 400 | 600, 610, 620 | 320 | 3 | 3 | 2 | 3 | sim | — | — | — |
| G6_Chiyo_Baa | 600 | — | — | 600, 610, 620 | — | 3 | 1 | 1 | 3 | — | — | — | 2 |
| Kimimaro | 2600, 600 | — | 310, 410 | 600, 610, 620 | — | 1 | 2 | 2 | 1 | — | 1 | 1 | 2 |
| G6_Zabuza | 600, ifelse(statetype = a,1580,1500) | 3225 | 300, 410, 420 | 600, 610, 620 | — | 4 | 3 | 1 | 3 | — | — | — | — |
| G6_Haku | 600, ifelse(statetype = a,1280,1200) | 1301 | 310, 410, 420 | 600, 610, 620 | — | 3 | 2 | 5 | 3 | — | — | 1 | — |
| G6_Deidara_Edo | 3001, 600 | — | 410 | 600, 610 | — | 2 | 1 | 2 | 2 | — | — | — | 2 |
| Nagato | 1080, 1480, 1600, 600 | — | 310, 410, 420 | 600, 610 | — | 2 | 2 | 1 | 2 | — | — | — | — |
| G6_Itachi_Edo | 600 | — | 410 | 600, 610 | — | 2 | 1 | 2 | 2 | — | — | — | 2 |
| G6_Danzo | 600, ifelse(statetype = a,1180,1000) | — | 300, 410, 420 | 600, 610, 620 | — | 3 | 1 | 3 | 3 | — | — | — | 2 |
| Obito_Zetsu | 1120, 600 | 310, 320 | 310, 320, 410, 400 | 600, 610, 620 | 310, 320 | 3 | 1 | 1 | 3 | sim | — | — | — |
| G6_MaskedMan | 3001, 600, ifelse(statetype = a,1080,1000), ifelse(statetype = a,1180,1100) | 420, 620 | 310, 415, 410, 420 | 600, 610 | 420 | 2 | 2 | 4 | 2 | sim | — | — | — |
| G6_Tobi | 600, ifelse(statetype = a,17080,17000) | 1500, 423 | 310, 320, 410, 420 | 600, 610, 620 | — | 4 | 3 | 2 | 2 | — | — | — | — |
| G6_Tobi_War | 600, ifelse(statetype = a,1180,1100), ifelse(statetype = a,1480,1400) | 320, 330, 610, 620 | 310, 320, 410, 400 | 600 | 320 | 3 | 3 | 2 | 1 | sim | — | — | 2 |
| G6_Obito | 600, ifelse(statetype = a,1080,1000) | 210, 420, 430, 620 | 310, 410, 420 | 600, 610 | 210, 420 | 2 | 3 | 2 | 2 | sim | — | — | 2 |
| G6_Obito_Rikudou | 2600, 600 | 210, 420, 430, 620, 2220 | 310, 410, 420 | 600, 610, 620 | 210, 420, 620 | 2 | 3 | 2 | 2 | sim | — | — | — |
| Yugito | 600 | — | 310, 320, 420 | 600, 610, 620 | — | 2 | 2 | 2 | 3 | — | 1 | — | 2 |
| Yagura | 600, ifelse(statetype = a,1180,1100) | — | 310 | 600, 610, 620 | — | 1 | 2 | 1 | 3 | — | — | — | — |
| Han | 600 | — | 300, 415, 410, 400 | 600, 610, 620 | — | 4 | 1 | 3 | 1 | — | 1 | — | — |
| G6_Utakata | 600, ifelse(statetype = a,1080,1000) | — | — | 600, 610 | — | 3 | 1 | 1 | 2 | — | — | 1 | — |
| Fuu | 600, 610, 620 | — | 410, 420 | 610, 620 | — | 1 | 1 | 1 | 1 | — | 1 | 1 | 2 |
| G6_Killer_Bee | 11600, 600 | 1301 | 310, 320, 410, 420 | 600, 610, 620 | — | 4 | 3 | 2 | 3 | — | — | — | — |
| G6_Madara | 3001, 600 | — | 310, 410 | 600, 610, 620 | — | 3 | 2 | 2 | 3 | — | — | — | — |
| Madara | 2600, 600, 630, 640 | — | 310, 410 | 600, 610, 620 | — | 2 | 2 | 2 | 3 | — | — | — | — |
| SK'Madara Rikudou | 1050, 110, 111, 1150, 300 | — | — | 300, 301, 302 | — | 1 | 1 | 1 | 3 | — | 1 | — | — |
| Mecha_Naruto | 600, 610 | — | 310 | 600, 610 | — | 4 | 1 | 1 | 3 | — | 1 | — | 2 |
| G6_Kushina | 600, ifelse(statetype = a,1080,1000), ifelse(statetype = a,1280,1200) | — | 410, 420 | 600, 610, 620 | — | 3 | 1 | 1 | 3 | — | 1 | — | 2 |
| G6_Yahiko | 600 | — | 310, 320, 410, 420 | 600, 610, 620 | — | 2 | 3 | 3 | 3 | — | — | — | 2 |
| G6_Shisui | 600 | 430 | 410, 420 | 600 | — | 2 | 1 | 3 | 1 | — | 1 | — | — |
| Zetsu_Rumble | 600, 610, 620 | — | — | 600, 610, 620 | — | 1 | 2 | 2 | 1 | — | 1 | — | — |
| G6_Kaguya | 600 | — | 410 | 600, 610, 620 | — | 3 | 1 | 2 | 3 | — | — | — | 2 |
| G6_Boruto | 600 | — | 310, 410 | 600, 610, 620 | — | 2 | 3 | 1 | 3 | — | — | 1 | 2 |
| Boruto time skip | 1007, 600, 7560, 7600 | 335, 7751, 3175 | 310, 410, 420 | 600, 610, 620 | — | 1 | 3 | 2 | 3 | — | — | 1 | 2 |
| kawaki | 1080, 10802, 600 | — | — | 600, 610, 620 | — | 2 | 1 | 1 | 3 | — | — | — | 2 |
| G6_Sarada | 600, ifelse(statetype = a,1080,1000), ifelse(statetype = a,1180,1100) | — | 410 | 600, 610 | — | 2 | 1 | 1 | 2 | — | — | 1 | 2 |
| G6_Mitsuki | 600, ifelse(statetype = a,1280,1200) | — | 310, 410 | 600, 610, 620 | — | 3 | 3 | 2 | 3 | — | — | 1 | 2 |
| SK'Konohamaru Sensei Re-work | 1020, 110, 111, 1120, 1220, 1320, 600 | — | 220 | 600, 610, 620 | — | 3 | 1 | 1 | 3 | — | — | — | 2 |
| Chocho | 2600, 600, ifelse(statetype = a,1180,1100), ifelse(statetype = a,1280,1200), ifelse(statetype = a,3180,3100) | — | 310, 320, 410, 420 | 600, 610, 620 | — | 2 | 1 | 3 | 3 | — | 1 | — | 2 |
| inojin | 600, ifelse(statetype = a,1480,1400) | — | 310, 410, 420 | 600, 610, 620 | — | 3 | 3 | 2 | 3 | — | 1 | — | 2 |
| Hagoromo_Otsutsuki | 600, 610, 620, 630, 640 | — | 310, 410 | — | — | 2 | 1 | 1 | 0 | — | — | 1 | 2 |
| hamura_Otsutsuki | 600, 610 | — | 310, 410 | 600 | — | 2 | 1 | 1 | 1 | — | — | — | — |
| Ashura_Otsutsuki | 600 | — | 310, 410 | 600, 610, 620 | — | 2 | 1 | 1 | 3 | — | — | — | — |
| Indra | 600 | 310, 320 | 310, 320 | — | 310, 320 | 2 | 1 | 1 | 0 | sim | — | 1 | 2 |
| Ba'Ootsutsuki-Momoshiki'J-NSSNT | 110, 115, 600, 610, 620 | — | — | 600, 610 | — | 1 | 1 | 1 | 1 | — | — | — | — |
| G6_Shukaku | — | — | — | — | — | 0 | 1 | 0 | 0 | — | — | — | — |
| G6_Matatabi | 600, ifelse(statetype = a,1080,1000), ifelse(statetype = a,1280,1200) | — | — | — | — | 1 | 1 | 1 | 0 | — | — | — | — |
| G6_Isobu | 600, ifelse(statetype = a,1080,1000), ifelse(statetype = a,1280,1200) | — | — | — | — | 1 | 1 | 1 | 0 | — | — | — | — |
| G6_Son_Goku | 600, ifelse(statetype = a,1080,1000), ifelse(statetype = a,1280,1200) | — | — | — | — | 1 | 1 | 1 | 0 | — | — | — | — |
| G6_Kokuo | 600, ifelse(statetype = a,1080,1000), ifelse(statetype = a,1280,1200) | — | — | — | — | 1 | 1 | 1 | 0 | — | — | — | — |
| G6_Saiken | — | — | — | — | — | 0 | 1 | 0 | 0 | — | — | — | — |
| G6_Chomei | — | — | — | — | — | 0 | 0 | 0 | 0 | — | — | — | 2 |
| G6_Gyuki | — | — | — | — | — | 1 | 1 | 1 | 0 | — | — | — | — |
| G6_Kurama | 600, ifelse(statetype = a,1080,1000), ifelse(statetype = a,1280,1200) | — | — | — | — | 0 | 1 | 0 | 0 | — | — | — | — |
| G6_Datara | — | — | — | — | — | 1 | 1 | 1 | 0 | — | — | — | — |
| Kurama_Chakra_Mode | — | — | — | — | — | 0 | 1 | 0 | 0 | — | — | — | — |
| G6_Gedo_Mazou | 600, ifelse(statetype = a,1080,1000), ifelse(statetype = a,1280,1200) | — | — | — | — | 0 | 1 | 0 | 0 | — | — | — | — |
