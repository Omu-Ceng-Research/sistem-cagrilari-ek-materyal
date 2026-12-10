#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
int main(int argc,char**argv){
  open("/etc/hostname",O_RDONLY); /* fd 3, CLOEXEC yok */
  open("/etc/passwd",O_RDONLY|O_CLOEXEC); /* fd 4 */
  execlp("ls","ls","-l","/proc/self/fd",(char*)0); return 1;
}
