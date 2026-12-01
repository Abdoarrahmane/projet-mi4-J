#include <stdio.h>
#include <string.h>
#include "year_data.h"
#include "csv_reader.h"
#include "common.h"
#include "ui.h"

#define SEVERITY_COUNT 5   /* 0 = inconnue, 1 = indemne, 2 = tue, 3 = grave, 4 = leger */

/* Statistiques d'une annee */
typedef struct {
    uint32_t accidents;
    uint32_t victims;
    uint32_t severity[SEVERITY_COUNT];
} YearStats;

/* Criteres pour la meilleure / pire annee (bonus) */
enum {
    CRITERION_ACCIDENTS,
    CRITERION_KILLED,
    CRITERION_INJURED,
    CRITERION_SERIOUS,
    CRITERION_LIGHT,
    CRITERION_COUNT
};

static const char *CRITERION_NAMES[CRITERION_COUNT] = {
    "Accidents", "Tues", "Blesses (total)", "Blesses graves", "Blesses legers"
};

/* Renvoie la valeur d'une annee pour un critere donne */
static uint32_t get_value(const YearStats *stats, int criterion)
{
    if (criterion == CRITERION_ACCIDENTS) {
        return stats->accidents;
    }
    if (criterion == CRITERION_KILLED) {
        return stats->severity[SEVERITY_KILLED];
    }
    if (criterion == CRITERION_INJURED) {
        return stats->severity[SEVERITY_SERIOUS] + stats->severity[SEVERITY_LIGHT];
    }
    if (criterion == CRITERION_SERIOUS) {
        return stats->severity[SEVERITY_SERIOUS];
    }
    return stats->severity[SEVERITY_LIGHT];
}

/* Affiche une ligne "libelle : nombre (pourcentage)" */
static void print_severity_line(const char *label, uint32_t count, uint32_t total)
{
    double percent = 0.0;

    if (total > 0) {
        percent = 100.0 * count / total;
    }
    printf("   %-18s : %9lu  (%5.1f %%)\n", label, (unsigned long)count, percent);
}

static void display_year(const YearStats *stats, int year)
{
    char title[32];

    snprintf(title, sizeof(title), "ANNEE %d", year);
    ui_print_title(title);

    if (stats->accidents == 0) {
        printf("  Aucun accident enregistre pour cette annee.\n");
        return;
    }
    printf("  Accidents           : %9lu\n", (unsigned long)stats->accidents);
    printf("  Victimes            : %9lu\n", (unsigned long)stats->victims);
    printf("  Repartition par gravite :\n");
    print_severity_line("Indemnes", stats->severity[SEVERITY_UNHURT], stats->victims);
    print_severity_line("Tues", stats->severity[SEVERITY_KILLED], stats->victims);
    print_severity_line("Blesses graves", stats->severity[SEVERITY_SERIOUS], stats->victims);
    print_severity_line("Blesses legers", stats->severity[SEVERITY_LIGHT], stats->victims);
    if (stats->severity[SEVERITY_UNKNOWN] > 0) {
        print_severity_line("Non renseigne", stats->severity[SEVERITY_UNKNOWN], stats->victims);
    }
}

/* Bonus : pour chaque critere, on cherche l'annee avec le minimum et le maximum */
static void display_best_worst(const YearStats stats[])
{
    int criterion, i;
    int best, worst;   /* indices dans le tableau (pas des annees) */
    uint32_t value;

    ui_print_title("MEILLEURE ET PIRE ANNEE");
    for (criterion = 0; criterion < CRITERION_COUNT; criterion++) {
        best = -1;
        worst = -1;
        for (i = 0; i < YEAR_COUNT; i++) {
            if (stats[i].accidents == 0) {
                continue;               /* annee sans donnee : ignoree */
            }
            value = get_value(&stats[i], criterion);
            if (best == -1 || value < get_value(&stats[best], criterion)) {
                best = i;
            }
            if (worst == -1 || value > get_value(&stats[worst], criterion)) {
                worst = i;
            }
        }
        if (best != -1) {
            printf("  %-16s pire : %d (%lu)   meilleure : %d (%lu)\n",
                   CRITERION_NAMES[criterion],
                   YEAR_MIN + worst, (unsigned long)get_value(&stats[worst], criterion),
                   YEAR_MIN + best, (unsigned long)get_value(&stats[best], criterion));
        }
    }
}

void run_year_data(const char *path)
{
    YearStats stats[YEAR_COUNT];   /* tableau statique : stats[0] = 2005 ... stats[19] = 2024 */
    FILE *file;
    CsvRow row;
    uint16_t previous_year = 0;
    uint32_t previous_id = 0;
    int index, quit = 0;
    long choice, year;

    memset(stats, 0, sizeof(stats));

    printf("Chargement de \"%s\" ...\n", path);
    file = csv_open(path);
    while (csv_read_row(file, &row)) {
        index = row.year - YEAR_MIN;

        /* Les lignes d'un meme accident se suivent dans le fichier :
           un nouvel accident commence quand l'annee ou le collision_id change. */
        if (row.year != previous_year || row.collision_id != previous_id) {
            stats[index].accidents++;
            previous_year = row.year;
            previous_id = row.collision_id;
        }
        stats[index].victims++;
        stats[index].severity[row.severity]++;
    }
    fclose(file);
    printf("Chargement termine.\n");

    while (quit == 0) {
        ui_print_title("STATISTIQUES PAR ANNEE");
        printf("  1) Consulter une annee\n");
        printf("  2) Meilleure et pire annee\n");
        printf("  0) Quitter\n\n");

        if (ui_read_number("Votre choix : ", 0, 2, &choice) == UI_QUIT || choice == 0) {
            quit = 1;
        } else if (choice == 1) {
            if (ui_read_number("Annee (2005-2024) : ", YEAR_MIN, YEAR_MAX, &year) == UI_QUIT) {
                quit = 1;
            } else {
                display_year(&stats[year - YEAR_MIN], (int)year);
            }
        } else {
            display_best_worst(stats);
        }
    }
    printf("\nAu revoir !\n");
}
