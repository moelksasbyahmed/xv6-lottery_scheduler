#include "pstate.h"
#include "param.h"

#include "types.h"
#include "user.h"
int main(void){
    struct pstate ps;
    
    // Zero out the structure
    memset(&ps, 0, sizeof(struct pstate));
    
    // Get the process information
    if(getpininfo(&ps) < 0){
        printf(2, "getpininfo: failed to get process information\n");
        exit();
    }
  //  int n = sizeof(ps1->inuse) / sizeof(ps1->inuse[0]);
    // Print process information
    int found = 0;
    for(int i = 0; i < NPROC; i++){
        if(ps.inuse[i] == 1){
            found = 1;
            printf(1, "this is the process id [%d] and its tickets [%d] and its ticks is [%d]\n",
                ps.pid[i], ps.tickets[i], ps.ticks[i]);
        }
    }
    
    if(!found){
        printf(1, "No active processes found\n");
    }
    
    exit();
    return 0;
}