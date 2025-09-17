/**
 * @mainpage Description du projet
 *
 * Sekoly Link est un outil de surveillance système et d'analyse de performance,
 * développé dans un contexte éducatif, visant à connecter l'utilisateur à l'état
 * interne de sa machine en temps réel et de manière pédagogique.
 *
 * Problématiques :
 * Dans tous les environnements, la stabilité du système est primordiale.
 * - [!] Des processus peuvent devenir incontrôlables (Consommation 100% CPU, RAM, ...)
 * - [!] Des processus peuvent voir des activités suspectes (accès réseau interdits ou ports)
 * - [!] Un processus particulier peut cacher ses actions
 *
 * Solutions :
 * - [v] Guardian Daemon permet de scanner la performance du système côté ressources en arrière-plan constamment
 * - [v] Trap process permet de tracker les activités d'un processus particulier
 * - [v] Real time guard permet d'afficher en temps réel l'activité du système
 * - [v] ConfigManager permet de configurer les seuils d'alertes et de terminaisons de processus
 * - [v] History permet de voir les historiques et logs générés par ce système
 */

#include"../en_tete/menu.h"

int main()
{
    affiche_menu() ; 
    return 0 ; 
}
