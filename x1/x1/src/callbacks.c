#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <gtk/gtk.h>
#include <string.h>
#include "callbacks.h"
#include "interface.h"
#include "support.h"
#include "fonction.h"
#include "citoyen.h"
#include<math.h>
#include<time.h>

char logged_in_citoyen_id[20] = ""; // Initially empty
int choix=1;
int choix1[]={0,0,0};
int choixx;
int choix2[]={0,0,0};
int notifc[]={0,0};
int citoyen_cb[]={0,0};
char real_login[100];
char incolor[100];
int rb_res=1;
int cb_res=0;
int w=1,z=1;
int hai=0;
int hai1=1;
//agent///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void on_ajout_agent_b_clicked(GtkWidget *button, gpointer user_data) {
    GtkWidget *id_agent_e;
    GtkWidget *nom_agent_e;
    GtkWidget *prenom_agent_e;
    GtkWidget *contact_agent_e;
    GtkWidget *fonction_agent_e;
    GtkWidget *sal_agent_e;
    GtkWidget *not;
    GtkWidget *not_l;
    GtkWidget *type_agent_c;
    GtkWidget *jour_agent_sb;
    GtkWidget *mois_agent_sb;
    GtkWidget *year_agent_sb;

    GdkColor red_color;
    GdkColor white_color;
    gboolean is_valid = TRUE;

    agent a;
    char res1[200] = "<span foreground='red' font_weight='bold'>L'id déjà existe</span>";
    char res2[200] = "<span foreground='green' font_weight='bold'>Agent ajouté avec succès</span>";

    
    gdk_color_parse("red", &red_color);
    gdk_color_parse("white", &white_color);

    id_agent_e = lookup_widget(button, "id_agent_e");
    nom_agent_e = lookup_widget(button, "nom_agent_e");
    prenom_agent_e = lookup_widget(button, "prenom_agent_e");
    contact_agent_e = lookup_widget(button, "contact_agent_e");
    fonction_agent_e = lookup_widget(button, "fonction_agent_e");
    sal_agent_e = lookup_widget(button, "sal_agent_e");
    type_agent_c = lookup_widget(button, "type_agent_c");
    jour_agent_sb = lookup_widget(button, "jour_agent_sb");
    mois_agent_sb = lookup_widget(button, "mois_agent_sb");
    year_agent_sb = lookup_widget(button, "year_agent_sb");

   
    if (strlen(gtk_entry_get_text(GTK_ENTRY(id_agent_e))) == 0) {
        gtk_widget_modify_bg(id_agent_e, GTK_STATE_NORMAL, &red_color);
        is_valid = FALSE;
    } else {
        gtk_widget_modify_bg(id_agent_e, GTK_STATE_NORMAL, &white_color);
    }

    if (strlen(gtk_entry_get_text(GTK_ENTRY(nom_agent_e))) == 0) {
        gtk_widget_modify_bg(nom_agent_e, GTK_STATE_NORMAL, &red_color);
        is_valid = FALSE;
    } else {
        gtk_widget_modify_bg(nom_agent_e, GTK_STATE_NORMAL, &white_color);
    }

    if (strlen(gtk_entry_get_text(GTK_ENTRY(prenom_agent_e))) == 0) {
        gtk_widget_modify_bg(prenom_agent_e, GTK_STATE_NORMAL, &red_color);
        is_valid = FALSE;
    } else {
        gtk_widget_modify_bg(prenom_agent_e, GTK_STATE_NORMAL, &white_color);
    }

    if (strlen(gtk_entry_get_text(GTK_ENTRY(contact_agent_e))) == 0) {
        gtk_widget_modify_bg(contact_agent_e, GTK_STATE_NORMAL, &red_color);
        is_valid = FALSE;
    } else {
        gtk_widget_modify_bg(contact_agent_e, GTK_STATE_NORMAL, &white_color);
    }

    if (strlen(gtk_entry_get_text(GTK_ENTRY(fonction_agent_e))) == 0) {
        gtk_widget_modify_bg(fonction_agent_e, GTK_STATE_NORMAL, &red_color);
        is_valid = FALSE;
    } else {
        gtk_widget_modify_bg(fonction_agent_e, GTK_STATE_NORMAL, &white_color);
    }

    if (strlen(gtk_entry_get_text(GTK_ENTRY(sal_agent_e))) == 0) {
        gtk_widget_modify_bg(sal_agent_e, GTK_STATE_NORMAL, &red_color);
        is_valid = FALSE;
    } else {
        gtk_widget_modify_bg(sal_agent_e, GTK_STATE_NORMAL, &white_color);
    }

    
    if (!is_valid) {
        return;
    }

   
    strcpy(a.id_agent, gtk_entry_get_text(GTK_ENTRY(id_agent_e)));
    strcpy(a.nom_agent, gtk_entry_get_text(GTK_ENTRY(nom_agent_e)));
    strcpy(a.prenom_agent, gtk_entry_get_text(GTK_ENTRY(prenom_agent_e)));
    strcpy(a.contact, gtk_entry_get_text(GTK_ENTRY(contact_agent_e)));
    strcpy(a.fonction_agent, gtk_entry_get_text(GTK_ENTRY(fonction_agent_e)));
    strcpy(a.sal_agent, gtk_entry_get_text(GTK_ENTRY(sal_agent_e)));
    sexe(a.sexe_agent, choix);
    moyen(a.moyen_agent, choix1);
    strcpy(a.type_contact, gtk_combo_box_get_active_text(GTK_COMBO_BOX(type_agent_c)));
    a.date_agent.j = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(jour_agent_sb));
    a.date_agent.m = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(mois_agent_sb));
    a.date_agent.a = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(year_agent_sb));

    int veri = verify("agents.txt", a.id_agent);

    not = create_not();
    not_l = lookup_widget(not, "not_l");

    if (veri == 0) {
        ajout("agents.txt", a);
        gtk_label_set_markup(GTK_LABEL(not_l), res2);
    } else {
        gtk_label_set_markup(GTK_LABEL(not_l), res1);
    }

    gtk_dialog_run(GTK_DIALOG(not));
    gtk_widget_destroy(not);
}




void on_mod_agent_b_clicked(GtkWidget *button, gpointer user_data) {
    GtkWidget *chercher_agent_e;
    GtkWidget *nom_agent_mod_e;
    GtkWidget *prenom_agent_mod_e;
    GtkWidget *contact_agent_mod_e;
    GtkWidget *fonction_agent_mod_e;
    GtkWidget *salaire_agent_mod_e;
    GtkWidget *not;
    GtkWidget *not_l;
    GtkWidget *type_agent_mod_c;
    GtkWidget *jour_agent_mod_sb;
    GtkWidget *mois_agent_mod_sb;
    GtkWidget *year_agent_mod_sb;

    agent a;
    char res2[200] = "<span foreground='green' font_weight='bold'>Modification avec succès</span>";
    
    chercher_agent_e = lookup_widget(button, "chercher_agent_e");
    nom_agent_mod_e = lookup_widget(button, "nom_agent_mod_e");
    prenom_agent_mod_e = lookup_widget(button, "prenom_agent_mod_e");
    contact_agent_mod_e = lookup_widget(button, "contact_agent_mod_e");
    fonction_agent_mod_e = lookup_widget(button, "fonction_agent_mod_e");
    salaire_agent_mod_e = lookup_widget(button, "salaire_agent_mod_e");
    type_agent_mod_c = lookup_widget(button, "type_agent_mod_c");
    jour_agent_mod_sb = lookup_widget(button, "jour_agent_mod_sb");
    mois_agent_mod_sb = lookup_widget(button, "mois_agent_mod_sb");
    year_agent_mod_sb = lookup_widget(button, "year_agent_mod_sb");

    strcpy(a.id_agent, gtk_entry_get_text(GTK_ENTRY(chercher_agent_e)));
    strcpy(a.nom_agent, gtk_entry_get_text(GTK_ENTRY(nom_agent_mod_e)));
    strcpy(a.prenom_agent, gtk_entry_get_text(GTK_ENTRY(prenom_agent_mod_e)));
    strcpy(a.contact, gtk_entry_get_text(GTK_ENTRY(contact_agent_mod_e)));
    strcpy(a.fonction_agent, gtk_entry_get_text(GTK_ENTRY(fonction_agent_mod_e)));
    strcpy(a.sal_agent, gtk_entry_get_text(GTK_ENTRY(salaire_agent_mod_e)));
    sexe(a.sexe_agent, choix);
    moyen(a.moyen_agent, choix1);
    strcpy(a.type_contact, gtk_combo_box_get_active_text(GTK_COMBO_BOX(type_agent_mod_c)));
    a.date_agent.j = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(jour_agent_mod_sb));
    a.date_agent.m = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(mois_agent_mod_sb));
    a.date_agent.a = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(year_agent_mod_sb));

    mod_agent("agents.txt", "temp_agents.txt", a.id_agent, &a);

    
    not = create_not();
    not_l = lookup_widget(not, "not_l");
    gtk_label_set_markup(GTK_LABEL(not_l), res2);
    gtk_dialog_run(GTK_DIALOG(not));
    gtk_widget_destroy(not);
}




void
on_chercher_agent_b_clicked            (GtkWidget       *button,
                                        gpointer         user_data)
{
	GtkWidget *chercher_agent_e , *chercher_agent_res;
	
	GtkWidget *nom_agent_mod_e;
	GtkWidget *prenom_agent_mod_e;
	GtkWidget *contact_agent_mod_e;
	GtkWidget *fonction_agent_mod_e;
	GtkWidget *salaire_agent_mod_e;
	
	GtkWidget * type_agent_mod_c;
	GtkWidget * jour_agent_mod_sb;
	GtkWidget * mois_agent_mod_sb;
	GtkWidget * year_agent_mod_sb;
	GtkWidget *mod_voiture_agent_cb;
	GtkWidget *moto_agent_mod_cb;
	GtkWidget *aucun_agent_mod_cb;
	GtkWidget *mod_agent_male;
	GtkWidget *mod_agent_female;	
	GtkWidget *not_l;
	GtkWidget*not;



int veri=0;
    agent a;
    char res1[200] = "<span foreground='red' font_weight='bold'>L'id n'existe pas</span>";
    char res2[200] = "<span foreground='green' font_weight='bold'>Agent Trouvé</span>";
	char x [20];
	

	chercher_agent_e = lookup_widget(button, "chercher_agent_e");
    	nom_agent_mod_e = lookup_widget(button, "nom_agent_mod_e");
    	prenom_agent_mod_e = lookup_widget(button, "prenom_agent_mod_e");
    	contact_agent_mod_e = lookup_widget(button, "contact_agent_mod_e");
    	fonction_agent_mod_e = lookup_widget(button, "fonction_agent_mod_e");
    	salaire_agent_mod_e = lookup_widget(button, "salaire_agent_mod_e");
    	chercher_agent_res = lookup_widget(button, "chercher_agent_res");
	type_agent_mod_c = lookup_widget(button,"type_agent_mod_c");
	
	jour_agent_mod_sb = lookup_widget(button,"jour_agent_mod_sb");
	mois_agent_mod_sb = lookup_widget(button,"mois_agent_mod_sb");
	year_agent_mod_sb = lookup_widget(button,"year_agent_mod_sb");
	
	mod_agent_male = lookup_widget(button, "mod_agent_male");
	mod_agent_female = lookup_widget(button, "mod_agent_female");


	mod_voiture_agent_cb=lookup_widget(button, "mod_voiture_agent_cb");
	moto_agent_mod_cb=lookup_widget(button, "moto_agent_mod_cb");
	aucun_agent_mod_cb=lookup_widget(button, "aucun_agent_mod_cb");


	strcpy(x, gtk_entry_get_text(GTK_ENTRY(chercher_agent_e)));


veri=verify("agents.txt", x);
not = create_not();
not_l = lookup_widget(not, "not_l");
if (veri==0)
{
gtk_label_set_markup(GTK_LABEL(not_l), res1);
}
	FILE *f = fopen("agents.txt", "r");  
    			if (f == NULL) {
        		printf("erreur \n");
        		return;
    			}
if (veri==1)
{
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
	if(strcmp(x,a.id_agent)==0)
	{
	gtk_entry_set_text(GTK_ENTRY(nom_agent_mod_e), a.nom_agent);
	gtk_entry_set_text(GTK_ENTRY(prenom_agent_mod_e), a.prenom_agent);
	gtk_entry_set_text(GTK_ENTRY(salaire_agent_mod_e), a.sal_agent);
	gtk_entry_set_text(GTK_ENTRY(fonction_agent_mod_e), a.fonction_agent);
	gtk_entry_set_text(GTK_ENTRY(contact_agent_mod_e), a.contact);
	gtk_spin_button_set_value(GTK_SPIN_BUTTON(jour_agent_mod_sb),a.date_agent.j);
	gtk_spin_button_set_value(GTK_SPIN_BUTTON(mois_agent_mod_sb),a.date_agent.m);
	gtk_spin_button_set_value(GTK_SPIN_BUTTON(year_agent_mod_sb),a.date_agent.a);	
	if (strcmp(a.type_contact, "Téléphone") == 0) 
	{
    	gtk_combo_box_set_active(GTK_COMBO_BOX(type_agent_mod_c), 0); 
	} 
	if (strcmp(a.type_contact, "Email") == 0) 
	{
    	gtk_combo_box_set_active(GTK_COMBO_BOX(type_agent_mod_c), 1); 
	}
	
	if (strcmp(a.sexe_agent, "male") == 0) 
	{
    	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(mod_agent_male), TRUE);
	
	} 
	else if (strcmp(a.sexe_agent, "female") == 0) 
	{
    	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(mod_agent_female), TRUE);
	
	}
	
	if (strcmp(a.moyen_agent, "voiture") == 0) 
	{
    	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(mod_voiture_agent_cb), TRUE);
	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(moto_agent_mod_cb), FALSE);
	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(aucun_agent_mod_cb), FALSE);
	
	} 
	if (strcmp(a.moyen_agent, "_moto") == 0) 
	{
    	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(moto_agent_mod_cb), TRUE);
	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(aucun_agent_mod_cb), FALSE);
	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(mod_voiture_agent_cb), FALSE);
	} 
	if (strcmp(a.moyen_agent, "_aucun") == 0) 
	{
    	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(aucun_agent_mod_cb), TRUE);
	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(mod_voiture_agent_cb), FALSE);
	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(moto_agent_mod_cb), FALSE);
	
	}
	if (strcmp(a.moyen_agent, "voiture_moto_aucun") == 0) 
	{
    	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(mod_voiture_agent_cb), TRUE);
	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(moto_agent_mod_cb), TRUE);
	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(aucun_agent_mod_cb), TRUE);
	
	} 
	if (strcmp(a.moyen_agent, "_moto_aucun") == 0) 
	{
    	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(mod_voiture_agent_cb), FALSE);
	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(moto_agent_mod_cb), TRUE);
	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(aucun_agent_mod_cb), TRUE);
	
	}
	
	if (strcmp(a.moyen_agent, "voiture_moto") == 0) 
	{
    	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(mod_voiture_agent_cb), TRUE);
	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(moto_agent_mod_cb), TRUE);
	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(aucun_agent_mod_cb), FALSE);
	
	}
	
	if (strcmp(a.moyen_agent, "voiture_aucun") == 0) 
	{
    	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(mod_voiture_agent_cb), TRUE);
	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(moto_agent_mod_cb), FALSE);
	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(aucun_agent_mod_cb), TRUE);
	
	}
	

	

	 
	}
	
	}


	gtk_label_set_markup(GTK_LABEL(not_l), res2);

	}


 	gtk_dialog_run(GTK_DIALOG(not));
    gtk_widget_destroy(not);
}
















void on_supp_agent_b_clicked(GtkWidget *button, gpointer user_data) {
    char res1[200] = "<span foreground='red' font_weight='bold'>L'ID n'existe pas</span>";
    char res2[200] = "<span foreground='green' font_weight='bold'>Suppression avec succès</span>";
    int t;
    agent a;
    GtkWidget *supp_agent_e;
    GtkWidget *supp_agent_res;
    GtkWidget *not;
    GtkWidget *not_l;
    
    supp_agent_e = lookup_widget(button, "supp_agent_e");
    supp_agent_res = lookup_widget(button, "supp_agent_res");
    
    strcpy(a.id_agent, gtk_entry_get_text(GTK_ENTRY(supp_agent_e)));
    t = verify("agents.txt", a.id_agent);

    if (t == 1) {
        GtkWidget *supp_agent_d;
        supp_agent_d = create_supp_agent_d();
        int response = gtk_dialog_run(GTK_DIALOG(supp_agent_d));

        if (response == GTK_RESPONSE_OK) {
            supp_agent("agents.txt", "temp_agents.txt", a.id_agent);
        }

        gtk_widget_destroy(supp_agent_d);

        not = create_not();  
        not_l = lookup_widget(not, "not_l");  
        gtk_label_set_markup(GTK_LABEL(not_l), res2);  
        gtk_dialog_run(GTK_DIALOG(not));  
        gtk_widget_destroy(not);  
    } else {
        not = create_not();  
        not_l = lookup_widget(not, "not_l");  
        gtk_label_set_markup(GTK_LABEL(not_l), res1);  
        gtk_dialog_run(GTK_DIALOG(not));  
        gtk_widget_destroy(not);  
    }
}




void on_aff_liste_b_clicked(GtkWidget *button, gpointer user_data)
{
GtkWidget *not;
    GtkWidget *not_l;
    GtkWidget *t, *j, *m, *y ,*tache_supp_agent_e;
char res2[200] = "<span foreground='blue' font_weight='bold'>Liste des réservations est Préte</span>";
    int x, yy, z;
char kk[50];

    t = lookup_widget(button, "liste_t");
    j = lookup_widget(button, "liste_jour_sb");
    m = lookup_widget(button, "liste_mois_sb");
    y = lookup_widget(button, "liste_year_sb");
	tache_supp_agent_e=lookup_widget(button,"tache_supp_agent_e");
strcpy(kk,gtk_entry_get_text(GTK_ENTRY(tache_supp_agent_e)));
    x = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(j));
    yy = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(m));
    z = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(y));

    
	afficher_res(t,x,yy,z,kk);
 not = create_not();

    not_l = lookup_widget(not, "not_l");
    gtk_label_set_markup(GTK_LABEL(not_l), res2);
    gtk_dialog_run(GTK_DIALOG(not));
    gtk_widget_destroy(not);
}




void
on_sexe_agent_male_toggled             (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(togglebutton)))
    choix = 1;


}


void
on_sexe_agent_female_toggled           (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(togglebutton)))
    choix = 2;

}


void
on_mod_agent_male_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(togglebutton)))
    choix = 1;

}


void
on_mod_agent_female_toggled            (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(togglebutton)))
    choix = 2;
}


void on_voiture_agent_cb_toggled(GtkToggleButton *togglebutton, gpointer user_data) {
    if (gtk_toggle_button_get_active(togglebutton)) {
        choix1[0] = 1;
    } else {
        choix1[0] = 0;
    }
}

void on_aucun_agent_cb_toggled(GtkToggleButton *togglebutton, gpointer user_data) {
    if (gtk_toggle_button_get_active(togglebutton)) {
        choix1[2] = 1;
    } else {
        choix1[2] = 0;
    }
}

void on_moto_agent_cb_toggled(GtkToggleButton *togglebutton, gpointer user_data) {
    if (gtk_toggle_button_get_active(togglebutton)) {
        choix1[1] = 1;
    } else {
        choix1[1] = 0;
    }
}



void
on_mod_voiture_agent_cb_toggled        (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
	if (gtk_toggle_button_get_active(togglebutton)) {
        choix1[0] = 1;
    } else {
        choix1[0] = 0;
    }

}


void
on_moto_agent_mod_cb_toggled           (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
	if (gtk_toggle_button_get_active(togglebutton)) {
        choix1[1] = 1;
    } else {
        choix1[1] = 0;
    }

}


void
on_aucun_agent_mod_cb_toggled          (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

 if (gtk_toggle_button_get_active(togglebutton)) {
        choix1[2] = 1;
    } else {
        choix1[2] = 0;
    }

}

void
on_aff_b_agent_clicked                 (GtkWidget       *button,
                                        gpointer         user_data)
{
GtkWidget *not;
GtkWidget *not_l;
    
char res2[200] = "<span foreground='blue' font_weight='bold'>La liste d'agent est Préte</span>";
GtkWidget * aff_agent_t;
aff_agent_t = lookup_widget(button, "aff_agent_t");

afficher_agent(aff_agent_t);

not = create_not();
not_l = lookup_widget(not, "not_l");
    gtk_label_set_markup(GTK_LABEL(not_l), res2);
    gtk_dialog_run(GTK_DIALOG(not));
    gtk_widget_destroy(not);

}



void on_aff_agent_t_row_activated(GtkTreeView *treeview,
                                  GtkTreePath *path,
                                  GtkTreeViewColumn *column,
                                  gpointer user_data)
{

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
    GtkTreeIter iter;
    GtkTreeModel *model = gtk_tree_view_get_model(treeview);
    agent selected_agent;  

    
    if (gtk_tree_model_get_iter(model, &iter, path))
    {
        gchar *id_agent, *nom_agent, *prenom_agent, *sexe_agent, *sal_agent, *type_contact;
        gchar *contact, *moyen_agent, *park, *fonction_agent, *date_agent;

        
        gtk_tree_model_get(model, &iter,
                           ID, &id_agent,
                           Nom, &nom_agent,
                           Prenom, &prenom_agent,
                           Sexe, &sexe_agent,
                           Salaire, &sal_agent,
                           Type_contact, &type_contact,
                           Contact, &contact,
                           Moyen_de_transport, &moyen_agent,
                           Parking, &park,
                           Fonction, &fonction_agent,
                           Date_de_naissance, &date_agent,
                           -1);

        
        strcpy(selected_agent.id_agent, id_agent);
        strcpy(selected_agent.nom_agent, nom_agent);
        strcpy(selected_agent.prenom_agent, prenom_agent);
        strcpy(selected_agent.sexe_agent, sexe_agent);
        strcpy(selected_agent.sal_agent, sal_agent);
        strcpy(selected_agent.type_contact, type_contact);
        strcpy(selected_agent.contact, contact);
        strcpy(selected_agent.moyen_agent, moyen_agent);
        strcpy(selected_agent.park, park);
        strcpy(selected_agent.fonction_agent, fonction_agent);

        
        supp_agent("agents.txt", "temp_agents.txt", selected_agent.id_agent);

        
        GtkWidget * aff_agent_t;
aff_agent_t = lookup_widget(GTK_WIDGET(treeview), "aff_agent_t");

afficher_agent(aff_agent_t);

        
        GtkWidget *not;
        GtkWidget *not_l;
        char res[200] = "<span foreground='green' font_weight='bold'>Agent supprimé avec succès</span>";
   not = create_not();
not_l = lookup_widget(not, "not_l");
    gtk_label_set_markup(GTK_LABEL(not_l), res);
    gtk_dialog_run(GTK_DIALOG(not));
    gtk_widget_destroy(not);

        
        g_free(id_agent);
        g_free(nom_agent);
        g_free(prenom_agent);
        g_free(sexe_agent);
        g_free(sal_agent);
        g_free(type_contact);
        g_free(contact);
        g_free(moyen_agent);
        g_free(park);
        g_free(fonction_agent);
        g_free(date_agent);
    }
}




//service///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////










void on_ajouter_service_b_clicked(GtkWidget *button, gpointer user_data) {
    GtkWidget *s_id, *s_ta, *s_a, *s_resultat_l,*s_ty;
    service s;
    int veri=1;
    const char *res1 = "<span foreground='red' font_weight='bold'>L'id déjà existe</span>";
    const char *res2 = "<span foreground='green' font_weight='bold'>Service ajouté avec succès</span>";

    
    s_id = lookup_widget(button, "s_id");
    s_ta = lookup_widget(button, "s_ta");
    s_a = lookup_widget(button, "s_a");
    s_resultat_l = lookup_widget(button, "s_resultat_l");
	s_ty=lookup_widget(button,"s_ty");
    
    strcpy(s.id_service, gtk_entry_get_text(GTK_ENTRY(s_id)));
    strcpy(s.tarif, gtk_entry_get_text(GTK_ENTRY(s_ta)));
    strcpy(s.autres_services, gtk_entry_get_text(GTK_ENTRY(s_a)));
	strcpy(s.type_service, gtk_combo_box_get_active_text(GTK_COMBO_BOX(s_ty)));
    
    //strcpy(s.type_service, "autres");
    //strcpy(s.dispo, "matin");
   // strcpy(s.duree_estime, "1h");
	duree (s.duree_estime,choixx);
	dispo(s.dispo, choix2) ;

    
    veri = verifier_service("services.txt", s.id_service);

    
    if (veri == 0) {
        ajouter_service("services.txt", s);
        gtk_label_set_markup(GTK_LABEL(s_resultat_l), res2);
    } else {
        gtk_label_set_markup(GTK_LABEL(s_resultat_l), res1);
    }
}



void
on_n_cb_toggled                        (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
 if (gtk_toggle_button_get_active(togglebutton)) {
        choix2[2] = 1;
    } else {
        choix2[2] = 0;
    }

}


void
on_m_cb_toggled                        (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
 if (gtk_toggle_button_get_active(togglebutton)) {
        choix2[1] = 1;
    } else {
        choix2[1] = 0;
    }
}


void
on_24_cb_toggled                       (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
 if (gtk_toggle_button_get_active(togglebutton)) {
        choix2[0] = 1;
    } else {
        choix2[0] = 0;
    }

}


void
on_2_rb_toggled                        (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(togglebutton)))
    choixx = 3;
}


void
on_1_rb_toggled                        (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(togglebutton)))
    choixx = 2;
}


void
on_30_rb_toggled                       (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(togglebutton)))
    choixx = 1;
}


void on_modifier_service_b_clicked(GtkWidget *button, gpointer user_data) {
    GtkWidget *ms_id = lookup_widget(button, "ms_id");
    GtkWidget *ms_a = lookup_widget(button, "ms_a");
    GtkWidget *ms_ty = lookup_widget(button, "ms_ty");
    GtkWidget *ms_ta = lookup_widget(button, "ms_ta");
    GtkWidget *ms_res1 = lookup_widget(button, "ms_res1");

    GtkWidget *ms_30 = lookup_widget(button, "ms_30");
    GtkWidget *ms_1 = lookup_widget(button, "ms_1");
    GtkWidget *ms_2 = lookup_widget(button, "ms_2");

    GtkWidget *ms_24 = lookup_widget(button, "ms_24");
    GtkWidget *ms_m = lookup_widget(button, "ms_m");
    GtkWidget *ms_n = lookup_widget(button, "ms_n");

    service s;
    char res1[200] = "<span foreground='red' font_weight='bold'>L'id n'existe pas</span>";
    char res2[200] = "<span foreground='green' font_weight='bold'>Service modifié avec succès</span>";
    char x[50];

    strcpy(x, gtk_entry_get_text(GTK_ENTRY(ms_id)));
    strcpy(s.id_service, x);
    strcpy(s.autres_services, gtk_entry_get_text(GTK_ENTRY(ms_a)));
    strcpy(s.tarif, gtk_entry_get_text(GTK_ENTRY(ms_ta)));

    strcpy(s.type_service, gtk_combo_box_get_active_text(GTK_COMBO_BOX(ms_ty)));

    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(ms_30))) {
        strcpy(s.duree_estime, "30Min");
    } else if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(ms_1))) {
        strcpy(s.duree_estime, "1H");
    } else if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(ms_2))) {
        strcpy(s.duree_estime, "2H");
    }

    strcpy(s.dispo, "");
    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(ms_24))) {
        strcat(s.dispo, "24_H");
    }
    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(ms_m))) {
        if (strlen(s.dispo) > 0) strcat(s.dispo, "_");
        strcat(s.dispo, "matin");
    }
    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(ms_n))) {
        if (strlen(s.dispo) > 0) strcat(s.dispo, "_");
        strcat(s.dispo, "nuit");
    }

    int veri = verifier_service("services.txt", s.id_service);
    if (veri == 0) {
        gtk_label_set_markup(GTK_LABEL(ms_res1), res1);
    } else {
        mod_service("services.txt", "temp_services.txt", s.id_service, &s);
        gtk_label_set_markup(GTK_LABEL(ms_res1), res2);
    }
}


void on_chercher_service_b_clicked(GtkWidget *button, gpointer user_data) {
    GtkWidget *ms_id, *ms_a, *ms_ty, *ms_ta;
    GtkWidget *ms_30, *ms_1, *ms_2;
    GtkWidget *ms_24, *ms_m, *ms_n;
    GtkWidget *ms_res1;

    service s;
    int veri = 0;
    char res1[200] = "<span foreground='red' font_weight='bold'>L'id n'existe pas</span>";
    char res2[200] = "<span foreground='green' font_weight='bold'>Service trouvé</span>";
    char chercher_id[50];

    
    ms_id = lookup_widget(button, "ms_id");
    ms_a = lookup_widget(button, "ms_a");
    ms_ty = lookup_widget(button, "ms_ty");
    ms_ta = lookup_widget(button, "ms_ta");
    ms_30 = lookup_widget(button, "ms_30");
    ms_1 = lookup_widget(button, "ms_1");
    ms_2 = lookup_widget(button, "ms_2");
    ms_24 = lookup_widget(button, "ms_24");
    ms_m = lookup_widget(button, "ms_m");
    ms_n = lookup_widget(button, "ms_n");
    ms_res1 = lookup_widget(button, "ms_res1");

   
    strcpy(chercher_id, gtk_entry_get_text(GTK_ENTRY(ms_id)));

   
    veri = verifier_service("services.txt", chercher_id);

    if (veri == 0) {
        gtk_label_set_markup(GTK_LABEL(ms_res1), res1);
        return;
    }

 
    FILE *f = fopen("services.txt", "r");
    if (f == NULL) {
        printf("Erreur \n");
        return;
    }

    while (fscanf(f, "%s %s %s %s %s %s", s.id_service, s.tarif, s.type_service, s.autres_services, s.dispo, s.duree_estime) != EOF) {
        if (strcmp(chercher_id, s.id_service) == 0) {
           
            gtk_entry_set_text(GTK_ENTRY(ms_id), s.id_service);
            gtk_entry_set_text(GTK_ENTRY(ms_a), s.autres_services);
            gtk_spin_button_set_value(GTK_SPIN_BUTTON(ms_ta), atof(s.tarif));

        
            if (strcmp(s.type_service, "zone_A") == 0) {
                gtk_combo_box_set_active(GTK_COMBO_BOX(ms_ty), 0);
            } else if (strcmp(s.type_service, "zone_B") == 0) {
                gtk_combo_box_set_active(GTK_COMBO_BOX(ms_ty), 1);
            } else if (strcmp(s.type_service, "zone_C") == 0) {
                gtk_combo_box_set_active(GTK_COMBO_BOX(ms_ty), 2);
            } else if (strcmp(s.type_service, "zone_D") == 0) {
                gtk_combo_box_set_active(GTK_COMBO_BOX(ms_ty), 3);
            }
	else if (strcmp(s.type_service, "zone_E") == 0) {
                gtk_combo_box_set_active(GTK_COMBO_BOX(ms_ty), 4);
            }

     
            if (strcmp(s.duree_estime, "30Min") == 0) {
                gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_30), TRUE);
            } else if (strcmp(s.duree_estime, "1H") == 0) {
                gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_1), TRUE);
            } else if (strcmp(s.duree_estime, "2H") == 0) {
                gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_2), TRUE);
            }

            if (strcmp(s.dispo, "24_H") == 0) {
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_24), TRUE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_m), FALSE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_n), FALSE);
} 
else if (strcmp(s.dispo, "matin") == 0) {
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_24), FALSE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_m), TRUE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_n), FALSE);
} 
else if (strcmp(s.dispo, "nuit") == 0) {
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_24), FALSE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_m), FALSE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_n), TRUE);
} 
else if (strcmp(s.dispo, "24_H_matin") == 0) {
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_24), TRUE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_m), TRUE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_n), FALSE);
} 
else if (strcmp(s.dispo, "24_H_nuit") == 0) {
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_24), TRUE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_m), FALSE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_n), TRUE);
} 
else if (strcmp(s.dispo, "matin_nuit") == 0) {
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_24), FALSE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_m), TRUE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_n), TRUE);
} 
else if (strcmp(s.dispo, "24_H_matin_nuit") == 0) {
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_24), TRUE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_m), TRUE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_n), TRUE);
} 
else {
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_24), FALSE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_m), FALSE);
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(ms_n), FALSE);
}

            gtk_label_set_markup(GTK_LABEL(ms_res1), res2);
            break;
        }
    }

    fclose(f);
}





void
on_ms_1_toggled                        (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(togglebutton)))
    choixx = 2;

}


void
on_ms_30_toggled                       (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(togglebutton)))
    choixx = 1;

}


void
on_ms_2_toggled                        (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(togglebutton)))
    choixx = 3;

}


void on_supprimer_service_b_clicked(GtkWidget *button, gpointer user_data) {
    char res1[200] = "<span foreground='red' font_weight='bold'>l'id n'existe pas</span>";
    char res2[200] = "<span foreground='green' font_weight='bold'>Suppression avec succès</span>";
    int t;
    service s;
    GtkWidget *supp_service_e;
    GtkWidget *supp_service_res;
	GtkWidget *not;
    GtkWidget *not_l;

    supp_service_e = lookup_widget(button, "ss_id");
    supp_service_res = lookup_widget(button, "ss_res");

    strcpy(s.id_service, gtk_entry_get_text(GTK_ENTRY(supp_service_e)));

    t = verifier_service("services.txt", s.id_service);

    /*if (t == 1) {
	
        supp_service("services.txt", "temp_services.txt", s.id_service);
        gtk_label_set_markup(GTK_LABEL(supp_service_res), res2);
	
	


    } else {
        gtk_label_set_markup(GTK_LABEL(supp_service_res), res1);
    }
*/

 if (t == 1) {
        GtkWidget *supp_agent_d;
        supp_agent_d = create_supp_agent_d();
        int response = gtk_dialog_run(GTK_DIALOG(supp_agent_d));

        if (response == GTK_RESPONSE_OK) {
            supp_service("services.txt", "temp_services.txt", s.id_service);
        }

        gtk_widget_destroy(supp_agent_d);

        not = create_not();  
        not_l = lookup_widget(not, "not_l");  
        gtk_label_set_markup(GTK_LABEL(not_l), res2);  
        gtk_dialog_run(GTK_DIALOG(not));  
        gtk_widget_destroy(not);  
    } else {
        not = create_not();  
        not_l = lookup_widget(not, "not_l");  
        gtk_label_set_markup(GTK_LABEL(not_l), res1);  
        gtk_dialog_run(GTK_DIALOG(not));  
        gtk_widget_destroy(not);  
    }





}


void
on_ms_24_toggled                       (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if (gtk_toggle_button_get_active(togglebutton)) {
        choix2[0] = 1;
    } else {
        choix2[0] = 0;
    }

}


void
on_ms_m_toggled                        (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if (gtk_toggle_button_get_active(togglebutton)) {
        choix2[1] = 1;
    } else {
        choix2[1] = 0;
    }

}


void
on_ms_n_toggled                        (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if (gtk_toggle_button_get_active(togglebutton)) {
        choix2[2] = 1;
    } else {
        choix2[2] = 0;
    }

}

void
on_aff_serv_anis_clicked               (GtkWidget       *button,
                                        gpointer         user_data)
{
char x[50],y[50];
char mess[200] = "<span foreground='green' font_weight='bold'>Affectation avec succés</span>";
GtkWidget *afs_id , *afs_idres ,*aff_anis ;
afs_id=lookup_widget(button,"afs_id");
afs_idres=lookup_widget(button,"afs_idres");
aff_anis=lookup_widget(button,"aff_anis");
strcpy(x, gtk_entry_get_text(GTK_ENTRY(afs_id)));
strcpy(y, gtk_entry_get_text(GTK_ENTRY(afs_idres)));
affecter_anis(x,y);
gtk_label_set_markup(GTK_LABEL(aff_anis), mess);


}


void
on_aff_serv_clicked                    (GtkWidget       *button,
                                        gpointer         user_data)
{

GtkWidget * as_t;
as_t = lookup_widget(button, "as_t");

afficher_service(as_t);

}

void on_as_t_row_activated(GtkTreeView *treeview,
                           GtkTreePath *path,
                           GtkTreeViewColumn *column,
                           gpointer user_data) 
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



    GtkTreeIter iter;
    GtkTreeModel *model;
    gchar *id_service;

   
    model = gtk_tree_view_get_model(treeview);
    if (gtk_tree_model_get_iter(model, &iter, path)) {
        
        gtk_tree_model_get(model, &iter, 0, &id_service, -1);  

      
        supp_service("services.txt", "temp_services.txt", id_service);

      
        g_free(id_service);

        
        afficher_service(GTK_WIDGET(treeview));
    }
}





//interfaceeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee

void
on_button7_clicked                     (GtkButton       *button,
                                        gpointer         user_data)
{
GtkWidget *agent_w;
agent_w = create_agent_w ();
  gtk_widget_show (agent_w);
}


void
on_button8_clicked                     (GtkButton       *button,
                                        gpointer         user_data)
{
GtkWidget *s_w;
s_w = create_s_w ();
  gtk_widget_show (s_w);


}


void
on_button10_clicked (GtkButton *button, gpointer user_data)
{
    GtkWidget *admin_log_w;
    GtkWidget *set_w;

    
    set_w = gtk_widget_get_toplevel(GTK_WIDGET(button));

    
    admin_log_w = create_admin_log_w();
    gtk_widget_show(admin_log_w);

    
    if (gtk_widget_is_toplevel(set_w))
    {
        gtk_widget_destroy(set_w);
    }
}






void
on_button11_clicked                    (GtkButton       *button,
                                        gpointer         user_data)
{
GtkWidget *set_w;
GtkWidget *sign_log_w;
sign_log_w = create_sign_log_w ();
  gtk_widget_show (sign_log_w);
set_w = gtk_widget_get_toplevel(GTK_WIDGET(button));
gtk_widget_destroy(set_w);
}


void
on_admin_log_b_clicked                 (GtkWidget       *button,
                                        gpointer         user_data)
{
char res1[200] = "<span foreground='green' font_weight='bold'>Welcome</span>";
    char res2[200] = "<span foreground='red' font_weight='bold'>Incorrect</span>";
 GtkWidget *not;
    GtkWidget *not_l;
GtkWidget *admin_log_w;
admin_log_w = gtk_widget_get_toplevel(GTK_WIDGET(button));
char x[50];
char y[20]="281000";
GtkWidget *pass ,*admin ;
pass=lookup_widget(button,"admin_log_e");
strcpy(x, gtk_entry_get_text(GTK_ENTRY(pass)));
not = create_not();
    not_l = lookup_widget(not, "not_l");
if(strcmp(x,y)==0)
{
admin = create_admin ();
gtk_widget_show (admin);
if (gtk_widget_is_toplevel(admin_log_w))
    {
        gtk_widget_destroy(admin_log_w);
    }
gtk_label_set_markup(GTK_LABEL(not_l), res1);
}
else
{
gtk_label_set_markup(GTK_LABEL(not_l), res2);
}
gtk_dialog_run(GTK_DIALOG(not));
    gtk_widget_destroy(not);
}







void
on_real_signup_b_clicked               (GtkButton       *button,
                                        gpointer         user_data)
{
GtkWidget *signup_w;
GtkWidget *sign_log_w;
signup_w = create_signup_w ();
gtk_widget_show (signup_w);
sign_log_w = gtk_widget_get_toplevel(GTK_WIDGET(button));
gtk_widget_destroy(sign_log_w);
}


void
on_real_login_b_clicked                (GtkButton       *button,
                                        gpointer         user_data)
{

GtkWidget *citoyen_login_w;
GtkWidget *sign_log_w;
citoyen_login_w = create_citoyen_login_w ();
  gtk_widget_show (citoyen_login_w);
sign_log_w = gtk_widget_get_toplevel(GTK_WIDGET(button));
gtk_widget_destroy(sign_log_w);

}
void
on_cit_login_b_clicked                 (GtkWidget       *button,
                                        gpointer         user_data)
{
int k=0;
char res1[200] = "<span foreground='red' font_weight='bold'>Info incorrect</span>";
    char res2[200] = "<span foreground='green' font_weight='bold'>Welcome</span>";

citoyen1 c;
GtkWidget *not;
GtkWidget *not_l;
GtkWidget *gestion_citoyen_w;
GtkWidget *citoyen_login_w;

 
not = create_not();
not_l = lookup_widget(not, "not_l");

char x[100],y[100];
GtkWidget *cit_login_email,*cit_login_password;
cit_login_email=lookup_widget(button,"cit_login_email");
cit_login_password=lookup_widget(button,"cit_login_password");
strcpy(x, gtk_entry_get_text(GTK_ENTRY(cit_login_email)));
strcpy(y, gtk_entry_get_text(GTK_ENTRY(cit_login_password)));
FILE *f=fopen("citoyens.txt","r");
while (fscanf(f, "%s %s %s %s %s %s %d %s %s\n", 
           	  c.id, 
                  c.n, 
                  c.p, 
                  c.email, 
                  c.pass, 
                  c.sexe, 
                  &c.age, 
                  c.ville, 
                  c.notif) != EOF)
{
if (strcmp(c.email,x)==0 && strcmp(c.pass,y)==0)
{
k=1;
strcpy(real_login,c.id);
}

}
if (k==1)
{

gtk_label_set_markup(GTK_LABEL(not_l), res2);
gestion_citoyen_w = create_gestion_citoyen_w ();
gtk_widget_show (gestion_citoyen_w);
citoyen_login_w = gtk_widget_get_toplevel(GTK_WIDGET(button));
gtk_widget_destroy(citoyen_login_w);


}
else
{
gtk_label_set_markup(GTK_LABEL(not_l), res1);
}

gtk_dialog_run(GTK_DIALOG(not));
gtk_widget_destroy(not);


}

void
on_ges_compte_b_clicked                (GtkButton       *button,
                                        gpointer         user_data)
{

}


void
on_ges_res_b_clicked                   (GtkButton       *button,
                                        gpointer         user_data)
{
char res3[200] = "<span foreground='green' font_weight='bold'>Welcome citoyen : </span>";
GtkWidget *reserva_welcome_label;


GtkWidget *window1;
window1 = create_window1 ();
reserva_welcome_label = lookup_widget(window1, "reserva_welcome_label");
snprintf(incolor, 100, "<span foreground='green' font_weight='bold'>%s</span>", real_login);
strcat(res3,incolor);
gtk_label_set_markup(GTK_LABEL(reserva_welcome_label), res3);

gtk_widget_show (window1);
}


void
on_ges_avis_b_clicked                  (GtkButton       *button,
                                        gpointer         user_data)
{

}

void
on_button9_clicked                     (GtkButton       *button,
                                        gpointer         user_data)
{
GtkWidget *parking_w;
parking_w = create_parking_w ();
  gtk_widget_show (parking_w);
}






//sign upppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppppp
void
on_c_email_cb_toggled                  (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if (gtk_toggle_button_get_active(togglebutton)) {
        citoyen_cb[0]=1;
    } else {
        citoyen_cb[0]=0;
    }

}


void
on_c_phone_cb_toggled                  (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if (gtk_toggle_button_get_active(togglebutton)) {
        citoyen_cb[1]=1;
    } else {
        citoyen_cb[1]=0;
    }
}


void
on_c_male_rb_toggled                   (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(togglebutton)))
    choix = 1;

}


void
on_c_female_rb_toggled                 (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(togglebutton)))
    choix = 2;
}


void
on_signup_b_clicked                    (GtkWidget       *button,
                                        gpointer         user_data)
{
int o=1;
char res1[200] = "<span foreground='red' font_weight='bold'>L'id déjà existe</span>";
    char res2[200] = "<span foreground='green' font_weight='bold'>Citoyen ajouté avec succès</span>";
citoyen1 cc;
GtkWidget *not;
    GtkWidget *not_l;
GtkWidget *c_id,*c_nom,*c_prenom,*c_email,*c_pass,*c_ville,*c_age;
c_id = lookup_widget(button, "c_id");
c_nom = lookup_widget(button, "c_nom");
c_prenom = lookup_widget(button, "c_prenom");
c_email = lookup_widget(button, "c_email");
c_pass = lookup_widget(button, "c_pass");
c_ville = lookup_widget(button, "c_ville");
c_age = lookup_widget(button, "c_age");


strcpy(cc.id, gtk_entry_get_text(GTK_ENTRY(c_id)));

strcpy(cc.n, gtk_entry_get_text(GTK_ENTRY(c_nom)));

strcpy(cc.p, gtk_entry_get_text(GTK_ENTRY(c_prenom)));

strcpy(cc.email, gtk_entry_get_text(GTK_ENTRY(c_email)));

strcpy(cc.pass, gtk_entry_get_text(GTK_ENTRY(c_pass)));

const gchar *ville_text = gtk_combo_box_get_active_text(GTK_COMBO_BOX(c_ville));
if (ville_text != NULL) {
    strcpy(cc.ville, ville_text);
} else {
    strcpy(cc.ville, "hello");
}


cc.age = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(c_age));

sexe (cc.sexe,choix);

not_citoyen(cc.notif,citoyen_cb);

o=verify_citoyen("citoyens.txt", cc.id);
not = create_not();
    not_l = lookup_widget(not, "not_l");
if (o==0)
{

ajout_citoyen(cc,"citoyens.txt");
gtk_label_set_markup(GTK_LABEL(not_l), res2);
}
else
{
gtk_label_set_markup(GTK_LABEL(not_l), res1);
}

gtk_dialog_run(GTK_DIALOG(not));
    gtk_widget_destroy(not);


}






//Reservationnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnn




void
on_res_s1_toggled                      (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(togglebutton)))
    rb_res = 1;

}


void
on_res_s2_toggled                      (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(togglebutton)))
    rb_res = 2;
}


void
on_res_s3_toggled                      (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(togglebutton)))
    rb_res = 3;
}


void
on_res_cb_toggled                      (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(togglebutton)))
cb_res=1;
else
cb_res=0;
}


void
on_reserver_b_clicked                  (GtkWidget       *button,
                                        gpointer         user_data)
{
char res5[200] = "<span foreground='green' font_weight='bold'>Réservation réussie\nID de réservation est : </span>";
char coloredid[200];
GtkWidget *not;
    GtkWidget *not_l;
not = create_not();
not_l = lookup_widget(not, "not_l");
GtkWidget *reserv_j,*reserv_m,*reserv_y,*res_c,*hd,*hf,*mat,*res_id_p_e,*res_des_e;
reservation1 r1;
reserv_j=lookup_widget(button,"reserv_j");
reserv_m=lookup_widget(button,"reserv_mois");
reserv_y=lookup_widget(button,"reserv_year");
res_c=lookup_widget(button,"res_c");
hd=lookup_widget(button,"spinbutton4");
hf=lookup_widget(button,"spinbutton5");
mat=lookup_widget(button,"entry3");
res_id_p_e=lookup_widget(button,"res_id_p_e");
res_des_e=lookup_widget(button,"res_des_e");


r1.date_ress.j = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(reserv_j));
r1.date_ress.m = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(reserv_m));
r1.date_ress.a = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(reserv_y));

strcpy(r1.mp, gtk_combo_box_get_active_text(GTK_COMBO_BOX(res_c)));
r1.h_d = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(hd));
r1.h_f = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(hf));
strcpy(r1.mat, gtk_entry_get_text(GTK_ENTRY(mat)));
strcpy(r1.id_p, gtk_entry_get_text(GTK_ENTRY(res_id_p_e)));
strcpy(r1.desc, gtk_entry_get_text(GTK_ENTRY(res_des_e)));
if(rb_res==1)
{
strcpy(r1.ty_par, "regular");
}
if(rb_res==2)
{
strcpy(r1.ty_par, "VIP");
}
if(rb_res==3)
{
strcpy(r1.ty_par, "Handicaped");
}

if(cb_res==1)
{
strcpy(r1.se,"oui");
}
if(cb_res==0)
{
strcpy(r1.se,"non");
}
generateRandomString(r1.id_res);
strcpy(r1.id_citoy,real_login);
ajout_reservation("reservations.txt", r1);
snprintf(coloredid, 200, "<span foreground='red' font_weight='bold'>%s</span>", r1.id_res);
strcat(res5,coloredid);
gtk_label_set_markup(GTK_LABEL(not_l), res5);

gtk_dialog_run(GTK_DIALOG(not));
    gtk_widget_destroy(not);





}


void
on_chercher_reserv_b_clicked           (GtkWidget       *button,
                                        gpointer         user_data)
{

char xx[50];
reservation1 res;
GtkWidget *q1,*q2,*q3,*q4,*q5,*q6,*q7,*q8,*q9,*q10;
GtkWidget *x,*y,*z,*qq;
q1=lookup_widget(button,"q1");
q2=lookup_widget(button,"q2");
q3=lookup_widget(button,"q3");
q4=lookup_widget(button,"q4");
q5=lookup_widget(button,"q5");
q6=lookup_widget(button,"q6");
q7=lookup_widget(button,"q7");
q8=lookup_widget(button,"q8");
q9=lookup_widget(button,"q9");
q10=lookup_widget(button,"q10");

qq=lookup_widget(button,"checkbutton2");

x=lookup_widget(button,"radiobutton4");
y=lookup_widget(button,"radiobutton5");
z=lookup_widget(button,"radiobutton6");

strcpy(xx, gtk_entry_get_text(GTK_ENTRY(q1)));
find_res(&res,xx);
gtk_spin_button_set_value(GTK_SPIN_BUTTON(q2),res.date_ress.j);
gtk_spin_button_set_value(GTK_SPIN_BUTTON(q3),res.date_ress.m);
gtk_spin_button_set_value(GTK_SPIN_BUTTON(q4),res.date_ress.a);
gtk_entry_set_text(GTK_ENTRY(q6), res.desc);
gtk_spin_button_set_value(GTK_SPIN_BUTTON(q8),res.h_d);
gtk_spin_button_set_value(GTK_SPIN_BUTTON(q9),res.h_f);
gtk_entry_set_text(GTK_ENTRY(q7), res.id_p);
gtk_entry_set_text(GTK_ENTRY(q10), res.mat);
if (strcmp(res.mp, "cash") == 0) 
	{
    	gtk_combo_box_set_active(GTK_COMBO_BOX(q5), 0); 
	} 
	if (strcmp(res.mp, "credit_card") == 0) 
	{
    	gtk_combo_box_set_active(GTK_COMBO_BOX(q5), 1); 
	}
if (strcmp(res.mp, "mobile_Payment") == 0) 
	{
    	gtk_combo_box_set_active(GTK_COMBO_BOX(q5), 2); 
	}
if (strcmp(res.ty_par, "regular") == 0) 
	{
    	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(x), TRUE);
	
	} 
	else if (strcmp(res.ty_par, "VIP") == 0) 
	{
    	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(y), TRUE);
	
	}
else if (strcmp(res.ty_par, "Handicaped") == 0) 
	{
    	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(z), TRUE);
	
	}
if(strcmp(res.se, "oui") == 0)
{
    	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(qq), TRUE);
	
	}
else if(strcmp(res.se, "non") == 0)
{
    	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(qq), FALSE);
	
	}


}


void on_mod_res_b_clicked(GtkButton *button, gpointer user_data)
{

char res2[200] = "<span foreground='green' font_weight='bold'>Réservation Modifier avec succès</span>";
    reservation1 res;
    GtkWidget *q1, *q2, *q3, *q4, *q5, *q6, *q7, *q8, *q9, *q10;
    GtkWidget *x, *y, *z, *qq,*firas_mod_res;

    
    q1 = lookup_widget(GTK_WIDGET(button), "q1");
    q2 = lookup_widget(GTK_WIDGET(button), "q2");
    q3 = lookup_widget(GTK_WIDGET(button), "q3");
    q4 = lookup_widget(GTK_WIDGET(button), "q4");
    q5 = lookup_widget(GTK_WIDGET(button), "q5");
    q6 = lookup_widget(GTK_WIDGET(button), "q6");
    q7 = lookup_widget(GTK_WIDGET(button), "q7");
    q8 = lookup_widget(GTK_WIDGET(button), "q8");
    q9 = lookup_widget(GTK_WIDGET(button), "q9");
    q10 = lookup_widget(GTK_WIDGET(button), "q10");

    qq = lookup_widget(GTK_WIDGET(button), "checkbutton2");
    x = lookup_widget(GTK_WIDGET(button), "radiobutton4");
    y = lookup_widget(GTK_WIDGET(button), "radiobutton5");
    z = lookup_widget(GTK_WIDGET(button), "radiobutton6");
	firas_mod_res=lookup_widget(GTK_WIDGET(button), "firas_mod_res");




   
    strcpy(res.id_res, gtk_entry_get_text(GTK_ENTRY(q1)));
    res.date_ress.j = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(q2));
    res.date_ress.m = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(q3));
    res.date_ress.a = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(q4));
    strcpy(res.desc, gtk_entry_get_text(GTK_ENTRY(q6)));
    res.h_d = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(q8));
    res.h_f = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(q9));
    strcpy(res.id_p, gtk_entry_get_text(GTK_ENTRY(q7)));
    strcpy(res.mat, gtk_entry_get_text(GTK_ENTRY(q10)));
	strcpy(res.id_citoy,real_login);

   
    int payment_index = gtk_combo_box_get_active(GTK_COMBO_BOX(q5));
    if (payment_index == 0)
        strcpy(res.mp, "cash");
    else if (payment_index == 1)
        strcpy(res.mp, "Credit_card");
    else if (payment_index == 2)
        strcpy(res.mp, "mobile_Payment");

  
    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(x)))
        strcpy(res.ty_par, "regular");
    else if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(y)))
        strcpy(res.ty_par, "VIP");
    else if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(z)))
        strcpy(res.ty_par, "Handicaped");

   
    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(qq)))
        strcpy(res.se, "oui");
    else
        strcpy(res.se, "non");

    
    modify_reservation(res);

    gtk_label_set_markup(GTK_LABEL(firas_mod_res), res2);
}



void
on_radiobutton4_toggled                (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_radiobutton5_toggled                (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_radiobutton6_toggled                (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_checkbutton2_toggled                (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}




void on_supp_reserv_b_clicked(GtkButton *button, gpointer user_data)
{
	char res2[200] = "<span foreground='green' font_weight='bold'>Réservation Supprimmée avec succès</span>";
    GtkWidget *entry8 = lookup_widget(GTK_WIDGET(button), "entry8");
GtkWidget *firas_mod_res1 = lookup_widget(GTK_WIDGET(button), "firas_mod_res1");
    char id_to_delete[50];
    strcpy(id_to_delete, gtk_entry_get_text(GTK_ENTRY(entry8)));

    if (strlen(id_to_delete) > 0)
    {
        delete_reservation(id_to_delete);
    }
	gtk_label_set_markup(GTK_LABEL(firas_mod_res1), res2);
}



void on_aff_reserv_b_clicked(GtkButton *button, gpointer user_data)
{
    GtkWidget *treeview;
    treeview = lookup_widget(GTK_WIDGET(button), "treeview1");
    afficher_reservation(treeview);
}




//cit azizzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzz


void
on_modifier_citoyen_clicked            (GtkButton       *button,
                                        gpointer         user_data)
{
 // Declare widget pointers
    GtkWidget *id_citoyen_m, *nom_citoyen_m, *prenom_citoyen_m, *mdp_citoyen_m, *email_citoyen_m;
    GtkWidget *tel_citoyen_m, *ville_citoyen_m, *jour_citoyen_m, *mois_citoyen_m, *annee_citoyen_m;
    GtkWidget *male_citoyen_m, *femelle_citoyen_m, *output_message, *tel_err, *mail_err;

    // Declare a citizen structure
    citoyen c;

    // Get widgets from the interface
    id_citoyen_m = lookup_widget(GTK_WIDGET(button), "id_citoyen_m");
    nom_citoyen_m = lookup_widget(GTK_WIDGET(button), "nom_citoyen_m");
    prenom_citoyen_m = lookup_widget(GTK_WIDGET(button), "prenom_citoyen_m");
    mdp_citoyen_m = lookup_widget(GTK_WIDGET(button), "mdp_citoyen_m");
    email_citoyen_m = lookup_widget(GTK_WIDGET(button), "email_citoyen_m");
    tel_citoyen_m = lookup_widget(GTK_WIDGET(button), "tel_citoyen_m");
    ville_citoyen_m = lookup_widget(GTK_WIDGET(button), "ville_citoyen_m");
    jour_citoyen_m = lookup_widget(GTK_WIDGET(button), "jour_citoyen_m");
    mois_citoyen_m = lookup_widget(GTK_WIDGET(button), "mois_citoyen_m");
    annee_citoyen_m = lookup_widget(GTK_WIDGET(button), "annee_citoyen_m");
    male_citoyen_m = lookup_widget(GTK_WIDGET(button), "male_citoyen_m");
    femelle_citoyen_m = lookup_widget(GTK_WIDGET(button), "femelle_citoyen_m");
    output_message = lookup_widget(GTK_WIDGET(button), "output_message");
    tel_err = lookup_widget(GTK_WIDGET(button), "tel_err_m"); // Hidden error label for telephone
    mail_err = lookup_widget(GTK_WIDGET(button), "mail_err_m"); // Hidden error label for email

    // Initialize error labels as hidden
    gtk_widget_hide(tel_err);
    gtk_widget_hide(mail_err);

    // Read values from the widgets
    strcpy(c.id_c, gtk_entry_get_text(GTK_ENTRY(id_citoyen_m)));
    strcpy(c.nom_c, gtk_entry_get_text(GTK_ENTRY(nom_citoyen_m)));
    strcpy(c.prenom_c, gtk_entry_get_text(GTK_ENTRY(prenom_citoyen_m)));
    strcpy(c.mot_c, gtk_entry_get_text(GTK_ENTRY(mdp_citoyen_m)));
    strcpy(c.email_c, gtk_entry_get_text(GTK_ENTRY(email_citoyen_m)));
    strcpy(c.tel_c, gtk_entry_get_text(GTK_ENTRY(tel_citoyen_m)));
    strcpy(c.ville_c, gtk_combo_box_get_active_text(GTK_COMBO_BOX(ville_citoyen_m)));
    c.date_nai.j = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(jour_citoyen_m));
    c.date_nai.m = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(mois_citoyen_m));
    c.date_nai.a = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(annee_citoyen_m));

    // Determine gender
   if (z== 1){
		strcpy(c.sexe_c,"homme");
	}
	else if(z== 2){
		strcpy(c.sexe_c,"femme");
	}
    strcpy(c.notification_c, "Y");

    // Input validation
    int is_valid = 1; // Flag to track if inputs are valid

    // Validate telephone number (must be digits only)
    for (int i = 0; i < strlen(c.tel_c); i++) {
        if (!isdigit(c.tel_c[i])) {
            gtk_label_set_text(GTK_LABEL(tel_err), "❌ Invalid telephone number. Only digits allowed.");
            GdkColor color;
            gdk_color_parse("#ff250d", &color);
            gtk_widget_modify_fg(tel_err, GTK_STATE_NORMAL, &color);
            gtk_widget_show(tel_err);
            is_valid = 0;
            break;
        }
    }

	

    // Validate email (must contain '@')
    if (strchr(c.email_c, '@') == NULL) {
        gtk_label_set_text(GTK_LABEL(mail_err), "❌ Invalid email. Must contain '@'.");
        GdkColor color;
        gdk_color_parse("#ff250d", &color);
        gtk_widget_modify_fg(mail_err, GTK_STATE_NORMAL, &color);
        gtk_widget_show(mail_err);
        is_valid = 0;
    }

    // If validation fails, stop processing
    if (!is_valid) {
        return;
    }

    // Check if the citizen ID exists before modifying
    if (!citoyen_existe(c.id_c)) {
        // Display error message if citizen ID does not exist
        gtk_label_set_text(GTK_LABEL(output_message), "❌ Citizen ID not found. Modification failed.");
        GdkColor color;
        gdk_color_parse("#ff250d", &color);
        gtk_widget_modify_fg(output_message, GTK_STATE_NORMAL, &color);
    } else {
        // Modify the citizen information
        modifier_citoyen(c);

        // Display success message
        gtk_label_set_text(GTK_LABEL(output_message), "✔️ Citizen information successfully updated.");
        GdkColor color;
        gdk_color_parse("#40e61a", &color);
        gtk_widget_modify_fg(output_message, GTK_STATE_NORMAL, &color);
    }
}


void
on_consulter_citoyen_clicked           (GtkButton       *button,
                                        gpointer         user_data)
{
  // Declare widget pointers for modification fields
    GtkWidget *id_citoyen_m, *nom_citoyen_m, *prenom_citoyen_m, *mdp_citoyen_m, *email_citoyen_m;
    GtkWidget *tel_citoyen_m, *ville_citoyen_m, *jour_citoyen_m, *mois_citoyen_m, *annee_citoyen_m;
    GtkWidget *male_citoyen_m, *femelle_citoyen_m, *output_message;

    citoyen c; // Structure to hold citizen data
    char id_citoyen[20];
    char message[200];

    // Locate widgets for modification fields
    id_citoyen_m = lookup_widget(GTK_WIDGET(button), "id_citoyen_m");
    nom_citoyen_m = lookup_widget(GTK_WIDGET(button), "nom_citoyen_m");
    prenom_citoyen_m = lookup_widget(GTK_WIDGET(button), "prenom_citoyen_m");
    mdp_citoyen_m = lookup_widget(GTK_WIDGET(button), "mdp_citoyen_m");
    email_citoyen_m = lookup_widget(GTK_WIDGET(button), "email_citoyen_m");
    tel_citoyen_m = lookup_widget(GTK_WIDGET(button), "tel_citoyen_m");
    ville_citoyen_m = lookup_widget(GTK_WIDGET(button), "ville_citoyen_m");
    jour_citoyen_m = lookup_widget(GTK_WIDGET(button), "jour_citoyen_m");
    mois_citoyen_m = lookup_widget(GTK_WIDGET(button), "mois_citoyen_m");
    annee_citoyen_m = lookup_widget(GTK_WIDGET(button), "annee_citoyen_m");
    male_citoyen_m = lookup_widget(GTK_WIDGET(button), "male_citoyen_m");
    femelle_citoyen_m = lookup_widget(GTK_WIDGET(button), "femelle_citoyen_m");
    output_message = lookup_widget(GTK_WIDGET(button), "output_message");

    // Initialize the citizen ID field
    if (id_citoyen_m == NULL || output_message == NULL) {
        printf("Error: Missing widgets.\n");
        return;
    }

    // Get the citizen ID from the input field
    strcpy(id_citoyen, gtk_entry_get_text(GTK_ENTRY(id_citoyen_m)));

    if (strlen(id_citoyen) == 0) {
        gtk_label_set_text(GTK_LABEL(output_message), "❌ Please enter a valid Citizen ID.");
        return;
    }

    // Retrieve citizen information
    c = trouver_citoyen(id_citoyen);

    // Check if citizen exists
    if (strcmp(c.id_c, "") == 0) {
        sprintf(message, "❌ Citizen with ID '%s' not found.", id_citoyen);
        gtk_label_set_text(GTK_LABEL(output_message), message);
        return;
    }

    // Populate modification widgets with citizen data
    gtk_entry_set_text(GTK_ENTRY(nom_citoyen_m), c.nom_c);
    gtk_entry_set_text(GTK_ENTRY(prenom_citoyen_m), c.prenom_c);
    gtk_entry_set_text(GTK_ENTRY(mdp_citoyen_m), c.mot_c);
    gtk_entry_set_text(GTK_ENTRY(email_citoyen_m), c.email_c);
    gtk_entry_set_text(GTK_ENTRY(tel_citoyen_m), c.tel_c);


  

    // Populate the date spin buttons
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(jour_citoyen_m), c.date_nai.j);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(mois_citoyen_m), c.date_nai.m);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(annee_citoyen_m), c.date_nai.a);

    // Populate gender radio buttons
    if (strcmp(c.sexe_c, "homme") == 0) {
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(male_citoyen_m), TRUE);
    } else if (strcmp(c.sexe_c, "femme") == 0) {
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(femelle_citoyen_m), TRUE);
    }

    // Display success message
    sprintf(message, "✔️ Citizen with ID '%s' loaded successfully.", id_citoyen);
    gtk_label_set_text(GTK_LABEL(output_message), message);
}


void
on_male_citoyen_m_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if(gtk_toggle_button_get_active(GTK_RADIO_BUTTON(togglebutton))){
        z = 1;
	}
}


void
on_femelle_citoyen_m_toggled           (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if(gtk_toggle_button_get_active(GTK_RADIO_BUTTON(togglebutton))){
        z = 2;
	}
}


void
on_supprimer_citoyen_clicked           (GtkButton       *button,
                                        gpointer         user_data)
{

 // Declare widget pointers
    GtkWidget *input_supp_citoyen, *output_supp;
    char id[20];
    char texte[100];


    input_supp_citoyen = lookup_widget(GTK_WIDGET(button), "entry_supp_citoyen");
    output_supp = lookup_widget(GTK_WIDGET(button), "output_supp");


    strcpy(id, gtk_entry_get_text(GTK_ENTRY(input_supp_citoyen)));


    if (citoyen_existe(id)) {

        supprimer_citoyen(id);


        sprintf(texte, "La suppression du citoyen a été effectuée avec succès.");
        GdkColor color;
        gdk_color_parse("#40e61a", &color); // Green color for success
        gtk_widget_modify_fg(output_supp, GTK_STATE_NORMAL, &color);
        gtk_label_set_text(GTK_LABEL(output_supp), texte);
    } else {

        sprintf(texte, "❌ Ce citoyen n'existe pas.");
        GdkColor color;
        gdk_color_parse("#ff250d", &color); // Red color for error
        gtk_widget_modify_fg(output_supp, GTK_STATE_NORMAL, &color);
        gtk_label_set_text(GTK_LABEL(output_supp), texte);
    }

}


void
on_afficher_citoyen_clicked            (GtkButton       *button,
                                        gpointer         user_data)
{
GtkWidget *treeview;

    // Locate the treeview in the UI
    treeview = lookup_widget(GTK_WIDGET(button), "treeview_citoyen");

    // Call the function to display agents in the treeview
    afficher_citoyens(treeview);
}


void
on_treeview_citoyen_row_activated      (GtkTreeView     *treeview,
                                        GtkTreePath     *path,
                                        GtkTreeViewColumn *column,
                                        gpointer         user_data)
{

}


void
on_calculer_cout_clicked               (GtkButton       *button,
                                        gpointer         user_data)
{
// Declare widgets and variables
    GtkWidget *id_stat, *spinbutton_7, *spinbutton_8, *output_cout;
    char id_cit[20];
    int mois, annee;
    float facture;

    // Get widgets from the UI
    id_stat = lookup_widget(GTK_WIDGET(button), "id_stat");
    spinbutton_7 = lookup_widget(GTK_WIDGET(button), "spinbutton_7");
    spinbutton_8 = lookup_widget(GTK_WIDGET(button), "spinbutton_8");
    output_cout = lookup_widget(GTK_WIDGET(button), "output_cout");

    // Ensure widgets are correctly linked
    if (!id_stat || !spinbutton_7 || !spinbutton_8 || !output_cout) {
        printf("Erreur : Impossible de trouver les widgets nécessaires.\n");
        return;
    }

    // Retrieve input values
    strcpy(id_cit, gtk_entry_get_text(GTK_ENTRY(id_stat)));
    mois = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spinbutton_7));
    annee = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spinbutton_8));

    // Validate user input
    if (strlen(id_cit) == 0) {
        gtk_label_set_text(GTK_LABEL(output_cout), "Erreur : Veuillez entrer un identifiant valide.");
        return;
    }

    // Calculate the monthly bill
    facture = calculer_facture_mensuelle_par_id(id_cit, mois, annee);

    // Display result or error message
    if (facture == -1) {
        gtk_label_set_text(GTK_LABEL(output_cout), "Aucune réservation trouvée pour cet utilisateur.");
    } else {
        char result[100];
        sprintf(result, "Facture mensuelle : %.2f TND", facture);
        gtk_label_set_text(GTK_LABEL(output_cout), result);
    }

}


void
on_ajouter_citoyen_b_clicked           (GtkButton       *button,
                                        gpointer         user_data)
{

 // Declare widget pointers
    GtkWidget *id_citoyen_e, *nom_citoyen_e, *prenom_citoyen_e, *motdepasse_citoyen_e, *Email_citoyen_e;
    GtkWidget *numero_e, *ville_citoyen_c, *jour_citoyen_sb, *mois_citoyen_sb, *annee_citoyen_sb;
    GtkWidget *checkbutton7, *checkbutton8, *output_id, *output_ajout;
    GtkWidget *genre_male_r, *genre_femelle_r, *tel_err, *mail_err, *mdp_err;

    // Declare a citizen structure
    citoyen c;

    // Get widgets from the interface
    id_citoyen_e = lookup_widget(button, "id_citoyen_e");
    nom_citoyen_e = lookup_widget(button, "nom_citoyen_e");
    prenom_citoyen_e = lookup_widget(button, "prenom_citoyen_e");
    motdepasse_citoyen_e = lookup_widget(button, "motdepasse_citoyen_e");
    Email_citoyen_e = lookup_widget(button, "Email_citoyen_e");
    numero_e = lookup_widget(button, "numero_e");
    ville_citoyen_c = lookup_widget(button, "ville_citoyen_c");
    jour_citoyen_sb = lookup_widget(button, "jour_citoyen_sb");
    mois_citoyen_sb = lookup_widget(button, "mois_citoyen_sb");
    annee_citoyen_sb = lookup_widget(button, "annee_citoyen_sb");
    genre_male_r = lookup_widget(button, "genre_male_r");
    genre_femelle_r = lookup_widget(button, "genre_femelle_r");
    checkbutton7 = lookup_widget(button, "checkbutton7");
    checkbutton8 = lookup_widget(button, "checkbutton8");
    output_id = lookup_widget(button, "output_id");
    output_ajout = lookup_widget(button, "output_ajout");
    tel_err = lookup_widget(button, "tel_err"); 
    mail_err = lookup_widget(button, "mail_err"); 
    mdp_err = lookup_widget(GTK_WIDGET(button), "mdp_err"); 



    strcpy(c.id_c, gtk_entry_get_text(GTK_ENTRY(id_citoyen_e)));
    strcpy(c.nom_c, gtk_entry_get_text(GTK_ENTRY(nom_citoyen_e)));
    strcpy(c.prenom_c, gtk_entry_get_text(GTK_ENTRY(prenom_citoyen_e)));
    strcpy(c.mot_c, gtk_entry_get_text(GTK_ENTRY(motdepasse_citoyen_e)));
    strcpy(c.email_c, gtk_entry_get_text(GTK_ENTRY(Email_citoyen_e)));
    strcpy(c.tel_c, gtk_entry_get_text(GTK_ENTRY(numero_e)));
    strcpy(c.ville_c, gtk_combo_box_get_active_text(GTK_COMBO_BOX(ville_citoyen_c)));
    c.date_nai.j = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(jour_citoyen_sb));
    c.date_nai.m = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(mois_citoyen_sb));
    c.date_nai.a = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(annee_citoyen_sb));


     if (w== 1){
		strcpy(c.sexe_c,"homme");
	}
	else if(w== 2){
		strcpy(c.sexe_c,"femme");
	}


    // Set notification preference
    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(checkbutton7))) {
        strcpy(c.notification_c, "Y");
    } else if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(checkbutton8))) {
        strcpy(c.notification_c, "N");
    }

    // Input validation
    int is_valid = 1; 


   if (strlen(c.tel_c) != 8) {
    gtk_label_set_text(GTK_LABEL(tel_err), "❌ Telephone number must be exactly 8 digits.");
    GdkColor color;
    gdk_color_parse("#ff250d", &color);
    gtk_widget_modify_fg(tel_err, GTK_STATE_NORMAL, &color);
    gtk_widget_show(tel_err);
    is_valid = 0;
} else {
    for (int i = 0; i < strlen(c.tel_c); i++) {
        if (!isdigit(c.tel_c[i])) {
            gtk_label_set_text(GTK_LABEL(tel_err), "❌ Invalid telephone number. Only digits allowed.");
            GdkColor color;
            gdk_color_parse("#ff250d", &color);
            gtk_widget_modify_fg(tel_err, GTK_STATE_NORMAL, &color);
            gtk_widget_show(tel_err);
            is_valid = 0;
            break;
        }
    }
}
	/*if (strlen(c.mot_c) < 8) {
	    gtk_label_set_text(GTK_LABEL(mdp_err), "❌ Password too short. Must be at least 8 characters.");
	    GdkColor color;
	    gdk_color_parse("#ff250d", &color);
	    gtk_widget_modify_fg(mdp_err, GTK_STATE_NORMAL, &color);
	    gtk_widget_show(mdp_err);
	    is_valid = 0;
	} else if (strpbrk(c.mot_c, "0123456789") == NULL) {
	    gtk_label_set_text(GTK_LABEL(mdp_err), "❌ Password must contain at least one digit.");
	    GdkColor color;
	    gdk_color_parse("#ff250d", &color);
	    gtk_widget_modify_fg(mdp_err, GTK_STATE_NORMAL, &color);
	    gtk_widget_show(mdp_err);
	    is_valid = 0;
	} else if (strpbrk(c.mot_c, "!@#$%^&*()-_=+[]{}|;:',.<>?/") == NULL) {
	    gtk_label_set_text(GTK_LABEL(mdp_err), "❌ Password must contain at least one special character.");
	    GdkColor color;
	    gdk_color_parse("#ff250d", &color);
	    gtk_widget_modify_fg(mdp_err, GTK_STATE_NORMAL, &color);
	    gtk_widget_show(mdp_err);
	    is_valid = 0;
	} else {
	    gtk_widget_hide(mdp_err); // Hide the error label if the password is valid
	}*/


    // Validate email (must contain '@')
    if (strchr(c.email_c, '@') == NULL) {
        gtk_label_set_text(GTK_LABEL(mail_err), "❌ Invalid email. Must contain '@'.");
        GdkColor color;
        gdk_color_parse("#ff250d", &color);
        gtk_widget_modify_fg(mail_err, GTK_STATE_NORMAL, &color);
        gtk_widget_show(mail_err);
        is_valid = 0;
    }

    // If validation fails, stop processing
    if (!is_valid) {
        return;
    }

    // Check if the citizen ID already exists
    if (citoyen_existe(c.id_c)) {
        gtk_label_set_text(GTK_LABEL(output_id), "❌ ID already exists.");
        GdkColor color;
        gdk_color_parse("#ff250d", &color);
        gtk_widget_modify_fg(output_id, GTK_STATE_NORMAL, &color);
    } else {
        // Add the new citizen
        ajouter_citoyen(c);

        // Show success message
        gtk_label_set_text(GTK_LABEL(output_id), "✔️ New ID registered.");
        gtk_label_set_text(GTK_LABEL(output_ajout), "Citizen added successfully!");
        GdkColor color;
        gdk_color_parse("#40e61a", &color);
        gtk_widget_modify_fg(output_ajout, GTK_STATE_NORMAL, &color);
    }


}


void
on_genre_male_r_toggled                (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if(gtk_toggle_button_get_active(GTK_RADIO_BUTTON(togglebutton))){
        w = 1;
	}
}


void
on_genre_femelle_r_toggled             (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if(gtk_toggle_button_get_active(GTK_RADIO_BUTTON(togglebutton))){
        w = 2;
	}
}


void
on_aziz_citoyen_xxx_clicked            (GtkButton       *button,
                                        gpointer         user_data)
{
 GtkWidget *citoyenns_nw;
  

citoyenns_nw = create_citoyenns_nw ();
  gtk_widget_show (citoyenns_nw);
 





}


void
on_button27_clicked                    (GtkButton       *button,
                                        gpointer         user_data)
{
GtkWidget *ajouterxx_citoyen;
 ajouterxx_citoyen = create_ajouterxx_citoyen ();
  gtk_widget_show (ajouterxx_citoyen);
}





//parkinggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggggg




void
on_radiobutton7_toggled                (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(togglebutton)))
    hai1 = 1;
}


void
on_hor_park_h_toggled                  (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
  if (gtk_toggle_button_get_active(togglebutton)) {
    hai=1;
} else {
    hai=0;
}

}






void on_ajout_haithem_b_clicked(GtkWidget *button, gpointer user_data)
{
    parking1 pxx;

    GtkWidget *entry_id, *spin_places, *entry_prix, *combo_adresse, *check_horaire;
    GtkWidget *radio_souterrain, *radio_surface, *radio_etages;
    GtkWidget *labelxx;

    entry_id = lookup_widget(button, "entry_id");
    spin_places = lookup_widget(button, "spin_places");
    entry_prix = lookup_widget(button, "entry_prix");
    combo_adresse = lookup_widget(button, "combo_adresse");
    check_horaire = lookup_widget(button, "check_horaire");

    radio_souterrain = lookup_widget(button, "radio_souterrain");
    radio_surface = lookup_widget(button, "radio_surface");
    radio_etages = lookup_widget(button, "radio_etages");

    labelxx = lookup_widget(button, "labelxx");

    strcpy(pxx.id_p, gtk_entry_get_text(GTK_ENTRY(entry_id)));
    pxx.pla = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(spin_places));
    strcpy(pxx.prix, gtk_entry_get_text(GTK_ENTRY(entry_prix)));
    strcpy(pxx.add, gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo_adresse)));
	if (hai==1)
{
strcpy(pxx.hor,"24/24");
}
if (hai==0)
{
strcpy(pxx.hor,"non");
}


    if (hai1==1)
    {
        strcpy(pxx.type, "souterrain");
    }
    else if (hai1==2)
    {
        strcpy(pxx.type, "surface");
    }
    else if (hai1==3)
    {
        strcpy(pxx.type, "etages");
    }

    ajouter_parking(pxx);

    gtk_label_set_text(GTK_LABEL(labelxx), "Parking added successfully!");
}




void
on_radiobutton9_toggled                (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(togglebutton)))
    hai1 = 3;
}









void on_mod_haithem_b_clicked(GtkWidget *button, gpointer user_data)
{
    char xx[50];
    parking1 pxx;

    
    GtkWidget *xentry_id, *xspin_places, *xentry_prix, *xcheck_horaire;
    GtkWidget *xradio_souterrain, *xradio_surface, *xradio_etages;

    xentry_id = lookup_widget(button, "xentry_id");
    xspin_places = lookup_widget(button, "xspin_places");
    xentry_prix = lookup_widget(button, "xentry_prix");
    xcheck_horaire = lookup_widget(button, "xcheck_horaire");

    xradio_souterrain = lookup_widget(button, "xradio_souterrain");
    xradio_surface = lookup_widget(button, "xradio_surface");
    xradio_etages = lookup_widget(button, "xradio_etages");
GtkWidget *combo_add1x=lookup_widget(button,"combo_add1x");

    strcpy(pxx.id_p, gtk_entry_get_text(GTK_ENTRY(xentry_id)));
    pxx.pla = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(xspin_places));
    strcpy(pxx.prix, gtk_entry_get_text(GTK_ENTRY(xentry_prix)));


    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(xcheck_horaire))) {
        strcpy(pxx.hor, "24/24");
    } else {
        strcpy(pxx.hor, "non");
    }

	strcpy(pxx.add, gtk_combo_box_get_active_text(GTK_COMBO_BOX(combo_add1x)));
    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(xradio_souterrain))) {
        strcpy(pxx.type, "souterrain");
    } else if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(xradio_surface))) {
        strcpy(pxx.type, "surface");
    } else if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(xradio_etages))) {
        strcpy(pxx.type, "etages");
    }

 
    modify_parking(pxx);
}




void on_supp_haithem_b_clicked(GtkWidget *button, gpointer user_data)
{
    char id_to_delete[50];

    GtkWidget *entry13 = lookup_widget(button, "entry13");

 
    strcpy(id_to_delete, gtk_entry_get_text(GTK_ENTRY(entry13)));

    
    supp_parking(id_to_delete);
}





void on_aff_haithem_b_clicked(GtkButton *button, gpointer user_data)
{
    GtkWidget *treeview;
    treeview = lookup_widget(GTK_WIDGET(button), "treeview3");
    afficher_parking(treeview);
}



void
on_affec_haithem_b_clicked             (GtkButton       *button,
                                        gpointer         user_data)
{
 GtkWidget *entry14;
 GtkWidget *entry15;
entry14 = lookup_widget(GTK_WIDGET(button), "entry14");
entry15 = lookup_widget(GTK_WIDGET(button), "entry15");
char x[50],y[50];
strcpy(x, gtk_entry_get_text(GTK_ENTRY(entry14)));
strcpy(y, gtk_entry_get_text(GTK_ENTRY(entry15)));
tache_p(x,y);
}


void
on_radio_surface_toggled               (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{
if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(togglebutton)))
    hai1 = 2;
}


void
on_radio_souterrain1_toggled           (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_radio_surface1_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_radio_etages1_toggled               (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void
on_check_horaire1_toggled              (GtkToggleButton *togglebutton,
                                        gpointer         user_data)
{

}


void on_cher_haithem_b_clicked(GtkWidget *button, gpointer user_data)
{
    char xx[50];
    parking1 pxx;

    GtkWidget *xentry_id, *xspin_places, *xentry_prix, *xcheck_horaire;
    GtkWidget *xradio_souterrain, *xradio_surface, *xradio_etages;

    xentry_id = lookup_widget(button, "xentry_id");
    xspin_places = lookup_widget(button, "xspin_places");
    xentry_prix = lookup_widget(button, "xentry_prix");
    xcheck_horaire = lookup_widget(button, "xcheck_horaire");

    xradio_souterrain = lookup_widget(button, "xradio_souterrain");
    xradio_surface = lookup_widget(button, "xradio_surface");
    xradio_etages = lookup_widget(button, "xradio_etages");

    strcpy(xx, gtk_entry_get_text(GTK_ENTRY(xentry_id)));
    chercher_parking(xx, &pxx);

    if (strcmp(pxx.id_p, "") != 0) 
    {
        gtk_spin_button_set_value(GTK_SPIN_BUTTON(xspin_places), pxx.pla);
        gtk_entry_set_text(GTK_ENTRY(xentry_prix), pxx.prix);

        if (strcmp(pxx.hor, "24/24") == 0)
        {
            gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(xcheck_horaire), TRUE);
        }
        else
        {
            gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(xcheck_horaire), FALSE);
            
        }

        if (strcmp(pxx.type, "souterrain") == 0)
        {
            gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(xradio_souterrain), TRUE);
        }
        else if (strcmp(pxx.type, "surface") == 0)
        {
            gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(xradio_surface), TRUE);
        }
        else if (strcmp(pxx.type, "etages") == 0)
        {
            gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(xradio_etages), TRUE);
        }
    }
}






void
on_button17_clicked                    (GtkButton       *button,
                                        gpointer         user_data)
{
order_parkings();

GtkWidget *liste;
liste=lookup_widget(button,"treeview2");

afficher_parking(liste);
}

