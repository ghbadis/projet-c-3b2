#include <stdlib.h>
#include <stdio.h>
#include<string.h>

#include <gtk/gtk.h>
#include "citoyen.h"
/******************* CRUD Functions *******************/

void ajouter_citoyen(citoyen c) {
    FILE *f = fopen("citoyen.txt", "a");
    if (f) {
        fprintf(f, "%s %s %s %s %s %s %s %s %02d/%02d/%04d %s\n",
                c.id_c, c.nom_c, c.prenom_c, c.sexe_c, c.email_c, c.tel_c,
                c.mot_c, c.ville_c, c.date_nai.j, c.date_nai.m, c.date_nai.a, c.notification_c);
    fflush(f);  // Flush file buffer to ensure data is saved
       
 fclose(f);
    }
}


int citoyen_existe(const char *id) {
    citoyen c;
    char date[12];
    FILE *f = fopen("citoyen.txt", "r");
    if (!f) return 0;

    while (fscanf(f, "%s %s %s %s %s %s %s %s %11s %s\n",
                  c.id_c, c.nom_c, c.prenom_c, c.sexe_c, c.email_c, c.tel_c,
                  c.mot_c, c.ville_c, date, c.notification_c) != EOF) {
        sscanf(date, "%2d/%2d/%4d", &c.date_nai.j, &c.date_nai.m, &c.date_nai.a);
        if (strcmp(c.id_c, id) == 0) {
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

void supprimer_citoyen(const char *id) {
    citoyen c;
    char date[12];
    FILE *f = fopen("citoyen.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (f && temp) {
        while (fscanf(f, "%s %s %s %s %s %s %s %s %11s %s\n",
                      c.id_c, c.nom_c, c.prenom_c, c.sexe_c, c.email_c, c.tel_c,
                      c.mot_c, c.ville_c, date, c.notification_c) != EOF) {
            sscanf(date, "%2d/%2d/%4d", &c.date_nai.j, &c.date_nai.m, &c.date_nai.a);
            if (strcmp(c.id_c, id) != 0) {
                fprintf(temp, "%s %s %s %s %s %s %s %s %02d/%02d/%04d %s\n",
                        c.id_c, c.nom_c, c.prenom_c, c.sexe_c, c.email_c, c.tel_c,
                        c.mot_c, c.ville_c, c.date_nai.j, c.date_nai.m, c.date_nai.a, c.notification_c);
            }
        }
    }
    if (f) fclose(f);
    if (temp) fclose(temp);
    remove("citoyen.txt");
    rename("temp.txt", "citoyen.txt");
}



void modifier_citoyen(citoyen c) {
    citoyen temp_c;
    char date[12];
    FILE *f = fopen("citoyen.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (!f || !temp) {
        printf("Erreur : Impossible d'ouvrir le fichier pour modification.\n");
        if (f) fclose(f);
        if (temp) fclose(temp);
        return;
    }

    while (fscanf(f, "%199s %299s %299s %99s %499s %499s %199s %299s %11s %1s\n",
                  temp_c.id_c, temp_c.nom_c, temp_c.prenom_c, temp_c.sexe_c,
                  temp_c.email_c, temp_c.tel_c, temp_c.mot_c, temp_c.ville_c,
                  date, temp_c.notification_c) != EOF) {
        sscanf(date, "%2d/%2d/%4d", &temp_c.date_nai.j, &temp_c.date_nai.m, &temp_c.date_nai.a);

        if (strcmp(temp_c.id_c, c.id_c) == 0) {
            // Replace with updated citizen
            fprintf(temp, "%s %s %s %s %s %s %s %s %02d/%02d/%04d %s\n",
                    c.id_c, c.nom_c, c.prenom_c, c.sexe_c, c.email_c, c.tel_c,
                    c.mot_c, c.ville_c, c.date_nai.j, c.date_nai.m, c.date_nai.a, c.notification_c);
        } else {
            // Keep the original citizen
            fprintf(temp, "%s %s %s %s %s %s %s %s %02d/%02d/%04d %s\n",
                    temp_c.id_c, temp_c.nom_c, temp_c.prenom_c, temp_c.sexe_c,
                    temp_c.email_c, temp_c.tel_c, temp_c.mot_c, temp_c.ville_c,
                    temp_c.date_nai.j, temp_c.date_nai.m, temp_c.date_nai.a, temp_c.notification_c);
        }
    }

    fclose(f);
    fclose(temp);

    // Replace the old file with the updated one
    remove("citoyen.txt");
    rename("temp.txt", "citoyen.txt");
}


citoyen trouver_citoyen(const char *id) {
    citoyen c;
    FILE *f = fopen("citoyen.txt", "r");

    if (f) {
        while (fscanf(f, "%s %s %s %s %s %s %s %s %d %d %d %s\n",
                      c.id_c, c.nom_c, c.prenom_c, c.sexe_c, c.email_c, c.tel_c,
                      c.mot_c, c.ville_c, &c.date_nai.j, &c.date_nai.m, &c.date_nai.a, c.notification_c) != EOF) {
            if (strcmp(c.id_c, id) == 0) {
                fclose(f);
                return c;
            }
        }
        fclose(f);
    }
    citoyen empty = {"", "", "", "", "", "", "", "", {0, 0, 0}, ""};
    return empty;
}

/******************* Display Function *******************/

enum {
    ID,
    NOM,
    PRENOM,
    SEXE,
    EMAIL,
    TELEPHONE,
    VILLE,
    DATE,
    NOTIFICATION,
    COLUMNS
};


void afficher_citoyens(GtkWidget *list) {
    GtkCellRenderer *renderer;
    GtkTreeViewColumn *column;
    GtkTreeIter iter;
    GtkListStore *store;

    char id_c[200], nom_c[300], prenom_c[300], sexe_c[100], email_c[500];
    char tel_c[500], mot_c[200], ville_c[300], notification_c[2];
    int jour, mois, annee;
    char date[12];

    store = gtk_tree_view_get_model(GTK_TREE_VIEW(list));

    if (store == NULL) {
        // Create columns for the TreeView
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("ID", renderer, "text", ID, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(list), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Nom", renderer, "text", NOM, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(list), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Prenom", renderer, "text", PRENOM, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(list), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Sexe", renderer, "text", SEXE, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(list), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Email", renderer, "text", EMAIL, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(list), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Telephone", renderer, "text", TELEPHONE, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(list), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Ville", renderer, "text", VILLE, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(list), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Date de Naissance", renderer, "text", DATE, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(list), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Notification", renderer, "text", NOTIFICATION, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(list), column);

        // Create ListStore with appropriate types
        store = gtk_list_store_new(COLUMNS,
                                   G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                                   G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                                   G_TYPE_STRING);
    }

    // Clear the store
    gtk_list_store_clear(store);

    FILE *f = fopen("citoyen.txt", "r");
    if (!f) {
        printf("Erreur : impossible d'ouvrir le fichier citoyen.txt.\n");
        return;
    }

    // Read data from file and populate the ListStore
    while (fscanf(f, "%199s %299s %299s %99s %499s %499s %199s %299s %d/%d/%d %1s\n",
                  id_c, nom_c, prenom_c, sexe_c, email_c, tel_c, mot_c, ville_c,
                  &jour, &mois, &annee, notification_c) != EOF) {
        snprintf(date, sizeof(date), "%02d/%02d/%04d", jour, mois, annee);

        gtk_list_store_append(store, &iter);
        gtk_list_store_set(store, &iter,
                           ID, id_c,
                           NOM, nom_c,
                           PRENOM, prenom_c,
                           SEXE, sexe_c,
                           EMAIL, email_c,
                           TELEPHONE, tel_c,
                           VILLE, ville_c,
                           DATE, date,
                           NOTIFICATION, notification_c,
                           -1);
    }

    fclose(f);

    // Set the ListStore as the model for the TreeView
    gtk_tree_view_set_model(GTK_TREE_VIEW(list), GTK_TREE_MODEL(store));

    // Unreference the store
    g_object_unref(store);
}





/*************************************************************************************/


void supprimer_citoyen_par_mdp(const char *mot_c) {
    citoyen c;
    FILE *f = fopen("citoyen.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (f && temp) {
        while (fscanf(f, "%s %s %s %s %s %s %s %s %d %d %d %s\n",
                      c.id_c, c.nom_c, c.prenom_c, c.sexe_c, c.email_c, c.tel_c,
                      c.mot_c, c.ville_c, &c.date_nai.j, &c.date_nai.m, &c.date_nai.a, c.notification_c) != EOF) {
            // Compare the password and skip writing the matching record to the temp file
            if (strcmp(c.mot_c, mot_c) != 0) {
                fprintf(temp, "%s %s %s %s %s %s %s %s %d %d %d %s\n",
                        c.id_c, c.nom_c, c.prenom_c, c.sexe_c, c.email_c, c.tel_c,
                        c.mot_c, c.ville_c, c.date_nai.j, c.date_nai.m, c.date_nai.a, c.notification_c);
            }
        }
    }
    if (f) fclose(f);
    if (temp) fclose(temp);

    // Replace the original file with the updated temp file
    remove("citoyen.txt");
    rename("temp.txt", "citoyen.txt");
}
/***************************************/
int login_citoyen(const char *id, const char *mot_c) {
    citoyen c;
    FILE *f = fopen("citoyen.txt", "r");

    if (!f) {
        printf("Erreur : impossible d'ouvrir le fichier citoyen.txt.\n");
        return 0; // File not found or could not be opened
    }

   while (fscanf(f, "%s %s %s %s %s %s %s %s %02d/%02d/%04d %s\n",
              c.id_c, c.nom_c, c.prenom_c, c.sexe_c, c.email_c, c.tel_c,
              c.mot_c, c.ville_c, &c.date_nai.j, &c.date_nai.m, &c.date_nai.a, c.notification_c) != EOF) {
    if (strcmp(c.id_c, id) == 0 && strcmp(c.mot_c, mot_c) == 0) {
        fclose(f);
        return 1; // Login successful
    }
}


    fclose(f);
    return 0; // Login failed
}

/***************************************/




int load_parkings(parking *parkings, int max_size) {
    FILE *file = fopen("parkings.txt", "r");
    if (!file) {
        printf("Erreur : Impossible d'ouvrir le fichier parkings.txt.\n");
        return 0;
    }

    int count = 0;
    while (fscanf(file, "%s %f", parkings[count].id_parking, &parkings[count].prix) == 2) {
        count++;
        if (count >= max_size) break;
    }

    fclose(file);
    return count;
}

// Helper function to load reservations from reservations.txt
int load_reservations(reservation *reservations, int max_size) {
    FILE *file = fopen("reservations.txt", "r");
    if (!file) {
        printf("Erreur : Impossible d'ouvrir le fichier reservations.txt.\n");
        return 0;
    }

    int count = 0;
    while (fscanf(file, "%s %d %d %s",
                  reservations[count].id_cit,
                  &reservations[count].mois,
                  &reservations[count].annee,
                  reservations[count].id_parking) == 4) {
        count++;
        if (count >= max_size) break;
    }

    fclose(file);
    return count;
}

// Simplified function to calculate the monthly invoice (parking only)
float calculer_facture_mensuelle_par_id(const char *id_cit, int mois, int annee) {
    parking parkings[100];
    reservation reservations[100];

    int nb_parkings = load_parkings(parkings, 100);
    int nb_reservations = load_reservations(reservations, 100);

    if (nb_parkings == 0 || nb_reservations == 0) {
        printf("Erreur : Données manquantes.\n");
        return -1;
    }

    float total_facture = 0.0;

    // Iterate through reservations
    for (int i = 0; i < nb_reservations; i++) {
        if (strcmp(reservations[i].id_cit, id_cit) == 0 &&
            reservations[i].mois == mois &&
            reservations[i].annee == annee) {

            // Calculate parking cost
            for (int j = 0; j < nb_parkings; j++) {
                if (strcmp(reservations[i].id_parking, parkings[j].id_parking) == 0) {
                    total_facture += parkings[j].prix;
                    break;
                }
            }
        }
    }

    return total_facture;
}
                   
