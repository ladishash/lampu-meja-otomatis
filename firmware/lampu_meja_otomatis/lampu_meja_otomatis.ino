#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Lampu Meja LED Strip Otomatis (ATmega328P)
// LDR membaca cahaya ruangan, potensio mengatur batas (ambang).
// Ruangan lebih gelap dari batas -> relay menyalakan LED strip.

// ===== Konfigurasi =====
LiquidCrystal_I2C lcd(0x27, 16, 2);  // alamat I2C LCD (cek pakai I2C scanner kalau beda)

const int PIN_LDR   = A0;
const int PIN_POT   = A1;
const int PIN_RELAY = 2;

// Modul relay aktif LOW: pin LOW = relay nyala, HIGH = relay mati
const int RELAY_ON  = LOW;
const int RELAY_OFF = HIGH;

// Histeresis: lampu baru ON di bawah (H - 40) dan baru OFF di atas (H + 40),
// supaya lampu tidak kedip-kedip saat cahaya pas di sekitar batas.
const int HISTERESIS = 40;

bool lampuNyala = false;
int nilaiSaatOn  = -1;   // nilai S terakhir saat lampu berubah jadi ON
int nilaiSaatOff = -1;   // nilai S terakhir saat lampu berubah jadi OFF

// ===== LCD terbalik 180 derajat =====
// Teks dibalik urutan kolom dan barisnya, lalu tiap huruf diputar 180 derajat.
// Huruf yang sudah simetris/ada pasangannya di ROM LCD dipakai langsung,
// sisanya dibuat sebagai karakter custom (LCD hanya punya 8 slot).
const uint8_t F_L[7] = {0b10000,0b10000,0b10000,0b10000,0b10000,0b10000,0b11111};
const uint8_t F_P[7] = {0b11110,0b10001,0b10001,0b11110,0b10000,0b10000,0b10000};
const uint8_t F_F[7] = {0b11111,0b10000,0b10000,0b11110,0b10000,0b10000,0b10000};
const uint8_t F_1[7] = {0b00100,0b01100,0b00100,0b00100,0b00100,0b00100,0b01110};
const uint8_t F_2[7] = {0b01110,0b10001,0b00001,0b00010,0b00100,0b01000,0b11111};
const uint8_t F_3[7] = {0b11111,0b00010,0b00100,0b00010,0b00001,0b10001,0b01110};
const uint8_t F_4[7] = {0b00010,0b00110,0b01010,0b10010,0b11111,0b00010,0b00010};
const uint8_t F_5[7] = {0b11111,0b10000,0b11110,0b00001,0b00001,0b10001,0b01110};
const uint8_t F_7[7] = {0b11111,0b00001,0b00010,0b00100,0b01000,0b01000,0b01000};

const uint8_t* fontDari(char c) {
  switch (c) {
    case 'L': return F_L; case 'P': return F_P; case 'F': return F_F;
    case '1': return F_1; case '2': return F_2; case '3': return F_3;
    case '4': return F_4; case '5': return F_5; case '7': return F_7;
  }
  return 0;
}

// Kode ROM bila hasil putaran 180 derajat sama dengan karakter ROM, atau -1
int romPutar(char c) {
  switch (c) {
    case 'O': case 'N': case 'S': case 'H': case '-': case '0': case '8': case ':': case ' ': return c;
    case '6': return '9';
    case '9': return '6';
    case 'M': return 'W';
    case 'W': return 'M';
  }
  return -1;
}

char slotChar[8] = {0,0,0,0,0,0,0,0};

void buatGlyphPutar(int slot, char c) {
  const uint8_t* f = fontDari(c);
  uint8_t g[8] = {0,0,0,0,0,0,0,0};
  for (int i = 0; i < 7; i++) {
    uint8_t b = f[i], r = 0;
    for (int k = 0; k < 5; k++) if (b & (1 << k)) r |= (1 << (4 - k));  // balik kiri-kanan
    g[6 - i] = r;                                                      // balik atas-bawah
  }
  lcd.createChar(slot, g);
  slotChar[slot] = c;
}

int slotUntuk(char c, const char* dipakai) {
  for (int s = 0; s < 8; s++) if (slotChar[s] == c) return s;
  for (int s = 0; s < 8; s++) {            // cari slot yang tidak dipakai frame ini
    bool dipakaiSlot = false;
    for (const char* p = dipakai; *p; p++) if (*p == slotChar[s]) dipakaiSlot = true;
    if (!dipakaiSlot) { buatGlyphPutar(s, c); return s; }
  }
  return -1;
}

// Tampilkan dua baris (masing-masing 16 karakter) dalam posisi terbalik
void tampilTerbalik(const char* baris0, const char* baris1) {
  const char* baris[2] = {baris0, baris1};
  char dipakai[33]; int n = 0; dipakai[0] = 0;
  for (int r = 0; r < 2; r++)
    for (int c = 0; c < 16; c++)
      if (romPutar(baris[r][c]) < 0 && fontDari(baris[r][c]) && !strchr(dipakai, baris[r][c])) {
        dipakai[n++] = baris[r][c]; dipakai[n] = 0;
      }
  dipakai[n] = 0;
  for (int r = 0; r < 2; r++)
    for (int c = 0; c < 16; c++) {
      char ch = baris[r][c];
      int kode = romPutar(ch);
      if (kode < 0) {
        int s = fontDari(ch) ? slotUntuk(ch, dipakai) : -1;
        kode = (s >= 0) ? s : '?';
      }
      lcd.setCursor(15 - c, 1 - r);
      lcd.write((uint8_t)kode);
    }
}

// Baca ADC 10 kali lalu dirata-rata agar nilai stabil
int bacaRata(int pin) {
  long total = 0;
  for (int i = 0; i < 10; i++) {
    total += analogRead(pin);
    delay(5);
  }
  return total / 10;
}

void setup() {
  pinMode(PIN_RELAY, OUTPUT);
  digitalWrite(PIN_RELAY, RELAY_OFF);

  Serial.begin(9600);

  // Layar LCD dipasang terbalik di casing, jadi semua teks dicetak terbalik
  lcd.init();
  lcd.backlight();
  tampilTerbalik("ON              ", "                ");
  delay(1000);
  lcd.clear();
}

void loop() {
  int nilaiLDR = bacaRata(PIN_LDR);
  int ambang   = bacaRata(PIN_POT);

  // Gelap (S di bawah H - 40) -> nyalakan; terang (S di atas H + 40) -> matikan.
  // Di antara keduanya status lampu dibiarkan tetap (zona histeresis).
  if (!lampuNyala && nilaiLDR < ambang - HISTERESIS) { lampuNyala = true;  nilaiSaatOn  = nilaiLDR; }
  if (lampuNyala && nilaiLDR > ambang + HISTERESIS)  { lampuNyala = false; nilaiSaatOff = nilaiLDR; }

  digitalWrite(PIN_RELAY, lampuNyala ? RELAY_ON : RELAY_OFF);

  // LCD untuk pencatatan data (ADC mentah 0-1023):
  //  baris 1: S = nilai sensor sekarang, H = batas (ambang) dari potensio
  //  baris 2: status lampu, N = nilai S saat lampu terakhir menyala,
  //           O = nilai S saat lampu terakhir mati ("----" = belum terjadi)
  char b0[17], b1[17], tN[6], tO[6];
  if (nilaiSaatOn  < 0) strcpy(tN, "----"); else sprintf(tN, "%-4d", nilaiSaatOn);
  if (nilaiSaatOff < 0) strcpy(tO, "----"); else sprintf(tO, "%-4d", nilaiSaatOff);
  sprintf(b0, "S:%-4d H:%-4d   ", nilaiLDR, ambang);
  sprintf(b1, "%-3s N%s O%s ", lampuNyala ? "ON" : "OFF", tN, tO);
  tampilTerbalik(b0, b1);

  // Serial: CSV mentah untuk Bab 4 (waktu_ms,LDR,POT,LAMPU) - bisa disalin ke Excel
  Serial.print(millis()); Serial.print(',');
  Serial.print(nilaiLDR); Serial.print(',');
  Serial.print(ambang);   Serial.print(',');
  Serial.println(lampuNyala ? 1 : 0);

  delay(150);
}
