#define _GNU_SOURCE
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <sys/syscall.h>
static double simdi(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec*1e9+t.tv_nsec;}
__attribute__((noinline)) static long bos(long x){__asm__ volatile("");return x+1;}
int main(void){
  const int N=1000000; double t; long s=0; struct timespec ts;
  t=simdi(); for(int i=0;i<N;i++) s+=bos(i);                       printf("fonksiyon çağrısı        : %6.1f ns\n",(simdi()-t)/N);
  t=simdi(); for(int i=0;i<N;i++) s+=syscall(SYS_getppid);           printf("getppid (sistem çağrısı) : %6.1f ns\n",(simdi()-t)/N);
  t=simdi(); for(int i=0;i<N;i++) clock_gettime(CLOCK_MONOTONIC,&ts);printf("clock_gettime (vDSO)     : %6.1f ns\n",(simdi()-t)/N);
  t=simdi(); for(int i=0;i<N;i++) syscall(SYS_clock_gettime,CLOCK_MONOTONIC,&ts);printf("clock_gettime (syscall)  : %6.1f ns\n",(simdi()-t)/N);
  return s==42;
}
