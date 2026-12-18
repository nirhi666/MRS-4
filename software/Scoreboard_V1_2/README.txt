MRS-4 REV. B / PC SCOREBOARD V1.2
Alvajarvi Engineering / R&D 2026
Pohjautuu Marko Korpikosken alkuperäiseen V1.1-versioon.

1. PIKAKOKEILU
   - Kopioi tämä koko kansio paikalliseen kansioon esimerkiksi C:\MRS-4\Scoreboard\.
   - Avaa KAYNNISTA.bat. Koneessa tarvitaan Python 3 ja Tkinter.
   - Paina Simulaatio, jos Arduino ei ole kytkettynä.
   - F11 = koko näyttö, ESC = takaisin ikkunatilaan.
   - Simulaatiotuloksia ei tallenneta.

2. ARDUINO UNO
   - V1.0-firmwareen ei tarvitse tehdä muutoksia.
   - Jos pyserial puuttuu, asenna se: py -3 -m pip install pyserial
   - Kytke USB-kaapeli ja sulje Arduino IDE:n Serial Monitor.
   - Valitse oikea COM-portti, paina Yhdistä.
   - Syötä pelaajan nimi ENNEN laitteen fyysistä START-painallusta.
   - Tuloslista käyttää firmwaresta tulevaa SCORE-viestiä ja GAME OVERia.
   - Ohjelma vain lukee sarjaliikennettä, ei ohjaa Arduinoa.
   - Yhteyden avaaminen voi nollata UNO:n; odota järjestelmän käynnistymistä.

3. WINDOWS-EXE JA TYÖPÖYTÄPIKAKUVAKE
   - Avaa TEE_EXE.bat paikallisesta kansiosta. Vältä OneDrivea tai muita
     synkronoituja työhakemistoja käännöksen aikana.
   - Tarvitset Python 3:n ja internetyhteyden rakennusriippuvuuksiin.
   - Skripti luo paikallisen virtuaaliympäristön ja asentaa
     PySerialin ja PyInstallerin siihen.
   - Kun build onnistuu, valmis ohjelma on dist\MRS-4_Scoreboard.exe
     ja työpöydälle luodaan MRS-4 Scoreboard -pikakuvake.
   - Älä siirrä dist-kansiota pikakuvakkeen luomisen jälkeen.
   - Valmiin EXE:n käynnistäminen ei vaadi erillistä Python-asennusta.

4. TULOSTEN TALLENNUS
   - Käynnistäessä Python-lähdekoodin vieressä tai EXE:n dist-kansiossa
     luodaan MRS4_Scoreboard.json, kun ensimmäinen positiivinen
     live-pelitulos valmistuu.
   - V1.1:n JSON-tiedosto on yhteensopiva: kopioi se ennen käynnistämistä
     ohjelmatiedoston viereen, jos haluat siirtää vanhat tulokset.
   - Tarvittaessa varmuuskopioi vanha tiedosto ennen korvaamista.

5. MUUTOKSET V1.1 -> V1.2
   - Alkuperäinen tumma käyttöliittymä ja 7-segmenttinäyttö säilytetty.
   - SCORE + GAME OVER käsitellään vain kerran (myös TIMEOUT/MAX SCORE).
   - Firmwaresta luettava MODE 01-03.
   - Nopeustaso perustuu tuotettuun LED-sekvenssiin eikä pistemäärään.
   - Windows-kuvake, build-skripti ja käynnistysskripti.
   - Yhdeksän automaattista parseri- ja tallennustestiä.

6. TESTAUS (18.12.2026)
   - 9 automaattista yksikkötestiä läpäisty: py -3 -m unittest -v
   - Windowsin käyttöliittymä ja simulaatiotila testattu.
   - Kehittäjän mukaan useita onnistuneita USB-yhteystestejä oikealla
     UNO:lla ja firmware V1.0:lla.
   - MODE 1:n pisteet päivittyivät; MODE 2 ja MODE 3 eivät
     käynnistä pelitulosten laskentaa.
   - Pitkäkestoista luotettavuustestausta ei ole tehty.
