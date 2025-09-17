#define LARGEUR_MENU 64
#define HAUTEUR_MENU 15

void efface_ecran() ;
void bouge_curseur( int ligne , int colonne) ; 
void affiche_au_centre( int hauteur , char* texte , const char* couleur ) ; 
void affiche_menu() ; 
void dessine_boite(int x , int y , int hauteur , int largeur) ; 
void select_option(int selected , int hauteur , char* texte) ; 
