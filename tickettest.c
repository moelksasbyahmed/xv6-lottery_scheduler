#include "types.h"
#include "stat.h"
#include "user.h"

void spin(int duration) {
    unsigned long long x = 0;
    unsigned long long max = (unsigned long long)duration * 1000000;
    for(x = 0; x < max; x++) {
        if((x -1000000) == 0) {
            sleep(0); 
    }
}
}

int
main(int argc, char *argv[])
{
    if(argc < 2) {
        printf(1, "Usage: tickettest n1 n2 n3 ...\n");
        printf(1, "Where n1, n2, n3, etc. are ticket numbers for each process\n");
        exit();
    }

    int i;
    int num_procs = argc - 1;  

    
    for(i = 0; i < num_procs; i++) {
        int tickets = atoi(argv[i + 1]);
        int pid = fork();
        
        if(pid < 0) {
            printf(1, "Fork failed!\n");
            exit();
        }
        
        if(pid == 0) {  
           
            if(setticket(tickets) < 0) {
                printf(1, "Failed to set tickets for process %d\n", getpid());
                exit();
            }
            
            printf(1, "Process %d started with %d tickets \n ", getpid(), tickets);
            
           
            spin(5); 
            
          
            struct pstate ps;
            getpininfo(&ps);
            
           
            for(int j = 0; j < 64; j++) { 
                if(ps.pid[j] == getpid() && ps.inuse[j]) {
                    printf(1, "Process %d (tickets: %d) finished with %d ticks\n", 
                           getpid(), tickets, ps.ticks[j]);
                    break;
                }
            }
            
            exit();
        } 
    }
    for(i = 0; i < num_procs; i++) {
        wait();
    }

    
    struct pstate ps;
    getpininfo(&ps);
    
    printf(1, "\nFinal Statistics:\n");
    printf(1, "----------------\n");
    
    
    for(i = 0; i < 64; i++) { 
        if(ps.inuse[i]) {
            printf(1, "PID: %d, Tickets: %d, Ticks: %d\n", 
                   ps.pid[i], ps.tickets[i], ps.ticks[i]);
        }
    }

    exit();
}
