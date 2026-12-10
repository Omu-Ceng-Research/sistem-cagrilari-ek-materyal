#define _GNU_SOURCE
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <unistd.h>
static long minf(void){struct rusage r;getrusage(RUSAGE_SELF,&r);return r.ru_minflt;}
static long majf(void){struct rusage r;getrusage(RUSAGE_SELF,&r);return r.ru_majflt;}
static void sigbus(int s){(void)s; const char m[]="SIGBUS yakalandı: dosya sonunun ötesindeki sayfaya dokunuldu\n"; write(1,m,sizeof m-1); _exit(1);}
int main(int argc,char**argv){
  const char*mod=argv[1]; long S=sysconf(_SC_PAGESIZE), N=25600; /* 100 MB */
  if(!strcmp(mod,"anon")){ char*p=mmap(0,N*S,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0); long a=minf();
    for(long i=0;i<N;i++) p[i*S]=1;
    printf("anonim, %ld sayfaya yazma: %ld minor fault\n",N,minf()-a); return 0;}
  int fd=open("eslem.dat",O_RDWR|O_CREAT,0644); ftruncate(fd,N*S);
  if(!strcmp(mod,"dosya")){ volatile char*p=mmap(0,N*S,PROT_READ,MAP_SHARED,fd,0); long a=minf(),b=majf(); long t=0;
    for(long i=0;i<N;i++) t+=p[i*S];
    printf("dosya, %ld sayfa okuma: %ld minor, %ld major fault\n",N,minf()-a,majf()-b); return t;}
  if(!strcmp(mod,"ozel")){ pwrite(fd,"ASIL",4,0); char*p=mmap(0,S,PROT_READ|PROT_WRITE,MAP_PRIVATE,fd,0); memcpy(p,"KOPY",4);
    char d[5]={0}; pread(fd,d,4,0); printf("MAP_PRIVATE: bellekte %.4s, dosyada %s\n",p,d);
    char*q=mmap(0,S,PROT_READ|PROT_WRITE,MAP_SHARED,fd,0); memcpy(q,"ORTK",4); pread(fd,d,4,0); printf("MAP_SHARED : bellekte %.4s, dosyada %s\n",q,d); return 0;}
  if(!strcmp(mod,"sigbus")){ signal(SIGBUS,sigbus); char*p=mmap(0,4*S,PROT_READ,MAP_SHARED,fd,0); ftruncate(fd,S);
    printf("1. sayfa: %d\n",p[0]); fflush(stdout); printf("3. sayfa: %d\n",p[2*S]); return 0;}
  return 2;
}
