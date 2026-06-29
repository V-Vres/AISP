Projekt Algoritmi i strukture podataka

Napomena: zbog nedavno pregorjelog sticka RAM memorije, morao sam koristiti manje podataka kako bi program lakše učitao dataset.
		komandom   Get-Content "all_stock_data.csv" -TotalCount 500001 | Set-Content "data_mali2.csv"  sam limitirao kolicinu podataka na 500000
	  također u ispisu je limitirano na 100 ispisa kako bi program lakše disao tjekom ispisa


Opis: 

16 upita

1. dohvačanje dionica prema datumu
2. prosječna završna cijena određene dionice u cjelom skupu
3. najviša cijena određene dionice u nekom razdoblju
4. navedi sve jedinstvene oznake dionica
5. provjeri postoji li određenaoznaka dionice
6. zbroj datuma u kojima je vrjednost dionice bila iznad zadane
7. cijena dionice na određen datum
8. svi datumi i cijene za određenu dionicu
9. ukupni volumen trgovanja za određenu dionicu
10. provjera postoje li podatci za određeni datum i dionicu
11. cijena otvaranja i zatvaranja za određenu dionicu i datum
12. iznos dividendi određene dionice na određen datum
13. 10 dionica s anjvečim volumenoim trgovanja na određeni datum
14. 5 dionica s najnižim završnim cjenama
15. ispis 5 dionica s najvecim isplacenim dividendama u datasetu
16. unos i brisanje tjekom rada programa


Kompleksnost pojedinog upita:

Upit                          Kompleksnost
1  - sve za datum             O(log n + k)   k = br. dionica tog dana
2  - prosjek                  O(m)           m = br. datuma tickera
3  - max u rasponu            O(log m + r)   r = br. datuma u rasponu
4  - jedinstveni tickeri      O(n)           n = br. tickera
5  - postoji ticker           O(log n)
6  - datumi iznad praga       O(D)           D = ukupan br. zapisa
7  - cijena zatvaranja        O(log n + log m)
8  - svi datumi tickera       O(m)
9  - ukupni volumen           O(1)           predracunato
10 - postoje podaci           O(log n + log m)
11 - open/close               O(log n + log m)
12 - dividende                O(log n + log m)
13 - top 10 volumen           O(k log 10)    k = br. dionica tog dana
14 - najnizih 5               O(D log 5)     prolazi kroz sve
15 - top 5 dividendi          O(n)
16 - unos/brisanje            O(log n + log m)


Naj sporiji su upiti 6 i 14 jer prolaze korz sve podatke, a naj brži je 9 jer samo dohvača već učitane podatke, iako sve ostalo je također jako brzo.

