# MiniGames

## My Snake Game · M5Stack Cardputer ADV

Pobierz **SNAKE.zip** z [najnowszego wydania](../../releases/latest). Rozpakuj archiwum do katalogu głównego karty microSD. W M5 Launcherze wybierz **SD → Projects → MiniGames → SNAKE → MySnakeGame.bin → Install**. Plik jest obrazem aplikacji. Jeśli pojawi się żądanie zmiany partycji, anuluj instalację i sprawdź układ pamięci.

### Sterowanie

- W/S i Enter obsługują menu. Esc wraca do poprzedniego ekranu.
- WASD lub klawisze ze strzałkami bez Fn zmieniają kierunek. Spacja włącza i wyłącza pauzę. Esc podczas pauzy porzuca rundę.
- Po zakończeniu wpisz do 12 znaków (A–Z, a–z, cyfry, myślnik, podkreślenie). Del usuwa znak. Enter zapisuje, pusty nick daje GOSC. Esc pomija zapis.
- A/D przełącza rankingi. Fn + Esc lub WYJDZ Z GRY uruchamia powrót do M5 Launchera przez krótkie uśpienie.

### Powrót do menu M5 Launchera

W CFG zaznacz **DeepSleep starts Launcher** oraz **Boot to Launcher**, jeśli chcesz wracać automatycznie do menu. Druga opcja zmienia również zwykły start urządzenia dla wszystkich aplikacji. Jeśli pozostawisz automatyczny start ostatniej gry, naciśnij Enter na ekranie startowym Launchera. Puść wcześniej klawisze użyte do wyjścia.

Gra tylko odczytuje ustawienia. Jeśli Launcher ignoruje wybudzenie, wyłącz i włącz urządzenie, naciśnij Enter na logo Launchera i włącz obsługę wybudzeń w CFG. Starsze wersje mogą mieć inny zestaw opcji.

| Tryb | Krawędzie | Przeszkody |
|---|---|---|
| 1 | przejście na przeciwną stronę | brak |
| 2 | koniec gry | brak |
| 3 | przejście na przeciwną stronę | kolizja kończy grę |
| 4 | koniec gry | kolizja kończy grę |

Każdy owoc daje 10 punktów, wydłuża węża i zwiększa tempo do ustalonego limitu. Ugryzienie się kończy grę. Pełna plansza oznacza wygraną.

Plik gry znajduje się w **/Projects/MiniGames/SNAKE/MySnakeGame.bin**. Gra tworzy brakujące katalogi i plik **/Projects/MiniGames/SNAKE/scores.csv**. Dopisuje wyniki do CSV na karcie w kolejności tryb, punkty, nick. Pokazuje pięć najlepszych wyników każdego trybu. Przy aktualizacji wymień tylko plik BIN. Przy instalacji przez OTA gra uruchamia się z pamięci urządzenia. Plik BIN na karcie jest opcjonalny. WYNIKI ponawia dostęp do karty. Po błędzie zapisu Enter ponawia próbę, a Esc pomija zapis. Gra nie formatuje karty.

### Budowanie

Z katalogu głównego repozytorium wykonaj `pio run -d SNAKE`. Obraz powstaje w `SNAKE/.pio/build/adv/firmware.bin`. Testy uruchom przez `g++ -std=c++11 SNAKE/tests.cpp -o /tmp/snake-tests && /tmp/snake-tests`. Nowe wydanie wymaga zmiany SNAKE/VERSION.
