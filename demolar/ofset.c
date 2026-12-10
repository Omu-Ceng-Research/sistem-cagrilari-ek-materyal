#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
/* mod: fork | ikiopen | append */
int main(int argc,char**argv){
  const char*yol=argv[1],*mod=argv[2]; int fd,fd2;
  fd=open(yol,O_WRONLY|O_CREAT|O_TRUNC|(strcmp(mod,"append")==0?O_APPEND:0),0644);
  if(strcmp(mod,"fork")==0){
    pid_t p=fork(); const char*s=p==0?"cocuk\n":"ebeveyn\n";
    for(int i=0;i<3;i++) write(fd,s,strlen(s));
    if(p==0) return 0;
    wait(NULL);
  } else {
    fd2=open(yol,O_WRONLY|(strcmp(mod,"append")==0?O_APPEND:0));
    for(int i=0;i<3;i++){ write(fd,"AAAA\n",5); write(fd2,"bb\n",3); }
  }
  return 0;
}
