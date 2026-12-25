# Tabule

Nekonečná kreslicí tabule pro grafický tablet, telefon i myš. Funguje bez internetu.

## Stáhnout

- **[Windows: Tabule.exe](https://github.com/troubajan33-collab/whiteboard/raw/main/Tabule.exe)**
- **[Android: Tabule.apk](https://github.com/troubajan33-collab/whiteboard/raw/main/Tabule.apk)**

Programy nejsou podepsané placeným certifikátem, takže Windows před prvním spuštěním ukáže varování: „Další informace“ a „Přesto spustit“. Na Windows je potřeba Microsoft Edge nebo Chrome.

## Co umí

- tři pera s přítlakem, zvýrazňovač, guma, tvary, text, lístky a obrázky
- výpočet příkladů psaných rukou: `12 + 7 =`
- světlý a tmavý motiv, velká paleta barev
- automatické ukládání, historie a verze, export do PNG, PDF a SVG

## Sestavení

Celá aplikace je v `index.html`. `windows/build.sh` sestaví `Tabule.exe`, `android/build.sh` sestaví `Tabule.apk` (při prvním spuštění si vytvoří vlastní podpisový klíč).
