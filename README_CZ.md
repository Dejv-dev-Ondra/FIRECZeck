[🇬🇧 English](README.md) | 🇨🇿 Čeština

<p align="center">
	<img src="assets/banner.png">
</p>

<h1 align="center">FIRECZeck</h1>

FIRECZeck je open-source simulátor napsaný v C, který pomáhá uživatelům odhadovat
růst investičního portfolia, stav finanční nezávislosti a výsledky dlouhodobého investování a spoření.

Byl vytvořen jako jednoduchá a transparentní alternativa k složitým finančním kalkulačkám.
Cílem je poskytnout silný a flexibilní finanční simulační engine zaměřený na růst portfolia, zahrnutí inflace a FIRE plánování zahrnující budování finanční rezervy, který bude v budoucnu pohánět webové rozhraní tohoto projektu.

## Vlastnosti

- simulace růstu investičního portfolia
- zahrnutí inflace do hodnoty investic
- validace cashflow
- FIRE detekce s využitím investičního pravidla 4 %
- růst portfolia podle nastavených scénářů (optimistický, průměrný a pesimistický)

## Plánované nové vlastnosti

- webové rozhraní
- podpora historických dat trhu
- Monte Carlo simulace
- modely rozložení portfolia
- export na formát CSV / PDF

## Screenshoty

### Czech CLI version

<p align="center">
	<img src="docs/screenshots/cz/CZ_INPUT_0.png" width="900">
</p>
<p align="center">
	<img src="docs/screenshots/cz/CZ_OUTPUT_0.png" width="900">
</p>
<p align="center">
	<img src="docs/screenshots/cz/CZ_INPUT_1.png" width="900">
</p>
<p align="center">
	<img src="docs/screenshots/cz/CZ_OUTPUT_1_OPTIMISTIC.png" width="900">
</p>
<p align="center">
	<img src="docs/screenshots/cz/CZ_OUTPUT_1_AVERAGE.png" width="900">
</p>
<p align="center">
	<img src="docs/screenshots/cz/CZ_OUTPUT_1_PESIMISTIC.png" width="900">
</p>

### English CLI version

<p align="center">
	<img src="docs/screenshots/en/EN_INPUT_0.png" width="900">
</p>
<p align="center">
	<img src="docs/screenshots/en/EN_OUTPUT_0.png" width="900">
</p>
<p align="center">
	<img src="docs/screenshots/en/EN_INPUT_1.png" width="900">
</p>
<p align="center">
	<img src="docs/screenshots/en/EN_OUTPUT_1_OPTIMISTIC.png" width="900">
</p>
<p align="center">
	<img src="docs/screenshots/en/EN_OUTPUT_1_AVERAGE.png" width="900">
</p>
<p align="center">
	<img src="docs/screenshots/en/EN_OUTPUT_1_PESIMISTIC.png" width="900">
</p>

## Instrukce k vytvoření programu

Jakmile si naklonujete repozitář, můžete vytvořit program v české nebo anglické verzi.
Pokud chcete vytvořit první verzi, přesuňte se na příkazovém řádku do adresáře repozitáře a napište příkaz make czech.
V druhém případě udělejte to samé, jen nyní napište příkaz make english.

V případě že byste chtěli odstranit vytvořený program, napište příkaz make clean a program bude odstraněn z místního adresáře. 

## Návod k použití

1.) Spusťte program.
2.) Zapište příjmy a výdaje.
3.) Určete si procentáž rozpočtového přebytku, kterou budete vydávat na spoření. 
4.) Nastavte si na svém spořicím účtě úrok.
5.) Rozhodněte se, zda chcete vývoj investičního portfolia s nastaveným zhodnocením (napsáním 0) nebo simulovaným v závislosti na scénářích vývoje (napsáním 1).
6.) Určete si výši pravidelné měsíční investice.
7.) Nastavte si počáteční kapitál.
8.) Určete si roční návratnost, pokud jste si vybrali investiční portfolio s vlastním zhodnocením.
9.) Zadejte výši inflace.
10.) Vyberte si dobu investování.
11.) Zadejte cílovou částku hodnoty portfolia.
12.) Spusťte simulaci.
13.) Prohlédněte si statistiku portfolia, pokrok k dosažení FIRE a stav finanční rezervy.

## Logika simulace

Simulátor skládá růst portfolia po měsících, přičemž k celkovým výsledkům zahrnuje vliv inflace k odhadnutí jak celkové nominální hodnoty portfolia, tak i té reálné.
Kromě toho simulátor skládá spoření, které se během času investování vyvíjí a jehož celková statistika je dostupná pod výsledky investování.

## Sada užitých technologií

- C
- HTML/CSS
- Git

## Licence

FIRECZeck
Copyright (C) 2026 David Ondrišík

Licencováno pod GNU GPLv3 License.
Pro více podrobností se podívejte na soubor LICENSE.

