#ifndef FONCTION_H
#define FONCTION_H
#include <gtk/gtk.h>

typedef struct
{
int j;
int m;
int a;
}date;

typedef struct
{

char id[100];
char n [50];
char p[50];
char email [50];
char pass[50];
char sexe [20];
char ville [50];
int age;
char notif[20];

}citoyen1;

typedef struct 
{
char id_res[50];
date date_ress;
char ty_par[50];
char mp[50];
char se[20];
char desc[50];
char id_p[50];
int h_d;
int h_f;
char mat[50];
char id_citoy[50];
}reservation1;


typedef struct
{
char id_p[50];
int pla;
char prix[50];
char add[50];
char hor[50];
char type[50];

}parking1;



















typedef struct
{

char id_agent[100];
char nom_agent[100];
char prenom_agent[100];
char sexe_agent[100];
char sal_agent[100];
char type_contact[100];
char contact[100];
char moyen_agent[100];
char park[100];
char fonction_agent[100];
date date_agent;
} agent ;

typedef struct
{
char id[20];
date date_res;
}res;


typedef struct 
{
  char id_service[100];
  char tarif[100];
  char type_service[100];
  char autres_services[100];
  char dispo[100];
  char duree_estime[100];
}service;
gboolean clear_label_text(gpointer data);
void ajout(char *agents, agent a);
int verify(char *agents, char *id);
void sexe (char msg[],int choix);
void moyen (char msg[],int choix[]);
void supp_agent(char *agents,char *temp_agents,char c[]);
void mod_agent(char *agents, char *temp_agents, char c[], agent *a);
void get_park_from_agent(agent xox,char b[],char c[]);


//sezrviceee
int verifier_service(char *services,char *id);
void ajouter_service(char *services,service s1);
void duree (char msg[],int choix);
void dispo(char msg[], int choix[]) ;
void mod_service(char *services, char *temp_services, char c[], service *s1);
void supp_service(char *services, char *temp_services, char c[]);
void afficher_agent(GtkWidget *liste);
void affecter_anis(char id_serv_aff[],char id_res_aff[]);
void afficher_res(GtkWidget *liste, int x, int yy, int z,char w[]);

void afficher_service(GtkWidget *liste);




//citoyen/////////////////////////////////////////////////////////////////////////////



void ajout_citoyen(citoyen1 cit,char *citoyens);
int verify_citoyen(char *citoyens, char *id);
void not_citoyen(char msg[],int t[]);

//reservation///////////////////////////////////////////////////////////////////////////////////////////////////////////
void generateRandomString(char* result);
void ajout_reservation(char *ff, reservation1 res);
void find_res(reservation1 *res, char x[]);
void modify_reservation(reservation1 res) ;
void order_parkings();
void delete_reservation(char id_to_delete[]);
void afficher_reservation(GtkWidget *liste);
//parkingggggggggggggg
void ajouter_parking(parking1 pxx);

void chercher_parking(char id[], parking1 *pxx);


void modify_parking(parking1 pxx) ;

void supp_parking(char id_to_delete[]);
void afficher_parking(GtkWidget *liste);
void tache_p(char id_p[],char id_agent[]);



















#endif
