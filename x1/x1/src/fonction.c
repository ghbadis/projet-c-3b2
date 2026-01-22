#include <stdlib.h>
#include <stdio.h>
#include<string.h>
#include "fonction.h"
#include <gtk/gtk.h>

//agentttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttttt





gboolean clear_label_text(gpointer data) {
    GtkLabel *label = GTK_LABEL(data);
    gtk_label_set_markup(label, ""); // Clear the text
    return FALSE; // Stop the timeout from repeating
}




void ajout(char *agents, agent a)
{

    FILE *f = fopen(agents, "a+");
    if (f == NULL)
    {
        printf("Error \n");
        return;
    }

    strcpy(a.park, "NULL");
fflush(stdin);
    fprintf(f, "%s %s %s %s %s %s %s %s %s %s %d-%d-%d\n", 
            a.id_agent, a.nom_agent, a.prenom_agent, a.sexe_agent, 
            a.sal_agent, a.type_contact, a.contact, a.moyen_agent, 
            a.park, a.fonction_agent, a.date_agent.j, a.date_agent.m, a.date_agent.a);

    fclose(f);
}

int verify(char *agents, char *id)
{
    int t = 0;
    agent a;

    FILE *f = fopen(agents, "r");
    if (f == NULL)
    {
        printf("Error");
        return 0;
    }
fflush(stdin);
    while (fscanf(f, "%s %s %s %s %s %s %s %s %s %s %d-%d-%d", 
                  a.id_agent, 
                  a.nom_agent, 
                  a.prenom_agent, 
                  a.sexe_agent, 
                  a.sal_agent, 
                  a.type_contact, 
                  a.contact, 
                  a.moyen_agent, 
                  a.park, 
                  a.fonction_agent, 
                  &a.date_agent.j, 
                  &a.date_agent.m, 
                  &a.date_agent.a) != EOF)
    {
        if (strcmp(id, a.id_agent) == 0)
        {
            t = 1;
            break;
        }
    }

    fclose(f);
    return t;
}

void sexe (char msg[],int choix)
{
fflush(stdin);
if(choix==1)
{
strcpy(msg,"male");
}
else
{
strcpy(msg,"female");
}
}

void moyen(char msg[], int choix[]) {
fflush(stdin);
      

    if (choix[0] == 1) {
        strcpy(msg, "voiture");
        
    }
    if (choix[1] == 1) {
        
            strcat(msg, "_moto"); 
        
    }
    if (choix[2] == 1) {
        
            strcat(msg, "_aucun"); 
       
        
    }
}


void supp_agent(char *agents,char *temp_agents,char c[])
		{
	
		
			FILE *f = fopen(agents, "r");  
    			if (f == NULL) {
        		printf("erreur \n");
        		return;
    			}
			FILE *f1 = fopen(temp_agents, "w");
			if (f1 == NULL) {
        		printf("erreur \n");
        		return;
    			}
			agent a;
			fflush(stdin);
		while (fscanf(f, "%s %s %s %s %s %s %s %s %s %s %d-%d-%d", 
                  a.id_agent, 
                  a.nom_agent, 
                  a.prenom_agent, 
                  a.sexe_agent, 
                  a.sal_agent, 
                  a.type_contact, 
                  a.contact, 
                  a.moyen_agent, 
                  a.park, 
                  a.fonction_agent, 
                  &a.date_agent.j, 
                  &a.date_agent.m, 
                  &a.date_agent.a) != EOF)
			{
       
			if(strcmp(c,a.id_agent)!=0)	
							{
				fprintf(f1, "%s %s %s %s %s %s %s %s %s %s %d-%d-%d\n", 
            a.id_agent, a.nom_agent, a.prenom_agent, a.sexe_agent, 
            a.sal_agent, a.type_contact, a.contact, a.moyen_agent, 
            a.park, a.fonction_agent, a.date_agent.j, a.date_agent.m, a.date_agent.a);
    							}

				}
			
			
			fclose(f);
			fclose(f1);
			
			remove(agents);
			rename(temp_agents,agents);
			
			
			
			
		

			
		
			}


void mod_agent(char *agents, char *temp_agents, char c[], agent *a) {
    int x;

    FILE *f = fopen(agents, "r+");  
    if (f == NULL) {
        printf("Error\n");
        return;
    }
    FILE *f1 = fopen(temp_agents, "w+");
    if (f1 == NULL) {
        printf("Error\n");
        fclose(f);
        return;
    }

    agent temp_agent;
fflush(stdin);
    while (fscanf(f, "%s %s %s %s %s %s %s %s %s %s %d-%d-%d", 
                  temp_agent.id_agent, 
                  temp_agent.nom_agent, 
                  temp_agent.prenom_agent, 
                  temp_agent.sexe_agent, 
                  temp_agent.sal_agent, 
                  temp_agent.type_contact, 
                  temp_agent.contact, 
                  temp_agent.moyen_agent, 
                  temp_agent.park, 
                  temp_agent.fonction_agent, 
                  &temp_agent.date_agent.j, 
                  &temp_agent.date_agent.m, 
                  &temp_agent.date_agent.a) != EOF) 
    {
        if (strcmp(c, temp_agent.id_agent) == 0) {
            
            strcpy(temp_agent.nom_agent, a->nom_agent);
            strcpy(temp_agent.prenom_agent, a->prenom_agent);
            strcpy(temp_agent.contact, a->contact);
            strcpy(temp_agent.fonction_agent, a->fonction_agent);
            strcpy(temp_agent.sal_agent, a->sal_agent);
            strcpy(temp_agent.sexe_agent, a->sexe_agent);
            strcpy(temp_agent.moyen_agent, a->moyen_agent);
            strcpy(temp_agent.type_contact, a->type_contact);
            temp_agent.date_agent.j = a->date_agent.j;
            temp_agent.date_agent.m = a->date_agent.m;
            temp_agent.date_agent.a = a->date_agent.a;
        }
        
       
        fprintf(f1, "%s %s %s %s %s %s %s %s %s %s %d-%d-%d\n", 
                temp_agent.id_agent, temp_agent.nom_agent, temp_agent.prenom_agent, 
                temp_agent.sexe_agent, temp_agent.sal_agent, temp_agent.type_contact, 
                temp_agent.contact, temp_agent.moyen_agent, temp_agent.park, 
                temp_agent.fonction_agent, temp_agent.date_agent.j, 
                temp_agent.date_agent.m, temp_agent.date_agent.a);
    }

    fclose(f);
    fclose(f1);
    
    
    remove(agents);
    rename(temp_agents, agents);


}

enum {
    ID,
    Nom,
    Prenom,
    Sexe,
    Salaire,
    Type_contact,
    Contact,
    Moyen_de_transport,
    Parking,
    Fonction,
    Date_de_naissance,
	COLOMUNS
};





void afficher_agent(GtkWidget *liste)
{
    GtkCellRenderer *renderer;
    GtkTreeViewColumn *column;
    GtkTreeIter iter;
    GtkListStore *store;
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
    char date_agent[20];
    FILE *f;

    store = GTK_LIST_STORE(gtk_tree_view_get_model(GTK_TREE_VIEW(liste)));



    if (store == NULL)
    {
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("ID", renderer, "text", ID, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Nom", renderer, "text", Nom, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Prenom", renderer, "text", Prenom, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Sexe", renderer, "text", Sexe, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Salaire", renderer, "text", Salaire, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Type de contact", renderer, "text", Type_contact, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Contact", renderer, "text", Contact, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Moyen de transport", renderer, "text", Moyen_de_transport, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Parking", renderer, "text", Parking, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Fonction", renderer, "text", Fonction, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Date de naissance", renderer, "text", Date_de_naissance, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);
    }

    store = gtk_list_store_new(COLOMUNS, 
        G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, 
        G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, 
        G_TYPE_STRING);

    f = fopen("agents.txt", "r");
    if (f == NULL)
    {
        return;
    }
    else
    {
        while (fscanf(f, "%s %s %s %s %s %s %s %s %s %s %s", 
                id_agent, nom_agent, prenom_agent, sexe_agent, sal_agent, 
                type_contact, contact, moyen_agent, park, fonction_agent, date_agent) != EOF)
        {
            gtk_list_store_append(store, &iter);
            gtk_list_store_set(store, &iter,
                ID, id_agent,
                Nom, nom_agent,
                Prenom, prenom_agent,
                Sexe, sexe_agent,
                Salaire, sal_agent,
                Type_contact, type_contact,
                Contact, contact,
                Moyen_de_transport, moyen_agent,
                Parking, park,
                Fonction, fonction_agent,
                Date_de_naissance, date_agent,
                -1);
        }
        fclose(f);

        gtk_tree_view_set_model(GTK_TREE_VIEW(liste), GTK_TREE_MODEL(store));
        g_object_unref(store);
    }
}








void afficher_res(GtkWidget *liste, int x, int yy, int z,char w[])
{

    enum {
        ID_RES,
        DATE_RESERVATION,
        TYPE_PARK,
        MOYEN_PAIEMENT,
        SERVICE,
        DESCRIPTION,
        ID_PARK,
        HEURE_DEBUT,
        HEURE_FIN,
        MATRICULE,
        ID_CITOYEN,
        COLUMNS
    };

    GtkCellRenderer *renderer;
    GtkTreeViewColumn *column;
    GtkTreeIter iter;
    GtkListStore *store;

    FILE *f;
    reservation1 res;

   
    store = GTK_LIST_STORE(gtk_tree_view_get_model(GTK_TREE_VIEW(liste)));
    if (store == NULL)
    {
       
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("ID Reservation", renderer, "text", ID_RES, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Date Reservation", renderer, "text", DATE_RESERVATION, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Type Park", renderer, "text", TYPE_PARK, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Moyen Paiement", renderer, "text", MOYEN_PAIEMENT, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Service", renderer, "text", SERVICE, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Description", renderer, "text", DESCRIPTION, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("ID Park", renderer, "text", ID_PARK, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Heure Debut", renderer, "text", HEURE_DEBUT, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Heure Fin", renderer, "text", HEURE_FIN, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Matricule", renderer, "text", MATRICULE, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("ID Citoyen", renderer, "text", ID_CITOYEN, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);
    }

  
    store = gtk_list_store_new(COLUMNS, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                               G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT, G_TYPE_INT,
                               G_TYPE_STRING, G_TYPE_STRING);

   
    f = fopen("reservations.txt", "r");
    if (f == NULL)
    {
        perror("Error opening file");
        return;
    }
agent xox;
char parid[50];


get_park_from_agent(xox,w,parid);

    
    while (fscanf(f, "%s %d-%d-%d %s %s %s %s %s %d %d %s %s\n",
                  res.id_res,
                  &res.date_ress.j, &res.date_ress.m, &res.date_ress.a,
                  res.ty_par,
                  res.mp,
                  res.se,
                  res.desc,
                  res.id_p,
                  &res.h_d,
                  &res.h_f,
                  res.mat,
                  res.id_citoy) != EOF)
    {
       
        if (x == res.date_ress.j && yy == res.date_ress.m && z == res.date_ress.a &&( strcmp(parid,res.id_p)==0))
        {
            char date_reservation[15];
            snprintf(date_reservation, sizeof(date_reservation), "%02d/%02d/%04d", res.date_ress.j, res.date_ress.m, res.date_ress.a);

            gtk_list_store_append(store, &iter);
            gtk_list_store_set(store, &iter,
                               ID_RES, res.id_res,
                               DATE_RESERVATION, date_reservation,
                               TYPE_PARK, res.ty_par,
                               MOYEN_PAIEMENT, res.mp,
                               SERVICE, res.se,
                               DESCRIPTION, res.desc,
                               ID_PARK, res.id_p,
                               HEURE_DEBUT, res.h_d,
                               HEURE_FIN, res.h_f,
                               MATRICULE, res.mat,
                               ID_CITOYEN, res.id_citoy,
                               -1);
        }
    }

    fclose(f);

    
    gtk_tree_view_set_model(GTK_TREE_VIEW(liste), GTK_TREE_MODEL(store));
    g_object_unref(store);
}


void get_park_from_agent(agent a,char b[],char c[])
{

FILE *f=fopen("agents.txt","r");
    while (fscanf(f, "%s %s %s %s %s %s %s %s %s %s %d-%d-%d", 
                  a.id_agent, 
                  a.nom_agent, 
                  a.prenom_agent, 
                  a.sexe_agent, 
                  a.sal_agent, 
                  a.type_contact, 
                  a.contact, 
                  a.moyen_agent, 
                  a.park, 
                  a.fonction_agent, 
                  &a.date_agent.j, 
                  &a.date_agent.m, 
                  &a.date_agent.a) != EOF)
{
if(strcmp(a.id_agent,b)==0)
{
strcpy(c,a.park);

}



}
fclose(f);
}









//serviceeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee



int verifier_service(char *services, char id[]) {
    service s1;
    int x = 0;
    FILE *f = fopen(services, "r+");

    if (f == NULL) {
        printf("Erreur  %s\n", services);
        return x; 
    }

    while (fscanf(f, "%s %s %s %s %s %s", s1.id_service, s1.tarif, s1.type_service, s1.autres_services, s1.dispo, s1.duree_estime) != EOF) {
        if (strcmp(id, s1.id_service) == 0) {
            x = 1;
            break;
        }
    }

    fclose(f);
    return x; 
}

void ajouter_service(char *services, service s1) {
    FILE *f = fopen(services, "a");

    if (f == NULL) {
        printf("Erreur  %s\n", services);
        return; 
    }

    fprintf(f, "%s %s %s %s %s %s\n", s1.id_service, s1.tarif, s1.type_service, s1.autres_services, s1.dispo, s1.duree_estime);
    fclose(f);
}

void duree (char msg[],int choix)
{
if(choix==1)
{
strcpy(msg,"30Min");
}
if(choix==2)
{
strcpy(msg,"1H");
}
if(choix==3)
{
strcpy(msg,"2H");
}
}

void dispo(char msg[], int choix[]) 
{
      

    if (choix[0] == 1) {
        strcpy(msg, "24_H");
        
    }
    if (choix[1] == 1) {
        
            strcat(msg, "_matin"); 
        
    }
    if (choix[2] == 1) {
        
            strcat(msg, "_nuit"); 
       
        
    }
}


void mod_service(char *services, char *temp_services, char c[], service *s1) {
    FILE *f = fopen(services, "r+");
    if (f == NULL) {
        printf("Erreur\n");
        return;
    }

    FILE *f1 = fopen(temp_services, "w+");
    if (f1 == NULL) {
        printf("Erreur\n");
        fclose(f);
        return;
    }

    service temp_service;
    while (fscanf(f, "%s %s %s %s %s %s", 
                  temp_service.id_service, 
                  temp_service.tarif, 
                  temp_service.type_service, 
                  temp_service.autres_services, 
                  temp_service.dispo, 
                  temp_service.duree_estime) != EOF) 
    {
        if (strcmp(c, temp_service.id_service) == 0) {
            strcpy(temp_service.tarif, s1->tarif);
            strcpy(temp_service.type_service, s1->type_service);
            strcpy(temp_service.autres_services, s1->autres_services);
            strcpy(temp_service.dispo, s1->dispo);
            strcpy(temp_service.duree_estime, s1->duree_estime);
        }

        fprintf(f1, "%s %s %s %s %s %s\n", 
                temp_service.id_service, temp_service.tarif, temp_service.type_service, 
                temp_service.autres_services, temp_service.dispo, temp_service.duree_estime);
    }

    fclose(f);
    fclose(f1);

    remove(services);
    rename(temp_services, services);
}

void supp_service(char *services, char *temp_services, char c[]) {
    FILE *f = fopen(services, "r");  
    if (f == NULL) {
        printf("erreur\n");
        return;
    }
    
    FILE *f1 = fopen(temp_services, "w");
    if (f1 == NULL) {
        printf("erreur\n");
        fclose(f);
        return;
    }

    service s;

    while (fscanf(f, "%s %s %s %s %s %s", 
                  s.id_service, 
                  s.tarif, 
                  s.type_service, 
                  s.autres_services, 
                  s.dispo, 
                  s.duree_estime) != EOF) {
        
        if (strcmp(c, s.id_service) != 0) {
            fprintf(f1, "%s %s %s %s %s %s\n", 
                    s.id_service, s.tarif, s.type_service, 
                    s.autres_services, s.dispo, s.duree_estime);
        }
    }

    fclose(f);
    fclose(f1);

    remove(services);
    rename(temp_services, services);
}




void afficher_service(GtkWidget *liste)
{

enum {
    ID_SERVICE,
    TARIF,
    TYPE_SERVICE,
    AUTRES_SERVICES,
    DISPO,
    DUREE_ESTIME,
    COLUMNS
};



    GtkCellRenderer *renderer;
    GtkTreeViewColumn *column;
    GtkTreeIter iter;
    GtkListStore *store;
    char id_service[100];
    char tarif[100];
    char type_service[100];
    char autres_services[100];
    char dispo[100];
    char duree_estime[100];
    FILE *f;

   store = GTK_LIST_STORE(gtk_tree_view_get_model(GTK_TREE_VIEW(liste)));



    if (store == NULL)
    {
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("ID Service", renderer, "text", ID_SERVICE, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Tarif", renderer, "text", TARIF, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Zone de Disponibilité", renderer, "text", TYPE_SERVICE, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Nom de Service", renderer, "text", AUTRES_SERVICES, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Disponibilité", renderer, "text", DISPO, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Durée Estimée", renderer, "text", DUREE_ESTIME, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);
    }

    store = gtk_list_store_new(COLUMNS, 
        G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);

    f = fopen("services.txt", "r");
    if (f == NULL)
    {
        return;
    }
    else
    {
        while (fscanf(f, "%s %s %s %s %s %s", 
                id_service, tarif, type_service, autres_services, dispo, duree_estime) != EOF)
        {
            gtk_list_store_append(store, &iter);
            gtk_list_store_set(store, &iter,
                ID_SERVICE, id_service,
                TARIF, tarif,
                TYPE_SERVICE, type_service,
                AUTRES_SERVICES, autres_services,
                DISPO, dispo,
                DUREE_ESTIME, duree_estime,
                -1);
        }
        fclose(f);

        gtk_tree_view_set_model(GTK_TREE_VIEW(liste), GTK_TREE_MODEL(store));
        g_object_unref(store);
    }
}



void affecter_anis(char id_serv_aff[],char id_res_aff[])
{

reservation1 res;

FILE* f = fopen("reservations.txt", "r"); 
FILE* f1 = fopen("t_res.txt", "w"); 

while (fscanf(f, "%s %d-%d-%d %s %s %s %s %s %d %d %s %s\n",
            res.id_res,
            &res.date_ress.j, &res.date_ress.m, &res.date_ress.a,
            res.ty_par,
            res.mp,
            res.se,
            res.desc,
            res.id_p,
            &res.h_d,
            &res.h_f,
            res.mat,
            res.id_citoy 
        )!=EOF)
{
if(strcmp(res.id_res,id_res_aff)==0)
{
strcpy(res.desc,id_serv_aff);
}
  fprintf(f1, "%s %d-%d-%d %s %s %s %s %s %d %d %s %s\n",
            res.id_res,
            res.date_ress.j, res.date_ress.m, res.date_ress.a,
            res.ty_par,
            res.mp,
            res.se,
            res.desc,
            res.id_p,
            res.h_d,
            res.h_f,
            res.mat,
            res.id_citoy 
        );

}

        fclose(f);
fclose(f1);
remove("reservations.txt");
rename("t_res.txt","reservations.txt");
    








}



































////////////////////////////////////////////////////////////////////////////////citoyen_amine///////




void ajout_citoyen(citoyen1 cit,char *citoyens) {
    FILE *f = fopen(citoyens, "a+"); 
  

   
 fprintf(f, "%s %s %s %s %s %s %d %s %s\n", 
            cit.id, 
            cit.n, 
            cit.p, 
            cit.email, 
            cit.pass, 
            cit.sexe, 
            cit.age, 
            cit.ville, 
            cit.notif);

    fclose(f); 
}



int verify_citoyen(char *citoyens, char *id) {
    int t = 0;
    citoyen1 c;

    FILE *f = fopen(citoyens, "r");
    

    while (fscanf(f, "%s %s %s %s %s %s %d %s %s\n", 
                  c.id, 
                  c.n, 
                  c.p, 
                  c.email, 
                  c.pass, 
                  c.sexe, 
                  &c.age, 
                  c.ville, 
                  c.notif) != EOF) {
        if (strcmp(id, c.id) == 0) {
            t = 1;
            break;
        }
    }

    fclose(f);
    return t;
}

void not_citoyen(char msg[],int t[])
{
char s1[]="email";
char s2[]="phone";
if(t[0]==1)
{

strcpy(msg,s1);
}
if(t[1]==1)
{

strcpy(msg,s2);
}

}



//reservation/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



#include <time.h>

void generateRandomString(char* result) {
    const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789"; 
    size_t charsetSize = sizeof(charset) - 1;

    static int seeded = 0; 
    if (!seeded) {
        srand(time(NULL));
        seeded = 1;
    }

    for (int i = 0; i < 4; i++) {
        result[i] = charset[rand() % charsetSize];
    }
    result[4] = '\0';
}

void ajout_reservation(char *ff, reservation1 res) {
    FILE* f = fopen(ff, "a"); 

    if (f != NULL) {
        fprintf(f, "%s %d-%d-%d %s %s %s %s %s %d %d %s %s\n",
            res.id_res,
            res.date_ress.j, res.date_ress.m, res.date_ress.a,
            res.ty_par,
            res.mp,
            res.se,
            res.desc,
            res.id_p,
            res.h_d,
            res.h_f,
            res.mat,
            res.id_citoy 
        );

        fclose(f);
    } else {
        perror("Error opening file");
    }
}



void find_res(reservation1 *res, char x[])
{
    FILE *f = fopen("reservations.txt", "r"); 
    if (f == NULL) 
    {
        printf("Erreur : Impossible d'ouvrir le fichier reservations.txt\n");
        return;
    }

    
    while (fscanf(f, "%s %d-%d-%d %s %s %s %s %s %d %d %s %s\n",
                  res->id_res,
                  &res->date_ress.j, &res->date_ress.m, &res->date_ress.a,
                  res->ty_par,
                  res->mp,
                  res->se,
                  res->desc,
                  res->id_p,
                  &res->h_d,
                  &res->h_f,
                  res->mat,
                  res->id_citoy) != EOF)
    {
        if (strcmp(x, res->id_res) == 0) 
        {
            break; 
        }
    }

    fclose(f); 
}

void modify_reservation(reservation1 res) 
{
    FILE *f_in = fopen("reservations.txt", "r");
    FILE *f_out = fopen("reservations_tmp.txt", "w"); 

    if (f_in == NULL || f_out == NULL) 
    {
        printf("Erreur : Impossible d'ouvrir les fichiers\n");
        return;
    }

    reservation1 current;

   
    while (fscanf(f_in, "%s %d-%d-%d %s %s %s %s %s %d %d %s %s\n",
                  current.id_res,
                  &current.date_ress.j, &current.date_ress.m, &current.date_ress.a,
                  current.ty_par,
                  current.mp,
                  current.se,
                  current.desc,
                  current.id_p,
                  &current.h_d,
                  &current.h_f,
                  current.mat,
                  current.id_citoy) != EOF)
    {
        
        if (strcmp(res.id_res, current.id_res) == 0) 
        {
            fprintf(f_out, "%s %d-%d-%d %s %s %s %s %s %d %d %s %s\n",
                    res.id_res,
                    res.date_ress.j, res.date_ress.m, res.date_ress.a,
                    res.ty_par,
                    res.mp,
                    res.se,
                    res.desc,
                    res.id_p,
                    res.h_d,
                    res.h_f,
                    res.mat,
                    res.id_citoy);
        }
        else 
        {
            
            fprintf(f_out, "%s %d-%d-%d %s %s %s %s %s %d %d %s %s\n",
                    current.id_res,
                    current.date_ress.j, current.date_ress.m, current.date_ress.a,
                    current.ty_par,
                    current.mp,
                    current.se,
                    current.desc,
                    current.id_p,
                    current.h_d,
                    current.h_f,
                    current.mat,
                    current.id_citoy);
        }
    }

    fclose(f_in);
    fclose(f_out);

    
    remove("reservations.txt");
    rename("reservations_tmp.txt", "reservations.txt");
}

void delete_reservation(char id_to_delete[])
{
    FILE *f_in = fopen("reservations.txt", "r");
    FILE *f_out = fopen("reservations_tmp.txt", "w");

    if (f_in == NULL || f_out == NULL)
        return;

    reservation1 current;

    while (fscanf(f_in, "%s %d-%d-%d %s %s %s %s %s %d %d %s %s\n",
                  current.id_res,
                  &current.date_ress.j, &current.date_ress.m, &current.date_ress.a,
                  current.ty_par,
                  current.mp,
                  current.se,
                  current.desc,
                  current.id_p,
                  &current.h_d,
                  &current.h_f,
                  current.mat,
                  current.id_citoy) != EOF)
    {
        if (strcmp(id_to_delete, current.id_res) != 0)
        {
            fprintf(f_out, "%s %d-%d-%d %s %s %s %s %s %d %d %s %s\n",
                    current.id_res,
                    current.date_ress.j, current.date_ress.m, current.date_ress.a,
                    current.ty_par,
                    current.mp,
                    current.se,
                    current.desc,
                    current.id_p,
                    current.h_d,
                    current.h_f,
                    current.mat,
                    current.id_citoy);
        }
    }

    fclose(f_in);
    fclose(f_out);
    remove("reservations.txt");
    rename("reservations_tmp.txt", "reservations.txt");
}


void afficher_reservation(GtkWidget *liste)
{
    enum {
        ID_RESERV,
        DATE_RESERV,
        TYPE_PARKING,
        MODE_PAIEMENT,
        SERVICE,
        DESCRIPTION,
        ID_PERSONNE,
        HEURE_DEBUT,
        HEURE_FIN,
        MATRICULE,
        ID_CITOYEN,
        COLUMNS
    };

    GtkCellRenderer *renderer;
    GtkTreeViewColumn *column;
    GtkTreeIter iter;
    GtkListStore *store;
    char id_res[50];
    char date_res[20];
    char ty_par[20];
    char mp[20];
    char se[20];
    char desc[50];
    char id_p[50];
    char h_d[10];
    char h_f[10];
    char mat[50];
    char id_citoy[50];
    FILE *f;

    store = GTK_LIST_STORE(gtk_tree_view_get_model(GTK_TREE_VIEW(liste)));

    if (store == NULL)
    {
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("ID Reservation", renderer, "text", ID_RESERV, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Date Reservation", renderer, "text", DATE_RESERV, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Type Parking", renderer, "text", TYPE_PARKING, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Mode Paiement", renderer, "text", MODE_PAIEMENT, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Service", renderer, "text", SERVICE, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Description", renderer, "text", DESCRIPTION, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("ID Personne", renderer, "text", ID_PERSONNE, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Heure Début", renderer, "text", HEURE_DEBUT, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Heure Fin", renderer, "text", HEURE_FIN, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Matricule", renderer, "text", MATRICULE, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("ID Citoyen", renderer, "text", ID_CITOYEN, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);
    }

    store = gtk_list_store_new(COLUMNS, 
        G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, 
        G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
        G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);

    f = fopen("reservations.txt", "r");
    if (f == NULL)
    {
        return;
    }
    else
    {
        while (fscanf(f, "%s %s %s %s %s %s %s %s %s %s %s",
                      id_res, date_res, ty_par, mp, se, desc, id_p, 
                      h_d, h_f, mat, id_citoy) != EOF)
        {
            gtk_list_store_append(store, &iter);
            gtk_list_store_set(store, &iter,
                ID_RESERV, id_res,
                DATE_RESERV, date_res,
                TYPE_PARKING, ty_par,
                MODE_PAIEMENT, mp,
                SERVICE, se,
                DESCRIPTION, desc,
                ID_PERSONNE, id_p,
                HEURE_DEBUT, h_d,
                HEURE_FIN, h_f,
                MATRICULE, mat,
                ID_CITOYEN, id_citoy,
                -1);
        }
        fclose(f);

        gtk_tree_view_set_model(GTK_TREE_VIEW(liste), GTK_TREE_MODEL(store));
        g_object_unref(store);
    }
}




#include <stdio.h>
#include <stdlib.h>
#include <string.h>



// Function to order the file parkings.txt by 'pla' in descending order
void order_parkings()
{
    FILE *f = fopen("parkings.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (f == NULL || temp == NULL)
    {
        printf("Error: Could not open files.\n");
        return;
    }

    parking1 parkings[100];
    int count = 0;

    // Read parking data into an array
    while (fscanf(f, "%s %d %s %s %s %s", 
            parkings[count].id_p, 
            &parkings[count].pla, 
            parkings[count].prix, 
            parkings[count].add, 
            parkings[count].hor, 
            parkings[count].type) != EOF)
    {
        count++;
    }
    fclose(f);

    // Sort the array by 'pla' in descending order
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            if (parkings[i].pla < parkings[j].pla)
            {
                parking1 temp = parkings[i];
                parkings[i] = parkings[j];
                parkings[j] = temp;
            }
        }
    }

    // Write the sorted data to the temporary file
    for (int i = 0; i < count; i++)
    {
        fprintf(temp, "%s %d %s %s %s %s\n", 
                parkings[i].id_p, 
                parkings[i].pla, 
                parkings[i].prix, 
                parkings[i].add, 
                parkings[i].hor, 
                parkings[i].type);
    }
    fclose(temp);

    // Replace the original file with the sorted file
    remove("parkings.txt");
    rename("temp.txt", "parkings.txt");

    printf("File has been ordered by 'pla' in descending order.\n");
}





































//parkingggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggg



void ajouter_parking(parking1 pxx)
{
    FILE *f = fopen("parkings.txt", "a");
 


   
    fprintf(f, "%s %d %s %s %s %s\n", pxx.id_p, pxx.pla, pxx.prix, pxx.add, pxx.hor, pxx.type);
    fclose(f);
}

void chercher_parking(char id[], parking1 *pxx)
{
    FILE *file = fopen("parkings.txt", "r");
    if (file == NULL)
    {
        printf("Error opening file.\n");
        return;
    }

    parking1 temp;
    while (fscanf(file, "%s %d %s %s %s %s\n", temp.id_p, &temp.pla, temp.prix, temp.add, temp.hor, temp.type) != EOF)
    {
        if (strcmp(temp.id_p, id) == 0)
        {
            
            strcpy(pxx->id_p, temp.id_p);
            pxx->pla = temp.pla;
            strcpy(pxx->prix, temp.prix);
            strcpy(pxx->add, temp.add);
            strcpy(pxx->hor, temp.hor);
            strcpy(pxx->type, temp.type);
            fclose(file);
            return;
        }
    }

    
    strcpy(pxx->id_p, "");
    fclose(file);
}

void modify_parking(parking1 pxx) 
{
    FILE *f_in = fopen("parkings.txt", "r");
    FILE *f_out = fopen("parkings_tmp.txt", "w");

    if (f_in == NULL || f_out == NULL)
    {
        printf("Erreur : Impossible d'ouvrir les fichiers\n");
        return;
    }

    parking1 current;

    
    while (fscanf(f_in, "%s %d %s %s %s %s\n",
                  current.id_p, &current.pla, current.prix, current.add, current.hor, current.type) != EOF)
    {
       
        if (strcmp(pxx.id_p, current.id_p) == 0)
        {
            
            fprintf(f_out, "%s %d %s %s %s %s\n",
                    pxx.id_p, pxx.pla, pxx.prix, pxx.add, pxx.hor, pxx.type);
        }
        else 
        {
            
            fprintf(f_out, "%s %d %s %s %s %s\n",
                    current.id_p, current.pla, current.prix, current.add, current.hor, current.type);
        }
    }

    fclose(f_in);
    fclose(f_out);

    
    remove("parkings.txt");
    rename("parkings_tmp.txt", "parkings.txt");
}


void supp_parking(char id_to_delete[]) 
{
    FILE *f_in = fopen("parkings.txt", "r");
    FILE *f_out = fopen("parkings_tmp.txt", "w");

    if (f_in == NULL || f_out == NULL)
    {
        printf("Erreur : Impossible d'ouvrir les fichiers\n");
        return;
    }

    parking1 current;

 
    while (fscanf(f_in, "%s %d %s %s %s %s\n",
                  current.id_p, &current.pla, current.prix, current.add, current.hor, current.type) != EOF)
    {
       
        if (strcmp(id_to_delete, current.id_p) != 0)
        {
            fprintf(f_out, "%s %d %s %s %s %s\n",
                    current.id_p, current.pla, current.prix, current.add, current.hor, current.type);
        }
    }

    fclose(f_in);
    fclose(f_out);

    
    remove("parkings.txt");
    rename("parkings_tmp.txt", "parkings.txt");
}


void afficher_parking(GtkWidget *liste)
{
    enum {
        ID_PARKING,
        PLACES,
        PRIX,
        ADDRESSE,
        HORAIRES,
        TYPE,
        COLUMNS
    };

    GtkCellRenderer *renderer;
    GtkTreeViewColumn *column;
    GtkTreeIter iter;
    GtkListStore *store;
    char id_p[50];
    int pla;
    char prix[20];
    char add[100];
    char hor[20];
    char type[20];
    FILE *f;

    store = GTK_LIST_STORE(gtk_tree_view_get_model(GTK_TREE_VIEW(liste)));

    if (store == NULL)
    {
        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("ID Parking", renderer, "text", ID_PARKING, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Places", renderer, "text", PLACES, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Prix", renderer, "text", PRIX, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Adresse", renderer, "text", ADDRESSE, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Horaires", renderer, "text", HORAIRES, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);

        renderer = gtk_cell_renderer_text_new();
        column = gtk_tree_view_column_new_with_attributes("Type", renderer, "text", TYPE, NULL);
        gtk_tree_view_append_column(GTK_TREE_VIEW(liste), column);
    }

    store = gtk_list_store_new(COLUMNS,
        G_TYPE_STRING, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING,
        G_TYPE_STRING, G_TYPE_STRING);

    f = fopen("parkings.txt", "r");
    if (f == NULL)
    {
        return;
    }
    else
    {
        while (fscanf(f, "%s %d %s %s %s %s\n",
                      id_p, &pla, prix, add, hor, type) != EOF)
        {
            gtk_list_store_append(store, &iter);
            gtk_list_store_set(store, &iter,
                ID_PARKING, id_p,
                PLACES, pla,
                PRIX, prix,
                ADDRESSE, add,
                HORAIRES, hor,
                TYPE, type,
                -1);
        }
        fclose(f);

        gtk_tree_view_set_model(GTK_TREE_VIEW(liste), GTK_TREE_MODEL(store));
        g_object_unref(store);
    }
}

void tache_p(char id_p[],char id_agent[])
{

int x;

    FILE *f = fopen("agents.txt", "r+");  
    if (f == NULL) {
        printf("Error\n");
        return;
    }
    FILE *f1 = fopen("temp_agents.txt", "w+");
    if (f1 == NULL) {
        printf("Error\n");
        fclose(f);
        return;
    }

    agent temp_agent;
fflush(stdin);
    while (fscanf(f, "%s %s %s %s %s %s %s %s %s %s %d-%d-%d", 
                  temp_agent.id_agent, 
                  temp_agent.nom_agent, 
                  temp_agent.prenom_agent, 
                  temp_agent.sexe_agent, 
                  temp_agent.sal_agent, 
                  temp_agent.type_contact, 
                  temp_agent.contact, 
                  temp_agent.moyen_agent, 
                  temp_agent.park, 
                  temp_agent.fonction_agent, 
                  &temp_agent.date_agent.j, 
                  &temp_agent.date_agent.m, 
                  &temp_agent.date_agent.a) != EOF) 
    {
        if (strcmp(id_agent, temp_agent.id_agent) == 0) {
            
          strcpy(temp_agent.park,id_p);
        }
        
       
        fprintf(f1, "%s %s %s %s %s %s %s %s %s %s %d-%d-%d\n", 
                temp_agent.id_agent, temp_agent.nom_agent, temp_agent.prenom_agent, 
                temp_agent.sexe_agent, temp_agent.sal_agent, temp_agent.type_contact, 
                temp_agent.contact, temp_agent.moyen_agent, temp_agent.park, 
                temp_agent.fonction_agent, temp_agent.date_agent.j, 
                temp_agent.date_agent.m, temp_agent.date_agent.a);
    }

    fclose(f);
    fclose(f1);
    
    
    remove("agents.txt");
    rename("temp_agents.txt", "agents.txt");







}














		
		
