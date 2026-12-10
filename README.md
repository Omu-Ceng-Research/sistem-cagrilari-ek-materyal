# Sistem Çağrıları — Ek Materyal ve Püf Noktaları

Sistem Programlama dersindeki **sistem çağrıları başvuru kılavuzu**
([vektor-deposu/uygulama/README.md](https://github.com/Omu-Ceng-Research/vektor-deposu/blob/main/uygulama/README.md))
için ek materyal, ölçülmüş deneyler ve püf noktaları bu repoda verilmektedir.

| Dosya | İçerik |
|---|---|
| [sistem-cagrilari-ek-materyal.md](sistem-cagrilari-ek-materyal.md) | Kaynaklar, önerilen çalışma planı, kılavuzun A–J gruplarına göre ana fikirler, ölçülmüş deneyler, sık yanılgılar, düşünme soruları ve cevapları |
| [demolar/](demolar/) | Deneylerin C ve Go kaynakları |

Deneyler `sysprog-go` imajında tek komutla yeniden üretilebilmektedir:

```bash
bash demolar/calistir.sh hizli    # ~1 dk
bash demolar/calistir.sh          # ~4 dk (1 ve 16 baytlık tampon denemeleri dahil)
```

Sayılar 2026-12-10'da Linux 7.0, glibc 2.41, Go 1.27.4 ile ölçülmüştür; süreler makineye göre
değişmekte, çağrı sayıları ve oranlar ise kararlı kalmaktadır.
