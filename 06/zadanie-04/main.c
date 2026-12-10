#include <stdio.h>
#include <stdlib.h>

enum Kategoria
{
    KATEGORIA_TRAMPKARZ,
    KATEGORIA_JUNIOR,
    KATEGORIA_SENIOR
};
enum StanMeczu
{
    MECZ_ZAPLANOWANY,
    MECZ_ROZEGRANY,
    MECZ_ODWOLANY
};
enum RezultatMeczu
{
    REZULTAT_WYGRANA,
    REZULTAT_PRZEGRANA,
    REZULTAT_REMIS
};
struct Druzyna;

struct Pilkarz
{
    int aktywny;
    char imie[30];
    char nazwisko[40];
    int wiek;
    enum Kategoria kategoria;
    struct Druzyna *druzyna;
};
struct Druzyna
{
    int aktywny;
    char nazwa[50];
    enum Kategoria kategoria;
    struct Pilkarz *pilkarze[5];
    size_t liczba;
};
struct Mecz
{
    int id;
    struct Druzyna *pierwsza;
    struct Druzyna *druga;
    enum StanMeczu stan;
    union {
        struct {
            int gole1;
            int gole2;
            enum RezultatMeczu rezultat;
        } wynik;
        char powod[100];
    } dane;
};
struct Liga
{
    int utworzona;
    enum Kategoria kategoria;
    struct Druzyna *druzny[4];
    size_t druzyny;
    struct Mecz mecze[6];
    size_t liczba;
};
void czysc(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
size_t dlugosc(const char *s)
{
    size_t n = 0;
    while (s[n] != '\0') n++;
    return n;
}
void zeruj(void *ptr, size_t n)
{
    unsigned char *p = ptr;
    for (size_t i = 0; i < n; i++) p[i] = 0;
}
int wczytaj_int(const char *komunikat)
{
    int wartosc = 0;
    while (1) {
        printf("%s", komunikat);
        if (scanf("%d", &wartosc) == 1)
        {
            czysc();
            return wartosc;
        }
        printf("Blad: wpisz poprawna liczbe calkowita\n");
        czysc();
    }
}
void wczytaj_linie(const char *komunikat, char *bufor, size_t rozmiar)
{
    printf("%s", komunikat);
    if (fgets(bufor, (int)rozmiar, stdin) != NULL) {
        size_t len = dlugosc(bufor);
        if (len > 0 && bufor[len - 1] == '\n') bufor[len - 1] = '\0';
        else czysc();
    } else bufor[0] = '\0';
}
enum Kategoria ustal_kategorie(int wiek)
{
    if (wiek >= 10 && wiek <= 14) return KATEGORIA_TRAMPKARZ;
    else if (wiek >= 15 && wiek <= 18) return KATEGORIA_JUNIOR;
    return KATEGORIA_SENIOR;
}
const char *nazwa_kategorii(enum Kategoria kategoria)
{
    if (kategoria == KATEGORIA_TRAMPKARZ) return "TRAMPKARZ";
    if (kategoria == KATEGORIA_JUNIOR) return "JUNIOR";
    if (kategoria == KATEGORIA_SENIOR) return "SENIOR";
    return "NIEZNANA";
}
enum RezultatMeczu ustal_rezultat(int gole1, int gole2)
{
    if (gole1 > gole2) return REZULTAT_WYGRANA;
    else if (gole1 < gole2) return REZULTAT_PRZEGRANA;
    return REZULTAT_REMIS;
}
const char *nazwa_rezultatu(enum RezultatMeczu rezultat)
{
    if (rezultat == REZULTAT_WYGRANA) return "wygrana pierwszej druzyny";
    if (rezultat == REZULTAT_PRZEGRANA) return "przegrana pierwszej druzyny";
    if (rezultat == REZULTAT_REMIS) return "remis";
    return "nieznany";
}
enum Kategoria wybierz_kategorie_menu(void)
{
    while (1)
    {
        printf("Wybierz kategorie:\n");
        printf("  0 - TRAMPKARZ (10-14 lat)\n");
        printf("  1 - JUNIOR (15-18 lat)\n");
        printf("  2 - SENIOR (19+ lat)\n");
        int wybor = wczytaj_int("Wybor: ");
        if (wybor == 0) return KATEGORIA_TRAMPKARZ;
        if (wybor == 1) return KATEGORIA_JUNIOR;
        if (wybor == 2) return KATEGORIA_SENIOR;
        printf("Niepoprawna kategoria\n");
    }
}
void wypisz_pilkarzy(const struct Pilkarz pilkarze[], size_t max)
{
    printf("\n--- Lista pilkarzy ---\n");
    int brak = 1;
    for (size_t i = 0; i < max; i++)
        if (pilkarze[i].aktywny)
        {
            brak = 0;
            printf("[%zu] %s %s | wiek: %d | kat: %s | druzyna: %s\n",
                   i,
                   pilkarze[i].imie,
                   pilkarze[i].nazwisko,
                   pilkarze[i].wiek,
                   nazwa_kategorii(pilkarze[i].kategoria),
                   pilkarze[i].druzyna ? pilkarze[i].druzyna->nazwa : "brak");
        }
    if (brak) printf("Brak pilkarzy w ewidencji\n");
}
void wypisz_druzyny(const struct Druzyna druzyny[], size_t max)
{
    printf("\n--- Lista druzyn ---\n");
    int brak = 1;
    for (size_t i = 0; i < max; i++)
        if (druzyny[i].aktywny)
        {
            brak = 0;
            printf("[%zu] %s | kat: %s | pilkarzy: %zu/%d\n",
                   i,
                   druzyny[i].nazwa,
                   nazwa_kategorii(druzyny[i].kategoria),
                   druzyny[i].liczba,
                   5);

            for (size_t j = 0; j < druzyny[i].liczba; j++)
            {
                const struct Pilkarz *p = druzyny[i].pilkarze[j];
                if (p != NULL && p->aktywny) printf("    - %s %s (wiek: %d)\n", p->imie, p->nazwisko, p->wiek);
            }
        }
    if (brak) printf("Brak druzyn\n");
}
void wypisz_mecz(const struct Mecz *mecz)
{
    printf("Mecz %d: %s - %s\n",
           mecz->id,
           mecz->pierwsza->nazwa,
           mecz->druga->nazwa);

    if (mecz->stan == MECZ_ZAPLANOWANY) printf("  Stan: zaplanowany\n");
    else if (mecz->stan == MECZ_ROZEGRANY)
    {
        printf("  Stan: rozegrany, wynik: %d:%d, rezultat: %s\n",
               mecz->dane.wynik.gole1,
               mecz->dane.wynik.gole2,
               nazwa_rezultatu(mecz->dane.wynik.rezultat));
    } 
    else if (mecz->stan == MECZ_ODWOLANY)
        printf("  Stan: odwolany, powod: %s\n",mecz->dane.powod);
}
void wypisz_lige(const struct Liga *liga)
{
    if (!liga->utworzona)
    {
        printf("\nLiga nie zostala jeszcze utworzona\n");
        return;
    }
    printf("\n=== LIGA - KATEGORIA: %s ===\n", nazwa_kategorii(liga->kategoria));
    printf("Druzyny w lidze (%zu):\n", liga->druzyny);
    for (size_t i = 0; i < liga->druzyny; i++) printf("  * %s\n", liga->druzny[i]->nazwa);

    printf("\nTerminarz i wyniki (%zu meczow):\n", liga->liczba);
    if (liga->liczba == 0) printf("  Brak wygenerowanych meczow\n");
    for (size_t i = 0; i < liga->liczba; i++) wypisz_mecz(&liga->mecze[i]);
}
size_t licz_pilkarzy(const struct Pilkarz pilkarze[], size_t max)
{
    size_t suma = 0;
    for (size_t i = 0; i < max; i++) if (pilkarze[i].aktywny) suma++;
    return suma;
}
int wolny_pilkarz(const struct Pilkarz pilkarze[], size_t max) {
    for (size_t i = 0; i < max; i++) if (!pilkarze[i].aktywny) return (int)i;
    return -1;
}
void dodaj_pilkarza(struct Pilkarz pilkarze[], size_t max)
{
    if (licz_pilkarzy(pilkarze, max) >= max)
    {
        printf("Osiagnieto limit %zu pilkarzy!\n", max);
        return;
    }
    int idx = wolny_pilkarz(pilkarze, max);
    if (idx < 0)
    {
        printf("Brak wolnych miejsc na pilkarza\n");
        return;
    }
    struct Pilkarz *p = &pilkarze[idx];
    zeruj(p, sizeof *p);
    p->aktywny = 1;

    wczytaj_linie("Imie: ", p->imie, sizeof p->imie);
    wczytaj_linie("Nazwisko: ", p->nazwisko, sizeof p->nazwisko);

    p->wiek = wczytaj_int("Wiek (min. 10 lat): ");
    while (p->wiek < 10) {
        printf("Minimalny wiek w kategorii TRAMPKARZ to 10 lat\n");
        p->wiek = wczytaj_int("Wiek (min. 10 lat): ");
    }

    p->kategoria = ustal_kategorie(p->wiek);
    p->druzyna = NULL;

    printf("Dodano pilkarza [%d]: %s %s (%s)\n",
           idx, p->imie, p->nazwisko, nazwa_kategorii(p->kategoria));
}
void edytuj_pilkarza(struct Pilkarz pilkarze[], size_t max)
    {
    wypisz_pilkarzy(pilkarze, max);
    int idx = wczytaj_int("Podaj indeks pilkarza do edycji (-1 aby anulowac): ");
    if (idx < 0 || (size_t)idx >= max || !pilkarze[idx].aktywny) {
        printf("Niepoprawny indeks pilkarza\n");
        return;
    }

    struct Pilkarz *p = &pilkarze[idx];
    wczytaj_linie("Nowe imie: ", p->imie, sizeof p->imie);
    wczytaj_linie("Nowe nazwisko: ", p->nazwisko, sizeof p->nazwisko);

    int wiek = wczytaj_int("Nowy wiek (min. 10 lat): ");
    while (wiek < 10)
    {
        printf("Minimalny wiek to 10 lat\n");
        wiek = wczytaj_int("Nowy wiek (min. 10 lat): ");
    }
    enum Kategoria kat = ustal_kategorie(wiek);
    if (p->druzyna != NULL && p->druzyna->kategoria != kat)
    {
        printf("Uwaga: nowy wiek zmienia kategorie na %s, co nie pasuje do druzyny \"%s\" (%s)\n",
               nazwa_kategorii(kat),
               p->druzyna->nazwa,
               nazwa_kategorii(p->druzyna->kategoria));
        printf("Najpierw usun pilkarza z druzyny, aby zmienic mu wiek na inna kategorie\n");
        return;
    }
    p->wiek = wiek;
    p->kategoria = kat;
    printf("Zaktualizowano dane pilkarza\n");
}
void usun_pilkarza(struct Pilkarz pilkarze[], size_t max)
{
    wypisz_pilkarzy(pilkarze, max);
    int idx = wczytaj_int("Podaj indeks pilkarza do usuniecia (-1 aby anulowac): ");
    if (idx < 0 || (size_t)idx >= max || !pilkarze[idx].aktywny)
    {
        printf("Niepoprawny indeks pilkarza\n");
        return;
    }
    if (pilkarze[idx].druzyna != NULL)
    {
        printf("Blad: pilkarz nalezy do druzyny \"%s\". Najpierw usun go z druzyny!\n",
               pilkarze[idx].druzyna->nazwa);
        return;
    }
    pilkarze[idx].aktywny = 0;
    printf("Usunieto pilkarza z ewidencji\n");
}
void menu_pilkarzy(struct Pilkarz pilkarze[], size_t max)
{
    while (1) {
        printf("\n--- Menu pilkarzy (aktywnych: %zu/%zu) ---\n",
               licz_pilkarzy(pilkarze, max), max);
        printf("1. Dodaj pilkarza\n");
        printf("2. Edytuj pilkarza\n");
        printf("3. Usun pilkarza\n");
        printf("4. Wyswietl pilkarzy\n");
        printf("0. Powrot\n");

        int wybor = wczytaj_int("Wybor: ");
        if (wybor == 1) dodaj_pilkarza(pilkarze, max);
        else if (wybor == 2) edytuj_pilkarza(pilkarze, max);
        else if (wybor == 3) usun_pilkarza(pilkarze, max);
        else if (wybor == 4) wypisz_pilkarzy(pilkarze, max);
        else if (wybor == 0) return;
        else printf("Niepoprawny wybor\n");
    }
}
size_t licz_druzyny(const struct Druzyna druzyny[], size_t max) {
    size_t suma = 0;
    for (size_t i = 0; i < max; i++) if (druzyny[i].aktywny) suma++;
    return suma;
}
int wolna_druzyna(const struct Druzyna druzyny[], size_t max) {
    for (size_t i = 0; i < max; i++) if (!druzyny[i].aktywny) return (int)i;
    return -1;
}
void dodaj_druzyne(struct Druzyna druzyny[], size_t max) {
    if (licz_druzyny(druzyny, max) >= max) {
        printf("Osiagnieto limit %zu druzyn!\n", max);
        return;
    }
    int idx = wolna_druzyna(druzyny, max);
    if (idx < 0) {
        printf("Brak wolnych miejsc na druzyne\n");
        return;
    }
    struct Druzyna *d = &druzyny[idx];
    zeruj(d, sizeof *d);
    d->aktywny = 1;
    wczytaj_linie("Nazwa druzyny: ", d->nazwa, sizeof d->nazwa);
    d->kategoria = wybierz_kategorie_menu();
    d->liczba = 0;

    printf("Utworzono druzyne [%d]: %s (%s)\n",
           idx, d->nazwa, nazwa_kategorii(d->kategoria));
}
void dopisz_pilkarza(struct Druzyna druzyny[], size_t max,
                     struct Pilkarz pilkarze[], size_t maxp)
{
    wypisz_druzyny(druzyny, max);
    int didx = wczytaj_int("Podaj indeks druzyny (-1 aby anulowac): ");
    if (didx < 0 || (size_t)didx >= max || !druzyny[didx].aktywny)
    {
        printf("Niepoprawny indeks druzyny\n");
        return;
    }
    struct Druzyna *d = &druzyny[didx];
    if (d->liczba >= 5)
    {
        printf("Druzyna \"%s\" ma juz maksymalnie %d pilkarzy\n",
               d->nazwa, 5);
        return;
    }
    wypisz_pilkarzy(pilkarze, maxp);
    int pidx = wczytaj_int("Podaj indeks pilkarza (-1 aby anulowac): ");
    if (pidx < 0 || (size_t)pidx >= maxp || !pilkarze[pidx].aktywny)
    {
        printf("Niepoprawny indeks pilkarza\n");
        return;
    }
    struct Pilkarz *p = &pilkarze[pidx];
    if (p->druzyna != NULL)
    {
        printf("Blad: pilkarz nalezy juz do druzyny \"%s\"\n", p->druzyna->nazwa);
        return;
    }
    if (p->kategoria != d->kategoria)
    {
        printf("Blad: kategoria pilkarza (%s) nie zgadza sie z kategoria druzyny (%s)\n",
               nazwa_kategorii(p->kategoria), nazwa_kategorii(d->kategoria));
        return;
    }
    d->pilkarze[d->liczba] = p;
    d->liczba++;
    p->druzyna = d;

    printf("Dopisano pilkarza %s %s do druzyny \"%s\"\n",
           p->imie, p->nazwisko, d->nazwa);
}
void usun_pilkarza_ze_skladu(struct Druzyna druzyny[], size_t max)
{
    wypisz_druzyny(druzyny, max);
    int didx = wczytaj_int("Podaj indeks druzyny (-1 aby anulowac): ");
    if (didx < 0 || (size_t)didx >= max || !druzyny[didx].aktywny)
    {
        printf("Niepoprawny indeks druzyny\n");
        return;
    }
    struct Druzyna *d = &druzyny[didx];
    if (d->liczba == 0)
    {
        printf("Druzyna nie ma zadnych pilkarzy\n");
        return;
    }
    for (size_t j = 0; j < d->liczba; j++) printf("  [%zu] %s %s\n", j, d->pilkarze[j]->imie, d->pilkarze[j]->nazwisko);
    int slot = wczytaj_int("Podaj numer pilkarza na liscie druzyny do usuniecia: ");
    if (slot < 0 || (size_t)slot >= d->liczba)
    {
        printf("Niepoprawny numer\n");
        return;
    }
    struct Pilkarz *p = d->pilkarze[(size_t)slot];
    p->druzyna = NULL;

    for (size_t j = (size_t)slot; j + 1 < d->liczba; j++) d->pilkarze[j] = d->pilkarze[j + 1];
    d->liczba--;
    d->pilkarze[d->liczba] = NULL;

    printf("Usunieto pilkarza %s %s ze skladu druzyny \"%s\"\n",
           p->imie, p->nazwisko, d->nazwa);
}
void menu_druzyn(struct Druzyna druzyny[], size_t max,
                 struct Pilkarz pilkarze[], size_t maxp) {
    while (1) {
        printf("\n--- Menu druzyn (aktywnych: %zu/%zu) ---\n",
               licz_druzyny(druzyny, max), max);
        printf("1. Utworz druzyne\n");
        printf("2. Dopisz pilkarza do druzyny\n");
        printf("3. Usun pilkarza z druzyny\n");
        printf("4. Wyswietl druzyny i sklady\n");
        printf("0. Powrot\n");

        int wybor = wczytaj_int("Wybor: ");
        if (wybor == 1) dodaj_druzyne(druzyny, max);
        else if (wybor == 2) dopisz_pilkarza(druzyny, max, pilkarze, maxp);
        else if (wybor == 3) usun_pilkarza_ze_skladu(druzyny, max);
        else if (wybor == 4) wypisz_druzyny(druzyny, max);
        else if (wybor == 0) return;
        else printf("Niepoprawny wybor\n");
    }
}
void utworz_lige(struct Liga *liga, struct Druzyna druzyny[], size_t max) {
    enum Kategoria kat = wybierz_kategorie_menu();
    size_t dodane = 0;

    zeruj(liga, sizeof *liga);
    liga->kategoria = kat;

    for (size_t i = 0; i < max; i++)
        if (druzyny[i].aktywny && druzyny[i].kategoria == kat) liga->druzny[dodane++] = &druzyny[i];

    liga->druzyny = dodane;
    liga->utworzona = 1;

    printf("Utworzono lige kategorii %s. Liczba zakwalifikowanych druzyn: %zu\n",
           nazwa_kategorii(kat), liga->druzyny);
}

void tasuj_mecze(struct Mecz mecze[], size_t liczba)
{
    if (liczba < 2)
        return;
    for (size_t i = liczba - 1; i > 0; i--)
    {
        size_t j = (size_t)(rand() % (int)(i + 1));
        struct Mecz tmp = mecze[i];
        mecze[i] = mecze[j];
        mecze[j] = tmp;
    }
    for (size_t i = 0; i < liczba; i++)
        mecze[i].id = (int)(i + 1);
}
void generuj_mecze(struct Liga *liga)
{
    if (!liga->utworzona)
    {
        printf("Najpierw utworz lige!\n");
        return;
    }
    if (liga->druzyny < 2)
    {
        printf("Potrzeba co najmniej 2 druzyn w lidze, aby wygenerowac mecze\n");
        return;
    }
    size_t idx = 0;
    for (size_t i = 0; i < liga->druzyny; i++)
        for (size_t j = i + 1; j < liga->druzyny; j++)
        {
            if (idx >= 6)
            {
                printf("Osiagnieto limit %d meczow w lidze!\n", 6);
                break;
            }
            zeruj(&liga->mecze[idx], sizeof liga->mecze[idx]);
            liga->mecze[idx].id = (int)(idx + 1);
            liga->mecze[idx].pierwsza = liga->druzny[i];
            liga->mecze[idx].druga = liga->druzny[j];
            liga->mecze[idx].stan = MECZ_ZAPLANOWANY;
            idx++;
        }
    liga->liczba = idx;
    tasuj_mecze(liga->mecze, liga->liczba);
    printf("Wygenerowano i wylosowano kolejnosc %zu meczow\n", liga->liczba);
}
void rozstrzygnij_mecz(struct Liga *liga)
{
    if (!liga->utworzona || liga->liczba == 0)
    {
        printf("Brak meczow w lidze\n");
        return;
    }
    for (size_t i = 0; i < liga->liczba; i++) wypisz_mecz(&liga->mecze[i]);
    int id = wczytaj_int("Podaj ID meczu do rozstrzygniecia/odwolania: ");
    int znaleziono = -1;
    for (size_t i = 0; i < liga->liczba; i++)
        if (liga->mecze[i].id == id)
        {
            znaleziono = (int)i;
            break;
        }
    if (znaleziono < 0)
    {
        printf("Nie znaleziono meczu o ID %d\n", id);
        return;
    }
    struct Mecz *m = &liga->mecze[znaleziono];
    if (m->stan == MECZ_ROZEGRANY || m->stan == MECZ_ODWOLANY)
    {
        printf("Blad: ten mecz ma juz ustalony stan koncowy i nie mozna go ponownie zmienic!\n");
        return;
    }
    printf("1 - Wpisz wynik meczu (ROZEGRANY)\n");
    printf("2 - Odwolaj mecz (ODWOLANY)\n");
    int akcja = wczytaj_int("Wybor: ");

    if (akcja == 1)
    {
        int g1 = wczytaj_int("Gole pierwszej druzyny (>= 0): ");
        int g2 = wczytaj_int("Gole drugiej druzyny (>= 0): ");
        while (g1 < 0 || g2 < 0)
        {
            printf("Liczba goli nie moze byc ujemna\n");
            g1 = wczytaj_int("Gole pierwszej druzyny (>= 0): ");
            g2 = wczytaj_int("Gole drugiej druzyny (>= 0): ");
        }

        m->stan = MECZ_ROZEGRANY;
        m->dane.wynik.gole1 = g1;
        m->dane.wynik.gole2 = g2;
        m->dane.wynik.rezultat = ustal_rezultat(g1, g2);
        printf("Zapisano wynik meczu\n");
    }
    else if (akcja == 2)
    {
        m->stan = MECZ_ODWOLANY;
        wczytaj_linie("Podaj powod odwolania: ",
                      m->dane.powod,
                      sizeof m->dane.powod);
        printf("Odwolano mecz\n");
    }
    else printf("Anulowano operacje\n");
}
void menu_ligi(struct Liga *liga, struct Druzyna druzyny[], size_t max) {
    while (1)
    {
        printf("\n--- Menu ligi i meczow ---\n");
        printf("1. Utworz lige dla wybranej kategorii\n");
        printf("2. Wygeneruj i wylosuj mecze (kazdy z kazdym)\n");
        printf("3. Wpisz wynik lub odwolaj mecz\n");
        printf("4. Wyswietl terminarz i wyniki\n");
        printf("0. Powrot\n");

        int wybor = wczytaj_int("Wybor: ");
        if (wybor == 1) utworz_lige(liga, druzyny, max);
        else if (wybor == 2) generuj_mecze(liga);
        else if (wybor == 3) rozstrzygnij_mecz(liga);
        else if (wybor == 4) wypisz_lige(liga);
        else if (wybor == 0) return;
        else printf("Niepoprawny wybor\n");
    }
}

void kopiuj(char *dst, size_t n, const char *src) {
    size_t i = 0;
    while (i + 1 < n && src[i] != '\0')
    {
        dst[i] = src[i];
        i++;
    }
    if (n > 0) dst[i] = '\0';
}
void start(struct Pilkarz pilkarze[],
           struct Druzyna druzyny[],
           struct Liga *liga) {
    pilkarze[0].aktywny = 1;
    kopiuj(pilkarze[0].imie, sizeof pilkarze[0].imie, "Jan");
    kopiuj(pilkarze[0].nazwisko, sizeof pilkarze[0].nazwisko, "Kowalski");
    pilkarze[0].wiek = 16;
    pilkarze[0].kategoria = ustal_kategorie(pilkarze[0].wiek);

    druzyny[0].aktywny = 1;
    kopiuj(druzyny[0].nazwa, sizeof druzyny[0].nazwa, "Orly");
    druzyny[0].kategoria = KATEGORIA_JUNIOR;
    pilkarze[0].druzyna = &druzyny[0];
    druzyny[0].pilkarze[0] = &pilkarze[0];
    druzyny[0].liczba = 1;

    druzyny[1].aktywny = 1;
    kopiuj(druzyny[1].nazwa, sizeof druzyny[1].nazwa, "Sokoly");
    druzyny[1].kategoria = KATEGORIA_JUNIOR;

    liga->utworzona = 1;
    liga->kategoria = KATEGORIA_JUNIOR;
    liga->druzny[0] = &druzyny[0];
    liga->druzny[1] = &druzyny[1];
    liga->druzyny = 2;

    liga->mecze[0].id = 1;
    liga->mecze[0].pierwsza = &druzyny[0];
    liga->mecze[0].druga = &druzyny[1];
    liga->mecze[0].stan = MECZ_ROZEGRANY;
    liga->mecze[0].dane.wynik.gole1 = 2;
    liga->mecze[0].dane.wynik.gole2 = 1;
    liga->mecze[0].dane.wynik.rezultat = ustal_rezultat(2, 1);

    liga->mecze[1].id = 2;
    liga->mecze[1].pierwsza = &druzyny[0];
    liga->mecze[1].druga = &druzyny[1];
    liga->mecze[1].stan = MECZ_ODWOLANY;
    kopiuj(liga->mecze[1].dane.powod,
           sizeof liga->mecze[1].dane.powod,
           "Zle warunki pogodowe");

    liga->liczba = 2;

    printf("=== Dane przykladowe (etap 1 i 2) ===\n");
    printf("Pilkarz: %s %s, wiek: %d, kategoria: %s\n",
           pilkarze[0].imie, pilkarze[0].nazwisko, pilkarze[0].wiek,
           nazwa_kategorii(pilkarze[0].kategoria));
    printf("Druzyna: %s, kategoria: %s, liczba pilkarzy: %zu\n\n",
           druzyny[0].nazwa, nazwa_kategorii(druzyny[0].kategoria),
           druzyny[0].liczba);
    wypisz_mecz(&liga->mecze[0]);
    wypisz_mecz(&liga->mecze[1]);
}
int main(void)
{
    struct Pilkarz pilkarze[20] = {0};
    struct Druzyna druzyny[4] = {0};
    struct Liga liga = {0};

    start(pilkarze, druzyny, &liga);

    while (1) {
        printf("\n================ EWIDENCJA LIGI ================\n");
        printf("1. Ewidencja pilkarzy (max %d)\n", 20);
        printf("2. Druzyny i sklady (max %d druzyn, max %d pilkarzy/druzyne)\n",
               4, 5);
        printf("3. Liga i mecze (max %d meczow)\n", 6);
        printf("4. Podglad calego stanu (pilkarze, druzyny, liga)\n");
        printf("0. Wyjscie\n");

        int wybor = wczytaj_int("Wybor: ");
        if (wybor == 1) menu_pilkarzy(pilkarze, 20);
        else if (wybor == 2) menu_druzyn(druzyny, 4, pilkarze, 20);
        else if (wybor == 3) menu_ligi(&liga, druzyny, 4);
        else if (wybor == 4)
        {
            wypisz_pilkarzy(pilkarze, 20);
            wypisz_druzyny(druzyny, 4);
            wypisz_lige(&liga);
        }
        else if (wybor == 0)
        {
            printf("Koniec programu\n");
            return 0;
        }
        else printf("Niepoprawny wybor\n");
    }
}
