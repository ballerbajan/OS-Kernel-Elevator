#include <unistd.h>
int main(){
    getpid();
    getppid();
    write(1, "Hi\n", 3);
    sleep(1);    
    chdir("/tmp");  
    return 0;
}