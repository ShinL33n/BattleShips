Projekt stworzony przez Tymona B i Adriana K
	        BATTLESHIPS MULTIPLAYER
//=====================================//
		      SERWER

- Serwer działa pod konsolą
- Serwer domyslnie nasluchuje portu 1999 by to zmienic trzeba zmienic zmienna unsigned int port w konstruktorze klasy ServerNetwork
- Serwer obsługuje wiele połączeń na raz. W przypadku 2 nowych graczy szukajacych gry wywołuje nowy wątek obsługujących ich
- Serwer ma sprawdzone działanie wielu wątków gier, nie została przetestowana ich dynamiczna terminacja pamieci jednakze po zakonczeniu rozgrywki same koncza swoja prace
- W folderze projektu jest plik 	'run.bat'	 ktory uruchamia serwer
- Serwer działa przez  'internet' tak jak lokalnie wymagane jest jednak przekierowanie portow

//=====================================//
		      KLIENT

- Klient domyslnie Szuka serwera na adres localhost i port 1999 by to zmienic wystarczy w pliku 'run.bat' podmienic numer portu a adres serwera mozna zastąpić:
nazwą hosta / adresem_ip / url ; np.:  " klientStatki.exe -i 192.168.1.13 -p 3001 " w przypadku wywolania w konsoli samej nazwy programu zostanie wyswietlona instrukcja

- Lewa mapa jest Do ustawiania statków(Scrollem można je obracać!) i obserwacji strzałów przeciwnika a prawa do ich oddawania.

???? JAK ZACZĄĆ ????
- Sterujemy jedynie myszką ( lewy przycisk oraz scroll )
- Rodzaje statków (2x 2segmenty, 2x 3segmenty, 2x 4segmenty, 1x 5segmentów)
- Zakładając że połączyliśmy się z serwerem (w koncu to gra wieloosobowa ... )
- Ustawiamy nasze statki (żółte segmenty) na lewej mapce, i wciskamy zielony przycisk. Jeśli je dobrze ustawiliśmy w konsoli powinniśmy zostac o tym poinformowani
inaczej zostaniemy poproszeni o zmiane ustawienia (segmenty różnych statków nie mogą się dotykać ze sobą w każdym z 8 kierunków)
- Jeśli dobrze ustawimy statki, obramówki plansz powinny zmienić kolory na zielone/czerwone

-W momencie w którym znajdzie nam grę będziemy w stanie oddawać strzały w naszej turze na plansze przeciwnika(gdy będzie "zielona") a obserwować strzał 
gdy będzie tura przeciwnika ("czerwona plansza przeciwnika oznacza że jest jego tura")

-Trafienie (czerwony kolor); Pudło (szaro-ciemnoniebieski);

- Wygrywa gracz który zestrzeli wszystkie 7 statków (łącznie 23 segmenty)
- O wygranej/przegranej zostaniemy poinformowani w konsoli, wrócimy do lobby serwera a nasze plansze się zresetują i będziemy mogli na nowo przystąpić do gry
//=====================================//

z Dnia 29.04.2021: 
notka na temat interfejsu:
Z góry przepraszamy za wywolywanie gry w konsoli, jest to niewygodne ale terminy nas goniły i nie było czasu na menu graficzne :( 
Tekstury mamy zrobione dla gry jednakże menu to inny kłopot



Projekt będzie dalej rozwijany.