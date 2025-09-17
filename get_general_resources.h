#define LINE_SIZE 2048

struct cpu_usage
{
    unsigned long long int user_consommation ;
    unsigned long long int modified_nice ;
    unsigned long long int system_consommation ;
    unsigned long long int inactivity ;
    unsigned long long int iowait ;
    unsigned long long int irq ; 
    unsigned long long int soft_irq ;
    unsigned long long int stoled_hyp ;
    unsigned long long int vm ;
    unsigned long long int nice_vm ; 
} ; 
typedef struct cpu_usage cpu_usage ;

struct double_cpu_usage
{
    long double user_consommation ;
    long double modified_nice ;
    long double system_consommation ;
    long double inactivity ;
    long double iowait ;
    long double irq ; 
    long double soft_irq ;
    long double stoled_hyp ;
    long double vm ;
    long double nice_vm ; 
} ; 
typedef struct double_cpu_usage double_cpu_usage ;

void get_cpu_state() ; 
