#!/usr/bin/env bash
# Ek materyaldeki ölçümleri sysprog-go imajında yeniden üretmektedir.
#
#   bash calistir.sh            bütün demolar (tampon deneyi ~4 dakika sürmektedir)
#   bash calistir.sh hizli      1 ve 16 baytlık tampon denemeleri atlanır
#
# Çıktılar makineye göre değişmektedir; materyaldeki sayılar 2026-12-10'da Linux 7.0, glibc 2.41,
# Go 1.27.4 ile ölçülmüştür.
set -euo pipefail
cd "$(dirname "$0")"
IMAJ=ghcr.io/omu-ceng-research/sysprog-go:latest
docker run --rm -v "$PWD":/k -e HIZLI="${1:-}" "$IMAJ" bash -c '
set -e
cd /k
for f in maliyet ofset tampon seyrek eslem cloexec merhaba; do gcc -O2 -Wall -o /tmp/$f $f.c; done
(cd go && for d in exec kopya mutex dosya mmap; do go build -o /tmp/g-$d ./$d; done && go build -o /tmp/g-merhaba merhaba.go)
mkdir -p /tmp/t && cd /tmp/t

echo "=== 1. Sistem çağrısının maliyeti";      /tmp/maliyet
echo "=== 1. strace altında";                   strace -c -e trace=getppid,clock_gettime /tmp/maliyet 2>&1 | tail -8
echo "=== 1. C merhaba (strace -c)";            strace -c /tmp/merhaba 2>&1 >/dev/null | tail -4
echo "=== 1. Go merhaba (strace -f -c)";        strace -f -c /tmp/g-merhaba 2>&1 >/dev/null | tail -4
echo "=== 2. Paylaşılan ofset";                 for k in fork ikiopen append; do /tmp/ofset o.txt $k; echo "--- $k"; cat o.txt; done
echo "=== 2. O_CLOEXEC";                         /tmp/cloexec
echo "=== 3. Tampon boyu";                       head -c 64M /dev/urandom > kaynak
for b in 1 16 256 4096 65536 1048576; do
  [ -n "$HIZLI" ] && [ $b -lt 256 ] && continue
  /tmp/tampon kaynak hedef $b
done
echo "=== 5. Seyrek dosya, fallocate";           /tmp/seyrek
echo "=== 4. Atomik değiştirme (Go)";            mkdir -p k && strace -e trace=openat,write,fsync,close,renameat,renameat2 /tmp/g-dosya k 2>&1 | grep -v "SIGURG\|= 3$\|close(3)"
echo "=== 6. mmap";                              /tmp/eslem anon; /tmp/eslem dosya; /tmp/eslem ozel; /tmp/eslem sigbus || true
echo "=== 6. Go mmap";                           head -c 8M /dev/zero > v.dat; strace -e trace=openat,mmap,munmap,fstat,close /tmp/g-mmap v.dat 2>&1 | grep -A5 v.dat
echo "=== 8. Go exec";                           strace -f -qq -e trace=clone,clone3,execve,pidfd_open,pidfd_send_signal,waitid,prctl,pipe2,dup3 /tmp/g-exec 2>&1 | grep -v "CLONE_THREAD\|PR_SET_VMA\|SIGURG\|resumed"
echo "=== 8. C fork";                            strace -f -qq -e trace=clone,clone3,wait4 /tmp/ofset o.txt fork 2>&1 | grep -v resumed
echo "=== 9. io.Copy dosya→dosya";               head -c 256M /dev/zero > b.bin; strace -f -c -e trace=read,write,copy_file_range,sendfile /tmp/g-kopya dosya b.bin c.bin 2>&1 | tail -6
echo "=== 9. io.Copy dosya→TCP";                 strace -f -c -e trace=read,write,copy_file_range,sendfile /tmp/g-kopya tcp b.bin 2>&1 | tail -6
echo "=== 10. futex";                            for k in tek cekisme; do echo "--- $k"; strace -f -c -e trace=futex /tmp/g-mutex $k 2>&1 | tail -3; done
'
