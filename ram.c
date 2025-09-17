#include<stdio.h>
#include<stdlib.h>
#include"../en_tete/ram.h"
#include<string.h>

void get_ram_state( ram_info* time1 )
{
    FILE* fichier ; 
    char* ligne=malloc(100) ; 
    fichier=fopen("/proc/meminfo" , "r") ;

    if(fichier==NULL)
    {
        printf("Couldn't open /proc/meminfo") ; 
        return;
    }

    while(fgets(ligne , 100 , fichier)!=NULL)
    {
        if(strstr(ligne , "MemTotal")!=NULL)
        {
            sscanf(ligne , "MemTotal: %f kB" , &time1->memtotal) ; 
        }
        else if(strstr(ligne , "MemFree")!=NULL)
        {
            sscanf(ligne , "MemFree: %f kB" , &time1->memfree) ; 
        }
        else if(strstr(ligne , "MemAvailable")!=NULL)
        {
            sscanf(ligne , "MemAvailable: %f kB" , &time1->memavailible) ; 
        }
        else if(strstr(ligne , "Buffers")!=NULL)
        {
            sscanf(ligne , "Buffers: %f kB" , &time1->buffers) ; 
        }
        else if(strstr(ligne , "Cached")!=NULL)
        {
            sscanf(ligne , "Cached: %f kB" , &time1->cached) ; 
        }
        else if(strstr(ligne , "SwapTotal")!=NULL)
        {
            sscanf(ligne , "SwapTotal: %f kB" , &time1->swaptotal) ; 
        }
        else if(strstr(ligne , "SwapFree")!=NULL)
        {
            sscanf(ligne , "SwapFree: %f kB" , &time1->swapfree) ; 
        }
    }
    fclose(fichier) ; 
    free(ligne) ; 
}

void print_ram_state()
{
    ram_info time1 ,time2 ; 
    get_ram_state( &time1 , &time2 ) ;
    printf("memtotal : %f\n" , time1.memtotal) ;
    printf("memfree : %f\n" , time1.memfree) ; 
    printf("memavailible : %f\n" , time1.memavailible) ; 
    printf("cached : %f\n" , time1.cached) ; 
    printf("buffers : %f\n" , time1.buffers) ; 
    printf("swaptotal : %f\n" , time1.swaptotal) ; 
    printf("swapfree : %f\n" , time1.swapfree) ; 
}

int main()
{
    print_ram_state() ;
    return 0 ; 
}