#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include"../en_tete/get_general_resources.h"
#include"../en_tete/define.h"
#include"../en_tete/menu.h"


void print_array(int nb_coeur , int ligne , int colonne , int espacement)
{
    int i , j ; 
    for(i=1 ; i<=colonne ; i++)
    {
        for(j=1 ; j<=ligne ; j++)
        {
            bouge_curseur(j , i) ;
            if( i%espacement==0 )
            {
                printf(BARRE_VERTICALE) ; 
            }
            else if(i==1)
            {
                printf(GAUCHE) ;
            }
            else if(i==colonne)
            {
                printf(DROITE) ;
            }
            else
            {
                j++ ; 
                printf(BARRE_HORIZONTALE) ;
            }
        }
    } 
    bouge_curseur( 1 , 1 ) ;
    printf(BARRE_SUP_GAUCHE) ; 
    bouge_curseur( 1 , colonne) ;
    printf(BARRE_SUP_DROITE) ; 
    bouge_curseur( ligne , 1 ) ;
    printf(BARRE_INF_GAUCHE) ; 
    bouge_curseur( ligne , colonne) ;
    printf(BARRE_INF_DROITE) ; 

}

int core_number()
{
    int compteur=0 ; 
    char* ligne=NULL , *core , *inutile ; 
    FILE* charge_cpu=NULL ;
    charge_cpu=fopen("/proc/stat" , "r")  ;
    ligne=malloc(LINE_SIZE) ; 
    core=malloc(6) ;
    inutile=malloc(LINE_SIZE) ;  
    do
    {
        fgets(ligne , LINE_SIZE , charge_cpu) ;
        sscanf(ligne , "%s %s" , core , inutile) ; 
        if(strstr( core , "cpu" ))
        {
            compteur++ ; 
        }
        else
        {
            break ; 
        }
    }
    while(feof(charge_cpu)==0) ; 
    fclose(charge_cpu) ;
    free(ligne) ;
    free(core) ;
    free(inutile) ;   
    return compteur ; 
}

void get_info( char* ligne , cpu_usage *cpu_info , int i )
{
    char* cpu ;
    cpu=calloc(10 , sizeof(char)) ; 
    sscanf( ligne , "%s %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu " , 
        cpu ,
        &cpu_info[i].user_consommation , 
        &cpu_info[i].modified_nice , 
        &cpu_info[i].system_consommation , 
        &cpu_info[i].inactivity , 
        &cpu_info[i].iowait , 
        &cpu_info[i].irq , 
        &cpu_info[i].soft_irq , 
        &cpu_info[i].stoled_hyp , 
        &cpu_info[i].vm , 
        &cpu_info[i].nice_vm ) ;
}

void affiche_en_tete()
{
    char user[13][20]={"CPU" , "User(%%)" , " Nice(%%)" ,  "System(%%)" , " Idle(%%)" , " I/Owait(%%)" , " IRQ(%%)" , " SIRQ(%%)" , " Hyp(%%)" , " VM(%%)" , " NiceVM(%%)" , "Activity(%%)" , "frq(%%)"} ; 
    int x[13]={2, 13 , 25 , 37 , 49 , 61 , 73 , 85 , 97 , 109 , 121 , 134 , 147 } , i ; 
    for(i=0 ; i<13 ; i++)
    {
        bouge_curseur(2 , x[i]) ; 
        printf("%s" , user[i]) ; 
    }
}

int print_cpu(int cpu_number , int y , double_cpu_usage cpu , long double consommation , float* frq)
{
    bouge_curseur( y ,  2 ) ;
    if(cpu_number==-1)
    {
        printf("ALL") ; 
    }
    else
    {
        printf(" CPU%d" , cpu_number) ;
    }
    bouge_curseur( y ,  13 ) ;
    printf("  %.3Lf " , cpu.user_consommation)   ; 
    bouge_curseur( y ,  25 ) ;
    printf("  %.3Lf " , cpu.modified_nice); 
    bouge_curseur( y ,  37 ) ;
    printf("  %.3Lf " , cpu.system_consommation) ; 
    bouge_curseur( y ,  49 ) ;
    printf("  %.3Lf " , cpu.inactivity) ; 
    bouge_curseur( y ,  61 ) ;
    printf("  %.3Lf " , cpu.iowait) ; 
    bouge_curseur( y ,  73 ) ;
    printf("  %.3Lf " , cpu.irq) ; 
    bouge_curseur( y ,  85 ) ;
    printf("  %.3Lf " , cpu.soft_irq); 
    bouge_curseur( y ,  97 ) ;
    printf("  %.3Lf " , cpu.stoled_hyp) ; 
    bouge_curseur( y ,  109 ) ;
    printf("  %.3Lf " , cpu.vm) ; 
    bouge_curseur( y ,  121 ) ;
    printf("  %.3Lf " , cpu.nice_vm) ; 
    bouge_curseur( y ,  134 ) ;
    printf("  %.3Lf " , consommation) ;
    bouge_curseur( y ,  147 ) ;
    printf("  %.3f " , frq[cpu_number]) ; 
}


cpu_usage get_statistic(  int i  , cpu_usage time1 , cpu_usage time2 , int nb_coeur , int cpu_number , int y , float* frq)
{
    long double total1 ,total2 , total1_activity1 , total2_activity2 , consommation ; 
    double_cpu_usage diff ; 
    if(i==0)
    {
        time1.user_consommation/=nb_coeur ; 
        time2.user_consommation/=nb_coeur ;  
        time1.system_consommation/=nb_coeur ; 
        time2.system_consommation/=nb_coeur ; 
        time1.inactivity/=nb_coeur ;
        time2.inactivity/=nb_coeur ;
        time1.iowait/=nb_coeur ; 
        time2.iowait/=nb_coeur ; 
        time1.irq/=nb_coeur ; 
        time2.irq/=nb_coeur ; 
        time1.soft_irq/=nb_coeur ; 
        time2.soft_irq/=nb_coeur ; 
        time1.stoled_hyp/=nb_coeur ; 
        time2.stoled_hyp/=nb_coeur ; 
        time1.vm /=nb_coeur ; 
        time2.vm /=nb_coeur ; 
        time1.nice_vm /=nb_coeur ; 
        time2.nice_vm /=nb_coeur ; 
    }
    total1=time1.user_consommation + time1.modified_nice + time1.system_consommation + time1.inactivity + time1.iowait + time1.irq + time1.soft_irq + time1.stoled_hyp + time1.vm + time1.nice_vm ; 
    total2=time2.user_consommation + time2.modified_nice + time2.system_consommation + time2.inactivity + time2.iowait + time2.irq + time2.soft_irq + time2.stoled_hyp + time2.vm + time2.nice_vm ; 
    
    total1_activity1=time1.user_consommation + time1.modified_nice + time1.system_consommation + time1.irq + time1.soft_irq + time1.stoled_hyp + time1.vm + time1.nice_vm ; 
    total2_activity2=time2.user_consommation + time2.modified_nice + time2.system_consommation + time2.irq + time2.soft_irq + time2.stoled_hyp + time2.vm + time2.nice_vm ; 

    diff.user_consommation=(long double)(100*(time2.user_consommation-time1.user_consommation)/(total2-total1)) ; 
    diff.modified_nice=(long double)(100*(time2.modified_nice-time1.modified_nice)/(total2-total1)) ; 
    diff.system_consommation=(long double)(100*(time2.system_consommation-time1.system_consommation)/(total2-total1)) ; 
    diff.inactivity=(long double)(100*(time2.inactivity-time1.inactivity)/(total2-total1)) ; 
    diff.iowait=(long double)(100*(time2.iowait-time1.iowait)/(total2-total1)) ; 
    diff.irq=(long double)(100*(time2.irq-time1.irq)/(total2-total1)) ; 
    diff.soft_irq=(long double)(100*(time2.soft_irq-time1.soft_irq)/(total2-total1)) ;
    diff.stoled_hyp=(long double)(100*(time2.stoled_hyp-time1.stoled_hyp)/(total2-total1)) ; 
    diff.vm=(long double)(100*(time2.vm-time1.vm)/(total2-total1)) ; 
    diff.nice_vm=(long double)(100*(time2.nice_vm-time1.nice_vm)/(total2-total1)) ; 
    consommation=(long double)(100*(total2_activity2-total1_activity1)/(total2-total1)) ; 
    print_cpu(cpu_number , y , diff , consommation , frq) ; 
}

float get_temperature()
{
    int i=0 ; 
    float temp=0 ;
    char* filename=NULL , *ligne ;
    FILE* fichier ; 
    filename=malloc(100);
    ligne=malloc(10) ; 
    while(temp==0)
    {
        sprintf(filename , "/sys/class/thermal/thermal_zone%d/type" , i) ;   
        fichier=fopen(filename , "r") ; 
        if(fichier==NULL)
        {
            printf("Fichier non trouve\n") ;
            return 0 ;  
        }
        fgets(ligne , 10 , fichier) ; 
        if(strstr(ligne , "x86") || strstr(ligne , "package"))
        {
            fclose(fichier) ; 
            sprintf(filename ,"/sys/class/thermal/thermal_zone%d/temp" , i ) ;
            fichier=fopen(filename , "r"); 
            fgets(ligne , 10 , fichier) ;
            fclose(fichier) ; 
            sscanf(ligne , "%f" , &temp) ; 
            return temp/1000 ; 
        }
        i++ ; 
    }
}

void get_frq(int nb_coeur , float* frq)
{
    int i ; 
    FILE* fichier ; 
    char* filename=NULL , *ligne=NULL; 
    filename=malloc(100) ; 
    ligne=malloc(25) ; 

    for(i=0 ; i<nb_coeur ; i++)
    {
        sprintf(filename , "/sys/devices/system/cpu/cpu%d/cpufreq/scaling_cur_freq" , i ) ;
        fichier=fopen(filename , "r") ;
        if(fichier==NULL)
        {
            return; 
        }
        fgets(ligne , 25 , fichier) ; 
        sscanf(ligne , "%f" , &frq[i]) ;
        frq[i]/=1000*1000 ;  
        fclose(fichier) ;       
    }
    free(filename) ;
    free(ligne) ; 
}

void print_load_avg()
{
    FILE* fichier ; 
    float minute1 , minute5 , minute15 ;
    int last_pid , running_process , all_proceses ; 
    char* filename=NULL , *ligne=NULL; 
    filename=malloc(100) ; 
    ligne=malloc(50) ; 
    sprintf(filename , "/proc/loadavg") ;
    fichier=fopen(filename , "r") ;
    if(fichier==NULL)
    {
        return; 
    }
    fgets(ligne , 50 , fichier) ; 
    fclose(fichier) ;  
    sscanf(ligne , "%f %f %f %d/%d %d" , &minute1 , &minute5 , &minute15 , &running_process , &all_proceses , &last_pid) ;
    free(filename) ;
    free(ligne) ;  
    printf("Charge moyenne du CPU (1min) : %.2f\n" , minute1) ;
    printf("Charge moyenne du CPU (5min) : %.2f\n" , minute5) ;  
    printf("Charge moyenne du CPU (15min) : %.2f\n" , minute15) ;  
    printf("Processus en execution : %d sur %d\n" , running_process , all_proceses ) ; 
    printf("Dernier processus cree : %d\n" , last_pid) ; 
}

void get_cpu_state()
{
    int i , nb_coeur , largeur_ecran , hauteur_ecran ; 
    float *frq=NULL ; 
    char* ligne = NULL ; 
    FILE* charge_cpu=NULL ;
    int ticks_par_seconde ;
    char cpu[4] ;

    cpu_usage *cpu_info1=NULL , *cpu_info2=NULL ;

    nb_coeur=core_number() ; 
    frq=malloc(nb_coeur*sizeof(float)) ; 

    ligne=calloc(LINE_SIZE , sizeof(char)) ; 

    cpu_info1=calloc(nb_coeur+1,sizeof(cpu_usage)) ;
    cpu_info2=calloc(nb_coeur+1,sizeof(cpu_usage)) ; 

    get_screen_size(&largeur_ecran, &hauteur_ecran) ; 
    efface_ecran() ; 
    print_array( nb_coeur , (2*nb_coeur )+3, 156 , 12 ) ; 
    affiche_en_tete() ; 

    while(1)
    {
        bouge_curseur(largeur_ecran , hauteur_ecran) ; 
        charge_cpu=fopen("/proc/stat" , "r")  ;
        fgets(ligne , LINE_SIZE , charge_cpu) ;
        get_info( ligne , &cpu_info1[0] , 0 ) ; 

        i=0 ; 
        do
        {
            i++ ; 
            fgets(ligne , LINE_SIZE , charge_cpu) ; 
            get_info( ligne , &cpu_info1[i] , 0 ) ; 
        }
        while(i<nb_coeur-1) ; 
        fclose(charge_cpu) ;

        sleep(1) ;

        charge_cpu=fopen("/proc/stat" , "r")  ;
        fgets(ligne , LINE_SIZE , charge_cpu) ;
        get_info( ligne , &cpu_info2[0] , 0 ) ; 

        i=0 ;
        do
        {
            i++ ; 
            fgets(ligne , LINE_SIZE , charge_cpu) ;
            get_info( ligne , &cpu_info2[i] , 0 ) ; 
        }
        while(i<nb_coeur-1) ; 
        
        fclose(charge_cpu) ;
        get_frq(nb_coeur , frq) ; 
        for(i=0 ; i<nb_coeur ; i++)
        {
            get_statistic( i , cpu_info1[i] , cpu_info2[i] , nb_coeur , i-1 , (2*i)+4 , frq) ; 
        }

        bouge_curseur((2*nb_coeur )+5 , 1) ;
        printf("CPU Temperature : %.2fC" , get_temperature());
        bouge_curseur((2*nb_coeur )+7 , 1) ;
        print_load_avg() ; 
        bouge_curseur(hauteur_ecran , largeur_ecran ) ; 
    }

    free(ligne) ; 
    free(cpu_info1) ; 
    free(cpu_info2) ; 
}

int main()
{
    get_cpu_state() ; 
    return 0 ; 
}

