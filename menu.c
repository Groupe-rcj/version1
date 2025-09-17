#include<stdio.h>
#include<stdlib.h>
#include<sys/ioctl.h>
#include<string.h>
#include<unistd.h>
#include "../en_tete/menu.h"
#include"../en_tete/define.h"


void get_screen_size(int* largeur , int* hauteur)
{
	struct winsize ecran ; 
	ioctl( STDOUT_FILENO , TIOCGWINSZ , &ecran ) ; 
	*largeur=ecran.ws_col ; 
	*hauteur=ecran.ws_row ; 
}

void efface_ecran()
{
	printf("\033[H\033[J") ; 
}

void bouge_curseur( int ligne , int colonne )
{
	printf("\033[%d;%dH" , ligne , colonne) ; 
}

void affiche_au_centre( int hauteur , char* texte , const char* couleur )
{
	int centre_x , largeur_ecran , hauteur_ecran ;
	get_screen_size(&largeur_ecran , &hauteur_ecran) ;  
	centre_x = (largeur_ecran- strlen(texte)) / 2 ;
	bouge_curseur( hauteur , centre_x ) ;
	printf("%s%s%s" , couleur , texte , NEUTRE) ;  
}

void dessine_boite(int x , int y , int hauteur , int largeur ) 
{
	int i , largeur_ecran , hauteur_ecran ;   
 	get_screen_size( &largeur_ecran , &hauteur_ecran) ; 
	bouge_curseur(y , x ) ; 
	printf( BLANC BARRE_SUP_GAUCHE NEUTRE ) ;
	bouge_curseur(y , x+1 ) ; 
 	for( i=1 ; i<=largeur; i++ )	
	{
		printf(BLANC BARRE_HORIZONTALE NEUTRE) ;  
	}
	bouge_curseur(y , x+largeur ) ; 
	printf( BLANC BARRE_SUP_DROITE NEUTRE ) ;

 	for( i=1 ; i<hauteur ; i++ )	
	{
		bouge_curseur(y+i , x ) ; 
		printf(BLANC BARRE_VERTICALE NEUTRE) ; 
		bouge_curseur(y+i , x+largeur) ; 
		printf(BLANC BARRE_VERTICALE NEUTRE) ; 
	}

	bouge_curseur(y+hauteur , x ) ; 
	printf( BLANC BARRE_INF_GAUCHE NEUTRE ) ;
	bouge_curseur(y+hauteur , x+1 ) ; 
	for( i=1 ; i<=largeur; i++ )	
	{
	    printf(BLANC BARRE_HORIZONTALE NEUTRE) ;
	}
	bouge_curseur(y+hauteur , x+largeur ) ; 
	printf( BLANC BARRE_INF_DROITE NEUTRE ) ;
}

void affiche_menu()
{
	int choix , largeur_ecran , hauteur_ecran ; 
	char car ; 
	get_screen_size(&largeur_ecran , &hauteur_ecran) ; 
	debut :
	efface_ecran() ;
	affiche_au_centre( (hauteur_ecran/2)-9 , "*** MONITOR TRACK ***" , VERT ) ; 
	dessine_boite((largeur_ecran/2)-(LARGEUR_MENU/2) , (hauteur_ecran/2)-10 , 2 , LARGEUR_MENU ) ;  
	dessine_boite((largeur_ecran/2)-(LARGEUR_MENU/2) , (hauteur_ecran/2)-(HAUTEUR_MENU/2) , HAUTEUR_MENU , LARGEUR_MENU ) ;  
	affiche_au_centre( (hauteur_ecran/2)-4 ,"[1] Monitoring systeme temps reel" , JAUNE ) ; 
	affiche_au_centre( (hauteur_ecran/2)-2 ,"[2] Suivi d'un processus specifique (PID)" , JAUNE ) ; 
	affiche_au_centre( (hauteur_ecran/2) ,"[3] Centre d'alerte et seuils personnalises (configuration)" , JAUNE ) ; 
	affiche_au_centre( (hauteur_ecran/2)+2 ,"[4] Historique et logs systemes" , JAUNE ) ; 
	affiche_au_centre( (hauteur_ecran/2)+4 ,"[5] Quitter" , JAUNE ) ;
	affiche_au_centre( (hauteur_ecran/2)+(HAUTEUR_MENU/2)+3 , "VOTRE CHOIX : " , VERT ) ; 
	if (scanf("%d%c" , &choix , &car)!=2 || car != '\n')
	{
		printf("Choix invalide\n") ;
		while(getchar() != '\n') ;  
		goto debut ;
	}
	switch (choix)
	{
		case 1 : 
		{
			printf("Choix numero 1\n") ; 
		}
		break ;
		case 2 : 
		{
			printf("Choix numero 2\n") ; 
		}
		break ; 
		case 3 : 
		{
			printf("Choix numero 3\n") ; 
		}
		break ;
		case 4 : 
		{
			printf("Choix numero 4\n") ; 
		}
		break ;
		case 5 : 
		{
			printf("Choix numero 5\n") ;
			exit(0) ;  
		}
		break ;
		default : 
		{
			printf("Choix invalide\n") ; 
			goto debut ; 
		}
		break ; 
	} 
	bouge_curseur(hauteur_ecran , largeur_ecran) ; 
}





































