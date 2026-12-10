#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
int main(int argc,char**argv){
  size_t b=atol(argv[3]); char*t=malloc(b); ssize_t n; long c=0;
  int g=open(argv[1],O_RDONLY), h=open(argv[2],O_WRONLY|O_CREAT|O_TRUNC,0644);
  struct timespec a,z; clock_gettime(CLOCK_MONOTONIC,&a);
  while((n=read(g,t,b))>0){ write(h,t,n); c+=2; }
  clock_gettime(CLOCK_MONOTONIC,&z);
  printf("tampon %7zu B: %9ld çağrı, %7.3f sn\n",b,c,(z.tv_sec-a.tv_sec)+(z.tv_nsec-a.tv_nsec)/1e9);
  return 0;
}
