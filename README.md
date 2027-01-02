# Lampu Meja LED Strip Otomatis

Lampu meja LED strip otomatis berbasis ATmega328P (Tugas Besar Dasar Mikrokomputer 2026).
Lampu menyala otomatis berdasarkan intensitas cahaya ruangan (LDR, input analog) dengan
ambang yang diatur potensiometer, dan status ditampilkan di LCD.

## Lihat online

- [Situs utama](https://ladishash.github.io/lampu-meja-otomatis/)
- [Layout PCB bolong 38×80](https://ladishash.github.io/lampu-meja-otomatis/designs/pcb-layout.html)
- [Model 3D maket meja](https://ladishash.github.io/lampu-meja-otomatis/designs/desk-3d-model.html)

## Isi repositori

| Folder | Isi |
| --- | --- |
| `firmware/lampu_meja_otomatis/` | Kode utama (`lampu_meja_otomatis.ino`), dibuka dengan Arduino IDE |
| `hardware/kicad/` | Skematik KiCad (`mikom_desk_lamp.kicad_sch`, `.kicad_pro`) |
| `hardware/diagrams/` | Diagram blok dan flowchart (`.drawio` + PNG) |
| `site/public/designs/` | Layout PCB bolong 38×80 dan model 3D maket meja (HTML interaktif) |
| `site/` | Situs Next.js (shadcn/ui) yang menampilkan file desain HTML |

Catatan as-built: D1 1N4007, C6 10 µF (input 7805), C7 100 µF (output 7805), LED power + 330 Ω, 3× 100 nF.

## Menjalankan situs

```bash
cd site
npm install
npm run dev
```

Buka http://localhost:3000. File HTML desain juga bisa dibuka langsung dari `site/public/designs/`.
