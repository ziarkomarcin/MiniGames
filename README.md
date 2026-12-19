# MiniGames

## My Snake Game · M5Stack Cardputer ADV

Pobierz **SNAKE.zip** z [najnowszego wydania](../../releases/latest). Rozpakuj archiwum do katalogu głównego karty microSD. W M5 Launcherze wybierz **SD → SNAKE → MySnakeGame.bin → Install**. Plik jest obrazem aplikacji. Jeśli pojawi się żądanie zmiany partycji, anuluj instalację i sprawdź układ pamięci.

### Sterowanie

- W/S i Enter obsługują menu. Esc wraca do poprzedniego ekranu.
- WASD lub klawisze ze strzałkami bez Fn zmieniają kierunek. Spacja włącza i wyłącza pauzę. Esc podczas pauzy porzuca rundę.
- Po zakończeniu wpisz do 12 znaków (A–Z, a–z, cyfry, myślnik, podkreślenie). Del usuwa znak. Enter zapisuje, pusty nick daje GOSC. Esc pomija zapis.
- A/D przełącza rankingi. Fn + Esc lub WYJDZ Z GRY restartuje urządzenie. Powrót do menu zależy od konfiguracji Launchera.

| Tryb | Krawędzie | Przeszkody |
|---|---|---|
| 1 | przejście na przeciwną stronę | brak |
| 2 | koniec gry | brak |
| 3 | przejście na przeciwną stronę | kolizja kończy grę |
| 4 | koniec gry | kolizja kończy grę |

Każdy owoc daje 10 punktów, wydłuża węża i zwiększa tempo do ustalonego limitu. Ugryzienie się kończy grę. Pełna plansza oznacza wygraną.

Gra dopisuje każdy zapis do **/SNAKE/scores.csv** na karcie w kolejności tryb, punkty, nick. Pokazuje pięć najlepszych wyników każdego trybu. Przy aktualizacji wymień tylko plik BIN. Bez karty można grać i pominąć zapis.

### Budowanie

Z katalogu głównego repozytorium wykonaj `pio run -d SNAKE`. Obraz powstaje w `SNAKE/.pio/build/adv/firmware.bin`. Testy uruchom przez `g++ -std=c++11 SNAKE/tests.cpp -o /tmp/snake-tests && /tmp/snake-tests`. Nowe wydanie wymaga zmiany SNAKE/VERSION.
