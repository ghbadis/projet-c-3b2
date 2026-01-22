#ifndef CITOYEN_H
#define CITOYEN_H

#include <gtk/gtk.h>

// Structure for Date of Birth
typedef struct {
    int j;
    int m;
    int a;
} date_nai;

// Structure for a Citizen
typedef struct {
    char id_c[200];
    char nom_c[300];
    char prenom_c[300];
    char sexe_c[100];
    char email_c[500];
    char tel_c[500];
    char mot_c[200];
    char ville_c[300];
    date_nai date_nai;
    char notification_c[2];
} citoyen;

extern char logged_in_citoyen_id[20];

// Structure for a Reservation
typedef struct {
    char id_cit[20];
    int mois;
    int annee;
    char id_parking[20];
    char id_service[20];
} reservation;

// Structure for Parking
typedef struct {
    char id_parking[20];
    float prix;
} parking;

// CRUD functions
void ajouter_citoyen(citoyen c);
int citoyen_existe(const char *id);
void supprimer_citoyen(const char *id);
void modifier_citoyen(citoyen c);
citoyen trouver_citoyen(const char *id);
float calculer_facture_mensuelle_par_id(const char *id_cit, int mois, int annee);
// Display function
void afficher_citoyens(GtkWidget *list);

// Function to calculate monthly invoice


// Function to display the invoice
void afficher_facture(float facture);

void supprimer_citoyen_par_mdp(const char *mot_c) ;
int login_citoyen(const char *id, const char *mot_c) ;
int load_parkings(parking *parkings, int max_size);
int load_reservations(reservation *reservations, int max_size);
#endif // CITOYEN_H

