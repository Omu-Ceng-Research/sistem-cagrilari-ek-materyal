#define _GNU_SOURCE
#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
static void goster(const char*ad){struct stat s;stat(ad,&s);printf("%-14s boyut %10lld B, diskte %10lld B\n",ad,(long long)s.st_size,(long long)s.st_blocks*512);}
int main(void){
  int fd=open("delikli.dat",O_WRONLY|O_CREAT|O_TRUNC,0644); write(fd,"bas",3); lseek(fd,100*1024*1024,SEEK_SET); write(fd,"son",3); close(fd); goster("delikli.dat");
  fd=open("kesik.dat",O_WRONLY|O_CREAT|O_TRUNC,0644); ftruncate(fd,100*1024*1024); close(fd); goster("kesik.dat");
  fd=open("ayrilmis.dat",O_WRONLY|O_CREAT|O_TRUNC,0644); if(fallocate(fd,0,0,100*1024*1024)) perror("fallocate"); close(fd); goster("ayrilmis.dat");
  fd=open("tutulmus.dat",O_WRONLY|O_CREAT|O_TRUNC,0644); if(fallocate(fd,FALLOC_FL_KEEP_SIZE,0,100*1024*1024)) perror("fallocate"); close(fd); goster("tutulmus.dat");
  return 0;
}
