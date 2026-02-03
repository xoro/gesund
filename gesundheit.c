/*
================================================================================
Projekt:    "Gesundheit" – Entscheidungslogik nach drei pragmatischen Kriterien
Datei:      gesundheit.c
Version:    1.0
Autor:      (angepasst für Timo Pallach)

Zweck / Kontext
---------------
Dieses Programm bildet eine pragmatische Definition von "Gesundheit" in Form
einer einfachen, nachvollziehbaren Entscheidungslogik ab. Es setzt unsere
vorangegangene Diskussion in Code um:

    "Gesund bist du dann, wenn
     (1) keine relevanten Funktionsstörungen bestehen und
     (2) du keinen subjektiven Leidensdruck hast und
     (3) du in deinen Lebensbereichen gut handlungsfähig bist."

Die drei Kriterien repräsentieren drei Perspektiven:
  • Objektiv-medizinisch   (Funktionsstörungen: z. B. klinische Befunde/Werte)
  • Subjektiv-psychologisch (Leidensdruck: persönliches Erleben von Beschwerden)
  • Sozial-funktional       (Handlungsfähigkeit: Alltag, Arbeit, Rollen)

Wesentliche Ideen aus der Diskussion
------------------------------------
1) Subjektives Erleben (Leidensdruck) ist wichtig, aber nicht hinreichend:
   Man kann sich gesund "anfühlen", obwohl objektive Risiken/Schäden bestehen
   (klassisches Beispiel: asymptomatische Hypertonie). Umgekehrt kann Leidens-
   druck ohne nachweisbare Funktionsstörung auftreten. In dieser Implementierung
   zählen alle drei Dimensionen gleichrangig: Für "gesund" müssen alle erfüllt
   sein.

2) Die Kriterien sind bewusst binär modelliert (ja/nein), um die Logik klar zu
   halten. In der Realität existieren Kontinua (z. B. „leichter“ Leidensdruck),
   die man später als Skalen modellieren könnte.

3) Handlungsfähigkeit ist ein praxisnaher Proxy dafür, ob Einschränkungen den
   Alltag wesentlich beeinträchtigen (z. B. Arbeit, Familie, soziale Teilhabe).

Datenmodell (aktuelle Implementierung)
--------------------------------------
• hatFunktionsstoerungen : bool
    true  = es liegen relevante Funktionsstörungen vor (→ Kriterium verletzt)
    false = es liegen keine relevanten Funktionsstörungen vor (→ Kriterium erfüllt)

• hatLeidensdruck : bool
    true  = subjektiver Leidensdruck vorhanden (→ Kriterium verletzt)
    false = kein subjektiver Leidensdruck (→ Kriterium erfüllt)

• istHandlungsfaehig : bool
    true  = Person ist in den wesentlichen Lebensbereichen handlungsfähig
    false = relevante Einschränkungen der Handlungsfähigkeit

Entscheidungsregel
------------------
"Gesund" ⇔ (!hatFunktionsstoerungen) && (!hatLeidensdruck) && (istHandlungsfaehig)

Eingaben & Ausgaben
-------------------
• Eingabeparameter: drei boolesche Flags (siehe oben)
• Ausgabe: bool (true = "gilt als gesund", false = "nicht alle Kriterien erfüllt")
• Beispielausgabe in main(): Text auf stdout

Beispielfälle (Erwartungen)
---------------------------
1) Keine Funktionsstörung, kein Leidensdruck, handlungsfähig → gesund = true
2) Keine Funktionsstörung, aber Leidensdruck → gesund = false
3) Funktionsstörung vorhanden, aber kein Leidensdruck (z. B. asymptomatisch)
   → gesund = false
4) Keine Funktionsstörung, kein Leidensdruck, aber nicht handlungsfähig
   → gesund = false

Erweiterungen (optional)
------------------------
• Granularität:
    - Ersetze bool durch Skalen (0..10) für Leidensdruck/Handlungsfähigkeit.
    - Schwellenwerte (Thresholds) oder gewichtete Scores einführen.
• Zeitliche Dimension:
    - Akut vs. chronisch (z. B. fensterbasierte Bewertung über mehrere Tage).
• Kontextsensitivität:
    - Arbeitsbezogene Handlungsfähigkeit gesondert modellieren (Return-to-Work).
• Validierung:
    - Eingaben aus Fragebögen (PROMs), klinischen Messwerten, Funktionsscores.

Grenzen / Haftungsausschluss
----------------------------
• Dieses Programm ist ein pädagogisches Beispiel und ersetzt keine ärztliche
  Diagnose oder Therapieentscheidung.
• Die binäre Logik ist bewusst simpel, um die diskutierten Prinzipien sauber
  zu demonstrieren. Für reale Entscheidungen müssten Datenqualität, Messfehler,
  Komorbiditäten, Verlauf, Präferenzen u. v. m. berücksichtigt werden.

Build & Ausführung
------------------
    gcc -std=c11 -Wall -Wextra -O2 gesundheit.c -o gesundheit
    ./gesundheit

Lizenz
------
Freie Nutzung, Modifikation und Weitergabe im Sinne eines Lernbeispiels.
================================================================================
*/

/**
 * @file gesundheit.c
 * @brief Pragmatische Gesundheitsentscheidung anhand dreier Kriterien.
 *
 * @details
 * Entscheidungsregel:
 *   gesund ⇔ !hatFunktionsstoerungen && !hatLeidensdruck && istHandlungsfaehig
 *
 * Dimensionen:
 *   - Objektiv-medizinisch (Funktionsstörungen)
 *   - Subjektiv-psychologisch (Leidensdruck)
 *   - Sozial-funktional (Handlungsfähigkeit)
 *
 * Grenzen:
 *   - Didaktisches Beispiel, ersetzt keine klinische Beurteilung.
 *   - Binäre Modellierung, real sind Kontinua → Skalenerweiterung möglich.
 *
 * Geplante Erweiterungen:
 *   - Skalen 0..10 mit Schwellenwerten
 *   - Gewichtete Scores, zeitliche Fenster
 *   - CLI-Eingaben, Unit-Tests, Doxygen-Seiten
 */

/* 
COPILOT_HINTS:
- Erzeuge eine Variante mit Skalen (int 0..10) für Leidensdruck und Handlungsfähigkeit.
- Führe einen Schwellwert (threshold) ein: gesund, wenn sum(weight_i * score_i) >= T.
- Implementiere CLI-Flags: --funktionsstoerungen, --leidensdruck=3, --handlungsfaehig=8, --mode=binary|scaled.
- Erzeuge Doxygen-Dokumentation und ein Beispiel in README.
- Generiere zusätzliche Unit-Tests und negative Testfälle.
*/

#include <stdio.h>
#include <stdbool.h>
#include <assert.h>
#include <string.h>
#include <ctype.h>

/**
 * @brief Prüft, ob die Person nach der Dreikriterien-Logik als gesund gilt.
 * @param hatFunktionsstoerungen true, wenn relevante Funktionsstörungen vorliegen.
 * @param hatLeidensdruck        true, wenn subjektiver Leidensdruck vorhanden ist.
 * @param istHandlungsfaehig     true, wenn die Person alltags-/arbeitsfähig ist.
 * @return true, wenn alle Gesundheitskriterien erfüllt sind, sonst false.
 */
bool istGesund(bool hatFunktionsstoerungen,
               bool hatLeidensdruck,
               bool istHandlungsfaehig)
{
    // (1) keine relevanten Funktionsstörungen
    // (2) kein subjektiver Leidensdruck
    // (3) gute Handlungsfähigkeit in den Lebensbereichen
    return (!hatFunktionsstoerungen &&
            !hatLeidensdruck &&
             istHandlungsfaehig);
}

/**
 * @brief Druckt eine Erklärung, welche Kriterien gegen "gesund" sprechen.
 */
void erklaereNichtErfuellteKriterien(bool hatFunktionsstoerungen,
                                     bool hatLeidensdruck,
                                     bool istHandlungsfaehig)
{
    if (!hatFunktionsstoerungen && !hatLeidensdruck && istHandlungsfaehig) {
        puts("Alle Kriterien erfuellt: keine Funktionsstoerung, kein Leidensdruck, handlungsfaehig.");
        return;
    }

    puts("Nicht alle Kriterien erfuellt:");
    if (hatFunktionsstoerungen) {
        puts(" - Relevante Funktionsstoerungen liegen vor.");
    }
    if (hatLeidensdruck) {
        puts(" - Subjektiver Leidensdruck ist vorhanden.");
    }
    if (!istHandlungsfaehig) {
        puts(" - Handlungsfaehigkeit ist eingeschraenkt.");
    }
}

/**
 * @brief Liest eine Ja/Nein-Antwort vom Benutzer ein.
 * @param prompt Die anzuzeigende Frage.
 * @return true bei 'j' oder 'J', false bei 'n' oder 'N'.
 */
bool frageJaNein(const char* prompt)
{
    char eingabe[10];
    while (true) {
        printf("%s (j/n): ", prompt);
        if (fgets(eingabe, sizeof(eingabe), stdin) == NULL) {
            continue;
        }
        char c = tolower(eingabe[0]);
        if (c == 'j') return true;
        if (c == 'n') return false;
        printf("Ungueltige Eingabe. Bitte 'j' oder 'n' eingeben.\n");
    }
}

/**
 * @brief Zeigt Hilfe-Text an.
 */
void zeigeHilfe(const char* programmname)
{
    printf("Verwendung: %s [OPTIONEN]\n", programmname);
    printf("\n");
    printf("Bewertet Gesundheit anhand von drei Kriterien:\n");
    printf("  1) Keine relevanten Funktionsstoerungen\n");
    printf("  2) Kein subjektiver Leidensdruck\n");
    printf("  3) Gute Handlungsfaehigkeit\n");
    printf("\n");
    printf("OPTIONEN:\n");
    printf("  --funktionsstoerung       Funktionsstoerungen liegen vor\n");
    printf("  --keine-funktionsstoerung Funktionsstoerungen liegen NICHT vor\n");
    printf("  --leidensdruck            Leidensdruck ist vorhanden\n");
    printf("  --kein-leidensdruck       Leidensdruck ist NICHT vorhanden\n");
    printf("  --handlungsfaehig         Person ist handlungsfaehig\n");
    printf("  --nicht-handlungsfaehig   Person ist NICHT handlungsfaehig\n");
    printf("  --hilfe                   Zeigt diese Hilfe an\n");
    printf("\n");
    printf("Ohne Argumente: Interaktive Eingabe\n");
    printf("\n");
    printf("Beispiele:\n");
    printf("  %s                                # Interaktive Abfrage\n", programmname);
    printf("  %s --handlungsfaehig              # Nur handlungsfaehig, sonst gesund\n", programmname);
    printf("  %s --funktionsstoerung --leidensdruck  # Funktionsstoerung + Leidensdruck\n", programmname);
}

/**
 * @brief Mini-Unit-Tests zur Absicherung der Kernlogik.
 */
static void run_tests(void)
{
    // Gesund: !F, !L, H
    assert( istGesund(false, false, true)  == true  );
    // Leidensdruck vorhanden → nicht gesund
    assert( istGesund(false, true,  true)  == false );
    // Asymptomatische Funktionsstörung → nicht gesund
    assert( istGesund(true,  false, true)  == false );
    // Keine Handlungsfähigkeit → nicht gesund
    assert( istGesund(false, false, false) == false );
}

int main(int argc, char* argv[])
{
    run_tests(); // einfache Smoke-Tests

    bool funktionsstoerungen = false;
    bool leidensdruck        = false;
    bool handlungsfaehig     = false; // Default: nicht gesetzt
    bool verwendeCLI         = false;

    // Command-Line Argumente parsen
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--hilfe") == 0 || strcmp(argv[i], "--help") == 0) {
            zeigeHilfe(argv[0]);
            return 0;
        }
        else if (strcmp(argv[i], "--funktionsstoerung") == 0) {
            funktionsstoerungen = true;
            verwendeCLI = true;
        }
        else if (strcmp(argv[i], "--keine-funktionsstoerung") == 0) {
            funktionsstoerungen = false;
            verwendeCLI = true;
        }
        else if (strcmp(argv[i], "--leidensdruck") == 0) {
            leidensdruck = true;
            verwendeCLI = true;
        }
        else if (strcmp(argv[i], "--kein-leidensdruck") == 0) {
            leidensdruck = false;
            verwendeCLI = true;
        }
        else if (strcmp(argv[i], "--handlungsfaehig") == 0) {
            handlungsfaehig = true;
            verwendeCLI = true;
        }
        else if (strcmp(argv[i], "--nicht-handlungsfaehig") == 0) {
            handlungsfaehig = false;
            verwendeCLI = true;
        }
        else {
            printf("Unbekannte Option: %s\n", argv[i]);
            printf("Verwende --hilfe fuer weitere Informationen.\n");
            return 1;
        }
    }

    // Interaktive Eingabe, wenn keine CLI-Argumente
    if (!verwendeCLI) {
        printf("=== Gesundheitsbewertung (Dreikriterien-Logik) ===\n\n");
        funktionsstoerungen = frageJaNein("Liegen relevante Funktionsstoerungen vor?");
        leidensdruck        = frageJaNein("Ist subjektiver Leidensdruck vorhanden?");
        handlungsfaehig     = frageJaNein("Ist die Person handlungsfaehig (Alltag/Arbeit)?");
        printf("\n");
    }

    bool gesund = istGesund(funktionsstoerungen, leidensdruck, handlungsfaehig);

    if (gesund) {
        printf("Ergebnis: Gilt nach dieser Definition als GESUND.\n");
    } else {
        printf("Ergebnis: Erfuellt NICHT alle Kriterien fuer Gesundheit.\n");
    }

    // Erklaerung zu den (nicht) erfuellten Kriterien ausgeben:
    erklaereNichtErfuellteKriterien(funktionsstoerungen, leidensdruck, handlungsfaehig);

    return 0;
}