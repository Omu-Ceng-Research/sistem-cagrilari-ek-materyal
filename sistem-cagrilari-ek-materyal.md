# Sistem Çağrıları — Ek Materyal ve Püf Noktaları

Sistem Programlama · 2026-27

Bu materyal, `vektor-deposu/uygulama/README.md` içindeki **Sistem çağrıları başvuru kılavuzu**
bölümünü ayrıntılandırmak için hazırlanmıştır. Kılavuzdaki A–J gruplarının her biri
için şunlar verilmektedir:

- **Ana fikir:** Temel kavramlar ve bunları özetleyen şekiller.
- **Kitaplarda:** Konunun hangi kaynakta iyi anlatıldığı ve oradaki yaklaşımın ne olduğu.
- **Deneyler:** `demolar/` klasöründeki programlarla yapılabilecek deneyler.
  Çıktıların hepsi **ölçülmüştür** (2026-12-10, `sysprog-go` imajı: Linux 7.0, glibc 2.41,
  Go 1.27.4, gcc 14.2, strace 6.13). Süreler makineye ve yüke göre değişmektedir; aynı demo iki
  kez çalıştırıldığında süreler 2–3 kat oynayabilmiştir. Oranlar ve çağrı sayıları ise kararlıdır.
- **Sık yanılgılar** ve **düşünme soruları**. Cevaplar en sondaki "Düşünme sorularının cevapları"
  bölümünde verilmektedir.

Bütün demolar tek komutla yeniden üretilebilmektedir:

```bash
cd demolar
bash calistir.sh hizli      # ~1 dk; "hizli" verilmezse 1 ve 16 baytlık tampon denemeleri de çalışır (~4 dk)
```

---

## İçindekiler

- [Kaynaklar ve kısaltmalar](#kaynaklar-ve-kısaltmalar)
- [Önerilen çalışma planı](#önerilen-çalışma-planı)
- [0. Giriş: Sistem çağrısı nedir, neye mal olur?](#0-giriş-sistem-çağrısı-nedir-neye-mal-olur)
- [A. Dosya açma ve dosya tanımlayıcıları](#a-dosya-açma-ve-dosya-tanımlayıcıları)
- [B–D. Yazma, okuma ve tamponlama](#bd-yazma-okuma-ve-tamponlama)
- [C. Kalıcılık: `fsync`, `fdatasync`, `rename`](#c-kalıcılık-fsync-fdatasync-rename)
- [E. Dosya boyu: seyrek dosyalar, `ftruncate`, `fallocate`](#e-dosya-boyu-seyrek-dosyalar-ftruncate-fallocate)
- [F. Bellek eşleme: `mmap` ailesi](#f-bellek-eşleme-mmap-ailesi)
- [G. Önbellek ve ölçüm](#g-önbellek-ve-ölçüm)
- [H. Process ve pipe](#h-process-ve-pipe)
- [I. Sıfır kopya ve ağ](#i-sıfır-kopya-ve-ağ)
- [J. Eşzamanlılık: `futex`](#j-eşzamanlılık-futex)
- [strace okurken görülen "gürültü"](#strace-okurken-görülen-gürültü)
- [Düşünme sorularının cevapları](#düşünme-sorularının-cevapları)

---

## Kaynaklar ve kısaltmalar

Bölüm numaraları kitapların son baskılarına göredir; sayfa numarası verilmemiştir.

| Kısaltma | Kaynak | Bu materyal için en yararlı bölümler |
|---|---|---|
| **TLPI** | Michael Kerrisk, *The Linux Programming Interface* (No Starch, 2010) | 3 (sistem programlama kavramları), 4–5 (dosya G/Ç), 13 (G/Ç tamponlama), 24–28 (process), 36 (kaynaklar, `getrusage`), 44 (pipe), 49–50 (bellek eşleme, `madvise`, `mincore`), 55 (dosya kilitleme), 61 (`sendfile`), 63 (`epoll`) |
| **APUE** | W. Richard Stevens, Stephen Rago, *Advanced Programming in the UNIX Environment*, 3. baskı (2013) | 3 (dosya G/Ç, atomik işlemler, `fsync`), 5 (standart G/Ç tamponlama), 8 (process kontrolü), 14 (gelişmiş G/Ç: `readv`/`writev`, `mmap`, kayıt kilitleme), 15 (pipe) |
| **LSP** | Robert Love, *Linux System Programming*, 2. baskı (O'Reilly, 2013) | 2 (dosya G/Ç), 3 (tamponlu G/Ç), 4 (gelişmiş G/Ç: scatter/gather, `epoll`, `mmap`, `posix_fadvise`), 5 (process), 9 (bellek yönetimi) |
| **OSTEP** | Remzi ve Andrea Arpaci-Dusseau, *Operating Systems: Three Easy Pieces* (ücretsiz, ostep.org) | 5 (process API), 6 (sınırlı doğrudan çalıştırma: trap mekanizması), 39 (dosyalar ve klasörler: `fsync`, `rename`), 42 (çökme tutarlılığı, journaling) |
| **CS:APP** | Randal Bryant, David O'Hallaron, *Computer Systems: A Programmer's Perspective*, 3. baskı | 8 (istisnai kontrol akışı: trap, process, sinyal), 9 (sanal bellek, `mmap`), 10 (sistem düzeyinde G/Ç: kısa sayımlar, Rio paketi, paylaşılan dosyalar) |
| **MOS** | Andrew Tanenbaum, *Modern Operating Systems* | 1.6 (sistem çağrıları; `read` çağrısının adım adım şekli) |
| **Makaleler** | Pillai vd., *All File Systems Are Not Created Equal*, OSDI 2014 · Rebello vd., *Can Applications Recover from fsync Failures?*, USENIX ATC 2020 · Drepper, *Futexes Are Tricky* (2004/2011) · Palaniappan ve Nagaraja, *Efficient Data Transfer through Zero Copy* (IBM developerWorks, 2008) | C, J ve I bölümleri |

Genel öneri: Kavramlar için **OSTEP** (ücretsiz ve giriş düzeyine uygun), çağrıların ayrıntısı için
**TLPI**, "neden böyle tasarlanmış" sorusu için **APUE**, tamponlama ve dosya paylaşımı için
**CS:APP 10** en iyi kaynaklardır. Zaman kısıtlıysa yalnızca OSTEP 5, 6, 39 ve 42'nin okunması yeterlidir.

---

## Önerilen çalışma planı

Kılavuz beş aşamada (her biri ~2 saat) çalışılabilmektedir. Her aşamanın sonu ödevdeki ilgili adıma
bağlanmaktadır.

| Aşama | Konu | Kılavuz | Ödevle bağlantı | Uygulama örneği |
|---|---|---|---|---|
| 1 | Sistem çağrısı nedir; dosya tanımlayıcıları; `strace`'e giriş | 0, A | Düğümün dosyaları açması | — |
| 2 | Yazma, okuma, tamponlama, kalıcılık, kurtarma | B, C, D, E | `Kaydet`, `AcDiskDepo`, M2 | 01, 02 |
| 3 | Sanal bellek ve `mmap`; page fault; ölçüm | F, G | `Ara`, M1, M5 | 03 |
| 4 | Process, pipe, sinyal, zombi | H | Embedder (hazır kod, savunmada sorulur) | 04 |
| 5 | Sıfır kopya, ağ, `futex`; ölçüm araçları | I, J | Yeniden kopyalama bonusu, M3, M5 | 05, 06 |

---

## 0. Giriş: Sistem çağrısı nedir, neye mal olur?

### Ana fikir

1. **İki ayrıcalık düzeyi.** İşlemci kullanıcı modunda (user mode, ring 3) çalışan koda donanıma doğrudan
   erişim izni vermemektedir. Disk, ağ kartı, başka bir sürecin belleği ancak çekirdek modunda
   (ring 0) kullanılabilmektedir. Sistem çağrısı, kullanıcı programının çekirdekten **denetimli
   olarak** hizmet istemesinin tek yoludur.
2. **Mekanizma (x86-64).** Çağrı numarası `rax`'a, argümanlar `rdi, rsi, rdx, r10, r8, r9`
   yazmaçlarına konmakta ve `syscall` komutu çalıştırılmaktadır. İşlemci modu değiştirip
   çekirdeğin giriş noktasına atlamaktadır. Çekirdek numaraya bakıp ilgili işlevi
   (`sys_write` gibi) çağırmakta, sonucu `rax`'a yazıp `sysret` ile dönmektedir. Hata durumunda
   `rax` içinde `-4095..-1` aralığında bir negatif değer bulunmaktadır.
3. **libc sarmalayıcısı.** C'deki `write()` bir sistem çağrısı değil, glibc'deki küçük bir
   fonksiyondur: yazmaçları doldurmakta, `syscall` komutunu çalıştırmakta, negatif sonucu `errno`'ya
   yazıp `-1` dönmektedir. **Go ise Linux'ta libc kullanmamaktadır**: `syscall.Syscall` aynı işi
   Go'nun kendi assembly kodunda yapmakta, hatayı `syscall.Errno` olarak dönmektedir.
4. **Maliyet.** Bir sistem çağrısı bir fonksiyon çağrısından **iki kat büyüklüğünde** pahalıdır
   (aşağıdaki ölçüm). Mod değişimine ek olarak Spectre/Meltdown sonrası azaltma önlemleri
   (sayfa tablosu ayrımı, dal tahmini temizliği) maliyeti artırmaktadır. Bu nedenle sistem
   programlamanın yarısı **daha az çağrı yapmak** üzerinedir: tamponlama, `writev`, `mmap`,
   `sendfile`, grup commit.
5. **vDSO.** Sık çağrılan ve yalnızca okuma yapan bazı çağrılar (`clock_gettime`, `gettimeofday`,
   `time`, `getcpu`) için çekirdek her sürecin adres uzayına küçük bir kütüphane (vDSO) eşlemektedir.
   Bu çağrılar çekirdeğe hiç girmeden yapılmakta ve **`strace`'te görünmemektedir**.

Çağrının yolu (MOS 1.6'daki `read` şeklinin sadeleştirilmiş hâli):

```text
 kullanıcı modu                         │ çekirdek modu
                                        │
 main() ─► write(fd, buf, n)  [glibc]   │
             rax=1, rdi=fd, rsi=buf,    │
             rdx=n; syscall ───────────►│─► giriş noktası ─► sys_call_table[1] ─► ksys_write()
                                        │                                         │ page cache'e kopya
             rax<0 ise errno=-rax,      │◄── sysret ◄──────────────────────────────┘
             return -1                  │
```

Aynı yol, çekirdeğin hangi denetimde hangi hata kodunu döndüğüyle birlikte Şekil 0.1'de ayrıntılı
verilmektedir.

```text
 KULLANICI MODU (ring 3)
   write(3, buf, 100)                     glibc sarmalayıcısı
   rax=1  rdi=3  rsi=buf  rdx=100         çağrı numarası ve argümanlar
   syscall                                işlemci ring 0'a geçer
──────────────────────────────────────────────────────────────────────────────
 ÇEKİRDEK MODU (ring 0)
   entry_SYSCALL_64                       yazmaçlar çekirdek yığınına
   do_syscall_64
   syscall_enter_from_user_mode           seccomp, izleme (strace)
   çağrı numarası geçerli mi? ─ hayır ──────────────► -ENOSYS ──────────────┐
   x64_sys_call → __x64_sys_write → ksys_write                              │
   fdget_pos: fd açık mı? ─ hayır ──────────────────► -EBADF ───────────────┤
   vfs_write                                                                │
   FMODE_WRITE: yazmak için açılmış mı? ─ hayır ────► -EBADF ───────────────┤
   FMODE_CAN_WRITE: yazılabilir dosya mı? ─ hayır ──► -EINVAL ──────────────┤
   access_ok: buf kullanıcı belleğinde mi? ─ hayır ─► -EFAULT ──────────────┤
   rw_verify_area: ofset, boyut, izin? ─ hayır ─────► -EINVAL vb. ──────────┤
   count = min(count, MAX_RW_COUNT)                                         │
   f_op->write_iter (ör. ext4)            veri page cache'e kopyalanır      │
   sonuç: yazılan bayt sayısı             kısmi yazma olabilir              │
   syscall_exit_to_user_mode  ◄─────────────────────────────────────────────┘
   sysret                                 sonuç rax'ta
──────────────────────────────────────────────────────────────────────────────
 KULLANICI MODU
   rax ≥ 0 → write() yazılan bayt sayısını döner
   rax < 0 → errno = -rax, write() -1 döner
```

**Şekil 0.1.** `write(3, buf, 100)` çağrısının Linux 6.12'deki yolu ve doğrulama adımları. Sağdaki
çizgi hata yollarını göstermektedir; hata yolları da `syscall_exit_to_user_mode` üzerinden
kullanıcı moduna dönmektedir.

### Kitaplarda

- **OSTEP 6** ("Limited Direct Execution"): Neden ayrıcalık düzeyleri gerektiğini, trap tablosunun
  açılışta nasıl kurulduğunu ve zamanlayıcı kesmesinin çekirdeğe denetimi nasıl geri verdiğini
  en sade biçimde anlatmaktadır. Derse buradan başlanması önerilir.
- **TLPI 3.1–3.4:** Sistem çağrısının adımlarını ve `errno` ile hata denetimi kalıbını
  vermektedir. "Her sistem çağrısının dönüş değeri denetlenmelidir" kuralı burada konmaktadır.
- **CS:APP 8.1:** Trap'i kesme ve hatalarla (fault) birlikte, istisnai kontrol akışının bir türü
  olarak sınıflandırmaktadır. Page fault'un (F bölümü) da aynı mekanizma olduğunu göstermek için iyi
  bir köprüdür.
- **MOS 1.6:** `read` çağrısının 11 adımlık şekli klasiktir; adımların tek tek izlenmesi önerilmektedir.

### Deneyler

**Demo 0.1 — Bir çağrının bedeli** (`maliyet.c`). Bir milyon kez boş fonksiyon, `getppid`
sistem çağrısı, vDSO üzerinden `clock_gettime` ve `syscall()` ile zorla çekirdeğe giden
`clock_gettime` çağrılmaktadır:

```text
fonksiyon çağrısı        :    2.5 ns
getppid (sistem çağrısı) :  152.0 ns
clock_gettime (vDSO)     :   12.1 ns
clock_gettime (syscall)  :  126.7 ns
```

Aynı program `strace` altında:

```text
clock_gettime (vDSO)     :   25.7 ns
clock_gettime (syscall)  : 16494.6 ns
% time     seconds  usecs/call     calls    errors syscall
 50.08    2.379449           2   1000000           clock_gettime
 49.92    2.371514           2   1000000           getppid
```

Bu çıktıdan üç ders çıkarılmaktadır:

1. Sistem çağrısı fonksiyon çağrısından ~60 kat pahalıdır.
2. vDSO'lu `clock_gettime` bir milyon kez çağrıldığı hâlde `strace` yalnızca `syscall()` ile
   yapılan bir milyon çağrıyı saymıştır; vDSO çağrıları görünmemektedir.
3. **`strace` her izlenen çağrıyı ~100 kat yavaşlatmaktadır** (127 ns → 16.500 ns). `strace` bir
   gözlem aracıdır, süre ölçüm aracı değildir. Ödevdeki M3'te çağrı **sayıları** `strace -c`'den,
   **süreler** ise `strace`'siz çalışmadan alınmalıdır.

**Demo 0.2 — Bir "merhaba" kaç çağrı yapar?** (`merhaba.c`, `go/merhaba.go`)

| Program | Toplam çağrı (`strace -f -c`) | Not |
|---|---|---|
| C, dinamik bağlı | 30 | Çoğu dinamik bağlayıcının `libc.so.6`'yı açıp `mmap` etmesidir |
| C, statik (`-static`) | 15 | `libc.so` açılmamaktadır |
| Go | ~240 | 114 `rt_sigaction`, 23 `prctl`, 23 `mmap`, 4 `clone` (thread) |

Go'nun fazlası çalışma zamanının kurulmasıdır: her sinyal için işleyici kurulmakta, iş
parçacıkları (`clone`, `CLONE_THREAD`) açılmakta, bellek bölgelerine `prctl(PR_SET_VMA, ...)` ile
ad verilmektedir. Programın asıl işi her üç durumda da **tek bir `write`** çağrısıdır. Bu, M3'te
"Go çok çağrı yapıyor" yorumunun neden çalışma zamanından ayrılarak yapılması gerektiğini
göstermektedir.

### Sık yanılgılar

- "`printf` bir sistem çağrısıdır." Hayır; tampona yazan bir kütüphane fonksiyonudur. Sistem
  çağrısı (`write`) ancak tampon dolunca ya da satır sonunda (terminale yazılıyorsa) yapılmaktadır.
- "Go, C'den daha yavaş çağrı yapar." Çağrının kendisi aynıdır (aynı `syscall` komutu). Farkı
  çalışma zamanının ek çağrıları ve goroutine'in çağrı boyunca thread'e bağlanması
  (`entersyscall`/`exitsyscall`) yaratmaktadır.

### Düşünme soruları

- **S0.1** `strace -c` çıktısında `clock_gettime` neden hiç görünmeyebilir? Hangi durumda görünür?
- **S0.2** Bir programın `strace` altında 10 kat yavaşlaması o programın hakkında ne söyler?
- **S0.3** C'de `write` `-1` döndü. Hatanın türü nereden ve **ne zaman** okunmalıdır?

---

## A. Dosya açma ve dosya tanımlayıcıları

### Ana fikir

1. **Dosya tanımlayıcısı bir dizinin indeksidir.** Çekirdek her süreç için bir tanımlayıcı tablosu
   tutmaktadır; `open` bu tablodaki **en küçük boş** indeksi dönmektedir (0, 1, 2 dolu olduğu için
   genellikle 3).
2. **Üç tablo.** Kılavuzun en önemli şeklidir. Ödevdeki `O_APPEND`, `pread`,
   `fork` sonrası paylaşım ve `dup2` bu şekil olmadan anlaşılamamaktadır:

```text
 süreç A tanımlayıcı tablosu      açık dosya tablosu (sistem geneli)       inode tablosu
 ┌───┬────────┐                   ┌──────────────────────────────┐        ┌──────────────┐
 │ 3 │ ───────┼──────────────────►│ ofset = 1544, O_APPEND|O_RDWR │──────►│ vektor.dat   │
 │ 4 │ ───────┼──────┐            └──────────────────────────────┘   ┌──►│ boyut, bloklar│
 └───┴────────┘      │            ┌──────────────────────────────┐   │   └──────────────┘
                     └───────────►│ ofset = 0, O_RDONLY          │───┘
 süreç B (fork ile çocuk)         └──────────────────────────────┘
 ┌───┬────────┐                          ▲
 │ 3 │ ───────┼──────────────────────────┘ (fork sonrası A'nın 3'üyle AYNI açık dosya kaydı:
 └───┴────────┘                             ofset paylaşılır)
```

   - **Tanımlayıcı** (süreç başına): yalnızca `FD_CLOEXEC` bayrağını taşımaktadır.
   - **Açık dosya kaydı** (open file description): **ofset**, erişim modu (access mode), `O_APPEND`,
     `O_NONBLOCK`. Her `open` çağrısı yeni bir kayıt oluşturmaktadır. `fork` ve `dup` ise yeni kayıt
     oluşturmamakta, var olanı paylaşmaktadır.
   - **inode:** Dosyanın kendisi: boyut, bloklar, izinler. Dosyanın içeriği ve boyutu buradadır.
3. **`openat` ve `AT_FDCWD`.** Glibc ve Go `open` yerine `openat(AT_FDCWD, ...)` çağırmaktadır.
   `openat` bir klasör tanımlayıcısına göre göreli yol açmaya izin vermekte, klasörün yolu arada
   değişse bile tutarlı davranmaktadır (yarış koşullarını önlemek için eklenmiştir).
4. **`O_CLOEXEC`.** Bayrak verilmezse açık tanımlayıcılar `execve` sonrasında yeni programa
   aktarılmaktadır. Çok thread'li bir programda `open` ile ayrı bir `fcntl(FD_CLOEXEC)` arasında
   başka bir thread `fork`+`exec` yapabileceği için bayrak açılışta verilmelidir. Go her
   tanımlayıcıya bu bayrağı kendiliğinden koymaktadır.
5. **`flock` tavsiye niteliğindedir.** Kilidi yalnızca kilide bakan süreçler dikkate almaktadır;
   kilit almadan dosyaya yazan bir süreç engellenmemektedir. `flock` kilidi açık dosya kaydına
   bağlıdır; `fcntl` (POSIX) kilidi ise sürece bağlıdır ve **sürecin o dosyaya ait herhangi bir
   tanımlayıcıyı kapatmasıyla** kaybolmaktadır. TLPI 55 ve APUE 14.3 bu tuzağı ayrıntılı
   anlatmaktadır; ödevde `flock`'un önerilmesinin nedeni budur.

### Kitaplarda

- **TLPI 4** ("The Universal I/O Model"): `open/read/write/close` dörtlüsünün her tür dosyada
  (disk, terminal, pipe, soket) aynı çalıştığını tek bir `copy` programıyla göstermektedir.
  "Her şey bir dosyadır" fikrini anlatmak için uygundur.
- **TLPI 5.4 ve APUE 3.10:** Üç tablo şekli her iki kitapta da vardır; APUE'deki şekil daha
  sadedir. **CS:APP 10.8** aynı şekli `fork` ve `dup2` örnekleriyle adım adım çizmektedir;
  en kolay anlaşılan sürüm budur.
- **APUE 3.11** ("Atomic Operations"): `lseek` + `write` ile sona eklemenin iki süreç arasında
  neden yarışa açık olduğunu, `O_APPEND`'in bunu nasıl çözdüğünü anlatmaktadır.

### Deneyler

**Demo A.1 — Ofset kimde?** (`ofset.c`) Aynı dosyaya üç farklı yolla altışar satır yazılmaktadır:

| Mod | Ne yapılıyor | Sonuç dosyası |
|---|---|---|
| `fork` | `open` → `fork` → ebeveyn 3 kez `"ebeveyn\n"`, çocuk 3 kez `"cocuk\n"` | 6 satırın **hepsi** var (ofset paylaşılmaktadır) |
| `ikiopen` | Aynı süreç dosyayı iki kez açıyor; `fd` `"AAAA\n"`, `fd2` `"bb\n"` yazıyor | `bb bb bb (boş) AAAA` — veri **ezildi** |
| `append` | Aynı, ama ikisi de `O_APPEND` | `AAAA bb AAAA bb AAAA bb` — hiçbir şey ezilmedi |

`ikiopen` sonucunun çıktıya bakılmadan önce tahmin edilmesi önerilmektedir. İki ayrı `open` iki ayrı açık dosya kaydı,
yani iki ayrı ofset demektir. `fd2` her yazmada 0, 3, 6 ofsetlerine yazmakta, `fd`'nin yazdıklarının
üzerine gelmektedir. `strace` çıktısında yalnızca `write(3, ...)`, `write(4, ...)` görünmekte;
ezilme çıktıdan anlaşılamamaktadır. Bu, "`strace` ne yapıldığını gösterir, sonucun doğru olduğunu
göstermez" demek için iyi bir fırsattır.

**Ödevle bağlantı:** Düğüm `metin.dat`'ı bir kez açıp tek tanımlayıcıyla yazmaktadır; ama
`Getir` için **aynı** tanımlayıcıda `pread` kullanılmaktadır. `pread` ofseti kullanmadığı ve
değiştirmediği için `O_APPEND` ile yapılan yazmalarla çakışmamaktadır.

**Demo A.2 — `O_CLOEXEC` sızıntısı** (`cloexec.c`). Program `/etc/hostname`'i bayraksız,
`/etc/passwd`'yi `O_CLOEXEC` ile açıp `ls -l /proc/self/fd` programını `exec` etmektedir:

```text
lr-x------ 1 root root 64 ... 3 -> /etc/hostname      ← sızdı: ls bu dosyayı hiç açmadı
lr-x------ 1 root root 64 ... 4 -> /proc/60/fd        ← ls'in kendi açtığı klasör
```

`/etc/passwd` görünmemektedir; `execve` sırasında kapatılmış, boşalan 4 numarayı `ls` kendisi
kullanmıştır. Güvenlik bağlantısı: Bir web sunucusunun sızan tanımlayıcısı, çalıştırdığı CGI
programının gizli bir dosyayı okumasına yol açabilmektedir. Ödevle bağlantısı: Embedder çocuk
sürecine düğümün veri dosyaları sızmamaktadır; çünkü Go bütün dosyaları `O_CLOEXEC` ile açmaktadır.

### Sık yanılgılar

- "`close` veriyi diske yazar." Yazmamaktadır (C bölümü). `close`'un hata dönüşü bazı dosya
  sistemlerinde (NFS) gecikmiş yazma hatasını taşıyabildiği için yine de denetlenmelidir.
- "Tanımlayıcı numarası dosyayı gösterir." Numara yalnızca süreç içinde anlamlıdır; iki sürecin 3
  numarası farklı dosyalar olabilmektedir.

### Düşünme soruları

- **SA.1** `fork` sonrası ebeveyn ve çocuk aynı dosyaya yazdığında neden birbirlerinin verisini
  ezmemektedir? Ezmemek "araya karışmamak" anlamına gelir mi?
- **SA.2** Bir program `close(1)` yapıp ardından bir dosya `open` ederse `printf` çıktısı nereye
  gider? Kabuk `>` yönlendirmesi bu fikri nasıl kullanmaktadır?
- **SA.3** Ödevde iki düğüm yanlışlıkla aynı veri klasörünü açarsa ne olur? `flock` bunu nasıl
  önler, neyi önleyemez?

---

## B–D. Yazma, okuma ve tamponlama

### Ana fikir

1. **`write` döndüğünde veri nerededir?** Çekirdeğin sayfa önbelleğinde (page cache), "kirli"
   olarak işaretlenmiş bir sayfadadır. Diske, çekirdeğin arka plan yazıcısı (writeback) tarafından
   **daha sonra** (varsayılan olarak en geç ~30 sn içinde) yazılmaktadır. Süreç `kill -9` ile
   ölürse veri kaybolmamaktadır (çekirdekte durmaktadır); **elektrik kesilirse** kaybolmaktadır.
   Bu ayrım ödevin kalıcılık sözünün özüdür.

```text
 kullanıcı tamponu ──write()──► page cache (kirli) ──writeback (~30 sn) ya da fsync──► disk
   [Go: []byte]                  [çekirdek belleği]                                    [kalıcı]
        ▲                               │
        └──────────read()───────────────┘ (sayfa önbellekte yoksa önce diskten okunur)
```

2. **Kısa sayımlar (short counts).** `read` ve `write` istenenden **az** bayt işleyebilmektedir.
   Bu hata değildir. Normal dosyada `read` yalnızca dosya sonunda kısa dönmektedir; ama pipe,
   soket ve terminalde kısa okuma olağandır. CS:APP 10.5'teki **Rio** (robust I/O) paketi
   bu sorunu çözmek için yazılmış `readn`/`writen` döngülerinin örneğidir; APUE 14.7'de aynı
   fonksiyonlar vardır. Go'daki karşılıkları `io.ReadFull` ve `f.Write`'ın kendi iç döngüsüdür.
3. **Tamponlama katmanları.** İki ayrı tampon vardır ve karıştırılmamalıdır:
   - **Kullanıcı tamponu** (`stdio`'nun `FILE*`'ı, Go'nun `bufio.Writer`'ı): Sistem çağrısı
     **sayısını** azaltmaktadır. Süreç ölürse içindeki veri **kaybolur**.
   - **Çekirdek tamponu** (page cache): Disk erişimini azaltmaktadır. Süreç ölse de kalır;
     elektrik kesilirse kaybolur.
4. **`writev` (scatter/gather).** Ayrı yerlerdeki parçalar tek çağrıyla yazılmaktadır. Hem
   çağrı sayısı azalmakta hem de parçaların başka bir sürecin yazdıklarıyla araya karışmaması
   sağlanmaktadır. Ödevde kayıt başlığı ile metin için doğal bir kullanımdır.
5. **`pread`/`pwrite` neden var?** `lseek` + `read` iki çağrıdır ve aradaki boşlukta başka bir
   thread ofseti değiştirebilmektedir. `pread` ikisini atomik yapmakta ve paylaşılan ofsete hiç
   dokunmamaktadır. Bu nedenle çok thread'li sunucuların (veritabanları, ödevdeki `Getir`) temel
   okuma çağrısıdır.

### Kitaplarda

- **APUE 3.9** ("I/O Efficiency"): Kitabın en çok alıntılanan deneylerinden biri, aynı dosyanın
  farklı tampon boylarıyla kopyalanıp süresinin ölçülmesidir. Sonuç: Tampon büyüdükçe süre hızla
  düşmekte, blok boyutunda (4096) dengelenmektedir. Aşağıdaki Demo B.1 bu deneyin bugünkü
  makinedeki tekrarıdır.
- **TLPI 13** ("File I/O Buffering"): İki tampon katmanını tek şekilde göstermekte, `fflush` ile
  `fsync` arasındaki farkı netleştirmektedir. Ders için en yararlı bölümlerden biridir.
- **CS:APP 10.5 ve 10.11:** Kısa sayımların nereden çıktığını ve hangi G/Ç fonksiyonunun ne zaman
  kullanılacağını (standart G/Ç, Rio, Unix G/Ç) tabloyla özetlemektedir. "Soketlerde standart G/Ç
  kullanmayınız" önerisi buradadır.
- **LSP 4.1:** `readv`/`writev`'in kısa bir gerçeklemesini vererek bunun "bir döngü değil, tek
  atomik çağrı" olduğunu vurgulamaktadır.

### Deneyler

**Demo B.1 — Tampon boyu deneyi** (`tampon.c`, APUE 3.9'un tekrarı). 64 MB'lık rastgele bir dosya
farklı tampon boylarıyla `read` + `write` döngüsüyle kopyalanmaktadır:

| Tampon | Sistem çağrısı | Süre |
|---|---:|---:|
| 1 B | 134.217.728 | 191,0 sn |
| 16 B | 8.388.608 | 14,3 sn |
| 256 B | 524.288 | 0,80 sn |
| 4 KiB | 32.768 | 0,12 sn |
| 64 KiB | 2.048 | 0,05 sn |
| 1 MiB | 128 | 0,16 sn |

Tablodan çıkan sonuçlar:

- 1 baytlık kopyada süre neredeyse tamamen çağrı maliyetidir: 191 sn / 134 M ≈ 1,4 µs/çağrı.
  Bu değer Demo 0.1'deki ~150 ns'den yüksektir. Neden? (`read` ve `write` page cache ile kopya yapmakta, `write`
  dosya boyunu ve zaman damgalarını güncellemektedir; konteynerin overlay dosya sistemi de bir katman
  eklemektedir.)
- 1 MiB, 64 KiB'tan **yavaştır**. Çağrı sayısı azaldığı hâlde süre neden artmıştır? (Tampon artık
  işlemcinin önbelleğine sığmamaktadır; kopya L2/L3 yerine ana bellekten yapılmaktadır. Bu
  sonucu ölçmeden tahmin etmek zordur; ölçmenin önemini gösteren iyi bir örnektir.)

**Ödevle bağlantı:** `metin.dat` ve `vektor.dat` kayıtları bu yüzden tek `write` ile (başlık +
gövde birleşik ya da `writev`) yazılmalıdır. `yuk ekle` ölçümünde çağrı sayısı `strace-dugum.sh`
ile görülmektedir.

**Demo B.2 — Kısa okuma:** Uygulama örneği 04'teki `./ebeveyn-go tekread`. 1536 baytlık vektör
pipe'tan tek `read` ile istendiğinde daha az bayt gelebilmektedir. Bu ödevin hazır kodunda
`io.ReadFull` kullanılmasının nedenidir.

### Sık yanılgılar

- "`fflush` veriyi diske yazar." Yalnızca kullanıcı tamponunu çekirdeğe (`write`) aktarmaktadır.
  Diske yazmak için ayrıca `fsync` gerekmektedir. Go'da `bufio.Writer.Flush` ile `f.Sync`
  arasında aynı fark vardır.
- "`read` 0'dan az bayt döndü, demek ki dosya bitti." Dosya sonu yalnızca `0` dönüşüyle
  anlaşılmaktadır; kısa okuma dosya sonu değildir.
- "`writev` bir döngüde `write` yapar." Tek sistem çağrısıdır; parçaların araya karışmadan yazılması
  bu yüzden sağlanmaktadır.

### Düşünme soruları

- **SB.1** Bir Go programı `bufio.Writer` ile yazıp `Flush` etmeden `os.Exit(0)` yaparsa ne olur?
  `kill -9` ile ölürse? Elektrik kesilirse?
- **SB.2** Tampon boyu tablosunda 4 KiB'tan 64 KiB'a geçişte çağrı sayısı 16 kat azaldı, süre ise
  yalnızca ~2,5 kat. Neden?
- **SB.3** Ödevde `Getir` için `ReadAt` yerine `Seek` + `Read` kullanılsaydı hangi hata ortaya
  çıkardı? Hangi koşulda?

---

## C. Kalıcılık: `fsync`, `fdatasync`, `rename`

Ödevin puan açısından en önemli bölümüdür; en çok zaman ayrılması gereken bölüm budur.

### Ana fikir

1. **`fsync`, `write`'ın vermediği sözü vermektedir.** Döndüğünde dosyanın kirli sayfaları ve üst
   verisi (inode: boyut, zamanlar) diske yazılmış, disk de kendi önbelleğini boşaltmıştır
   (dosya sistemi bunu bir "flush/FUA" komutuyla istemektedir). Maliyeti bu yüzden milisaniyeler
   düzeyindedir: uygulama örneği 01'de `fsync`'siz ~1.000.000 kayıt/sn, `fsync`'li ~1.100 kayıt/sn
   ölçülmüştür (yaklaşık **900 kat**).
2. **`fdatasync`** üst verinin yalnızca veriyi geri okumak için **gerekli** kısmını yazmaktadır
   (boyut gerekli; değiştirilme zamanı gereksiz). Sona eklemede boyut her seferinde değiştiği için
   kazanç küçüktür; `fallocate` ile önceden yer ayrılmışsa belirginleşebilmektedir (M5'te
   ölçülmektedir).
3. **Klasör de bir dosyadır.** Yeni oluşturulan bir dosyanın adı, klasörün içeriğinde (dizin
   girdisi) durmaktadır. Dosyanın `fsync` edilmesi klasörün `fsync` edildiği anlamına
   gelmemektedir. Çökme sonrasında verisi diskte olan ama **adı olmayan** bir dosya kalabilmektedir.
4. **Atomik değiştirme kalıbı.** Bir dosyanın (ör. shard haritası) yarım hâlinin hiçbir zaman
   görülmemesi için endüstride kullanılan sıra şudur:

```text
 1. tmp dosyasını oluştur, yaz     openat(O_CREAT|O_EXCL) + write
 2. tmp'yi fsync et                fsync(tmp)          ← veri diskte
 3. rename(tmp, asıl)              renameat            ← atomik ad değişimi
 4. klasörü fsync et               fsync(klasör)       ← ad değişimi diskte
```

   Herhangi bir adımda elektrik kesilirse dosya ya **eski** ya **yeni** hâlindedir. 2. adım
   atlanırsa (aşağıdaki ext4 öyküsü) "yeni ad, boş içerik" durumu ortaya çıkabilmektedir.
5. **`fsync` hatası bir kez raporlanmaktadır.** Linux'ta geri yazma (writeback) sırasında bir G/Ç
   hatası olursa çekirdek hatayı bir kez bildirmekte, sayfaları ise temiz işaretleyebilmektedir.
   Aynı `fsync`'i tekrar çağırmak "başarılı" dönebilmekte, ama veri diske hiç yazılmamış
   olabilmektedir. Tek güvenli davranış onay vermemek ve süreci durdurup kurtarmayı açılışta
   yapmaktır.

### Kitaplarda ve gerçek hayatta

- **OSTEP 39** ("Interlude: Files and Directories"): `fsync`, klasörün `fsync` edilmesi ve atomik
  `rename` kalıbını giriş düzeyinde anlatan en iyi kaynaktır. Bölüm ayrıca `strace`'i bir
  öğrenme aracı olarak kullanmaktadır.
- **OSTEP 42** ("Crash Consistency: FSCK and Journaling"): Bir yazmanın diskte neden birden çok
  bloğa dokunduğunu (veri, inode, bitmap) ve çökmenin bunları yarıda bırakabildiğini anlatmaktadır.
  Ödevdeki "iki dosya, 120 ve 119 kayıt" sorusuyla (örnek 02, egzersiz 4) doğrudan bağlantılıdır.
- **TLPI 13.3 ve APUE 3.13:** `sync`, `fsync`, `fdatasync`, `O_SYNC`, `O_DSYNC` arasındaki
  farkları tablolaştırmaktadır.
- **Öykü 1 — ext4 ve boş dosyalar (2009):** ext4 "gecikmeli blok ayırma" ile geldiğinde, `fsync`
  yapmadan "geçici dosyaya yaz → `rename`" kalıbını kullanan masaüstü uygulamalarının ayar dosyaları
  çökmeden sonra **sıfır bayt** olarak bulunmuştur. Sebep: `rename` (üst veri) diske veriden önce
  ulaşmıştır. Dosya sistemi geliştiricileri, POSIX'in bu sırayı hiçbir zaman garanti etmediğini,
  uygulamaların `fsync` yapması gerektiğini söylemiştir. Sonunda ext4'e bu kalıbı tanıyan bir
  sezgisel (`auto_da_alloc`) eklenmiştir. Buradan çıkan ders: Dosya sisteminin uygulamayı
  koruyacağına güvenilmemelidir; sıra 1-2-3-4'tür.
- **Öykü 2 — PostgreSQL "fsyncgate" (2018):** PostgreSQL yıllarca, başarısız bir `fsync`'in
  tekrar denenebileceğini varsaymıştır. Linux'ta hata sonrası sayfalar temiz işaretlendiği için
  ikinci `fsync` başarılı dönmüş ve veri sessizce kaybolmuştur. PostgreSQL bunun üzerine `fsync`
  hatasında veritabanını durduracak (panic) şekilde değiştirilmiştir. Rebello vd. (ATC 2020) aynı
  sorunu başka veritabanlarında da göstermiştir. Kılavuzdaki "Dikkat 2"nin kaynağı budur.
- **Pillai vd. (OSDI 2014):** SQLite, LevelDB, Git gibi yaygın uygulamaların çökme tutarlılığını
  sınamış ve çoğunda, dosya sisteminin davranışına bağlı olarak veri kaybına yol açan sıralama
  hataları bulmuştur. "Uzmanlar bile yanlış yapıyor" mesajı için kullanılabilir.

### Deneyler

**Demo C.1 — Atomik değiştirme `strace`'te** (`go/dosya`). Go ile 1-2-3-4 sırası:

```text
openat(AT_FDCWD, "k/harita-2157710079.tmp", O_RDWR|O_CREAT|O_EXCL|O_CLOEXEC, 0600) = 4
write(4, "shard-0: dugum-1,dugum-2\n", 25) = 25
fsync(4)                                = 0
close(4)                                = 0
renameat(AT_FDCWD, "k/harita-2157710079.tmp", AT_FDCWD, "k/harita.txt") = 0
openat(AT_FDCWD, "k", O_RDONLY|O_CLOEXEC) = 4
fsync(4)                                = 0
close(4)                                = 0
```

Dikkat edilecekler: `os.CreateTemp` `O_EXCL` kullanmaktadır (aynı adda dosya varsa hata verir).
`os.Rename` `strace`'te `renameat` olarak görünmektedir. Klasör `O_RDONLY` ile açılıp `fsync`
edilebilmektedir.

**Demo C.2 — `fsync` maliyeti:** Uygulama örneği 01 (`./yaz ... yok` ile `./yaz ... fsync`). Ek
olarak `strace -T -e trace=fsync ./yaz /tmp/m.dat 20 fsync` ile her `fsync`'in süresi satır satır
gösterilebilmektedir.

**Demo C.3 — "kill -9 yeterli mi?"** Elektrik kesmek her ortamda mümkün olmadığından şu düşünce deneyi
önerilmektedir: `fsync`'siz yazıp `kill -9` yapılan bir dosya hâlâ tamdır (veri çekirdekte).
Aynı dosya, sanal makine "güç kesme" ile kapatılırsa (VirtualBox'ta "Kapat → Gücü kes") kayıplar
görülebilmektedir. Ödevdeki testlerin `kill -9` kullandığı, dolayısıyla `fsync` eksikliğini
**yakalayamayacağı** açıkça söylenmelidir. Bu nedenle `fsync` savunmada ve kod okumasında
denetlenmektedir.

### Sık yanılgılar

- "`fsync` yapınca dosya güvendedir." Yeni dosyada klasör de `fsync` edilmelidir.
- "`O_SYNC` ile açarsam `fsync`'e gerek kalmaz." Doğrudur; ama her `write` ayrı bir `fsync`
  maliyetine dönüşmekte, grup commit imkânsızlaşmaktadır.
- "`fsync` hata verirse tekrar denerim." Öykü 2.
- "SSD'de `fsync` ucuzdur." Daha ucuzdur ama bellek kopyasına göre yine binlerce kat pahalıdır.
  Tüketici SSD'lerinin bir kısmı flush komutunu tam yerine getirmemekte, bu da ölçümleri
  iyimser gösterebilmektedir.

### Düşünme soruları

- **SC.1** Ödevde `Kaydet` önce `metin.dat`'ı, sonra `vektor.dat`'ı `fsync` etmektedir. Sıra ters
  olsaydı ve aradaki anda elektrik kesilseydi açılışta ne görülürdü? Hangisi kurtarılması daha
  kolay bir durumdur?
- **SC.2** Grup commit'te 10 isteğin verisi tek `fsync` ile yazılmaktadır. Hangi istemciye
  hangi anda `OK` dönülebilir?
- **SC.3** `fsync` `EIO` döndürdü. Düğüm ne yapmalıdır, neden?

---

## E. Dosya boyu: seyrek dosyalar, `ftruncate`, `fallocate`

### Ana fikir

1. **Boyut ile diskte kaplanan yer farklı kavramlardır.** `st_size` dosyanın mantıksal boyudur;
   `st_blocks` diskte gerçekten ayrılmış bloklardır. Yazılmamış bölgeler (**delikler**) yer
   kaplamamakta, okunduğunda sıfır dönmektedir.
2. **`ftruncate`** boyu değiştirmektedir: kısaltırsa sondaki veri gider, uzatırsa delik oluşur
   (yer ayrılmaz). Ödevdeki kurtarmada kısaltma için kullanılmaktadır.
3. **`fallocate`** gerçekten yer ayırmaktadır; `FALLOC_FL_KEEP_SIZE` ile boyu değiştirmeden.
   Disk doluysa hata **şimdi** alınmakta, yazma sırasında değil. Sonraki yazmalarda blok ayırma
   üst verisi değişmediği için `fdatasync` ucuzlayabilmektedir (M5).

### Kitaplarda

- **APUE 3.6** ("lseek"): Dosya sonunun ötesine `lseek` edip yazarak delikli dosya yapan küçük
  program ve `ls -l` ile `du` farkını gösteren çıktı klasiktir. Demo E.1 bunun genişletilmişidir.
- **TLPI 4.7 ve 5.8:** Delikler ve `ftruncate`.
- `man 2 fallocate`: `mode` argümanının değerleri ve hangi dosya sistemlerinin desteklediği.

### Deneyler

**Demo E.1** (`seyrek.c`) — dört dosya, dört davranış:

```text
delikli.dat    boyut  104857603 B, diskte       8192 B   ← 100 MB ötesine lseek + 3 bayt
kesik.dat      boyut  104857600 B, diskte          0 B   ← ftruncate(100 MB)
ayrilmis.dat   boyut  104857600 B, diskte  104857600 B   ← fallocate(0, 100 MB)
tutulmus.dat   boyut          0 B, diskte  104857600 B   ← fallocate(KEEP_SIZE, 100 MB)
```

`ls -ls` ile ilk sütunda (ayrılmış blok) aynı farklar görülmektedir. Son satır en
şaşırtıcı olanıdır: Boyu 0 olan dosya 100 MB yer kaplamaktadır.

**Ödevle bağlantı:**

- `mmap` uzunluğu `st_size`'tan hesaplanmaktadır. `fallocate` `mode = 0` ile ayrılmış bir dosyada
  sondaki sıfırlar "kayıt" gibi görünmektedir. Gerçek son CRC ile bulunmalıdır (kılavuz E, Dikkat).
- Kurtarmada `ftruncate`'ten sonra da `fsync` gerekmektedir.

### Düşünme soruları

- **SE.1** `cp` komutu delikli bir dosyayı kopyalarken delikleri korur mu? Nasıl anlaşılır?
  (İpucu: `cp --sparse`, `SEEK_HOLE`.)
- **SE.2** `vektor.dat` için `fallocate` ile 1 GB önceden ayrılsa açılıştaki "boyut 1544'ün katı
  mı?" denetimi ne olur?

---

## F. Bellek eşleme: `mmap` ailesi

### Ana fikir

1. **Sanal bellek ön bilgisi.** Her sürecin kendi sanal adres uzayı vardır; sayfa tablosu sanal
   sayfaları fiziksel çerçevelere eşlemektedir. Bir sayfaya ilk dokunuşta eşleme yoksa işlemci
   **page fault** üretmekte (CS:APP 8.1'deki "fault" türü istisna), çekirdek sayfayı bulup eşlemekte
   ve komutu yeniden çalıştırmaktadır. Program bunu fark etmemektedir.
2. **`mmap` dosyayı adres uzayına koymaktadır.** Eşlenen bölgedeki sanal sayfalar dosyanın
   sayfa önbelleğindeki sayfalarla **aynı fiziksel çerçevelere** bağlanmaktadır. `read`'de veri
   page cache'ten kullanıcı tamponuna kopyalanmaktadır; `mmap`'te kopya yoktur.

```text
 read():   disk ─DMA─► page cache ─CPU kopyası─► kullanıcı tamponu ─► iç çarpım
 mmap():   disk ─DMA─► page cache ◄──────────── sayfa tablosu ile doğrudan erişim ─► iç çarpım
```

3. **Minor ve major fault.** Sayfa zaten page cache'teyse çekirdek yalnızca sayfa tablosunu
   güncellemektedir (minor, mikrosaniyenin altı). Diskten okunması gerekiyorsa süreç uyumaktadır
   (major, mikrosaniyeler–milisaniyeler). M1'deki sıcak/soğuk önbellek farkının kaynağı budur.
4. **`MAP_SHARED` ile `MAP_PRIVATE`.** Paylaşımlı eşlemede belleğe yazılan dosyaya gitmektedir.
   Özel eşlemede ilk yazmada sayfanın **kopyası** çıkarılmaktadır (copy-on-write); dosya
   değişmemektedir. `fork` sonrasında ebeveyn ve çocuğun belleği de aynı mekanizmayla
   paylaşılmaktadır (H bölümüne köprü).
5. **Eşlemenin sınırları.** Eşleme oluşturulduğu andaki uzunluktadır. Dosya büyüdüğünde yeni veri
   eşlemenin dışında kalmaktadır (yenileme gerekir); dosya küçüldüğünde eşlemenin dosya sonundan
   sonraki sayfalarına dokunmak **`SIGBUS`** üretmektedir. `munmap` sonrasında eski adrese dokunmak
   ise **`SIGSEGV`** üretmektedir.
6. **Go ve GC.** `syscall.Mmap`'in döndürdüğü `[]byte` Go yığınında (heap) değildir; GC bu
   belleği taramamakta ve taşımamaktadır. `unsafe.Slice` ile `[]float32` olarak kopyasız
   okunabilmektedir. 1,5 GB'lık `vektor.dat` bu sayede GC'ye yük getirmemektedir.

### Kitaplarda

- **TLPI 49:** `mmap`'in dört kullanım biçimini (dosya/anonim × paylaşımlı/özel) bir tabloyla
  vermektedir. Tablonun çizilip incelenmesi önerilmektedir; ödev "dosya + paylaşımlı + salt okuma" hücresini
  kullanmaktadır. Aynı bölümde eşlemenin dosya sonunu aşan kısmında `SIGBUS` oluştuğunu
  şekille göstermektedir.
- **TLPI 50:** `madvise` ve `mincore`. Ödevdeki `onbellek` aracı `mincore` kullanmaktadır.
- **CS:APP 9.8:** Bellek eşlemeyi sanal belleğin bir uygulaması olarak, copy-on-write'ı `fork` ile
  birlikte anlatmaktadır. "`fork` neden ucuzdur?" sorusunun en iyi cevabı buradadır.
- **APUE 14.8:** `mmap` ile dosya kopyalayan program ve `read`/`write` ile karşılaştırma. Sonucun
  "her zaman daha hızlı değil" olması öğreticidir.
- **OSTEP 13–23:** Adres uzayı, sayfalama ve TLB için ön bilgi. Sanal bellek bilgisi
  eksikse önce OSTEP 18 (Paging: Introduction) okunmalıdır.

### Deneyler

**Demo F.1 — Page fault sayımı** (`eslem.c`, `getrusage` ile):

```text
anonim, 25600 sayfaya yazma: 25600 minor fault
dosya, 25600 sayfa okuma: 907 minor, 1 major fault
```

İlk satır tahminle örtüşmektedir: her sayfaya ilk dokunuş bir fault. İkinci satır
şaşırtıcıdır: 25.600 sayfa okunmuş ama yalnızca ~900 fault olmuştur. Sebep, çekirdeğin dosya
eşlemelerinde bir fault sırasında **komşu sayfaları da** (önbellekte hazır olanları) eşlemesidir
("fault-around"). Ders: Fault sayısı sayfa sayısına eşit değildir; ölçülmeden yorumlanmamalıdır.

**Demo F.2 — Copy-on-write:**

```text
MAP_PRIVATE: bellekte KOPY, dosyada ASIL
MAP_SHARED : bellekte ORTK, dosyada ORTK
```

**Demo F.3 — SIGBUS:** 4 sayfalık bir eşleme yapılmakta, dosya 1 sayfaya kısaltılmaktadır:

```text
1. sayfa: 79
SIGBUS yakalandı: dosya sonunun ötesindeki sayfaya dokunuldu
```

Ödevle bağlantı: Kurtarmada `ftruncate` ile kısaltılan `vektor.dat` hâlâ eski uzunlukta eşliyse
arama süreci `SIGBUS` ile çökmektedir. Bu yüzden kurtarma, eşleme kurulmadan **önce**
yapılmalıdır.

**Demo F.4 — Go'da `mmap`** (`go/mmap`):

```text
openat(AT_FDCWD, "v.dat", O_RDONLY|O_CLOEXEC) = 4
fstat(4, {st_mode=S_IFREG|0644, st_size=8388608, ...}) = 0
mmap(NULL, 8388608, PROT_READ, MAP_SHARED, 4, 0) = 0x77cf8a860000
close(4)                                = 0          ← dosya kapandı, eşleme yaşıyor
munmap(0x77cf8a860000, 8388608)         = 0
```

### Sık yanılgılar

- "`mmap` her zaman `read`'den hızlıdır." Sıralı tek geçişte fark küçük olabilmektedir; `mmap`
  kurulum, fault ve TLB maliyeti getirmektedir. Uygulama örneği 03'te ölçülmektedir.
- "`mmap` dosyayı belleğe yükler." Yalnızca adres aralığı ayırmaktadır; sayfalar dokunuldukça
  getirilmektedir.
- "`munmap` sonrası Go dilimi güvenlidir, GC korur." Korumamaktadır; `SIGSEGV`.

### Düşünme soruları

- **SF.1** `read` sürümünde minor fault neden `mmap` sürümünden fazla çıkmaktadır (örnek 03)?
- **SF.2** Ödevde `vektor.dat` büyürken eşleme nasıl yenilenmeli, eski eşlemeyi kullanan
  goroutine'ler ne olmalıdır?
- **SF.3** `fork` sonrası çocuk 1 GB'lık bir diziyi yalnızca okursa fiziksel bellek kullanımı ne
  kadar artar? Bir baytını yazarsa?

---

## G. Önbellek ve ölçüm

### Ana fikir

1. **Ölçümün üç kuralı:** (a) Önce **ne** ölçüldüğü tanımlanmalıdır (duvar saati mi, CPU mu,
   çağrı sayısı mı, fault mu?). (b) Sıcak ve soğuk önbellek ayrılmalıdır. (c) Her ölçüm en az üç
   kez tekrarlanmalı, ortanca verilmelidir. Bu materyaldeki süreler bile iki çalıştırma arasında
   2–3 kat oynamıştır.
2. **Saat seçimi.** Süre ölçümünde `CLOCK_MONOTONIC` kullanılmalıdır; `CLOCK_REALTIME` (duvar
   saati) NTP düzeltmesiyle geri gidebilmektedir. Go'nun `time.Now()` değeri her iki saati de
   taşımakta, `time.Since` monoton olanı kullanmaktadır.
3. **`getrusage`** tek çağrıda kullanıcı CPU, çekirdek CPU, fault ve bağlam değişimi sayılarını
   vermektedir. Duvar saati ile (kullanıcı + çekirdek) CPU süresi karşılaştırıldığında farkın
   bekleme (disk, ağ, kilit) olduğu anlaşılmaktadır. `/usr/bin/time -v` aynı bilgiyi dışarıdan
   vermektedir.
4. **Soğuk önbellek.** `echo 3 > /proc/sys/vm/drop_caches` bütün sistemi etkilemekte ve root
   istemektedir. Tek bir dosya için `posix_fadvise(POSIX_FADV_DONTNEED)` yeterlidir; kirli sayfalar
   atılamadığından önce `fdatasync` yapılmalıdır. `mincore` ile sonucun doğruluğu
   denetlenebilmektedir. Ödevde bu iş için `onbellek durum|bosalt` aracı hazır verilmiştir.

### Kitaplarda

- **TLPI 36** (`getrusage`) ve **TLPI 10/23** (saatler).
- **LSP 4** ("Advice for Normal File I/O"): `posix_fadvise` ve `readahead`.
- **CS:APP 5** (program performansının ölçülmesi ve iyileştirilmesi); **Brendan Gregg, *Systems Performance*** (2. baskı,
  2020) USE yöntemi ve "önce ölç" disiplini için ek kaynak olarak önerilebilir.

### Deneyler

- Demo 0.1'deki vDSO sonucu burada tekrar hatırlatılmalıdır: `time.Now()` çağrıları M3'teki
  `strace` sayımına girmemektedir.
- Ödevdeki araçlar (`vektor-deposu/README.md` 4.1): `onbellek durum vektor.dat` → `bosalt` →
  `durum` (yüzde 100 → yüzde 0), ardından `yuk sor` ile soğuk ilk sorgu süresi ölçülmektedir.

### Düşünme soruları

- **SG.1** Bir programın duvar saati süresi 10 sn, kullanıcı CPU 1 sn, çekirdek CPU 1 sn. Kalan
  8 sn nereye gitmiştir? Hangi araçla doğrulanabilir?
- **SG.2** `posix_fadvise(DONTNEED)` neden kirli sayfaları atmamaktadır? Atsaydı ne olurdu?

---

## H. Process ve pipe

### Ana fikir

1. **Unix'in iki adımlı process modeli.** Yeni bir program `fork` (kopyala) + `exec` (programı
   değiştir) ile başlatılmaktadır. Aradaki boşlukta çocuk kendi ortamını hazırlamaktadır:
   tanımlayıcıları `dup2` ile 0/1/2'ye yerleştirmek, sinyal ayarı (`prctl`), klasör değiştirmek.
   Kabuğun `cmd < in > out` yönlendirmesi tam olarak bu boşlukta yapılmaktadır.
2. **`fork` neden ucuzdur?** Bellek kopyalanmamakta, sayfa tabloları copy-on-write ile
   paylaşılmaktadır (F bölümü, Demo F.2).
3. **`vfork` ve `CLONE_VM`.** Hemen `exec` yapacak bir çocuk için sayfa tablolarını kopyalamak
   bile gereksizdir. `vfork`'ta çocuk ebeveynin belleğini **paylaşmakta**, ebeveyn çocuk `exec`
   yapana kadar beklemektedir. **Go'nun `exec.Command` kodu tam olarak bunu kullanmaktadır**
   (Demo H.1). Go, çok thread'li bir çalışma zamanında `fork`'un güvenli olmaması nedeniyle
   kullanıcıya `fork` sunmamaktadır.
4. **pidfd.** Klasik `kill(pid, ...)` çağrısında bir yarış vardır: Çocuk ölüp beklenmişse PID
   başka bir sürece verilmiş olabilmekte, sinyal yanlış sürece gitmektedir. pidfd, süreci gösteren
   bir dosya tanımlayıcısıdır; süreç ölse bile başka bir süreci göstermemektedir. Go 1.23 ve sonrası
   Linux'ta `Process.Kill` → `pidfd_send_signal`, `Wait` → `waitid(P_PIDFD, ...)` olmuştur.
5. **Zombi ve yetim.** Ölen çocuğun çıkış durumu ebeveyn `wait` yapana kadar çekirdekte tutulmaktadır
   (zombi, `Z`). Ebeveyn önce ölürse çocuk `init`'e (ya da bir "subreaper"a) devredilmektedir
   (yetim). `PR_SET_PDEATHSIG`, ebeveyn ölünce çocuğa sinyal gönderilmesini istemektedir;
   ödevde embedder'ın yetim kalmaması bununla sağlanmaktadır.
6. **Pipe.** Çekirdekte 64 KiB'lık (varsayılan) bir halka tampondur. Doluysa yazan, boşsa okuyan
   uyumaktadır. `PIPE_BUF` (4096) baytı aşmayan yazmalar atomiktir. Okuyan, **bütün** yazma uçları
   kapanınca EOF almaktadır; kapatılmamış tek bir uç (ör. ebeveynde unutulmuş yazma ucu) okuyanı
   sonsuza kadar bekletmektedir.

### Kitaplarda

- **OSTEP 5** ("Interlude: Process API"): `fork`/`exec`/`wait` üçlüsünü üç kısa programla
  anlatmakta, neden iki ayrı çağrı olduğunu (kabuk yönlendirmesi) açıklamaktadır. Ders buradan
  başlatılabilir.
- **APUE 8:** `fork` sonrası tanımlayıcıların paylaşımı (Demo A.1 ile bağlantılı), zombiler,
  `wait` makroları. 8.6'daki "çift fork ile zombiyi önleme" hilesi ilginç bir ek örnektir.
- **TLPI 24–28:** `vfork` ve `clone` bayrakları (28.2). Demo H.1'deki bayraklar burada tek tek
  açıklanmaktadır.
- **TLPI 44 ve APUE 15.2:** Pipe, `PIPE_BUF`, kullanılmayan uçların kapatılması.
- **CS:APP 8.4:** `fork`'u süreç grafiğiyle çizmektedir. "Bu program kaç satır basar?" türü
  sınav soruları için en iyi kaynaktır.

### Deneyler

**Demo H.1 — Go bir çocuğu nasıl başlatır?** (`go/exec`: `/bin/sleep 5` başlatılıp 100 ms sonra
öldürülmektedir.) `strace -f -qq`, thread açılışları ve `PR_SET_VMA` satırları süzülmüştür:

```text
pidfd_open(858, 0)          = 9                                  ┐ Go'nun pidfd desteğini
waitid(P_PIDFD, 9, ..., WEXITED, NULL) = -1 ECHILD              │ denetlemesi (kendine pidfd)
pidfd_send_signal(9, 0, NULL, 0) = 0                             ┘
clone(child_stack=NULL, flags=CLONE_VM|CLONE_PIDFD|CLONE_VFORK, parent_tid=[10]) = 863   ┐ CLONE_PIDFD
waitid(P_PIDFD, 10, {... CLD_EXITED ...}, WEXITED|__WCLONE, NULL) = 0                    ┘ denemesi
pipe2([9, 10], O_CLOEXEC)   = 0
clone(child_stack=NULL, flags=CLONE_VM|CLONE_PIDFD|CLONE_VFORK|SIGCHLD   ← asıl çocuk
[çocuk] prctl(PR_SET_PDEATHSIG, SIGKILL) = 0
[çocuk] dup3(4, 0, 0)               = 0                          ← stdin
[çocuk] dup3(7, 1, 0)               = 1                          ← stdout
[çocuk] dup3(8, 2, 0)               = 2                          ← stderr
[çocuk] execve("/bin/sleep", ["/bin/sleep", "5"], ...)
pidfd_send_signal(11, SIGKILL, NULL, 0) = 0                      ← Process.Kill()
waitid(P_PIDFD, 11, ...)                                         ← Wait()
--- SIGCHLD {si_code=CLD_KILLED, si_status=SIGKILL ...} ---
```

Çıktıdan çıkan sonuçlar:

- Çocuk `fork` ile değil, `clone(CLONE_VM|CLONE_VFORK|CLONE_PIDFD)` ile oluşturulmaktadır: bellek
  paylaşılmakta (`CLONE_VM`), ebeveyn `execve`'ye kadar beklemekte (`CLONE_VFORK`), çocuğun pidfd'si
  aynı çağrıda alınmaktadır (`CLONE_PIDFD`). **`clone3` kullanılmamaktadır.**
- Go, `dup2` yerine `dup3` çağırmaktadır. `dup3`'ün `O_CLOEXEC` bayrağı vermeden çağrılması,
  0/1/2'nin `execve`'den sağ çıkmasını sağlamaktadır.
- İlk üç satır ve ilk `clone` bir kez yapılan **yetenek denetimleridir**; program her
  `exec.Command`'da bunları tekrarlamamaktadır.
- Thread açılışları `clone(... CLONE_THREAD ...)` ile görünmektedir; thread de süreç de aynı
  çağrıyla, farklı bayraklarla oluşturulmaktadır. Bu, Linux'un "thread = belleği paylaşan süreç"
  modelini göstermektedir.

**Demo H.2 — C'de `fork`** (`ofset fork`):

```text
clone(child_stack=NULL, flags=CLONE_CHILD_CLEARTID|CLONE_CHILD_SETTID|SIGCHLD, child_tidptr=...) = 870
wait4(-1, NULL, 0, NULL)    = 870
--- SIGCHLD {si_code=CLD_EXITED, si_status=0 ...} ---
```

glibc'nin `fork()` fonksiyonu da `fork` sistem çağrısını değil, `clone`'u çağırmaktadır;
`CLONE_VM` yoktur, yani bellek copy-on-write ile ayrılmaktadır.

**Demo H.3 — Zombi ve kısa okuma:** Uygulama örneği 04 (`./ebeveyn oldur` → `ps` çıktısında `Z`;
`./ebeveyn-go tekread`).

### Sık yanılgılar

- "`exec` yeni bir süreç oluşturur." PID aynı kalmaktadır; yalnızca program değişmektedir.
- "Çocuğu öldürmek yeterlidir." Beklenmezse zombi kalmaktadır; uzun yaşayan bir sunucuda zombiler
  süreç tablosunu doldurabilmektedir.
- "Ebeveyn ölünce çocuk da ölür." Ölmemektedir; `PR_SET_PDEATHSIG` gerekmektedir.

### Düşünme soruları

- **SH.1** `strace -e trace=clone3` ile bir Go programının çocuk başlattığı görülebilir mi?
  Hangi süzgeç doğrudur?
- **SH.2** Koordinatör embedder'ın stdin'ine yazdığı pipe'ın yazma ucunu kapatmayı unutursa
  embedder ne zaman sonlanır?
- **SH.3** `kill(pid, SIGKILL)` ile `pidfd_send_signal(pidfd, SIGKILL)` arasındaki fark hangi
  zamanlama senaryosunda önem kazanır?

---

## I. Sıfır kopya ve ağ

### Ana fikir

1. **Kopya sayımı.** Bir dosyanın sokete `read` + `write` ile gönderilmesinde veri dört kez
   taşınmaktadır:

```text
 read+write:   disk ─DMA─► page cache ─CPU─► kullanıcı tamponu ─CPU─► soket tamponu ─DMA─► ağ kartı
               (her parça için 2 sistem çağrısı, 2 CPU kopyası)

 sendfile:     disk ─DMA─► page cache ────────────CPU─────────────► soket tamponu ─DMA─► ağ kartı
               (1 çağrı; kullanıcı tamponu yok. Ağ kartı scatter/gather destekliyorsa
                soket tamponu kopyası da kalkmaktadır)
```

2. **`copy_file_range`** dosyadan dosyaya aynı fikri uygulamaktadır. Bazı dosya sistemlerinde
   (Btrfs, XFS reflink, NFS sunucu tarafı kopya) veri hiç taşınmadan blok paylaşımıyla
   kopyalanabilmektedir.
3. **`splice`** uçlardan birinin pipe olmasını gerektirmektedir; soketten dosyaya kopyasız aktarım
   soket → pipe → dosya biçiminde yapılmaktadır.
4. **Go bunları kendisi seçmektedir.** `io.Copy`, hedef ve kaynağın türüne bakıp
   (`ReaderFrom`/`WriterTo` arayüzleri) uygun çağrıyı kullanmaktadır.
5. **Ağ: epoll ve Go netpoller.** Go soketleri bloklamayan (non-blocking) modda açmaktadır.
   Çağrı `EAGAIN` dönerse goroutine park edilmekte, soket `epoll`'a kayıtlı olduğundan hazır
   olunca uyandırılmaktadır. Programcı bloklayan kod yazmakta, çalışma zamanı olay döngüsünü
   gizlemektedir.

### Kitaplarda

- **TLPI 61.4:** `sendfile` (ve Linux'a özgü `TCP_CORK` ile başlık + dosya gönderimi).
- **LSP 4** ve **TLPI 63:** `select`/`poll`/`epoll` karşılaştırması; düzey tetiklemeli ve kenar
  tetiklemeli bildirim. Dan Kegel'in "The C10K problem" yazısı tarihsel bağlam için önerilebilir.
- **Palaniappan ve Nagaraja (2008):** Yukarıdaki kopya şeklinin kaynağıdır; Kafka belgeleri de
  tüketiciye veri gönderimini bu makaleye dayandırmaktadır (uygulama README'sindeki "Genel kültür"
  bölümü).

### Deneyler

**Demo I.1 — `io.Copy` hangi çağrıyı seçer?** (`go/kopya`, 256 MB)

```text
dosya → dosya:
 99.88    0.157157       78578         2           copy_file_range
  0.12    0.000182          26         7           read

dosya → TCP soketi (alıcı aynı programda, io.Discard'a okuyor):
 88.67    0.429054          13     32778           read        ← alıcı tarafın okumaları
 11.33    0.054822          83       657       288 sendfile    ← gönderen
```

Çıktıdan çıkan sonuçlar:

- Kodda hiç `sendfile` ya da `copy_file_range` yazılmamıştır; ikisi de `io.Copy`'nin seçimidir.
  Ödevdeki yeniden kopyalama bonusunda bu nedenle **`strace` kanıtı** istenmektedir.
- 256 MB dosyadan dosyaya **2 çağrıda** kopyalanmıştır (ikincisi dosya sonunu gören 0 dönüşüdür).
- `sendfile`'ın 288 "hata"sı `EAGAIN`'dir: Soket tamponu dolunca bloklamayan soket bekletmek yerine
  hata dönmekte, goroutine netpoller'da beklemektedir. Bu, Go'nun ağ modelini `strace`'te görmenin
  en kolay yoludur.
- Alıcı tarafta 32.778 `read` vardır: Sıfır kopya yalnızca **gönderen** tarafı hızlandırmaktadır
  (uygulama örneği 05, egzersiz 1).

### Düşünme soruları

- **SI.1** `sendfile` neden sokete-dosya yönünde kullanılamaz?
- **SI.2** `strace` çıktısındaki `sendfile ... = -1 EAGAIN` satırları bir hata mıdır?
- **SI.3** Bonusta `io.Copy(conn, f)` yazıldı ama `strace`'te `sendfile` görünmüyor. Olası
  nedenler nelerdir? (İpucu: `conn`'un türü, araya giren bir sarmalayıcı.)

---

## J. Eşzamanlılık: `futex`

### Ana fikir

1. **Kilit almak çoğu zaman sistem çağrısı değildir.** `sync.Mutex.Lock` önce kullanıcı modunda
   atomik bir karşılaştır-değiştir (CAS) komutu denemektedir; kilit boşsa iş bitmiştir. Yalnızca
   kilit doluysa (çekişme varsa) thread çekirdekte `futex(FUTEX_WAIT)` ile uyutulmakta, kilidi
   bırakan `futex(FUTEX_WAKE)` ile uyandırmaktadır. "futex" adı "fast userspace mutex"ten
   gelmektedir.
2. **Go'da iki katman vardır.** Goroutine'ler kilitte beklerken önce Go zamanlayıcısında park
   edilmektedir (sistem çağrısı yok). `futex`, işi kalmayan **thread**'lerin (M) uyutulması için
   kullanılmaktadır. Bu nedenle `futex` sayısı kilit çekişmesinin dolaylı bir göstergesidir.

### Kitaplarda

- **Drepper, *Futexes Are Tricky*:** Basit görünen bir futex kilidinin üç sürümünü verip ilk
  ikisindeki hataları göstermektedir. İlk (hatalı) sürümün neden hatalı olduğunun incelenmesi öğreticidir.
- **OSTEP 28** ("Locks"): Linux futex tabanlı kilidi ve iki aşamalı kilit fikrini anlatmaktadır.
- **TLPI 30:** Pthread mutex'lerinin kullanımı (futex'in üstündeki katman).

### Deneyler

**Demo J.1** (`go/mutex`): Bir sayaç bir milyon kez kilitlenip artırılmaktadır.

| Mod | `futex` çağrısı |
|---|---:|
| Tek goroutine (çekişme yok) | 17–23 |
| 8 goroutine (çekişme var) | ~2.430–2.480 |

Tek goroutine'de bir milyon `Lock`/`Unlock` çiftine karşılık görülen ~20 `futex` tamamen Go
çalışma zamanınındır. Çekişmede bile sayı bir milyon değil birkaç bindir; çünkü bekleyen
goroutine'lerin çoğu thread uyutulmadan park edilmektedir.

**Ödevle bağlantı:** M3'te `Ara` ve `Kaydet` eşzamanlı çalışırken `futex` sayısının artması,
`sync.RWMutex` üzerinde çekişme olduğunu göstermektedir. Okuma kilidinin (`RLock`) aramaları
birbirinden bağımsız çalıştırması beklenmektedir.

### Düşünme soruları

- **SJ.1** `strace -c` çıktısında `futex` sayısı sıfır değilse programda kilit çekişmesi var
  demek midir?
- **SJ.2** `sync.Mutex` yerine kanal kullanılsaydı `futex` sayısı değişir miydi? (Cevap ölçülerek
  verilmelidir.)

---

## strace okurken görülen "gürültü"

Go programlarının `strace` çıktısında en çok soru doğuran satırlar şunlardır; bunların bir kez
öğrenilmesi zaman kazandırmaktadır:

| Satır | Anlamı |
|---|---|
| `--- SIGURG {si_code=SI_TKILL ...} ---` | Go zamanlayıcısının uzun çalışan goroutine'i kesmek için thread'e gönderdiği sinyal (asenkron preemption). Hata değildir. `GODEBUG=asyncpreemptoff=1` ile kapatılabilmektedir. |
| `prctl(PR_SET_VMA, PR_SET_VMA_ANON_NAME, ..., " Go: heap")` | Go'nun bellek bölgelerine ad vermesidir; `/proc/<pid>/maps`'te görülmektedir. |
| `rt_sigaction` (100'den fazla) | Açılışta her sinyal için işleyici kurulması. |
| `clone(... CLONE_THREAD ...)` | Yeni bir işletim sistemi thread'i (Go'da M). Süreç değildir. |
| `futex` | J bölümü. |
| `epoll_pwait`, `nanosleep` | Netpoller ve zamanlayıcının boşta beklemesi. |
| `... <unfinished ...>` / `<... resumed>` | `-f` ile birden çok thread izlenirken bir çağrının araya giren başka bir çağrı yüzünden iki satıra bölünmesi. |

Önerilen süzgeçler: `-qq` (ekleme/çıkış iletilerini gizler), `-e trace=%file`, `-e trace=%desc`,
`-e trace=%process`, `-e '!futex,nanosleep,epoll_pwait,rt_sigaction,rt_sigprocmask'`. Ayrıntılar
system-calls-with-go reposundaki `STRACE.md`'dedir.

---

## Düşünme sorularının cevapları

**S0.1** Glibc ve Go `clock_gettime`'ı vDSO üzerinden, çekirdeğe girmeden yapmaktadır. Çekirdek
o saat türü için vDSO desteği vermiyorsa (bazı sanal makinelerde saat kaynağı vDSO'ya uygun
değilse) ya da çağrı `syscall()` ile zorla yapılırsa görünmektedir.

**S0.2** Programın çok sayıda sistem çağrısı yaptığını göstermektedir; çünkü `strace` her çağrıya
sabit bir maliyet eklemektedir. Programın kendi hızı hakkında bir şey söylememektedir.

**S0.3** `errno`'dan, **hemen**, başka bir kütüphane çağrısı yapılmadan okunmalıdır; aradaki
`printf` gibi bir çağrı `errno`'yu değiştirebilmektedir. Go'da hata değeri doğrudan dönüldüğü
için bu sorun yoktur.

**SA.1** Ebeveyn ve çocuk aynı açık dosya kaydını, dolayısıyla aynı ofseti paylaşmaktadır; her
`write` ofseti ilerletmektedir. Ezmemek araya karışmamak demek değildir: Satırların sırası
zamanlamaya bağlıdır (ölçümde önce ebeveynin üç satırı gelmiştir, her çalıştırmada böyle olmak
zorunda değildir).

**SA.2** `open` en küçük boş numarayı, yani 1'i dönmektedir; `printf` çıktısı dosyaya gitmektedir.
Kabuk `cmd > dosya` için çocukta `open` + `dup2(fd, 1)` + `exec` yapmaktadır.

**SA.3** İki düğüm aynı `O_APPEND` dosyaya kayıt ekleyip farklı bellek içi indeksler tutmakta,
ofset haritaları tutarsızlaşmaktadır. `flock(LOCK_EX|LOCK_NB)` ikinci düğümün açılışta hata alıp
durmasını sağlamaktadır. Tavsiye niteliğinde olduğundan kilide bakmayan bir araç (ör. `cat >>`)
engellenmemektedir; farklı makinelerdeki (NFS) düğümlerde de güvenilir değildir.

**SB.1** `os.Exit` ertelenmiş (`defer`) fonksiyonları çalıştırmamaktadır; tampondaki veri
kaybolmaktadır. `kill -9`'da da kaybolmaktadır (veri hâlâ süreç belleğindedir). Elektrik
kesilmesinde tampondaki veri de, `Flush` edilmiş ama `fsync` edilmemiş veri de kaybolabilmektedir.

**SB.2** 4 KiB'ta bile süre artık çağrı maliyetinden çok bellek kopyası ve page cache işlemlerinden
oluşmaktadır; çağrı sayısının azalması yalnızca çağrı maliyeti kısmını küçültmektedir (Amdahl).

**SB.3** `Seek` + `Read` iki çağrıdır ve ofset paylaşılmaktadır. Aynı tanımlayıcıda eşzamanlı
iki `Getir` (ya da `O_APPEND` olmadan bir yazma) varsa bir goroutine'in `Seek`'i ile `Read`'i
arasında diğeri ofseti değiştirmekte, yanlış kayıt okunmaktadır.

**SC.1** Ters sırada `vektor.dat` kaydı olup `metin.dat` kaydı olmayan bir durum oluşabilirdi:
metni olmayan bir vektör aramada bulunur ama `Getir` başarısız olur. Ödevdeki sırada ise metni olup
vektörü olmayan kayıt kalabilmektedir; bu kayıt aramada hiç bulunmadığı için zararsızdır ve
açılışta fazla metin kaydı kesilerek kolayca düzeltilmektedir.

**SC.2** Yalnızca verisi o `fsync`'ten **önce** `write` edilmiş istekler `fsync` döndükten
**sonra** onaylanabilmektedir. `fsync` sürerken gelen istekler bir sonraki gruba kalmaktadır.

**SC.3** `OK` dönmemeli, düğüm durmalı (süreç sonlandırılmalı) ve açılışta kurtarma yapılmalıdır.
Tekrar `fsync` denemek, sayfalar temiz işaretlendiği için yanlış bir başarı verebilmektedir
(fsyncgate).

**SE.1** GNU `cp` varsayılan olarak delikleri bulmaya çalışmaktadır (`--sparse=auto`).
`ls -ls` ya da `du` ile ayrılmış blok sayısı karşılaştırılarak anlaşılmaktadır.

**SE.2** Boyut 1 GB olduğu için denetim, 1 GB 1544'ün katı değilse açılışı reddetmektedir; katıysa
geçmektedir ama sondaki sıfırlar kayıt sanılmaktadır. `mode = 0` yerine `FALLOC_FL_KEEP_SIZE`
kullanılması ya da gerçek sonun CRC ile bulunması gerekmektedir.

**SF.1** `read` sürümü dosyanın tamamı için `malloc` ile büyük bir tampon almakta, bu anonim
belleğin her sayfasına ilk dokunuşta bir minor fault oluşmaktadır (Demo F.1'in ilk satırı).
`mmap` sürümünde ise fault-around nedeniyle fault sayısı sayfa sayısından çok küçüktür.

**SF.2** Yeni eşleme kurulmalı (ör. `mremap` ya da `munmap`+`mmap`, veya baştan büyük eşleme), işaretçi
yazma kilidi altında değiştirilmeli, eski eşleme ancak onu kullanan bütün aramalar bittikten sonra
(okuma kilitleri bırakılınca) kaldırılmalıdır.

**SF.3** Yalnızca okuyorsa neredeyse hiç artmaz (sayfalar paylaşılmaktadır). Bir bayt yazarsa yalnızca
o baytın bulunduğu **sayfa** (4 KiB) kopyalanmaktadır.

**SG.1** Bekleme: disk G/Ç'si, ağ, kilit ya da `sleep`. `/usr/bin/time -v` çıktısındaki gönüllü bağlam
değişimleri ve major fault'lar, `strace -T` ile uzun süren çağrılar ya da `getrusage` farkı ile
doğrulanabilmektedir.

**SG.2** Kirli sayfalar henüz diskte olmayan tek kopyadır; atılsaydı veri kaybolurdu.

**SH.1** Görülemez; Go çocuğu `clone` ile (`CLONE_VFORK`) oluşturmaktadır. Doğru süzgeç
`-e trace=clone,clone3,execve` ya da `-e trace=%process`'tir.

**SH.2** Hiçbir zaman (koordinatör kapanana kadar): Embedder stdin'den okurken EOF almamaktadır,
çünkü açık bir yazma ucu vardır.

**SH.3** Çocuk ölmüş, ebeveyn `wait` ile toplamış ve PID başka bir yeni sürece verilmişse
`kill(pid)` ilgisiz bir süreci öldürmektedir. pidfd ise yalnızca ilk süreci göstermekte, o süreç
yoksa `ESRCH` dönmektedir.

**SI.1** `sendfile`'ın giriş tarafı `mmap` edilebilen (sayfa önbelleğinde duran) bir dosya
olmalıdır; soketin verisi sayfa önbelleğinde durmamaktadır. Bu yön için `splice` (soket → pipe →
dosya) kullanılmaktadır.

**SI.2** Değildir; bloklamayan soketin "şimdi yer yok" demesidir. Go goroutine'i park edip soket
yazılabilir olunca çağrıyı tekrarlamaktadır.

**SI.3** `conn` bir `*net.TCPConn` değilse (ör. TLS bağlantısı, `bufio.Writer` ya da kendi
sarmalayıcı türü) ya da kaynak bir `*os.File` değilse (ör. `bufio.Reader` ya da kendi
sarmalayıcı türü; `io.LimitReader` ile sarılmış `*os.File` ise desteklenmektedir) `io.Copy` hızlı yolu seçememekte, `read`+`write` döngüsüne
düşmektedir.

**SJ.1** Değildir; Go çalışma zamanı çekişme olmadan da ~20 `futex` yapmaktadır (Demo J.1).
Karşılaştırma, çekişmesiz bir taban ölçümle yapılmalıdır.

**SJ.2** Açık uçlu sorudur; ölçülmeden cevaplanmamalıdır. `go/mutex` programı kanalla
yeniden yazılmalı ve `strace -f -c -e trace=futex` ile ölçülmelidir.
