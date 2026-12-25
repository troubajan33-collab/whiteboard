# Tabule

Nekonečná kreslicí tabule pro grafický tablet, telefon i myš. Funguje bez internetu.

## Nainstalovat

**[Otevřít Tabuli](https://troubajan33-collab.github.io/whiteboard/)** v Chromu nebo Edgi a kliknout na **Nainstalovat**. Funguje na Windows, Macu i Androidu, sama se aktualizuje a po prvním otevření běží i bez internetu.

Pro Android je k dispozici i [Tabule.apk](https://github.com/troubajan33-collab/whiteboard/raw/main/Tabule.apk). [Tabule.exe](https://github.com/troubajan33-collab/whiteboard/raw/main/Tabule.exe) není podepsaný, Windows ho proto obvykle zablokuje.

## Co umí

- tři pera s přítlakem, zvýrazňovač, guma, tvary, text, lístky a obrázky
- tabule bez okrajů, nebo sešit se stránkami A4 a 36 druhy papíru, obaly a přehledem stránek
- srovnání nakreslených tvarů: tlačítko Rovné tvary, nebo na konci tahu podržet pero
- výpočet příkladů psaných rukou: závorky, mocniny, odmocniny, zlomky, procenta, faktoriál, π a rovnice s x
- v psaném textu navíc sin, cos, tg, log a ln
- světlý a tmavý motiv, velká paleta barev
- automatické ukládání, historie a verze, export do PNG, PDF a SVG

## Sestavení

Celá aplikace je v `index.html`. `windows/build.sh` sestaví `Tabule.exe`, `android/build.sh` sestaví `Tabule.apk` (při prvním spuštění si vytvoří vlastní podpisový klíč).
