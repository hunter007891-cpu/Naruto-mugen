# Conexões e teste de defesa da 0.39.8

Cada linha representa uma abertura e uma técnica. Faça o comando logo no impacto, invertendo as direções se o adversário estiver à esquerda. Distâncias em unidades do port, primeiro com o adversário à direita, depois à esquerda. Cada valor é a primeira distância que funcionou entre 100 e 380, em passos de 40. O teste usou chakra cheio e um alvo de índice 100.

**Contínuo** indica que nos dois sentidos o adversário tentou defender após o primeiro contato e continuou em reação até o golpe seguinte, com contador mínimo de dois e sem guarda registrada. **Contato** indica acerto contra o alvo passivo nos dois sentidos, sem passar no critério anterior. A tabela cobre os casos positivos e não garante o mesmo resultado em outras distâncias ou contra outros personagens. Os TSV contêm também as falhas. Os nomes vêm dos arquivos do jogo e podem ser genéricos.

| Pasta | Abertura | Comando | Técnica | Estado | Chakra | Resultado | Distâncias |
|---|---|---|---|---|---|---|---|
| G6_Naruto_Kid | X | ↓↘→ X | rasengan | 1000 | 500 | Contato | 180 / 180 |
| G6_Naruto_Kid | □ | ↓↘→ X | rasengan | 1000 | 500 | Contato | 100 / 100 |
| G6_Naruto_Kid | △ | ↓↘→ X | rasengan | 1000 | 500 | Contato | 100 / 100 |
| G6_Naruto_Kid | X | ↓↙← □ | sexy jutsu | 1300 | 500 | Contato | 100 / 100 |
| G6_Naruto_Kid | □ | ↓↙← □ | sexy jutsu | 1300 | 500 | Contato | 100 / 100 |
| G6_Naruto_Kid | △ | ↓↙← □ | sexy jutsu | 1300 | 500 | Contato | 100 / 100 |
| G6_Naruto_Kid | X | ↓↘→ △ | bunshin rendan | 1400 | 1000 | Contínuo | 260 / 260 |
| G6_Naruto_Kid | △ | ↓↘→ △ | bunshin rendan | 1400 | 1000 | Contínuo | 180 / 180 |
| G6_Naruto_Kid | X | ↓↙← △ | kage bunshin assault | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Naruto_Kid | □ | ↓↙← △ | kage bunshin assault | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Naruto_Kid | △ | ↓↙← △ | kage bunshin assault | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Naruto_Kid | X | ↓↘→ □+X | kuchiyose gamabunta | 3000 | 2000 | Contato | 100 / 100 |
| G6_Naruto_Kid | □ | ↓↘→ □+X | kuchiyose gamabunta | 3000 | 2000 | Contato | 100 / 100 |
| G6_Naruto_Kid | △ | ↓↘→ □+X | kuchiyose gamabunta | 3000 | 2000 | Contato | 100 / 100 |
| G6_Naruto_Kid | X | ↓↘→ □+△ | uzumaki barrage | 3100 | 2500 | Contínuo | 140 / 140 |
| G6_Naruto_Kid | □ | ↓↘→ □+△ | uzumaki barrage | 3100 | 2500 | Contínuo | 140 / 140 |
| G6_Naruto_Kid | △ | ↓↘→ □+△ | uzumaki barrage | 3100 | 2500 | Contínuo | 140 / 140 |
| G6_Naruto | X | ↓↙← □ | kuchiyose gamakichi | 1300 | 500 | Contato | 100 / 100 |
| G6_Naruto | X | ↓↘→ △ | rasenrengan | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Naruto | X | ↓↘→ □+△ | naruto rendan | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Naruto | X | ↓↘→ X+△ | fuuton rasen shuriken | 3200 | 3000 | Contato | 100 / 100 |
| naruto_1_cola | X | ↓↘→ X | kuchiyose gamakichi | 1000 | 500 | Contato | 100 / 100 |
| naruto_1_cola | □ | ↓↘→ X | kuchiyose gamakichi | 1000 | 500 | Contato | 100 / 100 |
| naruto_1_cola | △ | ↓↘→ X | kuchiyose gamakichi | 1000 | 500 | Contato | 100 / 100 |
| naruto_1_cola | X | ↓↙← △ | kuchiyose gamatatsu | 1200 | 1000 | Contínuo | 100 / 100 |
| naruto_1_cola | □ | ↓↙← △ | kuchiyose gamatatsu | 1200 | 1000 | Contínuo | 100 / 100 |
| naruto_1_cola | △ | ↓↙← △ | kuchiyose gamatatsu | 1200 | 1000 | Contínuo | 100 / 100 |
| naruto_1_cola | X | ↓↘→ X+△ | fuuton rasen shuriken | 3000 | 3000 | Contato | 220 / 220 |
| naruto_1_cola | □ | ↓↘→ X+△ | fuuton rasen shuriken | 3000 | 3000 | Contato | 180 / 180 |
| naruto_1_cola | △ | ↓↘→ X+△ | fuuton rasen shuriken | 3000 | 3000 | Contato | 180 / 180 |
| naruto_1_cola | X | ↓↘→ △ | rasenrengan | 9000 | 1000 | Contato | 100 / 100 |
| naruto_1_cola | □ | ↓↘→ △ | rasenrengan | 9000 | 1000 | Contato | 100 / 100 |
| naruto_1_cola | △ | ↓↘→ △ | rasenrengan | 9000 | 1000 | Contato | 100 / 100 |
| naruto_1_cola | X | ↓↘→ □ | kuchiyose gamakichi | 17101 | 500 | Contínuo | 100 / 100 |
| naruto_1_cola | □ | ↓↘→ □ | kuchiyose gamakichi | 17101 | 500 | Contínuo | 100 / 100 |
| naruto_1_cola | △ | ↓↘→ □ | kuchiyose gamakichi | 17101 | 500 | Contínuo | 100 / 100 |
| naruto_1_cola | X | ↓↙← □ | kuchiyose gamakichi | 17200 | 500 | Contínuo | 100 / 100 |
| naruto_1_cola | □ | ↓↙← □ | kuchiyose gamakichi | 17200 | 500 | Contínuo | 100 / 100 |
| naruto_1_cola | △ | ↓↙← □ | kuchiyose gamakichi | 17200 | 500 | Contínuo | 100 / 100 |
| G6_Naruto_4_Tails | X | ↓↙← △ | kuchiyose gamatatsu | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Naruto_Sennin | X | ↓↘→ △ | sempou rasengan | 1000 | 1500 | Contínuo | 220 / 220 |
| G6_Naruto_Sennin | □ | ↓↘→ △ | sempou rasengan | 1000 | 1500 | Contato | 100 / 100 |
| G6_Naruto_Sennin | △ | ↓↘→ △ | sempou rasengan | 1000 | 1500 | Contínuo | 220 / 220 |
| G6_Naruto_Sennin | X | ↓↘→ X | rasenrengan | 1400 | 1000 | Contato | 100 / 100 |
| G6_Naruto_Sennin | □ | ↓↘→ X | rasenrengan | 1400 | 1000 | Contato | 100 / 100 |
| G6_Naruto_Sennin | △ | ↓↘→ X | rasenrengan | 1400 | 1000 | Contato | 100 / 100 |
| G6_Naruto_Sennin | X | ↓↙← △ | bushin charge | 1900 | 1000 | Contato | 100 / 100 |
| G6_Naruto_Sennin | □ | ↓↙← △ | bushin charge | 1900 | 1000 | Contato | 100 / 100 |
| G6_Naruto_Sennin | △ | ↓↙← △ | bushin charge | 1900 | 1000 | Contato | 100 / 100 |
| G6_Naruto_KCM2 | X | ↓↙← X | sempou rasengan bushin | 1300 | 1000 | Contato | 220 / 220 |
| G6_Naruto_KCM2 | □ | ↓↙← X | sempou rasengan bushin | 1300 | 1000 | Contato | 100 / 100 |
| G6_Naruto_KCM2 | △ | ↓↙← X | sempou rasengan bushin | 1300 | 1000 | Contato | 220 / 220 |
| G6_Naruto_KCM2 | X | ↓↘→ △ | cho oodama rasengan | 1500 | 1500 | Contínuo | 100 / 100 |
| G6_Naruto_KCM2 | □ | ↓↘→ △ | cho oodama rasengan | 1500 | 1500 | Contínuo | 100 / 100 |
| G6_Naruto_KCM2 | △ | ↓↘→ △ | cho oodama rasengan | 1500 | 1500 | Contínuo | 100 / 100 |
| G6_Naruto_KCM2 | X | ↓↘→ □+△ | super 2 | 3100 | 2500 | Contato | 100 / 100 |
| G6_Naruto_KCM2 | □ | ↓↘→ □+△ | super 2 | 3100 | 2500 | Contato | 100 / 100 |
| G6_Naruto_KCM2 | △ | ↓↘→ □+△ | super 2 | 3100 | 2500 | Contato | 100 / 100 |
| G6_Naruto_Bijuu | X | ↓↘→ X | sempou rasengan | 1000 | 1000 | Contato | 100 / 100 |
| G6_Naruto_Bijuu | □ | ↓↘→ X | sempou rasengan | 1000 | 1000 | Contato | 100 / 100 |
| G6_Naruto_Bijuu | △ | ↓↘→ X | sempou rasengan | 1000 | 1000 | Contato | 100 / 100 |
| G6_Naruto_Bijuu | X | ↓↘→ □ | kurama hunt | 1300 | 1000 | Contínuo | 140 / 140 |
| G6_Naruto_Bijuu | □ | ↓↘→ □ | kurama hunt | 1300 | 1000 | Contínuo | 140 / 140 |
| G6_Naruto_Bijuu | △ | ↓↘→ □ | kurama hunt | 1300 | 1000 | Contínuo | 140 / 140 |
| G6_Naruto_Bijuu | X | ↓↙← △ | cho oodama rasengan | 1500 | 1500 | Contínuo | 100 / 100 |
| G6_Naruto_Bijuu | □ | ↓↙← △ | cho oodama rasengan | 1500 | 1500 | Contínuo | 100 / 100 |
| G6_Naruto_Bijuu | △ | ↓↙← △ | cho oodama rasengan | 1500 | 1500 | Contínuo | 100 / 100 |
| G6_Naruto_Bijuu | X | ↓↘→ □+△ | super 2 | 3000 | 2500 | Contato | 100 / 100 |
| G6_Naruto_Bijuu | □ | ↓↘→ □+△ | super 2 | 3000 | 2500 | Contato | 180 / 180 |
| G6_Naruto_Bijuu | △ | ↓↘→ □+△ | super 2 | 3000 | 2500 | Contato | 180 / 180 |
| G6_Naruto_Bijuu | X | ↓↘→ □+X | super 1 | 17300 | 2000 | Contínuo | 140 / 140 |
| G6_Naruto_Bijuu | □ | ↓↘→ □+X | super 1 | 17300 | 2000 | Contínuo | 140 / 140 |
| G6_Naruto_Bijuu | △ | ↓↘→ □+X | super 1 | 17300 | 2000 | Contínuo | 140 / 140 |
| G6_Naruto_Rikudou | X | ↓↘→ X | sempou rasengan | 1000 | 1000 | Contato | 100 / 100 |
| G6_Naruto_Rikudou | □ | ↓↘→ X | sempou rasengan | 1000 | 1000 | Contato | 100 / 100 |
| G6_Naruto_Rikudou | △ | ↓↘→ X | sempou rasengan | 1000 | 1000 | Contato | 100 / 100 |
| G6_Naruto_Rikudou | X | ↓↘→ □ | kurama hunt | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Naruto_Rikudou | □ | ↓↘→ □ | kurama hunt | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Naruto_Rikudou | △ | ↓↘→ □ | kurama hunt | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Naruto_Rikudou | X | ↓↙← □ | fuuma shuriken | 1300 | 1000 | Contato | 100 / 100 |
| G6_Naruto_Rikudou | □ | ↓↙← □ | fuuma shuriken | 1300 | 1000 | Contato | 100 / 100 |
| G6_Naruto_Rikudou | △ | ↓↙← □ | fuuma shuriken | 1300 | 1000 | Contato | 100 / 100 |
| G6_Naruto_Rikudou | X | ↓↘→ △ | rasenrengan | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Naruto_Rikudou | □ | ↓↘→ △ | rasenrengan | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Naruto_Rikudou | △ | ↓↘→ △ | rasenrengan | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Naruto_Rikudou | X | ↓↙← △ | cho oodama rasengan | 3000 | 1500 | Contato | 100 / 100 |
| G6_Naruto_Rikudou | □ | ↓↙← △ | cho oodama rasengan | 3000 | 1500 | Contato | 100 / 100 |
| G6_Naruto_Rikudou | △ | ↓↙← △ | cho oodama rasengan | 3000 | 1500 | Contato | 100 / 100 |
| G6_Naruto_Rikudou | X | ↓↘→ X+△ | super 3 | 3900 | 3000 | Contínuo | 100 / 100 |
| G6_Naruto_Rikudou | □ | ↓↘→ X+△ | super 3 | 3900 | 3000 | Contínuo | 100 / 100 |
| G6_Naruto_Rikudou | △ | ↓↘→ X+△ | super 3 | 3900 | 3000 | Contínuo | 100 / 100 |
| G6_Naruto_The_Last | X | ↓↘→ X | rasengan | 1000 | 1000 | Contato | 100 / 100 |
| G6_Naruto_The_Last | □ | ↓↘→ X | rasengan | 1000 | 1000 | Contato | 100 / 100 |
| G6_Naruto_The_Last | X | ↓↘→ □ | chakra punch | 1100 | 500 | Contínuo | 100 / 100 |
| G6_Naruto_The_Last | □ | ↓↘→ □ | chakra punch | 1100 | 500 | Contínuo | 100 / 100 |
| G6_Naruto_The_Last | X | ↓↙← □ | bunshin rendan | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Naruto_The_Last | □ | ↓↙← □ | bunshin rendan | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Naruto_The_Last | X | ↓↙← △ | bijuudama | 1500 | 1000 | Contato | 180 / 180 |
| G6_Naruto_The_Last | □ | ↓↙← △ | bijuudama | 1500 | 1000 | Contato | 260 / 260 |
| G6_Naruto_The_Last | X | ↓↘→ □+X | rasen shuriken tarengan | 3000 | 2000 | Contato | 100 / 100 |
| G6_Naruto_The_Last | □ | ↓↘→ □+X | rasen shuriken tarengan | 3000 | 2000 | Contato | 100 / 100 |
| G6_Naruto_The_Last | X | ↓↘→ □+△ | cho naruto rendan | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Naruto_The_Last | □ | ↓↘→ □+△ | cho naruto rendan | 3100 | 2500 | Contínuo | 140 / 140 |
| G6_Naruto_The_Last | X | ↓↘→ X+△ | cho oodama rasengan | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Naruto_The_Last | □ | ↓↘→ X+△ | cho oodama rasengan | 3200 | 3000 | Contato | 100 / 100 |
| G6_Sasuke_Kid | X | ↓↘→ X | chidori | 1000 | 500 | Contato | 100 / 100 |
| G6_Sasuke_Kid | △ | ↓↘→ X | chidori | 1000 | 500 | Contato | 100 / 100 |
| G6_Sasuke_Kid | X | ↓↘→ □ | fuuma shuriken | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Sasuke_Kid | △ | ↓↘→ □ | fuuma shuriken | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Sasuke_Kid | X | ↓↘→ △ | sasuke no taijutsu | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Sasuke_Kid | □ | ↓↘→ △ | sasuke no taijutsu | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Sasuke_Kid | △ | ↓↘→ △ | sasuke no taijutsu | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Sasuke_Kid | X | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Sasuke_Kid | □ | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Sasuke_Kid | △ | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Sasuke_Kid | X | ↓↘→ □+X | katon | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Sasuke_Kid | △ | ↓↘→ □+X | katon | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Sasuke_Kid | X | ↓↘→ □+△ | lions barrage | 3100 | 2500 | Contato | 100 / 100 |
| G6_Sasuke_Kid | △ | ↓↘→ □+△ | lions barrage | 3100 | 2500 | Contato | 100 / 100 |
| G6_Sasuke_Kid | X | ↓↘→ X+△ | katon gouryuuka no jutsu | 3200 | 3000 | Contato | 100 / 100 |
| G6_Sasuke_Kid | □ | ↓↘→ X+△ | katon gouryuuka no jutsu | 3200 | 3000 | Contato | 100 / 100 |
| G6_Sasuke_Kid | △ | ↓↘→ X+△ | katon gouryuuka no jutsu | 3200 | 3000 | Contato | 100 / 100 |
| G6_Sasuke_Hebi | X | ↓↘→ X | chidori | 1000 | 500 | Contato | 100 / 100 |
| G6_Sasuke_Hebi | □ | ↓↘→ X | chidori | 1000 | 500 | Contato | 100 / 100 |
| G6_Sasuke_Hebi | △ | ↓↘→ X | chidori | 1000 | 500 | Contato | 100 / 100 |
| G6_Sasuke_Hebi | X | ↓↘→ △ | kuchiyose manda | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi | □ | ↓↘→ △ | kuchiyose manda | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi | △ | ↓↘→ △ | kuchiyose manda | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi | X | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Sasuke_Hebi | □ | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Sasuke_Hebi | △ | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Sasuke_Hebi | X | ↓↘→ □+X | chidori eiso | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi | □ | ↓↘→ □+X | chidori eiso | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi | △ | ↓↘→ □+X | chidori eiso | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi | X | ↓↘→ □+△ | chidori nagashi | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi | □ | ↓↘→ □+△ | chidori nagashi | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi | △ | ↓↘→ □+△ | chidori nagashi | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi | X | ↓↘→ X+△ | kirin | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi | □ | ↓↘→ X+△ | kirin | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi | △ | ↓↘→ X+△ | kirin | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi_BC | X | ↓↘→ X | chidori | 1000 | 500 | Contato | 100 / 100 |
| G6_Sasuke_Hebi_BC | □ | ↓↘→ X | chidori | 1000 | 500 | Contato | 300 / 300 |
| G6_Sasuke_Hebi_BC | △ | ↓↘→ X | chidori | 1000 | 500 | Contato | 100 / 100 |
| G6_Sasuke_Hebi_BC | X | ↓↘→ □ | fuuma shuriken | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi_BC | □ | ↓↘→ □ | fuuma shuriken | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi_BC | △ | ↓↘→ □ | fuuma shuriken | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi_BC | X | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Sasuke_Hebi_BC | □ | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Sasuke_Hebi_BC | △ | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Sasuke_Hebi_BC | X | ↓↘→ △ | shuriken rendan | 1700 | 1000 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi_BC | □ | ↓↘→ △ | shuriken rendan | 1700 | 1000 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi_BC | △ | ↓↘→ △ | shuriken rendan | 1700 | 1000 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi_BC | X | ↓↘→ □+X | chidori eiso | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi_BC | □ | ↓↘→ □+X | chidori eiso | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi_BC | △ | ↓↘→ □+X | chidori eiso | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi_BC | X | ↓↘→ □+△ | chidori nagashi | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi_BC | □ | ↓↘→ □+△ | chidori nagashi | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi_BC | △ | ↓↘→ □+△ | chidori nagashi | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi_BC | X | ↓↘→ X+△ | kirin | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi_BC | □ | ↓↘→ X+△ | kirin | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Sasuke_Hebi_BC | △ | ↓↘→ X+△ | kirin | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Sasuke_Akatsuki | X | ↓↘→ X | chidori | 1000 | 1000 | Contato | 100 / 100 |
| G6_Sasuke_Akatsuki | □ | ↓↘→ X | chidori | 1000 | 1000 | Contato | 100 / 100 |
| G6_Sasuke_Akatsuki | △ | ↓↘→ X | chidori | 1000 | 1000 | Contato | 100 / 100 |
| G6_Sasuke_Akatsuki | X | ↓↘→ □ | chidori zembon | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Sasuke_Akatsuki | □ | ↓↘→ □ | chidori zembon | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Sasuke_Akatsuki | △ | ↓↘→ □ | chidori zembon | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Sasuke_Akatsuki | X | ↓↙← □ | chidori nagashi | 1300 | 1500 | Contínuo | 100 / 100 |
| G6_Sasuke_Akatsuki | □ | ↓↙← □ | chidori nagashi | 1300 | 1500 | Contínuo | 100 / 100 |
| G6_Sasuke_Akatsuki | △ | ↓↙← □ | chidori nagashi | 1300 | 1500 | Contínuo | 100 / 100 |
| G6_Sasuke_Akatsuki | X | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Sasuke_Akatsuki | □ | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Sasuke_Akatsuki | △ | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Sasuke_Akatsuki | X | ↓↘→ △ | shuriken rendan | 1700 | 1000 | Contínuo | 100 / 100 |
| G6_Sasuke_Akatsuki | □ | ↓↘→ △ | shuriken rendan | 1700 | 1000 | Contínuo | 100 / 100 |
| G6_Sasuke_Akatsuki | △ | ↓↘→ △ | shuriken rendan | 1700 | 1000 | Contínuo | 100 / 100 |
| G6_Sasuke_Akatsuki | X | ↓↘→ □+X | chidori eiso | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Sasuke_Akatsuki | □ | ↓↘→ □+X | chidori eiso | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Sasuke_Akatsuki | △ | ↓↘→ □+X | chidori eiso | 3000 | 2000 | Contato | 100 / 100 |
| G6_Sasuke_Akatsuki | X | ↓↘→ □+△ | tsukuyomi | 3100 | 2500 | Contato | 100 / 100 |
| G6_Sasuke_Akatsuki | □ | ↓↘→ □+△ | tsukuyomi | 3100 | 2500 | Contato | 100 / 100 |
| G6_Sasuke_Akatsuki | △ | ↓↘→ □+△ | tsukuyomi | 3100 | 2500 | Contato | 100 / 100 |
| G6_Sasuke_Akatsuki | X | ↓↘→ X+△ | amaterasu | 3200 | 3000 | Contato | 100 / 100 |
| G6_Sasuke_Akatsuki | □ | ↓↘→ X+△ | amaterasu | 3200 | 3000 | Contato | 100 / 100 |
| G6_Sasuke_Akatsuki | △ | ↓↘→ X+△ | amaterasu | 3200 | 3000 | Contato | 100 / 100 |
| G6_Sasuke_Taka | X | ↓↘→ X | chidori | 1000 | 1000 | Contato | 100 / 100 |
| G6_Sasuke_Taka | □ | ↓↘→ X | chidori | 1000 | 1000 | Contato | 100 / 100 |
| G6_Sasuke_Taka | △ | ↓↘→ X | chidori | 1000 | 1000 | Contato | 100 / 100 |
| G6_Sasuke_Taka | X | ↓↙← □ | chidori nagashi | 1300 | 1500 | Contínuo | 100 / 100 |
| G6_Sasuke_Taka | □ | ↓↙← □ | chidori nagashi | 1300 | 1500 | Contínuo | 100 / 100 |
| G6_Sasuke_Taka | △ | ↓↙← □ | chidori nagashi | 1300 | 1500 | Contínuo | 100 / 100 |
| G6_Sasuke_Taka | X | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Sasuke_Taka | □ | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Sasuke_Taka | △ | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Sasuke_Taka | X | ↓↘→ △ | chidori eiso | 1700 | 1500 | Contínuo | 100 / 100 |
| G6_Sasuke_Taka | □ | ↓↘→ △ | chidori eiso | 1700 | 1500 | Contínuo | 100 / 100 |
| G6_Sasuke_Taka | △ | ↓↘→ △ | chidori eiso | 1700 | 1500 | Contínuo | 100 / 100 |
| G6_Sasuke_Taka | X | ↓↘→ □+X | amaterasu | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Sasuke_Taka | □ | ↓↘→ □+X | amaterasu | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Sasuke_Taka | X | ↓↘→ X+△ | susanoo arrow | 3200 | 3000 | Contato | 220 / 220 |
| G6_Sasuke_Taka | □ | ↓↘→ X+△ | susanoo arrow | 3200 | 3000 | Contato | 220 / 220 |
| G6_Sasuke_Taka | △ | ↓↘→ X+△ | susanoo arrow | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Sasuke_War | X | ↓↘→ X | chidori | 1000 | 1000 | Contato | 100 / 100 |
| G6_Sasuke_War | □ | ↓↘→ X | chidori | 1000 | 1000 | Contato | 100 / 100 |
| G6_Sasuke_War | △ | ↓↘→ X | chidori | 1000 | 1000 | Contato | 100 / 100 |
| G6_Sasuke_War | X | ↓↘→ □ | amaterasu entenka | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Sasuke_War | □ | ↓↘→ □ | amaterasu entenka | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Sasuke_War | △ | ↓↘→ □ | amaterasu entenka | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Sasuke_War | X | ↓↙← □ | chidori nagashi | 1300 | 1500 | Contato | 180 / 180 |
| G6_Sasuke_War | □ | ↓↙← □ | chidori nagashi | 1300 | 1500 | Contato | 100 / 100 |
| G6_Sasuke_War | △ | ↓↙← □ | chidori nagashi | 1300 | 1500 | Contínuo | 340 / 340 |
| G6_Sasuke_War | X | ↓↘→ △ | chidori eiso | 1400 | 1500 | Contínuo | 100 / 100 |
| G6_Sasuke_War | □ | ↓↘→ △ | chidori eiso | 1400 | 1500 | Contínuo | 100 / 100 |
| G6_Sasuke_War | △ | ↓↘→ △ | chidori eiso | 1400 | 1500 | Contínuo | 100 / 100 |
| G6_Sasuke_War | X | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Sasuke_War | □ | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Sasuke_War | △ | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Sasuke_War | X | ↓↘→ □+X | amaterasu | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Sasuke_War | △ | ↓↘→ □+X | amaterasu | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Sasuke_War | X | ↓↘→ □+△ | tsukuyomi | 3100 | 2500 | Contato | 180 / 180 |
| G6_Sasuke_War | □ | ↓↘→ □+△ | tsukuyomi | 3100 | 2500 | Contato | 100 / 100 |
| G6_Sasuke_War | △ | ↓↘→ □+△ | tsukuyomi | 3100 | 2500 | Contínuo | 340 / 340 |
| G6_Sasuke_War | X | ↓↘→ X+△ | susanoo arrow | 3200 | 3000 | Contínuo | 260 / 260 |
| G6_Sasuke_War | □ | ↓↘→ X+△ | susanoo arrow | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Sasuke_War | △ | ↓↘→ X+△ | susanoo arrow | 3200 | 3000 | Contínuo | 260 / 260 |
| Sasuke Indra | X | ↓↘→ X | chidori(hold) | 1000 | 1000 | Contínuo | 140 / 140 |
| Sasuke Indra | □ | ↓↘→ X | chidori(hold) | 1000 | 1000 | Contínuo | 140 / 140 |
| Sasuke Indra | △ | ↓↘→ X | chidori(hold) | 1000 | 1000 | Contínuo | 140 / 140 |
| Sasuke Indra | X | ↓↙← X | katon(hold) | 1100 | 1500 | Contínuo | 100 / 100 |
| Sasuke Indra | □ | ↓↙← X | katon(hold) | 1100 | 1500 | Contínuo | 100 / 100 |
| Sasuke Indra | △ | ↓↙← X | katon(hold) | 1100 | 1500 | Contínuo | 100 / 100 |
| Sasuke Indra | X | ↓↘→ □ | amaterasu | 1200 | 1500 | Contínuo | 100 / 100 |
| Sasuke Indra | □ | ↓↘→ □ | amaterasu | 1200 | 1500 | Contínuo | 100 / 100 |
| Sasuke Indra | △ | ↓↘→ □ | amaterasu | 1200 | 1500 | Contínuo | 100 / 100 |
| Sasuke Indra | X | ↓↘→ △ | shinra tensie | 1400 | 1000 | Contínuo | 100 / 100 |
| Sasuke Indra | □ | ↓↘→ △ | shinra tensie | 1400 | 1000 | Contínuo | 100 / 100 |
| Sasuke Indra | △ | ↓↘→ △ | shinra tensie | 1400 | 1000 | Contínuo | 100 / 100 |
| Sasuke Indra | X | ↓↘→ □+X | kuchiyose aoda | 1700 | 1000 | Contínuo | 100 / 100 |
| Sasuke Indra | □ | ↓↘→ □+X | kuchiyose aoda | 1700 | 1000 | Contínuo | 100 / 100 |
| Sasuke Indra | △ | ↓↘→ □+X | kuchiyose aoda | 1700 | 1000 | Contínuo | 100 / 100 |
| Sasuke Indra | X | ↓↘→ X+△ | chibaku tensei | 1800 | 2000 | Contato | 100 / 100 |
| Sasuke Indra | □ | ↓↘→ X+△ | chibaku tensei | 1800 | 2000 | Contato | 100 / 100 |
| Sasuke Indra | △ | ↓↘→ X+△ | chibaku tensei | 1800 | 2000 | Contato | 100 / 100 |
| Sasuke Indra | X | ↓↘→ □+△ | susano lv2 arrow | 1900 | 1500 | Contato | 260 / 260 |
| Sasuke Indra | □ | ↓↘→ □+△ | susano lv2 arrow | 1900 | 1500 | Contato | 220 / 220 |
| Sasuke Indra | △ | ↓↘→ □+△ | susano lv2 arrow | 1900 | 1500 | Contínuo | 100 / 100 |
| G6_Sasuke_The_Last | X | ↓↘→ X | chidori | 1000 | 1000 | Contato | 100 / 100 |
| G6_Sasuke_The_Last | □ | ↓↘→ X | chidori | 1000 | 1000 | Contato | 100 / 100 |
| G6_Sasuke_The_Last | △ | ↓↘→ X | chidori | 1000 | 1000 | Contato | 100 / 100 |
| G6_Sasuke_The_Last | X | ↓↘→ □ | amaterasu entenka | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Sasuke_The_Last | △ | ↓↘→ □ | amaterasu entenka | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Sasuke_The_Last | X | ↓↙← □ | kirin | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Sasuke_The_Last | □ | ↓↙← □ | kirin | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Sasuke_The_Last | △ | ↓↙← □ | kirin | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Sasuke_The_Last | X | ↓↘→ □+X | amaterasu | 3000 | 2000 | Contato | 100 / 100 |
| G6_Sasuke_The_Last | □ | ↓↘→ □+X | amaterasu | 3000 | 2000 | Contato | 100 / 100 |
| G6_Sasuke_The_Last | △ | ↓↘→ □+X | amaterasu | 3000 | 2000 | Contato | 100 / 100 |
| G6_Sasuke_The_Last | X | ↓↘→ □+△ | tsukuyomi | 3100 | 2500 | Contato | 100 / 100 |
| G6_Sasuke_The_Last | □ | ↓↘→ □+△ | tsukuyomi | 3100 | 2500 | Contato | 100 / 100 |
| G6_Sasuke_The_Last | △ | ↓↘→ □+△ | tsukuyomi | 3100 | 2500 | Contato | 100 / 100 |
| G6_Sasuke_The_Last | X | ↓↘→ X+△ | susanoo arrow | 3200 | 3000 | Contato | 100 / 100 |
| G6_Sasuke_The_Last | □ | ↓↘→ X+△ | susanoo arrow | 3200 | 3000 | Contato | 100 / 100 |
| G6_Sasuke_The_Last | △ | ↓↘→ X+△ | susanoo arrow | 3200 | 3000 | Contato | 100 / 100 |
| G6_Sakura | X | ↓↙← □ | kuchiyose katsuyu | 1600 | 1000 | Contato | 180 / 180 |
| G6_Sakura | □ | ↓↙← □ | kuchiyose katsuyu | 1600 | 1000 | Contato | 100 / 100 |
| G6_Sakura | X | ↓↘→ X+△ | power liberation | 3300 | 3000 | Contínuo | 100 / 100 |
| G6_Sakura | □ | ↓↘→ X+△ | power liberation | 3300 | 3000 | Contínuo | 100 / 100 |
| G6_Sakura_War | X | ↓↘→ X | okasho | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Sakura_War | □ | ↓↘→ X | okasho | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Sai | X | ↓↙← □ | choujuu giga mice | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Sai | □ | ↓↙← □ | choujuu giga mice | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Sai | △ | ↓↙← □ | choujuu giga mice | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Sai | X | ↓↙← X | choujuu giga snakes | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Sai | □ | ↓↙← X | choujuu giga snakes | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Sai | X | ↓↘→ △ | choujuu giga diving birds | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Sai | □ | ↓↘→ △ | choujuu giga diving birds | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Sai | △ | ↓↘→ △ | choujuu giga diving birds | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Sai | X | ↓↙← △ | choujuu giga eagle | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Sai | □ | ↓↙← △ | choujuu giga eagle | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Sai | X | ↓↘→ □+X | kyodai kami | 3000 | 2000 | Contato | 100 / 100 |
| G6_Sai | □ | ↓↘→ □+X | kyodai kami | 3000 | 2000 | Contato | 100 / 100 |
| G6_Sai | X | ↓↘→ □+△ | koshi tandan | 3100 | 2500 | Contato | 100 / 100 |
| G6_Sai | □ | ↓↘→ □+△ | koshi tandan | 3100 | 2500 | Contato | 100 / 100 |
| G6_Sai | △ | ↓↘→ □+△ | koshi tandan | 3100 | 2500 | Contato | 100 / 100 |
| G6_Sai | X | ↓↘→ X+△ | chojuu giga ryu | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Sai | □ | ↓↘→ X+△ | chojuu giga ryu | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Sai | △ | ↓↘→ X+△ | chojuu giga ryu | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Kakashi_Kid | X | ↓↙← △ | bushin attack | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Kakashi_Kid | □ | ↓↙← △ | bushin attack | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Kakashi_Kid | X | ↓↘→ X | raikiri | 1200 | 1000 | Contato | 100 / 100 |
| G6_Kakashi_Kid | □ | ↓↘→ X | raikiri | 1200 | 1000 | Contato | 100 / 100 |
| G6_Kakashi_Kid | X | ↓↘→ △ | kakashi no taijutsu | 1400 | 1000 | Contato | 100 / 100 |
| G6_Kakashi_Kid | □ | ↓↘→ △ | kakashi no taijutsu | 1400 | 1000 | Contato | 100 / 100 |
| G6_Kakashi_Kid | X | ↓↘→ □+X | raiju hashiri no jutsu | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Kakashi_Kid | □ | ↓↘→ □+X | raiju hashiri no jutsu | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Kakashi_Kid | X | ↓↘→ X+△ | shidori pride | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Kakashi_Kid | □ | ↓↘→ X+△ | shidori pride | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Kakashi_Sharingan | X | ↓↘→ X | raikiri | 1200 | 1000 | Contato | 100 / 100 |
| G6_Kakashi_Sharingan | □ | ↓↘→ X | raikiri | 1200 | 1000 | Contato | 100 / 100 |
| G6_Kakashi_Sharingan | X | ↓↘→ △ | kakashi no taijutsu | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Kakashi_Sharingan | □ | ↓↘→ △ | kakashi no taijutsu | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Kakashi_Sharingan | X | ↓↙← X | raiton bushin | 1900 | 1000 | Contínuo | 100 / 100 |
| G6_Kakashi_Sharingan | □ | ↓↙← X | raiton bushin | 1900 | 1000 | Contínuo | 100 / 100 |
| G6_Kakashi_Sharingan | X | ↓↘→ □ | raiju hashiri no jutsu | 2870 | 1000 | Contato | 100 / 100 |
| G6_Kakashi_Sharingan | □ | ↓↘→ □ | raiju hashiri no jutsu | 2870 | 1000 | Contato | 100 / 100 |
| G6_Kakashi_Sharingan | X | ↓↙← △ | genjutsu sharingan | 2900 | 500 | Contato | 100 / 100 |
| G6_Kakashi_Sharingan | □ | ↓↙← △ | genjutsu sharingan | 2900 | 500 | Contato | 100 / 100 |
| G6_Kakashi_Sharingan | X | ↓↘→ □+△ | raikiri so raising | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Kakashi_Sharingan | □ | ↓↘→ □+△ | raikiri so raising | 3100 | 2500 | Contínuo | 100 / 100 |
| kakashi | X | ↓↘→ X | katon(hold) | 1000 | 1000 | Contínuo | 100 / 100 |
| kakashi | □ | ↓↘→ X | katon(hold) | 1000 | 1000 | Contínuo | 100 / 100 |
| kakashi | △ | ↓↘→ X | katon(hold) | 1000 | 1000 | Contínuo | 100 / 100 |
| kakashi | X | ↓↙← X | suiton suiryudan no jutsu | 1100 | 1000 | Contato | 100 / 100 |
| kakashi | □ | ↓↙← X | suiton suiryudan no jutsu | 1100 | 1000 | Contato | 100 / 100 |
| kakashi | △ | ↓↙← X | suiton suiryudan no jutsu | 1100 | 1000 | Contato | 100 / 100 |
| kakashi | X | ↓↘→ □ | raikiri(hold) | 1200 | 1000 | Contato | 100 / 100 |
| kakashi | □ | ↓↘→ □ | raikiri(hold) | 1200 | 1000 | Contato | 100 / 100 |
| kakashi | △ | ↓↘→ □ | raikiri(hold) | 1200 | 1000 | Contato | 100 / 100 |
| kakashi | X | ↓↙← □ | rasengan | 1300 | 1000 | Contato | 100 / 100 |
| kakashi | □ | ↓↙← □ | rasengan | 1300 | 1000 | Contato | 100 / 100 |
| kakashi | △ | ↓↙← □ | rasengan | 1300 | 1000 | Contato | 100 / 100 |
| kakashi | X | ↓↘→ △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| kakashi | □ | ↓↘→ △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| kakashi | △ | ↓↘→ △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| kakashi | X | ↓↘→ □+△ | raikiri so raising | 1700 | 1500 | Contínuo | 100 / 100 |
| kakashi | □ | ↓↘→ □+△ | raikiri so raising | 1700 | 1500 | Contínuo | 100 / 100 |
| kakashi | △ | ↓↘→ □+△ | raikiri so raising | 1700 | 1500 | Contínuo | 100 / 100 |
| kakashi | X | ↓↘→ X+△ | kakashi festival | 1800 | 3000 | Contato | 100 / 100 |
| kakashi | □ | ↓↘→ X+△ | kakashi festival | 1800 | 3000 | Contato | 100 / 100 |
| kakashi | △ | ↓↘→ X+△ | kakashi festival | 1800 | 3000 | Contato | 100 / 100 |
| G6_Yamato | X | ↓↘→ △ | mokuton bushin shuu | 511 | 1000 | Contínuo | 100 / 100 |
| G6_Yamato | □ | ↓↘→ △ | mokuton bushin shuu | 511 | 1000 | Contínuo | 100 / 100 |
| G6_Yamato | X | ↓↙← △ | mokuton floor woods | 513 | 1000 | Contínuo | 100 / 100 |
| G6_Yamato | □ | ↓↙← △ | mokuton floor woods | 513 | 1000 | Contínuo | 100 / 100 |
| G6_Yamato | X | ↓↘→ □+X | mokuton jubaku eisou | 518 | 2000 | Contato | 100 / 100 |
| G6_Yamato | □ | ↓↘→ □+X | mokuton jubaku eisou | 518 | 2000 | Contato | 100 / 100 |
| G6_Yamato | X | ↓↘→ X+△ | mokuton wood golem | 538 | 3000 | Contato | 100 / 100 |
| G6_Yamato | □ | ↓↘→ X+△ | mokuton wood golem | 538 | 3000 | Contato | 100 / 100 |
| G6_Might_Guy | X | ↓↘→ X | konoha senpu | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Might_Guy | □ | ↓↘→ X | konoha senpu | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Might_Guy | X | ↓↙← X | konoha shofu | 1100 | 1500 | Contato | 100 / 100 |
| G6_Might_Guy | □ | ↓↙← X | konoha shofu | 1100 | 1500 | Contato | 100 / 100 |
| G6_Might_Guy | X | ↓↘→ □ | kunai throw | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Might_Guy | □ | ↓↘→ □ | kunai throw | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Might_Guy | X | ↓↘→ △ | omote renge | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Might_Guy | □ | ↓↘→ △ | omote renge | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Might_Guy | X | ↓↘→ □+△ | asa kujaku | 3100 | 2500 | Contato | 100 / 100 |
| G6_Might_Guy | □ | ↓↘→ □+△ | asa kujaku | 3100 | 2500 | Contato | 100 / 100 |
| G6_Might_Guy_8_Gates | X | ↓↘→ X | konoha senpu | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Might_Guy_8_Gates | □ | ↓↘→ X | konoha senpu | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Might_Guy_8_Gates | X | ↓↙← X | konoha shofu | 1100 | 1000 | Contato | 100 / 100 |
| G6_Might_Guy_8_Gates | □ | ↓↙← X | konoha shofu | 1100 | 1000 | Contato | 100 / 100 |
| G6_Might_Guy_8_Gates | X | ↓↘→ □ | kunai throw | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Might_Guy_8_Gates | □ | ↓↘→ □ | kunai throw | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Might_Guy_8_Gates | X | ↓↘→ △ | omote renge | 1400 | 1000 | Contato | 100 / 100 |
| G6_Might_Guy_8_Gates | □ | ↓↘→ △ | omote renge | 1400 | 1000 | Contato | 100 / 100 |
| G6_Might_Guy_8_Gates | X | ↓↘→ □+△ | asa kujaku | 3100 | 2500 | Contato | 100 / 100 |
| G6_Might_Guy_8_Gates | □ | ↓↘→ □+△ | asa kujaku | 3100 | 2500 | Contato | 100 / 100 |
| G6_Asuma | X | ↓↘→ X | flying swallow thrust | 1000 | 1000 | Contato | 100 / 100 |
| G6_Asuma | □ | ↓↘→ X | flying swallow thrust | 1000 | 1000 | Contato | 100 / 100 |
| G6_Asuma | X | ↓↙← X | katon gokakyu no jutsu | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Asuma | □ | ↓↙← X | katon gokakyu no jutsu | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Asuma | X | ↓↘→ △ | chakra trench knife | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Asuma | □ | ↓↘→ △ | chakra trench knife | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Asuma | □ | ↓↘→ □+△ | katon haisekishou | 3000 | 2500 | Contato | 220 / 220 |
| G6_Asuma | X | ↓↘→ □+X | fuuton senpuuken | 3200 | 2000 | Contínuo | 100 / 100 |
| G6_Asuma | □ | ↓↘→ □+X | fuuton senpuuken | 3200 | 2000 | Contínuo | 100 / 100 |
| Kurenai | X | ↓↘→ X | 1000 | 1000 | 1000 | Contínuo | 100 / 100 |
| Kurenai | □ | ↓↘→ X | 1000 | 1000 | 1000 | Contínuo | 100 / 100 |
| Kurenai | △ | ↓↘→ X | 1000 | 1000 | 1000 | Contínuo | 100 / 100 |
| Kurenai | X | ↓↙← X | 1100 | 1100 | 1000 | Contínuo | 100 / 100 |
| Kurenai | □ | ↓↙← X | 1100 | 1100 | 1000 | Contínuo | 100 / 100 |
| Kurenai | △ | ↓↙← X | 1100 | 1100 | 1000 | Contínuo | 100 / 100 |
| Kurenai | X | ↓↙← □ | 1300 | 1300 | 500 | Contato | 100 / 100 |
| Kurenai | □ | ↓↙← □ | 1300 | 1300 | 500 | Contato | 100 / 100 |
| Kurenai | △ | ↓↙← □ | 1300 | 1300 | 500 | Contato | 100 / 100 |
| Kurenai | X | ↓↘→ △ | 1400 | 1400 | 500 | Contínuo | 100 / 100 |
| Kurenai | □ | ↓↘→ △ | 1400 | 1400 | 500 | Contínuo | 100 / 100 |
| Kurenai | △ | ↓↘→ △ | 1400 | 1400 | 500 | Contínuo | 100 / 100 |
| Kurenai | X | ↓↘→ □+△ | 1500 | 1500 | 1500 | Contínuo | 100 / 100 |
| Kurenai | □ | ↓↘→ □+△ | 1500 | 1500 | 1500 | Contínuo | 100 / 100 |
| Kurenai | △ | ↓↘→ □+△ | 1500 | 1500 | 1500 | Contínuo | 100 / 100 |
| G6_Rock Lee | X | ↓↘→ X | konoha senpu | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Rock Lee | □ | ↓↘→ X | konoha senpu | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Rock Lee | X | ↓↙← X | konoha shofu | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Rock Lee | □ | ↓↙← X | konoha shofu | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Rock Lee | X | ↓↘→ □ | kunai throw | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Rock Lee | □ | ↓↘→ □ | kunai throw | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Rock Lee | X | ↓↘→ △ | omote renge | 1400 | 1000 | Contato | 100 / 100 |
| G6_Rock Lee | □ | ↓↘→ △ | omote renge | 1400 | 1000 | Contato | 100 / 100 |
| G6_Rock Lee | X | ↓↘→ □+X | dynamic entry | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Rock Lee | □ | ↓↘→ □+X | dynamic entry | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Rock Lee | X | ↓↘→ X+△ | ura renge | 3100 | 3000 | Contato | 100 / 100 |
| G6_Rock Lee | □ | ↓↘→ X+△ | ura renge | 3100 | 3000 | Contato | 100 / 100 |
| G6_Rock Lee | X | ↓↘→ □+△ | konoha daisempu | 3200 | 2500 | Contato | 100 / 100 |
| G6_Rock Lee | □ | ↓↘→ □+△ | konoha daisempu | 3200 | 2500 | Contato | 100 / 100 |
| Tenten | X | ↓↘→ X | sogu ranka koshin | 1000 | 1000 | Contínuo | 100 / 100 |
| Tenten | □ | ↓↘→ X | sogu ranka koshin | 1000 | 1000 | Contínuo | 100 / 100 |
| Tenten | △ | ↓↘→ X | sogu ranka koshin | 1000 | 1000 | Contínuo | 100 / 100 |
| Tenten | X | ↓↙← □ | chain trap | 1300 | 1000 | Contato | 100 / 100 |
| Tenten | □ | ↓↙← □ | chain trap | 1300 | 1000 | Contato | 100 / 100 |
| Tenten | △ | ↓↙← □ | chain trap | 1300 | 1000 | Contato | 100 / 100 |
| Tenten | X | ↓↙← △ | bakuryugeki | 1500 | 1500 | Contínuo | 100 / 100 |
| Tenten | □ | ↓↙← △ | bakuryugeki | 1500 | 1500 | Contínuo | 100 / 100 |
| Tenten | △ | ↓↙← △ | bakuryugeki | 1500 | 1500 | Contínuo | 100 / 100 |
| Tenten | X | ↓↘→ X+△ | kyodaina tekkyu | 3200 | 3000 | Contato | 100 / 100 |
| Tenten | □ | ↓↘→ X+△ | kyodaina tekkyu | 3200 | 3000 | Contato | 100 / 100 |
| Tenten | △ | ↓↘→ X+△ | kyodaina tekkyu | 3200 | 3000 | Contato | 100 / 100 |
| G6_Neji | X | ↓↘→ □ | kunai throw | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Neji | □ | ↓↘→ □ | kunai throw | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Neji | X | ↓↙← △ | hakke sanjuni sho | 1500 | 1500 | Contínuo | 140 / 140 |
| G6_Neji | □ | ↓↙← △ | hakke sanjuni sho | 1500 | 1500 | Contínuo | 140 / 140 |
| G6_Neji | X | ↓↘→ □+X | hakke hasangeki | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Neji | □ | ↓↘→ □+X | hakke hasangeki | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Neji | X | ↓↘→ □+△ | juuken burst | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Neji | □ | ↓↘→ □+△ | juuken burst | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Neji | X | ↓↘→ X+△ | hakke rokujuu yonshou | 3200 | 3000 | Contato | 100 / 100 |
| G6_Neji | □ | ↓↘→ X+△ | hakke rokujuu yonshou | 3200 | 3000 | Contato | 100 / 100 |
| G6_Shikamaru | X | ↓↘→ □ | bakushiki shojin | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Shikamaru | □ | ↓↘→ □ | bakushiki shojin | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Shikamaru | △ | ↓↘→ □ | bakushiki shojin | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Shikamaru | X | ↓↘→ △ | chakra trench knife | 1700 | 1000 | Contínuo | 100 / 100 |
| G6_Shikamaru | □ | ↓↘→ △ | chakra trench knife | 1700 | 1000 | Contínuo | 100 / 100 |
| G6_Shikamaru | △ | ↓↘→ △ | chakra trench knife | 1700 | 1000 | Contínuo | 100 / 100 |
| G6_Shikamaru | X | ↓↘→ □+△ | portable water field | 3100 | 2500 | Contato | 100 / 100 |
| G6_Shikamaru | □ | ↓↘→ □+△ | portable water field | 3100 | 2500 | Contato | 100 / 100 |
| G6_Shikamaru | △ | ↓↘→ □+△ | portable water field | 3100 | 2500 | Contato | 100 / 100 |
| G6_Ino | X | ↓↙← □ | imposible heart | 1300 | 1000 | Contato | 100 / 100 |
| G6_Ino | □ | ↓↙← □ | imposible heart | 1300 | 1000 | Contato | 100 / 100 |
| G6_Ino | △ | ↓↙← □ | imposible heart | 1300 | 1000 | Contato | 100 / 100 |
| G6_Ino | X | ↓↘→ △ | shin ranshin no jutsu | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Ino | □ | ↓↘→ △ | shin ranshin no jutsu | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Ino | △ | ↓↘→ △ | shin ranshin no jutsu | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Ino | X | ↓↘→ X+△ | ninpou gekka bijin | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Ino | □ | ↓↘→ X+△ | ninpou gekka bijin | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Ino | △ | ↓↘→ X+△ | ninpou gekka bijin | 3200 | 3000 | Contínuo | 100 / 100 |
| Choji | X | ↓↙← X | nikudan sensha | 1100 | 1000 | Contínuo | 100 / 100 |
| Choji | □ | ↓↙← X | nikudan sensha | 1100 | 1000 | Contínuo | 100 / 100 |
| Choji | △ | ↓↙← X | nikudan sensha | 1100 | 1000 | Contínuo | 100 / 100 |
| Choji | X | ↓↘→ □ | fuuma shuriken | 1200 | 500 | Contínuo | 100 / 100 |
| Choji | □ | ↓↘→ □ | fuuma shuriken | 1200 | 500 | Contínuo | 100 / 100 |
| Choji | △ | ↓↘→ □ | fuuma shuriken | 1200 | 500 | Contínuo | 100 / 100 |
| Choji | X | ↓↘→ △ | chodan bakugeki | 1400 | 1500 | Contínuo | 100 / 100 |
| Choji | □ | ↓↘→ △ | chodan bakugeki | 1400 | 1500 | Contínuo | 100 / 100 |
| Choji | △ | ↓↘→ △ | chodan bakugeki | 1400 | 1500 | Contínuo | 100 / 100 |
| Choji | X | ↓↙← △ | giant palm | 1500 | 1000 | Contínuo | 100 / 100 |
| Choji | □ | ↓↙← △ | giant palm | 1500 | 1000 | Contínuo | 100 / 100 |
| Choji | △ | ↓↙← △ | giant palm | 1500 | 1000 | Contínuo | 100 / 100 |
| Choji | X | ↓↘→ □+X | nikudan hari sensha | 3000 | 2000 | Contínuo | 100 / 100 |
| Choji | □ | ↓↘→ □+X | nikudan hari sensha | 3000 | 2000 | Contínuo | 100 / 100 |
| Choji | △ | ↓↘→ □+X | nikudan hari sensha | 3000 | 2000 | Contínuo | 100 / 100 |
| Choji | X | ↓↘→ □+△ | cho harite | 3100 | 2500 | Contato | 100 / 100 |
| Choji | □ | ↓↘→ □+△ | cho harite | 3100 | 2500 | Contínuo | 100 / 100 |
| Choji | △ | ↓↘→ □+△ | cho harite | 3100 | 2500 | Contato | 100 / 100 |
| G6_Kiba | X | ↓↘→ X | gatsuga | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Kiba | □ | ↓↘→ X | gatsuga | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Kiba | △ | ↓↘→ X | gatsuga | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Kiba | X | ↓↘→ △ | trap dog | 1400 | 1500 | Contato | 260 / 260 |
| G6_Kiba | □ | ↓↘→ △ | trap dog | 1400 | 1500 | Contato | 100 / 100 |
| G6_Kiba | △ | ↓↘→ △ | trap dog | 1400 | 1500 | Contato | 220 / 220 |
| G6_Kiba | X | ↓↙← △ | smoke rendan | 1500 | 1500 | Contato | 100 / 100 |
| G6_Kiba | □ | ↓↙← △ | smoke rendan | 1500 | 1500 | Contínuo | 100 / 100 |
| G6_Kiba | △ | ↓↙← △ | smoke rendan | 1500 | 1500 | Contato | 100 / 100 |
| G6_Kiba | X | ↓↘→ □+X | garoga | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Kiba | □ | ↓↘→ □+X | garoga | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Kiba | △ | ↓↘→ □+X | garoga | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Kiba | X | ↓↘→ □+△ | densetsu gatsuga | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Kiba | □ | ↓↘→ □+△ | densetsu gatsuga | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Kiba | △ | ↓↘→ □+△ | densetsu gatsuga | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Kiba | X | ↓↘→ X+△ | ooi gagatenga | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Kiba | □ | ↓↘→ X+△ | ooi gagatenga | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Kiba | △ | ↓↘→ X+△ | ooi gagatenga | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Hinata | X | ↓↙← △ | fifteen soft palms | 529 | 1500 | Contínuo | 100 / 100 |
| G6_Hinata | △ | ↓↙← △ | fifteen soft palms | 529 | 1500 | Contínuo | 100 / 100 |
| G6_Hinata | X | ↓↘→ □+△ | hakke rokujuu yonshou | 541 | 2500 | Contínuo | 140 / 140 |
| G6_Hinata | △ | ↓↘→ □+△ | hakke rokujuu yonshou | 541 | 2500 | Contínuo | 140 / 140 |
| G6_Hinata | X | ↓↘→ X+△ | shugohakke rokujuu yonshou | 550 | 3000 | Contínuo | 100 / 100 |
| G6_Hinata | △ | ↓↘→ X+△ | shugohakke rokujuu yonshou | 550 | 3000 | Contínuo | 100 / 100 |
| G6_Hinata | X | ↓↘→ □+X | twin lion fists | 576 | 2000 | Contato | 100 / 100 |
| G6_Hinata | △ | ↓↘→ □+X | twin lion fists | 576 | 2000 | Contato | 100 / 100 |
| G6_Shino | X | ↓↘→ X | mushitama | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Shino | □ | ↓↘→ X | mushitama | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Shino | △ | ↓↘→ X | mushitama | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Shino | X | ↓↙← △ | mushi seal combo | 1500 | 1000 | Contato | 100 / 100 |
| G6_Shino | □ | ↓↙← △ | mushi seal combo | 1500 | 1000 | Contato | 100 / 100 |
| G6_Shino | △ | ↓↙← △ | mushi seal combo | 1500 | 1000 | Contato | 100 / 100 |
| G6_Shino | X | ↓↘→ X+△ | mushitama paradise | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Shino | □ | ↓↘→ X+△ | mushitama paradise | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Shino | △ | ↓↘→ X+△ | mushitama paradise | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Gaara | X | ↓↘→ △ | ryusa bakuryu | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Gaara | □ | ↓↘→ △ | ryusa bakuryu | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Gaara | X | ↓↙← □ | endan suna shigure | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Gaara | □ | ↓↙← □ | endan suna shigure | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Gaara | X | ↓↘→ □+△ | sabaku taiso | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Gaara | □ | ↓↘→ □+△ | sabaku taiso | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Temari | X | ↓↘→ X | fuuton:tornado | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Temari | X | ↓↙← X | fuuton:tornado | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Temari | X | ↓↘→ □ | kunai throw | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Temari | X | ↓↘→ △ | mokuton | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Temari | X | ↓↘→ □+X | izanagi | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Temari | X | ↓↘→ □+△ | fuuton:shinku taigyoku | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Orochimaru | X | ↓↙← X | rashoumon | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Orochimaru | □ | ↓↙← X | rashoumon | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Orochimaru | X | ↓↘→ □ | poison snake | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Orochimaru | □ | ↓↘→ □ | poison snake | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Orochimaru | X | ↓↙← □ | snake trhow | 1300 | 1000 | Contato | 100 / 100 |
| G6_Orochimaru | □ | ↓↙← □ | snake trhow | 1300 | 1000 | Contato | 100 / 100 |
| G6_Orochimaru | X | ↓↘→ X | kuchiyose snake | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Orochimaru | □ | ↓↘→ X | kuchiyose snake | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Orochimaru | X | ↓↙← △ | fuinjutsu gojuufuin | 1500 | 1000 | Contínuo | 140 / 140 |
| G6_Orochimaru | □ | ↓↙← △ | fuinjutsu gojuufuin | 1500 | 1000 | Contínuo | 140 / 140 |
| G6_Orochimaru | X | ↓↘→ □+X | ten thousand snakes | 3000 | 2000 | Contato | 100 / 100 |
| G6_Orochimaru | □ | ↓↘→ □+X | ten thousand snakes | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Orochimaru | X | ↓↘→ X+△ | jutsu serpiente de ocho cabezas | 6000 | 3000 | Contato | 100 / 100 |
| G6_Orochimaru | □ | ↓↘→ X+△ | jutsu serpiente de ocho cabezas | 6000 | 3000 | Contínuo | 100 / 100 |
| G6_Tsunade | X | ↓↘→ X | jisuberi | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Tsunade | □ | ↓↘→ X | jisuberi | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Tsunade | △ | ↓↘→ X | jisuberi | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Tsunade | X | ↓↘→ △ | solid gold fist | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Tsunade | □ | ↓↘→ △ | solid gold fist | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Tsunade | △ | ↓↘→ △ | solid gold fist | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Tsunade | X | ↓↘→ □ | gokuraku jodo | 1500 | 500 | Contínuo | 100 / 100 |
| G6_Tsunade | □ | ↓↘→ □ | gokuraku jodo | 1500 | 500 | Contínuo | 100 / 100 |
| G6_Tsunade | △ | ↓↘→ □ | gokuraku jodo | 1500 | 500 | Contínuo | 100 / 100 |
| G6_Tsunade | X | ↓↘→ □+X | super 1 | 3000 | 2000 | Contato | 100 / 100 |
| G6_Tsunade | □ | ↓↘→ □+X | super 1 | 3000 | 2000 | Contato | 100 / 100 |
| G6_Tsunade | △ | ↓↘→ □+X | super 1 | 3000 | 2000 | Contato | 100 / 100 |
| G6_Tsunade | X | ↓↘→ X+△ | super 3 | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Tsunade | □ | ↓↘→ X+△ | super 3 | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Tsunade | △ | ↓↘→ X+△ | super 3 | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Jiraiya | X | ↓↘→ X | rasengan | 1000 | 500 | Contato | 100 / 100 |
| G6_Jiraiya | □ | ↓↘→ X | rasengan | 1000 | 500 | Contato | 100 / 100 |
| G6_Jiraiya | X | ↓↙← X | katon endan | 1100 | 1500 | Contínuo | 100 / 100 |
| G6_Jiraiya | □ | ↓↙← X | katon endan | 1100 | 1500 | Contínuo | 100 / 100 |
| G6_Jiraiya | X | ↓↘→ □ | fuuma shuriken | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Jiraiya | □ | ↓↘→ □ | fuuma shuriken | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Jiraiya | X | ↓↙← □ | needle jizou | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Jiraiya | □ | ↓↙← □ | needle jizou | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Jiraiya_Sennin | X | ↓↙← X | katon endan | 1100 | 1500 | Contínuo | 100 / 100 |
| G6_Jiraiya_Sennin | □ | ↓↙← X | katon endan | 1100 | 1500 | Contínuo | 100 / 100 |
| G6_Jiraiya_Sennin | X | ↓↘→ □ | fuuma shuriken | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Jiraiya_Sennin | □ | ↓↘→ □ | fuuma shuriken | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Jiraiya_Sennin | X | ↓↙← □ | needle jizou | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Jiraiya_Sennin | □ | ↓↙← □ | needle jizou | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Jiraiya_Sennin | X | ↓↘→ X+△ | cho oodama rasengan | 3200 | 3000 | Contato | 100 / 100 |
| G6_Jiraiya_Sennin | □ | ↓↘→ X+△ | cho oodama rasengan | 3200 | 3000 | Contato | 100 / 100 |
| Hashirama | X | ↓↘→ □ | mokuton mokuryu no jutsu | 1200 | 1000 | Contínuo | 100 / 100 |
| Hashirama | □ | ↓↘→ □ | mokuton mokuryu no jutsu | 1200 | 1000 | Contínuo | 100 / 100 |
| Hashirama | △ | ↓↘→ □ | mokuton mokuryu no jutsu | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Hashirama_Sennin | X | ↓↘→ □ | mokuton mokuryu no jutsu | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Hashirama_Sennin | □ | ↓↘→ □ | mokuton mokuryu no jutsu | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Hashirama_Sennin | △ | ↓↘→ □ | mokuton mokuryu no jutsu | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Hashirama_Sennin | X | ↓↘→ △ | senpo mokuton shin shusenju | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Hashirama_Sennin | □ | ↓↘→ △ | senpo mokuton shin shusenju | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Hashirama_Sennin | △ | ↓↘→ △ | senpo mokuton shin shusenju | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Hashirama_Sennin | X | ↓↙← X | iryo ninjutsu | 1600 | 1000 | Contato | 100 / 100 |
| G6_Hashirama_Sennin | □ | ↓↙← X | iryo ninjutsu | 1600 | 1000 | Contato | 100 / 100 |
| G6_Hashirama_Sennin | △ | ↓↙← X | iryo ninjutsu | 1600 | 1000 | Contato | 100 / 100 |
| G6_Tobirama | X | ↓↘→ X | suiton suiryudan no jutsu | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Tobirama | △ | ↓↘→ X | suiton suiryudan no jutsu | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Tobirama | X | ↓↙← X | suiton suidanha | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Tobirama | △ | ↓↙← X | suiton suidanha | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Tobirama | X | ↓↘→ □ | gojo kibaku fuda | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Tobirama | △ | ↓↘→ □ | gojo kibaku fuda | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Tobirama | X | ↓↘→ △ | suiton suijinheki | 1400 | 1500 | Contínuo | 100 / 100 |
| G6_Tobirama | △ | ↓↘→ △ | suiton suijinheki | 1400 | 1500 | Contínuo | 100 / 100 |
| G6_Tobirama | X | ↓↙← △ | suiton shigure | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Tobirama | △ | ↓↙← △ | suiton shigure | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Tobirama | X | ↓↘→ □+X | super 1 | 3000 | 2000 | Contato | 100 / 100 |
| G6_Tobirama | △ | ↓↘→ □+X | super 1 | 3000 | 2000 | Contato | 100 / 100 |
| Hiruzen | X | ↓↘→ X | katon karyu endan | 1000 | 1000 | Contínuo | 100 / 100 |
| Hiruzen | □ | ↓↘→ X | katon karyu endan | 1000 | 1000 | Contínuo | 100 / 100 |
| Hiruzen | △ | ↓↘→ X | katon karyu endan | 1000 | 1000 | Contínuo | 100 / 100 |
| Hiruzen | X | ↓↙← X | suiton suijinheki | 1100 | 1500 | Contínuo | 100 / 100 |
| Hiruzen | □ | ↓↙← X | suiton suijinheki | 1100 | 1500 | Contínuo | 100 / 100 |
| Hiruzen | △ | ↓↙← X | suiton suijinheki | 1100 | 1500 | Contínuo | 100 / 100 |
| Hiruzen | X | ↓↘→ □ | giant shuriken kage bunshin | 1200 | 1500 | Contínuo | 100 / 100 |
| Hiruzen | □ | ↓↘→ □ | giant shuriken kage bunshin | 1200 | 1500 | Contínuo | 100 / 100 |
| Hiruzen | △ | ↓↘→ □ | giant shuriken kage bunshin | 1200 | 1500 | Contínuo | 100 / 100 |
| Hiruzen | X | ↓↙← □ | enma speed attack | 1300 | 1000 | Contínuo | 100 / 100 |
| Hiruzen | □ | ↓↙← □ | enma speed attack | 1300 | 1000 | Contínuo | 100 / 100 |
| Hiruzen | △ | ↓↙← □ | enma speed attack | 1300 | 1000 | Contínuo | 100 / 100 |
| Hiruzen | X | ↓↘→ △ | doton doryudan | 1400 | 1000 | Contato | 100 / 100 |
| Hiruzen | △ | ↓↘→ △ | doton doryudan | 1400 | 1000 | Contato | 260 / 260 |
| Hiruzen | X | ↓↙← △ | shiki fuujin | 1500 | 3000 | Contínuo | 100 / 100 |
| Hiruzen | □ | ↓↙← △ | shiki fuujin | 1500 | 3000 | Contínuo | 100 / 100 |
| Hiruzen | △ | ↓↙← △ | shiki fuujin | 1500 | 3000 | Contínuo | 100 / 100 |
| Minato | □ | ↓↙← □ | hiraisin lv2 | 1300 | 1000 | Contínuo | 100 / 100 |
| Minato | □ | ↓↙← △ | kiiroi senko | 1500 | 1000 | Contato | 100 / 100 |
| Minato | □ | ↓↘→ □+X | kuchiyose no jutsu | 3000 | 2000 | Contato | 100 / 100 |
| Minato | □ | ↓↘→ □+△ | shiki fuujin | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Minato_Jonin | X | ↓↙← □ | hiraisin lv2 | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Minato_Jonin | X | ↓↘→ △ | rasenrengan | 1400 | 1000 | Contato | 100 / 100 |
| G6_Minato_Jonin | X | ↓↙← △ | kiiroi senko | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Minato_Jonin | X | ↓↘→ □+X | kuchiyose no jutsu | 3000 | 2000 | Contato | 220 / 220 |
| G6_Minato_Jonin | X | ↓↘→ □+△ | shiki fuujin | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Minato_KCM | X | ↓↘→ X | rasengan(hold) | 1000 | 1000 | Contato | 100 / 100 |
| G6_Minato_KCM | X | ↓↙← X | hiraishin no jutsu | 1100 | 1000 | Contínuo | 140 / 140 |
| G6_Minato_KCM | X | ↓↘→ □ | hiraishin dance | 1215 | 1000 | Contato | 100 / 100 |
| G6_Minato_KCM | X | ↓↘→ □+X | rasenrangan | 1400 | 2000 | Contínuo | 140 / 140 |
| G6_Minato_KCM | X | ↓↘→ □+△ | bijuudama | 1500 | 2500 | Contato | 180 / 180 |
| G6_Minato_KCM | X | ↓↘→ △ | rasenrangan | 1700 | 1000 | Contínuo | 100 / 100 |
| Obito_Kid | X | ↓↘→ □ | kunai throw | 1200 | 500 | Contínuo | 100 / 100 |
| Obito_Kid | □ | ↓↘→ □ | kunai throw | 1200 | 500 | Contínuo | 100 / 100 |
| Obito_Kid | △ | ↓↘→ □ | kunai throw | 1200 | 500 | Contínuo | 100 / 100 |
| Obito_Kid | X | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| Obito_Kid | □ | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| Obito_Kid | △ | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| Obito_Kid | X | ↓↘→ □+X | triple katon | 3000 | 2000 | Contínuo | 100 / 100 |
| Obito_Kid | □ | ↓↘→ □+X | triple katon | 3000 | 2000 | Contínuo | 100 / 100 |
| Obito_Kid | △ | ↓↘→ □+X | triple katon | 3000 | 2000 | Contínuo | 100 / 100 |
| Obito_Kid | X | ↓↘→ □+△ | rain of explosive kunais | 3100 | 2500 | Contínuo | 100 / 100 |
| Obito_Kid | □ | ↓↘→ □+△ | rain of explosive kunais | 3100 | 2500 | Contínuo | 100 / 100 |
| Obito_Kid | △ | ↓↘→ □+△ | rain of explosive kunais | 3100 | 2500 | Contínuo | 100 / 100 |
| Obito_Kid | X | ↓↘→ X+△ | sharingan pride | 3200 | 3000 | Contínuo | 100 / 100 |
| Obito_Kid | □ | ↓↘→ X+△ | sharingan pride | 3200 | 3000 | Contínuo | 100 / 100 |
| Obito_Kid | △ | ↓↘→ X+△ | sharingan pride | 3200 | 3000 | Contínuo | 100 / 100 |
| C-Rin | X | ↓↘→ □+X | cat gash | 3000 | 2000 | Contínuo | 100 / 100 |
| C-Rin | □ | ↓↘→ □+X | cat gash | 3000 | 2000 | Contínuo | 100 / 100 |
| C-Rin | △ | ↓↘→ □+X | cat gash | 3000 | 2000 | Contínuo | 100 / 100 |
| C-Rin | X | ↓↘→ □+△ | bijuu dama | 3100 | 2500 | Contato | 100 / 100 |
| C-Rin | □ | ↓↘→ □+△ | bijuu dama | 3100 | 2500 | Contato | 100 / 100 |
| C-Rin | △ | ↓↘→ □+△ | bijuu dama | 3100 | 2500 | Contato | 100 / 100 |
| C-Rin | X | ↓↘→ X+△ | kasoku houmatsu | 3200 | 3000 | Contínuo | 100 / 100 |
| C-Rin | □ | ↓↘→ X+△ | kasoku houmatsu | 3200 | 3000 | Contínuo | 100 / 100 |
| C-Rin | △ | ↓↘→ X+△ | kasoku houmatsu | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Onoki | X | ↓↘→ □ | doton kengan no jutsu | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Onoki | □ | ↓↘→ □ | doton kengan no jutsu | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Onoki | △ | ↓↘→ □ | doton kengan no jutsu | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Onoki | X | ↓↙← □ | doton ganseki shuriken | 1300 | 1000 | Contato | 100 / 100 |
| G6_Onoki | □ | ↓↙← □ | doton ganseki shuriken | 1300 | 1000 | Contato | 100 / 100 |
| G6_Onoki | △ | ↓↙← □ | doton ganseki shuriken | 1300 | 1000 | Contato | 100 / 100 |
| G6_Onoki | X | ↓↘→ △ | doton chidokaku | 1400 | 1500 | Contínuo | 100 / 100 |
| G6_Onoki | □ | ↓↘→ △ | doton chidokaku | 1400 | 1500 | Contínuo | 100 / 100 |
| G6_Onoki | △ | ↓↘→ △ | doton chidokaku | 1400 | 1500 | Contínuo | 100 / 100 |
| G6_Onoki | X | ↓↘→ □+X | doton chokaijugan no jutsu | 3100 | 2000 | Contínuo | 100 / 100 |
| G6_Onoki | □ | ↓↘→ □+X | doton chokaijugan no jutsu | 3100 | 2000 | Contínuo | 100 / 100 |
| G6_Onoki | △ | ↓↘→ □+X | doton chokaijugan no jutsu | 3100 | 2000 | Contínuo | 100 / 100 |
| G6_Onoki | X | ↓↘→ X+△ | jinton disband | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Onoki | □ | ↓↘→ X+△ | jinton disband | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Onoki | △ | ↓↘→ X+△ | jinton disband | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Mizukage_Mei | X | ↓↘→ X | yoton yokai no jutsu | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Mizukage_Mei | □ | ↓↘→ X | yoton yokai no jutsu | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Mizukage_Mei | △ | ↓↘→ X | yoton yokai no jutsu | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Mizukage_Mei | X | ↓↙← △ | suiton water pillars | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Mizukage_Mei | □ | ↓↙← △ | suiton water pillars | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Mizukage_Mei | △ | ↓↙← △ | suiton water pillars | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Mizukage_Mei | X | ↓↘→ □+X | lava breath | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Mizukage_Mei | □ | ↓↘→ □+X | lava breath | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Mizukage_Mei | △ | ↓↘→ □+X | lava breath | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Mizukage_Mei | X | ↓↘→ □+△ | boil style poison mist | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Mizukage_Mei | □ | ↓↘→ □+△ | boil style poison mist | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Mizukage_Mei | △ | ↓↘→ □+△ | boil style poison mist | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Mizukage_Mei | X | ↓↘→ X+△ | multi suiton suiryudan no jutsu | 3200 | 3000 | Contínuo | 260 / 260 |
| G6_Mizukage_Mei | □ | ↓↘→ X+△ | multi suiton suiryudan no jutsu | 3200 | 3000 | Contínuo | 220 / 220 |
| G6_Mizukage_Mei | △ | ↓↘→ X+△ | multi suiton suiryudan no jutsu | 3200 | 3000 | Contínuo | 220 / 220 |
| G6_Raikage_Ay | X | ↓↘→ X | lariat | 1000 | 1000 | Contato | 100 / 100 |
| G6_Raikage_Ay | □ | ↓↘→ X | lariat | 1000 | 1000 | Contato | 300 / 300 |
| G6_Raikage_Ay | X | ↓↙← △ | raikage speed | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Raikage_Ay | X | ↓↘→ □ | kunai explosivo | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Raikage_Ay | □ | ↓↘→ □ | kunai explosivo | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Raikage_Ay | X | ↓↘→ △ | elbow | 1400 | 500 | Contínuo | 100 / 100 |
| G6_Raikage_Ay | □ | ↓↘→ △ | elbow | 1400 | 500 | Contínuo | 100 / 100 |
| G6_Raikage_Ay | X | ↓↘→ □+△ | raiga bomb | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Raikage_Ay | □ | ↓↘→ □+△ | raiga bomb | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Raikage_Ay | X | ↓↘→ X+△ | kajugan raiton impact | 3200 | 3000 | Contato | 100 / 100 |
| G6_Raikage_Ay | □ | ↓↘→ X+△ | kajugan raiton impact | 3200 | 3000 | Contato | 100 / 100 |
| G6_Kabuto | X | ↓↘→ X | chakra mesu | 1000 | 1000 | Contato | 100 / 100 |
| G6_Kabuto | △ | ↓↘→ X | chakra mesu | 1000 | 1000 | Contato | 100 / 100 |
| G6_Kabuto | X | ↓↙← □ | nehan shuoja no jutsu | 1300 | 1000 | Contato | 100 / 100 |
| G6_Kabuto | □ | ↓↙← □ | nehan shuoja no jutsu | 1300 | 1000 | Contato | 100 / 100 |
| G6_Kabuto | △ | ↓↙← □ | nehan shuoja no jutsu | 1300 | 1000 | Contato | 100 / 100 |
| G6_Kabuto | X | ↓↙← △ | doton mogura takaki no jutsu | 1500 | 1000 | Contato | 100 / 100 |
| G6_Kabuto | △ | ↓↙← △ | doton mogura takaki no jutsu | 1500 | 1000 | Contato | 100 / 100 |
| G6_Kabuto | X | ↓↘→ □+X | katon kasumi embu no jutsu | 3000 | 2000 | Contato | 100 / 100 |
| G6_Kabuto | □ | ↓↘→ □+X | katon kasumi embu no jutsu | 3000 | 2000 | Contato | 100 / 100 |
| G6_Kabuto | △ | ↓↘→ □+X | katon kasumi embu no jutsu | 3000 | 2000 | Contato | 100 / 100 |
| G6_Kabuto | X | ↓↘→ X+△ | dead soul | 3200 | 3000 | Contato | 100 / 100 |
| G6_Kabuto | □ | ↓↘→ X+△ | dead soul | 3200 | 3000 | Contato | 100 / 100 |
| G6_Kabuto | △ | ↓↘→ X+△ | dead soul | 3200 | 3000 | Contato | 100 / 100 |
| Kabuto | X | ↓↙← X | deidara | 1100 | 1000 | Contato | 100 / 100 |
| Kabuto | □ | ↓↙← X | deidara | 1100 | 1000 | Contato | 220 / 220 |
| Kabuto | △ | ↓↙← X | deidara | 1100 | 1000 | Contato | 100 / 100 |
| Kabuto | X | ↓↙← □ | kakuzu | 1300 | 1000 | Contato | 180 / 180 |
| Kabuto | □ | ↓↙← □ | kakuzu | 1300 | 1000 | Contato | 300 / 300 |
| Kabuto | △ | ↓↙← □ | kakuzu | 1300 | 1000 | Contato | 220 / 220 |
| Kabuto | X | ↓↘→ △ | asuma | 1400 | 1000 | Contato | 100 / 100 |
| Kabuto | □ | ↓↘→ △ | asuma | 1400 | 1000 | Contato | 100 / 100 |
| Kabuto | △ | ↓↘→ △ | asuma | 1400 | 1000 | Contato | 100 / 100 |
| Kabuto | X | ↓↙← △ | muu | 1500 | 2000 | Contato | 100 / 100 |
| Kabuto | □ | ↓↙← △ | muu | 1500 | 2000 | Contato | 260 / 260 |
| Kabuto | △ | ↓↙← △ | muu | 1500 | 2000 | Contato | 180 / 180 |
| Kabuto | X | ↓↘→ □+△ | poison smoke | 1700 | 1000 | Contínuo | 100 / 100 |
| Kabuto | □ | ↓↘→ □+△ | poison smoke | 1700 | 1000 | Contínuo | 100 / 100 |
| Kabuto | △ | ↓↘→ □+△ | poison smoke | 1700 | 1000 | Contínuo | 100 / 100 |
| G6_Kabuto_Sennin | X | ↓↘→ X | kuchiyose snake | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Kabuto_Sennin | □ | ↓↘→ X | kuchiyose snake | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Kabuto_Sennin | X | ↓↙← □ | rashoumon | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Kabuto_Sennin | □ | ↓↙← □ | rashoumon | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Kabuto_Sennin | X | ↓↘→ □ | poison snake | 1200 | 500 | Contato | 100 / 100 |
| G6_Kabuto_Sennin | □ | ↓↘→ □ | poison snake | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Kabuto_Sennin | X | ↓↘→ △ | kuchiyose snake | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Kabuto_Sennin | □ | ↓↘→ △ | kuchiyose snake | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Kabuto_Sennin | X | ↓↙← △ | poison smoke | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Kabuto_Sennin | □ | ↓↙← △ | poison smoke | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Kabuto_Sennin | X | ↓↘→ □+X | kimmimaru | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Kabuto_Sennin | □ | ↓↘→ □+X | kimmimaru | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Kabuto_Sennin | X | ↓↘→ □+△ | edo tensei v1 | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Kabuto_Sennin | □ | ↓↘→ □+△ | edo tensei v1 | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Juugo | X | ↓↘→ X | violent rush | 1000 | 1000 | Contato | 100 / 100 |
| G6_Juugo | □ | ↓↘→ X | violent rush | 1000 | 1000 | Contato | 100 / 100 |
| G6_Juugo | △ | ↓↘→ X | violent rush | 1000 | 1000 | Contato | 100 / 100 |
| G6_Juugo | X | ↓↙← □ | axe counter | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Juugo | □ | ↓↙← □ | axe counter | 1300 | 1000 | Contato | 100 / 100 |
| G6_Juugo | △ | ↓↙← □ | axe counter | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Juugo | X | ↓↘→ △ | chakra jet booster | 1500 | 1500 | Contínuo | 100 / 100 |
| G6_Juugo | □ | ↓↘→ △ | chakra jet booster | 1500 | 1500 | Contínuo | 100 / 100 |
| G6_Juugo | △ | ↓↘→ △ | chakra jet booster | 1500 | 1500 | Contínuo | 100 / 100 |
| G6_Juugo | X | ↓↘→ □+X | ground smash | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Juugo | △ | ↓↘→ □+X | ground smash | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Juugo | X | ↓↘→ □+△ | violent burst | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Juugo | △ | ↓↘→ □+△ | violent burst | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Juugo | △ | ↓↘→ X+△ | cs2 cannon | 3200 | 3000 | Contato | 340 / 340 |
| G6_Karin | X | ↓↘→ X | fury | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Karin | □ | ↓↘→ X | fury | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Karin | △ | ↓↘→ X | fury | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Karin | X | ↓↘→ □ | needle throw | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Karin | □ | ↓↘→ □ | needle throw | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Karin | △ | ↓↘→ □ | needle throw | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Karin | X | ↓↘→ △ | slap explosion | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Karin | □ | ↓↘→ △ | slap explosion | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Karin | △ | ↓↘→ △ | slap explosion | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Karin | X | ↓↘→ X+△ | kagura shingan | 3000 | 3000 | Contínuo | 100 / 100 |
| G6_Karin | □ | ↓↘→ X+△ | kagura shingan | 3000 | 3000 | Contínuo | 100 / 100 |
| G6_Karin | △ | ↓↘→ X+△ | kagura shingan | 3000 | 3000 | Contínuo | 100 / 100 |
| G6_Suigetsu | X | ↓↘→ X | suiton suiryudan no jutsu | 1000 | 1000 | Contato | 100 / 100 |
| G6_Suigetsu | △ | ↓↘→ X | suiton suiryudan no jutsu | 1000 | 1000 | Contato | 100 / 100 |
| G6_Suigetsu | X | ↓↙← X | grand aqua slash | 1100 | 1000 | Contato | 100 / 100 |
| G6_Suigetsu | □ | ↓↙← X | grand aqua slash | 1100 | 1000 | Contato | 100 / 100 |
| G6_Suigetsu | △ | ↓↙← X | grand aqua slash | 1100 | 1000 | Contato | 100 / 100 |
| G6_Suigetsu | X | ↓↘→ □ | aqua pistol | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Suigetsu | □ | ↓↘→ □ | aqua pistol | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Suigetsu | △ | ↓↘→ □ | aqua pistol | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Suigetsu | X | ↓↙← □ | kubikiri houchou shuriken | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Suigetsu | □ | ↓↙← □ | kubikiri houchou shuriken | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Suigetsu | △ | ↓↙← □ | kubikiri houchou shuriken | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Suigetsu | X | ↓↘→ △ | suirou no jutsu | 1400 | 1000 | Contato | 100 / 100 |
| G6_Suigetsu | □ | ↓↘→ △ | suirou no jutsu | 1400 | 1000 | Contato | 100 / 100 |
| G6_Suigetsu | △ | ↓↘→ △ | suirou no jutsu | 1400 | 1000 | Contato | 100 / 100 |
| G6_Suigetsu | X | ↓↘→ □+X | suiton goshokuzame | 3000 | 2000 | Contato | 100 / 100 |
| G6_Suigetsu | □ | ↓↘→ □+X | suiton goshokuzame | 3000 | 2000 | Contato | 100 / 100 |
| G6_Suigetsu | △ | ↓↘→ □+X | suiton goshokuzame | 3000 | 2000 | Contato | 100 / 100 |
| G6_Suigetsu | X | ↓↘→ □+△ | suiton daibakufu no jutsu | 3100 | 2500 | Contato | 100 / 100 |
| G6_Suigetsu | □ | ↓↘→ □+△ | suiton daibakufu no jutsu | 3100 | 2500 | Contato | 100 / 100 |
| G6_Suigetsu | △ | ↓↘→ □+△ | suiton daibakufu no jutsu | 3100 | 2500 | Contato | 100 / 100 |
| G6_Itachi | X | ↓↘→ □ | cuervos | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Itachi | □ | ↓↘→ □ | cuervos | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Itachi | △ | ↓↘→ □ | cuervos | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Itachi | X | ↓↙← X | katon no jutsu | 1300 | 1500 | Contínuo | 100 / 100 |
| G6_Itachi | □ | ↓↙← X | katon no jutsu | 1300 | 1500 | Contínuo | 100 / 100 |
| G6_Itachi | △ | ↓↙← X | katon no jutsu | 1300 | 1500 | Contínuo | 100 / 100 |
| G6_Itachi | X | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Itachi | □ | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Itachi | △ | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Itachi | X | ↓↘→ △ | shuriken rendan | 1700 | 1000 | Contínuo | 100 / 100 |
| G6_Itachi | □ | ↓↘→ △ | shuriken rendan | 1700 | 1000 | Contínuo | 100 / 100 |
| G6_Itachi | △ | ↓↘→ △ | shuriken rendan | 1700 | 1000 | Contínuo | 100 / 100 |
| G6_Itachi | X | ↓↘→ □+X | amaterasu | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Itachi | □ | ↓↘→ □+X | amaterasu | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Itachi | △ | ↓↘→ □+X | amaterasu | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Itachi | X | ↓↘→ □+△ | tsukuyomi | 3100 | 2500 | Contato | 100 / 100 |
| G6_Itachi | □ | ↓↘→ □+△ | tsukuyomi | 3100 | 2500 | Contato | 100 / 100 |
| G6_Itachi | △ | ↓↘→ □+△ | tsukuyomi | 3100 | 2500 | Contato | 100 / 100 |
| G6_Itachi | X | ↓↘→ X+△ | totsuka no tsurugi | 3200 | 3000 | Contínuo | 180 / 180 |
| G6_Itachi | □ | ↓↘→ X+△ | totsuka no tsurugi | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Itachi | △ | ↓↘→ X+△ | totsuka no tsurugi | 3200 | 3000 | Contínuo | 180 / 180 |
| G6_Kisame | X | ↓↘→ X | suiton suiryudan no jutsu | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Kisame | X | ↓↘→ △ | suirou no jutsu | 1400 | 1000 | Contato | 100 / 100 |
| G6_Kisame | X | ↓↘→ □ | executor drop | 1500 | 1500 | Contínuo | 100 / 100 |
| G6_Kisame | X | ↓↘→ □+X | suiton goshokuzame | 3000 | 2000 | Contato | 100 / 100 |
| G6_Kisame | X | ↓↘→ X+△ | aqua monster | 3200 | 3000 | Contato | 100 / 100 |
| G6_Deidara | X | ↓↘→ X | flying swallow thrust | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Deidara | □ | ↓↘→ X | flying swallow thrust | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Deidara | △ | ↓↘→ X | flying swallow thrust | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Deidara | X | ↓↙← □ | trench knife throw | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Deidara | □ | ↓↙← □ | trench knife throw | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Deidara | △ | ↓↙← □ | trench knife throw | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Deidara | X | ↓↙← X | hien | 1300 | 1000 | Contato | 100 / 100 |
| G6_Deidara | △ | ↓↙← X | hien | 1300 | 1000 | Contato | 100 / 100 |
| G6_Deidara | X | ↓↘→ X+△ | raigo senjusatsu | 3200 | 3000 | Contato | 100 / 100 |
| G6_Deidara | □ | ↓↘→ X+△ | raigo senjusatsu | 3200 | 3000 | Contato | 100 / 100 |
| G6_Deidara | △ | ↓↘→ X+△ | raigo senjusatsu | 3200 | 3000 | Contato | 100 / 100 |
| G6_Hiruko | X | ↓↘→ X | dai kibaku dama | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Hiruko | □ | ↓↘→ X | dai kibaku dama | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Hiruko | X | ↓↘→ △ | mogura tatakai no jutsu 1 | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Hiruko | □ | ↓↘→ △ | mogura tatakai no jutsu 1 | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Hiruko | X | ↓↘→ □ | kibaku dama | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Hiruko | □ | ↓↘→ □ | kibaku dama | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Hiruko | X | ↓↙← □ | seishin mode | 1300 | 1000 | Contato | 100 / 100 |
| G6_Hiruko | □ | ↓↙← □ | seishin mode | 1300 | 1000 | Contato | 100 / 100 |
| G6_Hiruko | X | ↓↙← X | tenchi bakusou | 1400 | 1000 | Contato | 100 / 100 |
| G6_Hiruko | □ | ↓↙← X | tenchi bakusou | 1400 | 1000 | Contato | 100 / 100 |
| G6_Hiruko | X | ↓↘→ □+X | rendan kibaku dama | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Hiruko | □ | ↓↘→ □+X | rendan kibaku dama | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Hiruko | X | ↓↘→ □+△ | enkyori bakugeki | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Hiruko | □ | ↓↘→ □+△ | enkyori bakugeki | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Sasori | X | ↓↘→ △ | suiton no jutsu | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Sasori | □ | ↓↘→ △ | suiton no jutsu | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Hidan | X | ↓↘→ X | dai kibaku dama | 1000 | 1000 | Contato | 100 / 100 |
| G6_Hidan | □ | ↓↘→ X | dai kibaku dama | 1000 | 1000 | Contato | 100 / 100 |
| G6_Hidan | △ | ↓↘→ X | dai kibaku dama | 1000 | 1000 | Contato | 100 / 100 |
| G6_Hidan | X | ↓↘→ □ | chakra bat throw | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Hidan | □ | ↓↘→ □ | chakra bat throw | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Hidan | △ | ↓↘→ □ | chakra bat throw | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Hidan | X | ↓↙← □ | seishin mode | 1300 | 1000 | Contato | 100 / 100 |
| G6_Hidan | □ | ↓↙← □ | seishin mode | 1300 | 1000 | Contato | 100 / 100 |
| G6_Hidan | △ | ↓↙← □ | seishin mode | 1300 | 1000 | Contato | 100 / 100 |
| G6_Hidan | X | ↓↙← △ | kamil xd | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Hidan | □ | ↓↙← △ | kamil xd | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Hidan | △ | ↓↙← △ | kamil xd | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Hidan | X | ↓↘→ △ | shoryuken xd | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Hidan | □ | ↓↘→ △ | shoryuken xd | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Hidan | △ | ↓↘→ △ | shoryuken xd | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Hidan | X | ↓↘→ □+X | getsuga tensho xd | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Hidan | □ | ↓↘→ □+X | getsuga tensho xd | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Hidan | △ | ↓↘→ □+X | getsuga tensho xd | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Hidan | X | ↓↘→ □+△ | shinigami storm | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Hidan | □ | ↓↘→ □+△ | shinigami storm | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Hidan | △ | ↓↘→ □+△ | shinigami storm | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Hidan | X | ↓↘→ X+△ | imitacion de sangre | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Hidan | □ | ↓↘→ X+△ | imitacion de sangre | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Hidan | △ | ↓↘→ X+△ | imitacion de sangre | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Kakuzu | X | ↓↘→ X | suiton no jutsu | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Kakuzu | △ | ↓↘→ X | suiton no jutsu | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Kakuzu | X | ↓↙← □ | kiko junbu | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Kakuzu | △ | ↓↙← □ | kiko junbu | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Kakuzu | X | ↓↘→ △ | haha | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Kakuzu | △ | ↓↘→ △ | haha | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Kakuzu | X | ↓↘→ □+X | puppet neddle | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Kakuzu | △ | ↓↘→ □+X | puppet neddle | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Kakuzu | X | ↓↘→ □+△ | sanbo kyukai | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Kakuzu | △ | ↓↘→ □+△ | sanbo kyukai | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Kakuzu | X | ↓↘→ X+△ | jikki chikamatsu no shu | 3200 | 3000 | Contato | 100 / 100 |
| G6_Kakuzu | △ | ↓↘→ X+△ | jikki chikamatsu no shu | 3200 | 3000 | Contato | 100 / 100 |
| G6_Pain | X | ↓↘→ □ | special 3 | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Pain | △ | ↓↘→ □ | special 3 | 1200 | 1000 | Contínuo | 220 / 220 |
| G6_Konan | X | ↓↘→ □ | kunai throw | 1000 | 500 | Contínuo | 100 / 100 |
| G6_Konan | □ | ↓↘→ □ | kunai throw | 1000 | 500 | Contínuo | 100 / 100 |
| G6_Konan | △ | ↓↘→ □ | kunai throw | 1000 | 500 | Contínuo | 100 / 100 |
| G6_Konan | X | ↓↘→ X+△ | shikigami spear | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Konan | □ | ↓↘→ X+△ | shikigami spear | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Konan | △ | ↓↘→ X+△ | shikigami spear | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Mifune | X | ↓↘→ X | flying swallow thrust | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Mifune | □ | ↓↘→ X | flying swallow thrust | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Mifune | △ | ↓↘→ X | flying swallow thrust | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Mifune | X | ↓↙← □ | hien | 1300 | 1000 | Contato | 100 / 100 |
| G6_Mifune | △ | ↓↙← □ | hien | 1300 | 1000 | Contato | 100 / 100 |
| G6_Mifune | X | ↓↙← △ | katon hiuchi yagura | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Mifune | △ | ↓↙← △ | katon hiuchi yagura | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Mifune | X | ↓↘→ □+X | fuuton senpuuken | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Mifune | □ | ↓↘→ □+X | fuuton senpuuken | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Mifune | △ | ↓↘→ □+X | fuuton senpuuken | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Mifune | X | ↓↘→ □+△ | katon haisekishou | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Mifune | △ | ↓↘→ □+△ | katon haisekishou | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Mifune | X | ↓↘→ X+△ | raigo senjusatsu | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Mifune | □ | ↓↘→ X+△ | raigo senjusatsu | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Mifune | △ | ↓↘→ X+△ | raigo senjusatsu | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Hanzo | X | ↓↙← X | iryo ninjutsu | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Hanzo | □ | ↓↙← X | iryo ninjutsu | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Hanzo | △ | ↓↙← X | iryo ninjutsu | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Hanzo | X | ↓↘→ □+X | shin tensin no jutsu | 3000 | 2000 | Contato | 100 / 100 |
| G6_Hanzo | □ | ↓↘→ □+X | shin tensin no jutsu | 3000 | 2000 | Contato | 100 / 100 |
| G6_Hanzo | △ | ↓↘→ □+X | shin tensin no jutsu | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Hanzo | X | ↓↘→ X+△ | ninpou gekka bijin | 3200 | 3000 | Contato | 100 / 100 |
| G6_Hanzo | □ | ↓↘→ X+△ | ninpou gekka bijin | 3200 | 3000 | Contato | 100 / 100 |
| G6_Hanzo | △ | ↓↘→ X+△ | ninpou gekka bijin | 3200 | 3000 | Contato | 100 / 100 |
| G6_Chiyo_Baa | X | ↓↘→ □ | soshujin | 1000 | 500 | Contato | 100 / 100 |
| G6_Chiyo_Baa | □ | ↓↘→ □ | soshujin | 1000 | 500 | Contato | 100 / 100 |
| G6_Chiyo_Baa | △ | ↓↘→ □ | soshujin | 1000 | 500 | Contato | 100 / 100 |
| G6_Chiyo_Baa | X | ↓↘→ X+△ | jikki chikamatsu no shu | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Chiyo_Baa | □ | ↓↘→ X+△ | jikki chikamatsu no shu | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Chiyo_Baa | △ | ↓↘→ X+△ | jikki chikamatsu no shu | 3200 | 3000 | Contínuo | 100 / 100 |
| Kimimaro | X | ↓↘→ X | rasengan(hold) | 1000 | 1500 | Contínuo | 100 / 100 |
| Kimimaro | □ | ↓↘→ X | rasengan(hold) | 1000 | 1500 | Contínuo | 100 / 100 |
| Kimimaro | X | ↓↙← X | kyubi rasengan | 1100 | 1000 | Contato | 100 / 100 |
| Kimimaro | □ | ↓↙← X | kyubi rasengan | 1100 | 1000 | Contato | 100 / 100 |
| Kimimaro | X | ↓↘→ □+△ | kuchiyose gamatatsu | 1300 | 1500 | Contato | 100 / 100 |
| Kimimaro | □ | ↓↘→ □+△ | kuchiyose gamatatsu | 1300 | 1500 | Contato | 100 / 100 |
| Kimimaro | X | ↓↘→ X+△ | kyubi rage | 1500 | 2000 | Contínuo | 100 / 100 |
| Kimimaro | □ | ↓↘→ X+△ | kyubi rage | 1500 | 2000 | Contínuo | 100 / 100 |
| Kimimaro | X | ↓↘→ □ | kage bunshin no jutsu | 1600 | 500 | Contínuo | 100 / 100 |
| Kimimaro | □ | ↓↘→ □ | kage bunshin no jutsu | 1600 | 500 | Contínuo | 100 / 100 |
| Kimimaro | X | ↓↙← □ | rasenrengan | 1800 | 500 | Contínuo | 100 / 100 |
| Kimimaro | □ | ↓↙← □ | rasenrengan | 1800 | 500 | Contínuo | 100 / 100 |
| Kimimaro | X | ↓↘→ □+X | kuchiyose gamakichi | 1900 | 1000 | Contínuo | 100 / 100 |
| Kimimaro | □ | ↓↘→ □+X | kuchiyose gamakichi | 1900 | 1000 | Contínuo | 100 / 100 |
| G6_Zabuza | X | ↓↘→ X | suiton suiryudan no jutsu | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Zabuza | □ | ↓↘→ X | suiton suiryudan no jutsu | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Zabuza | X | ↓↘→ □ | aqua pistol | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Zabuza | □ | ↓↘→ □ | aqua pistol | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Zabuza | X | ↓↙← □ | kubikiri houchou shuriken | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Zabuza | □ | ↓↙← □ | kubikiri houchou shuriken | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Zabuza | X | ↓↘→ △ | suirou no jutsu | 1400 | 1000 | Contato | 100 / 100 |
| G6_Zabuza | □ | ↓↘→ △ | suirou no jutsu | 1400 | 1000 | Contato | 100 / 100 |
| G6_Zabuza | X | ↓↘→ X+△ | aqua monster | 3200 | 3000 | Contato | 100 / 100 |
| G6_Zabuza | □ | ↓↘→ X+△ | aqua monster | 3200 | 3000 | Contato | 100 / 100 |
| G6_Haku | X | ↓↙← □ | kawarami no jutsu | 1300 | 1000 | Contato | 100 / 100 |
| G6_Haku | □ | ↓↙← □ | kawarami no jutsu | 1300 | 1000 | Contato | 100 / 100 |
| G6_Haku | X | ↓↘→ △ | kagura mode | 1500 | 1000 | Contato | 100 / 100 |
| G6_Haku | □ | ↓↘→ △ | kagura mode | 1500 | 1000 | Contato | 100 / 100 |
| G6_Haku | X | ↓↘→ □+△ | shousen no jutsu | 3100 | 2500 | Contato | 100 / 100 |
| G6_Haku | □ | ↓↘→ □+△ | shousen no jutsu | 3100 | 2500 | Contato | 100 / 100 |
| G6_Haku | X | ↓↘→ X+△ | dead soul | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Haku | □ | ↓↘→ X+△ | dead soul | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Deidara_Edo | X | ↓↘→ X | flying swallow thrust | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Deidara_Edo | □ | ↓↘→ X | flying swallow thrust | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Deidara_Edo | △ | ↓↘→ X | flying swallow thrust | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Deidara_Edo | X | ↓↙← □ | trench knife throw | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Deidara_Edo | □ | ↓↙← □ | trench knife throw | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Deidara_Edo | △ | ↓↙← □ | trench knife throw | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Deidara_Edo | X | ↓↙← X | hien | 1300 | 1000 | Contato | 100 / 100 |
| G6_Deidara_Edo | △ | ↓↙← X | hien | 1300 | 1000 | Contato | 100 / 100 |
| G6_Deidara_Edo | X | ↓↘→ X+△ | raigo senjusatsu | 3200 | 3000 | Contato | 100 / 100 |
| G6_Deidara_Edo | □ | ↓↘→ X+△ | raigo senjusatsu | 3200 | 3000 | Contato | 100 / 100 |
| G6_Deidara_Edo | △ | ↓↘→ X+△ | raigo senjusatsu | 3200 | 3000 | Contato | 100 / 100 |
| Nagato | X | ↓↘→ X | shura no ko | 1000 | 1000 | Contato | 100 / 100 |
| Nagato | □ | ↓↘→ X | shura no ko | 1000 | 1000 | Contato | 100 / 100 |
| Nagato | △ | ↓↘→ X | shura no ko | 1000 | 1000 | Contato | 100 / 100 |
| Nagato | X | ↓↙← X | kyukon no jutsu | 1100 | 1000 | Contato | 100 / 100 |
| Nagato | □ | ↓↙← X | kyukon no jutsu | 1100 | 1000 | Contínuo | 140 / 140 |
| Nagato | △ | ↓↙← X | kyukon no jutsu | 1100 | 1000 | Contato | 100 / 100 |
| Nagato | X | ↓↘→ □ | shura missiles | 1200 | 1000 | Contínuo | 100 / 100 |
| Nagato | □ | ↓↘→ □ | shura missiles | 1200 | 1000 | Contínuo | 100 / 100 |
| Nagato | △ | ↓↘→ □ | shura missiles | 1200 | 1000 | Contínuo | 100 / 100 |
| Nagato | X | ↓↘→ △ | shinra tensei | 1400 | 1000 | Contínuo | 100 / 100 |
| Nagato | □ | ↓↘→ △ | shinra tensei | 1400 | 1000 | Contínuo | 100 / 100 |
| Nagato | △ | ↓↘→ △ | shinra tensei | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Itachi_Edo | X | ↓↘→ X | katon gokakyu no jutsu | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Itachi_Edo | □ | ↓↘→ X | katon gokakyu no jutsu | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Itachi_Edo | △ | ↓↘→ X | katon gokakyu no jutsu | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Itachi_Edo | X | ↓↘→ □ | cuervos | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Itachi_Edo | □ | ↓↘→ □ | cuervos | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Itachi_Edo | △ | ↓↘→ □ | cuervos | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Itachi_Edo | X | ↓↙← X | katon no jutsu | 1300 | 1500 | Contínuo | 180 / 180 |
| G6_Itachi_Edo | □ | ↓↙← X | katon no jutsu | 1300 | 1500 | Contínuo | 100 / 100 |
| G6_Itachi_Edo | △ | ↓↙← X | katon no jutsu | 1300 | 1500 | Contínuo | 100 / 100 |
| G6_Itachi_Edo | X | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Itachi_Edo | □ | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Itachi_Edo | △ | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Itachi_Edo | X | ↓↘→ △ | shuriken rendan | 1700 | 1000 | Contínuo | 100 / 100 |
| G6_Itachi_Edo | □ | ↓↘→ △ | shuriken rendan | 1700 | 1000 | Contínuo | 100 / 100 |
| G6_Itachi_Edo | △ | ↓↘→ △ | shuriken rendan | 1700 | 1000 | Contínuo | 100 / 100 |
| G6_Itachi_Edo | X | ↓↘→ □+X | amaterasu | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Itachi_Edo | □ | ↓↘→ □+X | amaterasu | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Itachi_Edo | X | ↓↘→ □+△ | tsukuyomi | 3100 | 2500 | Contato | 100 / 100 |
| G6_Itachi_Edo | □ | ↓↘→ □+△ | tsukuyomi | 3100 | 2500 | Contato | 100 / 100 |
| G6_Itachi_Edo | △ | ↓↘→ □+△ | tsukuyomi | 3100 | 2500 | Contato | 100 / 100 |
| G6_Itachi_Edo | X | ↓↘→ X+△ | totsuka no tsurugi | 3200 | 3000 | Contínuo | 180 / 180 |
| G6_Itachi_Edo | □ | ↓↘→ X+△ | totsuka no tsurugi | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Itachi_Edo | △ | ↓↘→ X+△ | totsuka no tsurugi | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Danzo | X | ↓↘→ □ | kunai throw | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Danzo | □ | ↓↘→ □ | kunai throw | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Danzo | △ | ↓↘→ □ | kunai throw | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Danzo | X | ↓↙← □ | fuuton:shinku ha | 1300 | 1500 | Contínuo | 100 / 100 |
| G6_Danzo | □ | ↓↙← □ | fuuton:shinku ha | 1300 | 1500 | Contínuo | 100 / 100 |
| G6_Danzo | △ | ↓↙← □ | fuuton:shinku ha | 1300 | 1500 | Contínuo | 100 / 100 |
| G6_Danzo | X | ↓↘→ △ | mokuton | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Danzo | △ | ↓↘→ △ | mokuton | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Danzo | X | ↓↘→ □+△ | fuuton:shinku taigyoku | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Danzo | □ | ↓↘→ □+△ | fuuton:shinku taigyoku | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Danzo | △ | ↓↘→ □+△ | fuuton:shinku taigyoku | 3100 | 2500 | Contínuo | 100 / 100 |
| Obito_Zetsu | X | ↓↘→ X | 7 | 1180 | 1000 | Contínuo | 100 / 100 |
| Obito_Zetsu | □ | ↓↘→ X | 7 | 1180 | 1000 | Contínuo | 100 / 100 |
| Obito_Zetsu | △ | ↓↘→ X | 7 | 1180 | 1000 | Contínuo | 100 / 100 |
| Obito_Zetsu | X | ↓↘→ □ | 9 | 1900 | 1000 | Contato | 100 / 100 |
| Obito_Zetsu | □ | ↓↘→ □ | 9 | 1900 | 1000 | Contínuo | 100 / 100 |
| Obito_Zetsu | △ | ↓↘→ □ | 9 | 1900 | 1000 | Contato | 100 / 100 |
| Obito_Zetsu | X | ↓↘→ □+△ | 2 | 3100 | 2500 | Contato | 100 / 100 |
| Obito_Zetsu | □ | ↓↘→ □+△ | 2 | 3100 | 2500 | Contato | 100 / 100 |
| Obito_Zetsu | △ | ↓↘→ □+△ | 2 | 3100 | 2500 | Contato | 100 / 100 |
| G6_MaskedMan | X | ↓↘→ □ | kibaku dama | 1200 | 1000 | Contato | 100 / 100 |
| G6_MaskedMan | □ | ↓↘→ □ | kibaku dama | 1200 | 1000 | Contato | 100 / 100 |
| G6_MaskedMan | △ | ↓↘→ □ | kibaku dama | 1200 | 1000 | Contato | 100 / 100 |
| G6_MaskedMan | X | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_MaskedMan | □ | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_MaskedMan | △ | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_MaskedMan | X | ↓↘→ □+X | triple katon | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_MaskedMan | □ | ↓↘→ □+X | triple katon | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_MaskedMan | △ | ↓↘→ □+X | triple katon | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Tobi | X | ↓↘→ X | dai kibaku dama | 1000 | 1000 | Contato | 100 / 100 |
| G6_Tobi | □ | ↓↘→ X | dai kibaku dama | 1000 | 1000 | Contato | 100 / 100 |
| G6_Tobi | X | ↓↘→ □ | kibaku dama | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Tobi | □ | ↓↘→ □ | kibaku dama | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Tobi | X | ↓↘→ □+△ | enkyori bakugeki | 3000 | 2500 | Contato | 100 / 100 |
| G6_Tobi | □ | ↓↘→ □+△ | enkyori bakugeki | 3000 | 2500 | Contato | 100 / 100 |
| G6_Tobi | X | ↓↘→ □+X | rendan kibaku dama | 3100 | 2000 | Contínuo | 100 / 100 |
| G6_Tobi | □ | ↓↘→ □+X | rendan kibaku dama | 3100 | 2000 | Contínuo | 100 / 100 |
| G6_Tobi_War | X | ↓↘→ X | fuuton kaze no maki | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Tobi_War | □ | ↓↘→ X | fuuton kaze no maki | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Tobi_War | △ | ↓↘→ X | fuuton kaze no maki | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Tobi_War | X | ↓↘→ □ | giant shuriken rendan | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Tobi_War | □ | ↓↘→ □ | giant shuriken rendan | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Tobi_War | △ | ↓↘→ □ | giant shuriken rendan | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Tobi_War | X | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Tobi_War | □ | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Tobi_War | △ | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Tobi_War | X | ↓↘→ □+X | tenbakusou no jutsu | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Tobi_War | □ | ↓↘→ □+X | tenbakusou no jutsu | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Tobi_War | △ | ↓↘→ □+X | tenbakusou no jutsu | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Tobi_War | X | ↓↘→ X+△ | kuchiyose gedo mazo | 3200 | 3000 | Contato | 100 / 100 |
| G6_Tobi_War | □ | ↓↘→ X+△ | kuchiyose gedo mazo | 3200 | 3000 | Contato | 100 / 100 |
| G6_Tobi_War | △ | ↓↘→ X+△ | kuchiyose gedo mazo | 3200 | 3000 | Contato | 100 / 100 |
| G6_Obito | X | ↓↙← X | katon bakufu ranbu | 1100 | 1500 | Contínuo | 100 / 100 |
| G6_Obito | X | ↓↘→ □ | giant shuriken rendan | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Obito | X | ↓↘→ △ | mokuton: chika no ne no jutsu | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Obito | X | ↓↙← △ | genjutsu sharingan | 1500 | 500 | Contato | 100 / 100 |
| G6_Obito | X | ↓↘→ X+△ | kuchiyose juubi: tenpenchi | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Obito | □ | ↓↘→ X+△ | kuchiyose juubi: tenpenchi | 3200 | 3000 | Contínuo | 100 / 100 |
| Yugito | X | ↓↙← X | hinezumi | 1100 | 1000 | Contínuo | 100 / 100 |
| Yugito | □ | ↓↙← X | hinezumi | 1100 | 1000 | Contínuo | 100 / 100 |
| Yugito | △ | ↓↙← X | hinezumi | 1100 | 1000 | Contínuo | 100 / 100 |
| Yugito | X | ↓↘→ □ | hiso | 1200 | 1000 | Contínuo | 100 / 100 |
| Yugito | □ | ↓↘→ □ | hiso | 1200 | 1000 | Contínuo | 100 / 100 |
| Yugito | △ | ↓↘→ □ | hiso | 1200 | 1000 | Contínuo | 100 / 100 |
| Yugito | X | ↓↙← □ | nekozume | 1300 | 1500 | Contínuo | 100 / 100 |
| Yugito | □ | ↓↙← □ | nekozume | 1300 | 1500 | Contínuo | 100 / 100 |
| Yugito | △ | ↓↙← □ | nekozume | 1300 | 1500 | Contínuo | 100 / 100 |
| Yugito | X | ↓↘→ △ | chakra cannon | 1400 | 2000 | Contato | 100 / 100 |
| Yugito | □ | ↓↘→ △ | chakra cannon | 1400 | 2000 | Contato | 100 / 100 |
| Yugito | △ | ↓↘→ △ | chakra cannon | 1400 | 2000 | Contato | 100 / 100 |
| Yugito | X | ↓↙← △ | katon gokakyu no jutsu | 1500 | 1000 | Contínuo | 100 / 100 |
| Yugito | □ | ↓↙← △ | katon gokakyu no jutsu | 1500 | 1000 | Contínuo | 100 / 100 |
| Yugito | △ | ↓↙← △ | katon gokakyu no jutsu | 1500 | 1000 | Contínuo | 100 / 100 |
| Yagura | X | ↓↘→ □ | suiton suiryudan no jutsu | 1200 | 1000 | Contato | 100 / 100 |
| Yagura | □ | ↓↘→ □ | suiton suiryudan no jutsu | 1200 | 1000 | Contínuo | 100 / 100 |
| Yagura | △ | ↓↘→ □ | suiton suiryudan no jutsu | 1200 | 1000 | Contínuo | 100 / 100 |
| Yagura | X | ↓↘→ △ | chakra cannon | 1400 | 2000 | Contato | 100 / 100 |
| Yagura | □ | ↓↘→ △ | chakra cannon | 1400 | 2000 | Contato | 100 / 100 |
| Yagura | △ | ↓↘→ △ | chakra cannon | 1400 | 2000 | Contato | 100 / 100 |
| Yagura | X | ↓↙← △ | angry roar | 1500 | 1500 | Contínuo | 100 / 100 |
| Yagura | □ | ↓↙← △ | angry roar | 1500 | 1500 | Contínuo | 100 / 100 |
| Yagura | △ | ↓↙← △ | angry roar | 1500 | 1500 | Contínuo | 100 / 100 |
| Han | X | ↓↘→ X | sango rensho | 1000 | 1000 | Contato | 100 / 100 |
| Han | △ | ↓↘→ X | sango rensho | 1000 | 1000 | Contato | 100 / 100 |
| Han | X | ↓↘→ □ | suiton suiryudan no jutsu | 1200 | 1000 | Contato | 100 / 100 |
| Han | △ | ↓↘→ □ | suiton suiryudan no jutsu | 1200 | 1000 | Contínuo | 100 / 100 |
| Han | X | ↓↙← X | sangosho | 1300 | 1500 | Contato | 100 / 100 |
| Han | △ | ↓↙← X | sangosho | 1300 | 1500 | Contato | 100 / 100 |
| Han | X | ↓↙← △ | chakra cannon | 1400 | 2000 | Contato | 100 / 100 |
| Han | △ | ↓↙← △ | chakra cannon | 1400 | 2000 | Contato | 100 / 100 |
| Han | X | ↓↙← □ | angry roar | 1500 | 1500 | Contínuo | 100 / 100 |
| Han | △ | ↓↙← □ | angry roar | 1500 | 1500 | Contínuo | 100 / 100 |
| Han | X | ↓↘→ △ | kuchiyose gamakichi | 1600 | 1000 | Contato | 100 / 100 |
| Han | △ | ↓↘→ △ | kuchiyose gamakichi | 1600 | 1000 | Contato | 100 / 100 |
| Han | X | ↓↘→ □+△ | kuchiyose gamakichi | 1700 | 1500 | Contato | 100 / 100 |
| Han | △ | ↓↘→ □+△ | kuchiyose gamakichi | 1700 | 1500 | Contato | 100 / 100 |
| Han | X | ↓↘→ X+△ | kuchiyose gamakichi | 1800 | 2000 | Contato | 100 / 100 |
| Han | △ | ↓↘→ X+△ | kuchiyose gamakichi | 1800 | 2000 | Contato | 100 / 100 |
| G6_Utakata | X | ↓↘→ △ | suiton santouka | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Utakata | □ | ↓↘→ △ | suiton santouka | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Utakata | △ | ↓↘→ △ | suiton santouka | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Utakata | X | ↓↘→ □+X | suiton chou houmatsu no jutsu | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Utakata | □ | ↓↘→ □+X | suiton chou houmatsu no jutsu | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Utakata | △ | ↓↘→ □+X | suiton chou houmatsu no jutsu | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Utakata | X | ↓↘→ □+△ | suiton mugen houmatsu | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Utakata | □ | ↓↘→ □+△ | suiton mugen houmatsu | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Utakata | △ | ↓↘→ □+△ | suiton mugen houmatsu | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Utakata | X | ↓↘→ X+△ | kasoku houmatsu | 3200 | 3000 | Contato | 100 / 100 |
| G6_Utakata | □ | ↓↘→ X+△ | kasoku houmatsu | 3200 | 3000 | Contato | 100 / 100 |
| Fuu | X | ↓↘→ X | 1000 | 1000 | 1000 | Contínuo | 100 / 100 |
| Fuu | □ | ↓↘→ X | 1000 | 1000 | 1000 | Contínuo | 100 / 100 |
| Fuu | △ | ↓↘→ X | 1000 | 1000 | 1000 | Contínuo | 100 / 100 |
| Fuu | X | ↓↘→ □ | 1100 | 1100 | 500 | Contínuo | 100 / 100 |
| Fuu | □ | ↓↘→ □ | 1100 | 1100 | 500 | Contínuo | 100 / 100 |
| Fuu | △ | ↓↘→ □ | 1100 | 1100 | 500 | Contínuo | 100 / 100 |
| Fuu | X | ↓↙← X | 1200 | 1200 | 1500 | Contínuo | 100 / 100 |
| Fuu | □ | ↓↙← X | 1200 | 1200 | 1500 | Contínuo | 100 / 100 |
| Fuu | △ | ↓↙← X | 1200 | 1200 | 1500 | Contínuo | 100 / 100 |
| Fuu | X | ↓↙← □ | 1300 | 1300 | 1000 | Contínuo | 100 / 100 |
| Fuu | □ | ↓↙← □ | 1300 | 1300 | 1000 | Contínuo | 100 / 100 |
| Fuu | △ | ↓↙← □ | 1300 | 1300 | 1000 | Contínuo | 100 / 100 |
| Fuu | X | ↓↘→ △ | 1400 | 1400 | 1000 | Contínuo | 100 / 100 |
| Fuu | □ | ↓↘→ △ | 1400 | 1400 | 1000 | Contínuo | 100 / 100 |
| Fuu | △ | ↓↘→ △ | 1400 | 1400 | 1000 | Contínuo | 100 / 100 |
| Fuu | X | ↓↘→ □+△ | 3100 | 3100 | 2000 | Contínuo | 100 / 100 |
| Fuu | □ | ↓↘→ □+△ | 3100 | 3100 | 2000 | Contínuo | 100 / 100 |
| Fuu | △ | ↓↘→ □+△ | 3100 | 3100 | 2000 | Contínuo | 100 / 100 |
| Fuu | X | ↓↘→ X+△ | 3200 | 3200 | 2500 | Contínuo | 100 / 100 |
| Fuu | □ | ↓↘→ X+△ | 3200 | 3200 | 2500 | Contínuo | 100 / 100 |
| Fuu | △ | ↓↘→ X+△ | 3200 | 3200 | 2500 | Contínuo | 100 / 100 |
| G6_Killer_Bee | X | ↓↘→ X | lariat | 1000 | 1000 | Contato | 100 / 100 |
| G6_Killer_Bee | □ | ↓↘→ X | lariat | 1000 | 1000 | Contato | 100 / 100 |
| G6_Killer_Bee | △ | ↓↘→ X | lariat | 1000 | 1000 | Contato | 100 / 100 |
| G6_Killer_Bee | X | ↓↘→ □ | sword throw | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Killer_Bee | □ | ↓↘→ □ | sword throw | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Killer_Bee | △ | ↓↘→ □ | sword throw | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Killer_Bee | X | ↓↘→ △ | samehada | 1400 | 1000 | Contínuo | 220 / 220 |
| G6_Killer_Bee | □ | ↓↘→ △ | samehada | 1400 | 1000 | Contínuo | 220 / 220 |
| G6_Killer_Bee | △ | ↓↘→ △ | samehada | 1400 | 1000 | Contínuo | 220 / 220 |
| G6_Killer_Bee | X | ↓↙← △ | combo 9 swords | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Killer_Bee | □ | ↓↙← △ | combo 9 swords | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Killer_Bee | △ | ↓↙← △ | combo 9 swords | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Killer_Bee | X | ↓↘→ □+X | dai butsu giri | 3000 | 2000 | Contato | 100 / 100 |
| G6_Killer_Bee | □ | ↓↘→ □+X | dai butsu giri | 3000 | 2000 | Contato | 100 / 100 |
| G6_Killer_Bee | △ | ↓↘→ □+X | dai butsu giri | 3000 | 2000 | Contato | 100 / 100 |
| G6_Killer_Bee | X | ↓↘→ □+△ | bijuu lariat | 3100 | 2500 | Contato | 100 / 100 |
| G6_Killer_Bee | □ | ↓↘→ □+△ | bijuu lariat | 3100 | 2500 | Contato | 100 / 100 |
| G6_Killer_Bee | △ | ↓↘→ □+△ | bijuu lariat | 3100 | 2500 | Contato | 100 / 100 |
| G6_Madara | X | ↓↘→ X | katon gokakyu(hold) | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Madara | □ | ↓↘→ X | katon gokakyu(hold) | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Madara | X | ↓↙← X | katon(hold) | 1100 | 1500 | Contato | 100 / 100 |
| G6_Madara | □ | ↓↙← X | katon(hold) | 1100 | 1500 | Contato | 100 / 100 |
| G6_Madara | X | ↓↙← △ | fujutsu kyuin | 1500 | 500 | Contato | 100 / 100 |
| G6_Madara | □ | ↓↙← △ | fujutsu kyuin | 1500 | 500 | Contato | 100 / 100 |
| G6_Madara | X | ↓↘→ △ | mokuton yukai kotan | 1900 | 1500 | Contato | 100 / 100 |
| G6_Madara | □ | ↓↘→ △ | mokuton yukai kotan | 1900 | 1500 | Contato | 100 / 100 |
| G6_Madara | X | ↓↘→ □+X | mokuton kajukai korin | 3100 | 2000 | Contínuo | 100 / 100 |
| G6_Madara | □ | ↓↘→ □+X | mokuton kajukai korin | 3100 | 2000 | Contínuo | 100 / 100 |
| G6_Madara | X | ↓↘→ X+△ | kuchiyose gedo mazo | 3200 | 3000 | Contato | 100 / 100 |
| G6_Madara | □ | ↓↘→ X+△ | kuchiyose gedo mazo | 3200 | 3000 | Contato | 100 / 100 |
| Madara | X | ↓↘→ X | katon gokakyu(hold) | 1000 | 1000 | Contínuo | 100 / 100 |
| Madara | □ | ↓↘→ X | katon gokakyu(hold) | 1000 | 1000 | Contínuo | 100 / 100 |
| Madara | △ | ↓↘→ X | katon gokakyu(hold) | 1000 | 1000 | Contínuo | 100 / 100 |
| Madara | X | ↓↙← X | katon(hold) | 1100 | 1500 | Contínuo | 100 / 100 |
| Madara | □ | ↓↙← X | katon(hold) | 1100 | 1500 | Contínuo | 100 / 100 |
| Madara | △ | ↓↙← X | katon(hold) | 1100 | 1500 | Contínuo | 100 / 100 |
| Madara | X | ↓↘→ □ | mokuton mokuryu no jutsu | 1200 | 1000 | Contínuo | 100 / 100 |
| Madara | □ | ↓↘→ □ | mokuton mokuryu no jutsu | 1200 | 1000 | Contínuo | 100 / 100 |
| Madara | △ | ↓↘→ □ | mokuton mokuryu no jutsu | 1200 | 1000 | Contínuo | 100 / 100 |
| Mecha_Naruto | X | ↓↘→ X | special 1 | 1000 | 1000 | Contínuo | 100 / 100 |
| Mecha_Naruto | □ | ↓↘→ X | special 1 | 1000 | 1000 | Contínuo | 100 / 100 |
| Mecha_Naruto | X | ↓↘→ △ | special 5 | 1400 | 1500 | Contínuo | 100 / 100 |
| Mecha_Naruto | □ | ↓↘→ △ | special 5 | 1400 | 1500 | Contínuo | 100 / 100 |
| Mecha_Naruto | X | ↓↘→ □ | special 3 | 2000 | 1000 | Contínuo | 100 / 100 |
| Mecha_Naruto | □ | ↓↘→ □ | special 3 | 2000 | 1000 | Contínuo | 100 / 100 |
| G6_Kushina | X | ↓↙← △ | explosive seal | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Kushina | □ | ↓↙← △ | explosive seal | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Kushina | X | ↓↘→ △ | gatsuga | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Kushina | □ | ↓↘→ △ | gatsuga | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Kushina | X | ↓↘→ □+X | cat gash | 3000 | 2000 | Contato | 100 / 100 |
| G6_Kushina | □ | ↓↘→ □+X | cat gash | 3000 | 2000 | Contato | 100 / 100 |
| G6_Kushina | X | ↓↘→ □+△ | shiki fuujin | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Kushina | □ | ↓↘→ □+△ | shiki fuujin | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Kushina | X | ↓↘→ X+△ | kasoku houmatsu | 3200 | 3000 | Contato | 100 / 100 |
| G6_Kushina | □ | ↓↘→ X+△ | kasoku houmatsu | 3200 | 3000 | Contato | 100 / 100 |
| G6_Yahiko | X | ↓↘→ X | suiton suiryudan no jutsu | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Yahiko | □ | ↓↘→ X | suiton suiryudan no jutsu | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Yahiko | △ | ↓↘→ X | suiton suiryudan no jutsu | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Yahiko | X | ↓↘→ □ | bakushiki shojin | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Yahiko | △ | ↓↘→ □ | bakushiki shojin | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Yahiko | X | ↓↘→ △ | suiton shigure | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Yahiko | □ | ↓↘→ △ | suiton shigure | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Yahiko | △ | ↓↘→ △ | suiton shigure | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Yahiko | X | ↓↙← △ | suiton water pillars | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Yahiko | □ | ↓↙← △ | suiton water pillars | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Yahiko | △ | ↓↙← △ | suiton water pillars | 1500 | 1000 | Contínuo | 100 / 100 |
| G6_Yahiko | X | ↓↘→ □+△ | sword rampage | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Yahiko | □ | ↓↘→ □+△ | sword rampage | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Yahiko | △ | ↓↘→ □+△ | sword rampage | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Shisui | X | ↓↘→ X | katon(hold) | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Shisui | □ | ↓↘→ X | katon(hold) | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Shisui | △ | ↓↘→ X | katon(hold) | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Shisui | X | ↓↘→ △ | katon dai gokakyu | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Shisui | □ | ↓↘→ △ | katon dai gokakyu | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Shisui | △ | ↓↘→ △ | katon dai gokakyu | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Shisui | X | ↓↘→ □ | shunshin no jutsu | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Shisui | □ | ↓↘→ □ | shunshin no jutsu | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Shisui | △ | ↓↘→ □ | shunshin no jutsu | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Shisui | X | ↓↙← △ | koto amatsukami: kobo | 1500 | 500 | Contato | 100 / 100 |
| G6_Shisui | □ | ↓↙← △ | koto amatsukami: kobo | 1500 | 500 | Contato | 100 / 100 |
| G6_Shisui | △ | ↓↙← △ | koto amatsukami: kobo | 1500 | 500 | Contato | 100 / 100 |
| G6_Shisui | X | ↓↘→ □+X | mokuton kajukai korin | 3000 | 2000 | Contato | 100 / 100 |
| G6_Shisui | □ | ↓↘→ □+X | mokuton kajukai korin | 3000 | 2000 | Contato | 100 / 100 |
| G6_Shisui | △ | ↓↘→ □+X | mokuton kajukai korin | 3000 | 2000 | Contato | 100 / 100 |
| G6_Shisui | X | ↓↘→ □+△ | kuchiyose kyubi | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Shisui | □ | ↓↘→ □+△ | kuchiyose kyubi | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Shisui | △ | ↓↘→ □+△ | kuchiyose kyubi | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Shisui | X | ↓↘→ X+△ | kuchiyose gedo mazo | 3200 | 3000 | Contato | 100 / 100 |
| G6_Shisui | □ | ↓↘→ X+△ | kuchiyose gedo mazo | 3200 | 3000 | Contato | 100 / 100 |
| G6_Shisui | △ | ↓↘→ X+△ | kuchiyose gedo mazo | 3200 | 3000 | Contato | 100 / 100 |
| G6_Kaguya | X | ↓↘→ X | yasogami kugeki | 1000 | 1500 | Contínuo | 100 / 100 |
| G6_Kaguya | □ | ↓↘→ X | yasogami kugeki | 1000 | 1500 | Contínuo | 100 / 100 |
| G6_Kaguya | △ | ↓↘→ X | yasogami kugeki | 1000 | 1500 | Contínuo | 100 / 100 |
| G6_Kaguya | X | ↓↘→ □ | tomogoroshi no haikotsu | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Kaguya | □ | ↓↘→ □ | tomogoroshi no haikotsu | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Kaguya | △ | ↓↘→ □ | tomogoroshi no haikotsu | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Kaguya | X | ↓↙← □ | togebari | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Kaguya | □ | ↓↙← □ | togebari | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Kaguya | △ | ↓↙← □ | togebari | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Kaguya | X | ↓↘→ □+X | tempechi | 3700 | 2000 | Contato | 100 / 100 |
| G6_Kaguya | □ | ↓↘→ □+X | tempechi | 3700 | 2000 | Contato | 100 / 100 |
| G6_Kaguya | △ | ↓↘→ □+X | tempechi | 3700 | 2000 | Contato | 100 / 100 |
| G6_Boruto | X | ↓↘→ □ | ninja tool - mizu | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Boruto | □ | ↓↘→ □ | ninja tool - mizu | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Boruto | △ | ↓↘→ □ | ninja tool - mizu | 1200 | 1000 | Contínuo | 100 / 100 |
| G6_Boruto | X | ↓↙← □ | ninja tool - horo | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Boruto | □ | ↓↙← □ | ninja tool - horo | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Boruto | △ | ↓↙← □ | ninja tool - horo | 1300 | 1000 | Contínuo | 100 / 100 |
| G6_Boruto | X | ↓↘→ △ | ninja tool - kaze | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Boruto | □ | ↓↘→ △ | ninja tool - kaze | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Boruto | △ | ↓↘→ △ | ninja tool - kaze | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Boruto | X | ↓↙← △ | bunshin assault | 1500 | 1000 | Contato | 100 / 100 |
| G6_Boruto | □ | ↓↙← △ | bunshin assault | 1500 | 1000 | Contato | 100 / 100 |
| G6_Boruto | △ | ↓↙← △ | bunshin assault | 1500 | 1000 | Contato | 100 / 100 |
| G6_Boruto | X | ↓↘→ □+X | ninja tool - kaminari | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Boruto | □ | ↓↘→ □+X | ninja tool - kaminari | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Boruto | △ | ↓↘→ □+X | ninja tool - kaminari | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Boruto | X | ↓↘→ □+△ | ninja tool - suijinheki | 3100 | 2500 | Contato | 100 / 100 |
| G6_Boruto | □ | ↓↘→ □+△ | ninja tool - suijinheki | 3100 | 2500 | Contato | 100 / 100 |
| G6_Boruto | △ | ↓↘→ □+△ | ninja tool - suijinheki | 3100 | 2500 | Contato | 100 / 100 |
| G6_Boruto | X | ↓↘→ X+△ | cho oodama rasengan | 3200 | 3000 | Contato | 100 / 100 |
| G6_Boruto | □ | ↓↘→ X+△ | cho oodama rasengan | 3200 | 3000 | Contato | 100 / 100 |
| G6_Boruto | △ | ↓↘→ X+△ | cho oodama rasengan | 3200 | 3000 | Contato | 100 / 100 |
| kawaki | X | ↓↘→ X | katon gokakyu no jutsu | 1000 | 1000 | Contínuo | 100 / 100 |
| kawaki | □ | ↓↘→ X | katon gokakyu no jutsu | 1000 | 1000 | Contínuo | 100 / 100 |
| kawaki | X | ↓↘→ △ | suiton mizu no maki | 1400 | 1500 | Contínuo | 100 / 100 |
| kawaki | □ | ↓↘→ △ | suiton mizu no maki | 1400 | 1500 | Contínuo | 100 / 100 |
| kawaki | X | ↓↘→ □ | shuriken kage bunshin | 1600 | 500 | Contínuo | 100 / 100 |
| kawaki | □ | ↓↘→ □ | shuriken kage bunshin | 1600 | 500 | Contínuo | 100 / 100 |
| kawaki | X | ↓↘→ □+X | elemental jutsu | 3000 | 2000 | Contínuo | 100 / 100 |
| kawaki | □ | ↓↘→ □+X | elemental jutsu | 3000 | 2000 | Contínuo | 100 / 100 |
| kawaki | X | ↓↘→ □+△ | shiki fuujin | 3200 | 2500 | Contato | 100 / 100 |
| kawaki | X | ↓↙← X | kage bunshin no jutsu | 10002 | 1000 | Contínuo | 100 / 100 |
| kawaki | □ | ↓↙← X | kage bunshin no jutsu | 10002 | 1000 | Contínuo | 100 / 100 |
| G6_Sarada | X | ↓↘→ □ | fuuma shuriken | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Sarada | □ | ↓↘→ □ | fuuma shuriken | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Sarada | △ | ↓↘→ □ | fuuma shuriken | 1200 | 500 | Contínuo | 100 / 100 |
| G6_Sarada | X | ↓↙← △ | genjutsu sharingan | 1500 | 1000 | Contato | 100 / 100 |
| G6_Sarada | □ | ↓↙← △ | genjutsu sharingan | 1500 | 1000 | Contato | 100 / 100 |
| G6_Sarada | △ | ↓↙← △ | genjutsu sharingan | 1500 | 1000 | Contato | 100 / 100 |
| G6_Sarada | X | ↓↘→ □+X | katon dai gokakyu | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Sarada | □ | ↓↘→ □+X | katon dai gokakyu | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Sarada | △ | ↓↘→ □+X | katon dai gokakyu | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Sarada | X | ↓↘→ X+△ | power liberation | 3200 | 3000 | Contato | 100 / 100 |
| G6_Sarada | □ | ↓↘→ X+△ | power liberation | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Sarada | △ | ↓↘→ X+△ | power liberation | 3200 | 3000 | Contínuo | 100 / 100 |
| G6_Mitsuki | X | ↓↘→ X | kuchiyose snake | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Mitsuki | □ | ↓↘→ X | kuchiyose snake | 1000 | 1000 | Contínuo | 100 / 100 |
| G6_Mitsuki | X | ↓↙← X | rashoumon | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Mitsuki | □ | ↓↙← X | rashoumon | 1100 | 1000 | Contínuo | 100 / 100 |
| G6_Mitsuki | X | ↓↙← □ | sennen goroshi | 1300 | 1000 | Contato | 100 / 100 |
| G6_Mitsuki | □ | ↓↙← □ | sennen goroshi | 1300 | 1000 | Contato | 100 / 100 |
| G6_Mitsuki | X | ↓↘→ △ | kakashi no taijutsu | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Mitsuki | □ | ↓↘→ △ | kakashi no taijutsu | 1400 | 1000 | Contínuo | 100 / 100 |
| G6_Mitsuki | X | ↓↘→ □+X | fuuton toppa | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Mitsuki | □ | ↓↘→ □+X | fuuton toppa | 3000 | 2000 | Contínuo | 100 / 100 |
| G6_Mitsuki | X | ↓↘→ □+△ | raiton hebi mikazuchi | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Mitsuki | □ | ↓↘→ □+△ | raiton hebi mikazuchi | 3100 | 2500 | Contínuo | 100 / 100 |
| G6_Mitsuki | X | ↓↘→ X+△ | sennin mode | 3200 | 3000 | Contato | 100 / 100 |
| G6_Mitsuki | □ | ↓↘→ X+△ | sennin mode | 3200 | 3000 | Contato | 100 / 100 |
| Chocho | X | ↓↘→ □+X | nikudan jusensha | 1000 | 1000 | Contínuo | 100 / 100 |
| Chocho | □ | ↓↘→ □+X | nikudan jusensha | 1000 | 1000 | Contínuo | 100 / 100 |
| Chocho | △ | ↓↘→ □+X | nikudan jusensha | 1000 | 1000 | Contínuo | 100 / 100 |
| Chocho | X | ↓↘→ X | giant palm | 1500 | 1000 | Contínuo | 100 / 100 |
| Chocho | □ | ↓↘→ X | giant palm | 1500 | 1000 | Contínuo | 100 / 100 |
| Chocho | △ | ↓↘→ X | giant palm | 1500 | 1000 | Contato | 100 / 100 |
| Chocho | X | ↓↘→ □+△ | nikudan hari sensha | 3000 | 1500 | Contínuo | 100 / 100 |
| Chocho | □ | ↓↘→ □+△ | nikudan hari sensha | 3000 | 1500 | Contínuo | 100 / 100 |
| Chocho | △ | ↓↘→ □+△ | nikudan hari sensha | 3000 | 1500 | Contínuo | 100 / 100 |
| Chocho | X | ↓↘→ X+△ | cho baika no jutsu | 3200 | 2000 | Contato | 100 / 100 |
| Chocho | □ | ↓↘→ X+△ | cho baika no jutsu | 3200 | 2000 | Contato | 100 / 100 |
| Chocho | △ | ↓↘→ X+△ | cho baika no jutsu | 3200 | 2000 | Contato | 100 / 100 |
| inojin | X | ↓↙← △ | 1700 | 1700 | 1000 | Contato | 100 / 100 |
| inojin | X | ↓↘→ □+X | 1800 | 1800 | 1500 | Contínuo | 100 / 100 |
| inojin | □ | ↓↘→ □+X | 1800 | 1800 | 1500 | Contínuo | 100 / 100 |
| inojin | △ | ↓↘→ □+X | 1800 | 1800 | 1500 | Contínuo | 100 / 100 |
| inojin | X | ↓↘→ X+△ | 3300 | 3300 | 2000 | Contato | 100 / 100 |
| inojin | □ | ↓↘→ X+△ | 3300 | 3300 | 2000 | Contato | 100 / 100 |
| inojin | △ | ↓↘→ X+△ | 3300 | 3300 | 2000 | Contato | 100 / 100 |
| inojin | X | ↓↘→ □+△ | 3400 | 3400 | 1500 | Contínuo | 100 / 100 |
| inojin | □ | ↓↘→ □+△ | 3400 | 3400 | 1500 | Contínuo | 100 / 100 |
| inojin | △ | ↓↘→ □+△ | 3400 | 3400 | 1500 | Contínuo | 100 / 100 |
| Hagoromo_Otsutsuki | X | ↓↘→ X | n special 1 | 1000 | 1000 | Contínuo | 100 / 100 |
| Hagoromo_Otsutsuki | □ | ↓↘→ X | n special 1 | 1000 | 1000 | Contínuo | 100 / 100 |
| Hagoromo_Otsutsuki | △ | ↓↘→ X | n special 1 | 1000 | 1000 | Contínuo | 100 / 100 |
| Hagoromo_Otsutsuki | X | ↓↙← X | n special 2 | 1100 | 1000 | Contínuo | 100 / 100 |
| Hagoromo_Otsutsuki | □ | ↓↙← X | n special 2 | 1100 | 1000 | Contínuo | 100 / 100 |
| Hagoromo_Otsutsuki | △ | ↓↙← X | n special 2 | 1100 | 1000 | Contínuo | 100 / 100 |
| Hagoromo_Otsutsuki | X | ↓↘→ □ | n special 3 | 1200 | 1000 | Contínuo | 100 / 100 |
| Hagoromo_Otsutsuki | □ | ↓↘→ □ | n special 3 | 1200 | 1000 | Contínuo | 100 / 100 |
| Hagoromo_Otsutsuki | △ | ↓↘→ □ | n special 3 | 1200 | 1000 | Contínuo | 100 / 100 |
| Hagoromo_Otsutsuki | X | ↓↙← △ | n special 6 | 1500 | 1000 | Contato | 100 / 100 |
| Hagoromo_Otsutsuki | □ | ↓↙← △ | n special 6 | 1500 | 1000 | Contato | 100 / 100 |
| Hagoromo_Otsutsuki | △ | ↓↙← △ | n special 6 | 1500 | 1000 | Contato | 100 / 100 |
| hamura_Otsutsuki | X | ↓↘→ X | n special 1 | 1000 | 1000 | Contínuo | 100 / 100 |
| hamura_Otsutsuki | □ | ↓↘→ X | n special 1 | 1000 | 1000 | Contínuo | 100 / 100 |
| hamura_Otsutsuki | △ | ↓↘→ X | n special 1 | 1000 | 1000 | Contínuo | 100 / 100 |
| hamura_Otsutsuki | X | ↓↙← X | n special 2 | 1100 | 1000 | Contínuo | 100 / 100 |
| hamura_Otsutsuki | □ | ↓↙← X | n special 2 | 1100 | 1000 | Contínuo | 100 / 100 |
| hamura_Otsutsuki | △ | ↓↙← X | n special 2 | 1100 | 1000 | Contínuo | 100 / 100 |
| hamura_Otsutsuki | X | ↓↘→ □ | n special 3 | 1200 | 1000 | Contato | 260 / 260 |
| hamura_Otsutsuki | □ | ↓↘→ □ | n special 3 | 1200 | 1000 | Contato | 260 / 260 |
| hamura_Otsutsuki | △ | ↓↘→ □ | n special 3 | 1200 | 1000 | Contato | 260 / 260 |
| hamura_Otsutsuki | X | ↓↙← □ | n special 4 | 1300 | 1000 | Contínuo | 100 / 100 |
| hamura_Otsutsuki | □ | ↓↙← □ | n special 4 | 1300 | 1000 | Contínuo | 100 / 100 |
| hamura_Otsutsuki | △ | ↓↙← □ | n special 4 | 1300 | 1000 | Contínuo | 100 / 100 |
| hamura_Otsutsuki | X | ↓↙← △ | n special 6 | 1500 | 1000 | Contínuo | 100 / 100 |
| hamura_Otsutsuki | □ | ↓↙← △ | n special 6 | 1500 | 1000 | Contínuo | 100 / 100 |
| hamura_Otsutsuki | △ | ↓↙← △ | n special 6 | 1500 | 1000 | Contínuo | 100 / 100 |
| hamura_Otsutsuki | X | ↓↘→ □+△ | n ssper 2 | 3000 | 2500 | Contínuo | 100 / 100 |
| hamura_Otsutsuki | □ | ↓↘→ □+△ | n ssper 2 | 3000 | 2500 | Contínuo | 100 / 100 |
| hamura_Otsutsuki | △ | ↓↘→ □+△ | n ssper 2 | 3000 | 2500 | Contínuo | 100 / 100 |
| hamura_Otsutsuki | X | ↓↘→ X+△ | n ssper 3 | 3200 | 2000 | Contato | 100 / 100 |
| hamura_Otsutsuki | □ | ↓↘→ X+△ | n ssper 3 | 3200 | 2000 | Contato | 100 / 100 |
| hamura_Otsutsuki | △ | ↓↘→ X+△ | n ssper 3 | 3200 | 2000 | Contato | 100 / 100 |
| Indra | X | ↓↙← X | katon gokakyu no jutsu | 1100 | 1000 | Contínuo | 100 / 100 |
| Indra | □ | ↓↙← X | katon gokakyu no jutsu | 1100 | 1000 | Contínuo | 100 / 100 |
| Indra | △ | ↓↙← X | katon gokakyu no jutsu | 1100 | 1000 | Contínuo | 100 / 100 |
| Indra | X | ↓↙← □ | doton tsuiga no jutsu | 1300 | 1000 | Contínuo | 100 / 100 |
| Indra | □ | ↓↙← □ | doton tsuiga no jutsu | 1300 | 1000 | Contínuo | 100 / 100 |
| Indra | △ | ↓↙← □ | doton tsuiga no jutsu | 1300 | 1000 | Contínuo | 100 / 100 |
| Indra | X | ↓↘→ △ | kakashi no taijutsu | 1400 | 1000 | Contínuo | 100 / 100 |
| Indra | □ | ↓↘→ △ | kakashi no taijutsu | 1400 | 1000 | Contínuo | 100 / 100 |
| Indra | △ | ↓↘→ △ | kakashi no taijutsu | 1400 | 1000 | Contínuo | 100 / 100 |
| Indra | X | ↓↘→ □+X | kamui | 3000 | 2000 | Contínuo | 100 / 100 |
| Indra | □ | ↓↘→ □+X | kamui | 3000 | 2000 | Contínuo | 100 / 100 |
| Indra | △ | ↓↘→ □+X | kamui | 3000 | 2000 | Contínuo | 100 / 100 |
| Indra | X | ↓↘→ □+△ | raikiri so raising | 3100 | 2500 | Contínuo | 100 / 100 |
| Indra | □ | ↓↘→ □+△ | raikiri so raising | 3100 | 2500 | Contínuo | 100 / 100 |
| Indra | △ | ↓↘→ □+△ | raikiri so raising | 3100 | 2500 | Contínuo | 100 / 100 |
