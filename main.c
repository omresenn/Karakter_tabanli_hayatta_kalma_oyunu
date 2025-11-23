#include <stdio.h>
#include <stdlib.h>
#include <time.h>   // time() fonksiyonu ile rastgele sayi uretimini zamana baglamak icin

// Kodun okunabilirligini artirmak ve renk kodlarini tek yerden yonetmek icin define kullaniyoruz.
// ANSI Escape Codes cikti rengini degistirmek icin kullanilir.
#define KIRMIZI "\033[1;31m" // Hata ve Hasar durumlari
#define YESIL   "\033[1;32m" // Basari ve Odul durumlari
#define SARI    "\033[1;33m" // Basliklar
#define MAVI    "\033[1;34m" // Bilgilendirme mesajlari
#define RESET   "\033[0m"    // Rengi varsayilana dondurmek


// Oyuncunun tum ozelliklerini tek bir cati altinda toplamak icin 'struct' yapisi kullanildi.
// Bu sayede verileri fonksiyonlara tek tek gondermek yerine, tek bir obje olarak tasiyabiliriz.
typedef struct {
    int saglik;           // Oyuncunun cani
    int enerji;           // Hareket puani
    int yemek;            // Envanterdeki yemek sayisi
    int siginak_bulundu;  // 0: Yok, 1: Var
    int siginak_kilitli;  // 0: Acik, 1: Kilitli
    int tur_sayaci;       // Kac gundur hayatta kalindigini tutar
} Karakter;

// YARDIMCI FONKSIYONLAR

// Degerlerin mantiksiz araliklara (orn: 105 can veya -10 enerji) cikmasini engellemek.
// Pointer Kullanimi: Degiskenin kopyasi degil, bellekteki adresi gonderildigi icin
// yapilan degisiklikler dogrudan ana karakteri etkiler.
void sinirlari_duzelt(Karakter *k) {
    // Ust Sinir Kontrolu
    if (k->saglik > 100) k->saglik = 100;
    if (k->enerji > 100) k->enerji = 100;

    //  Alt Sinir Kontrolu
    if (k->saglik < 0) k->saglik = 0;
    if (k->enerji < 0) k->enerji = 0;
}

// Amac: Oyuncuya mevcut istatistiklerini renkli ve okunabilir sekilde sunmak.
// Burada degisiklik yapilmayacagi icin struct'i pointer degil, deger olarak  aldik.
void durumu_yazdir(Karakter k) {
    printf("\n%s GUN %d: GENEL DURUM %s\n", SARI, k.tur_sayaci, RESET);

    // Saglik durumuna gore renk degisimi
    if(k.saglik < 30) printf("Saglik: %s%d/100%s | ", KIRMIZI, k.saglik, RESET);
    else printf("Saglik: %s%d/100%s | ", YESIL, k.saglik, RESET);

    printf("Enerji: %d/100 | Yemek: %d\n", k.enerji, k.yemek);

    // Siginak durumu ve kilit kontrolu
    if (k.siginak_bulundu) {
        if (k.siginak_kilitli)
            printf("Siginak: %sBULUNDU (KILITLI - 'P' ile ac)%s\n", KIRMIZI, RESET);
        else
            printf("Siginak: %sGUVENLI (Gece korur)%s\n", YESIL, RESET);
    } else {
        printf("Siginak: %sYOK (Gece Hasar Alirsin!! 'S' ile ara)%s\n", KIRMIZI, RESET);
    }
}


// Amac: 'F' komutu ile tetiklenen rastgele olaylar serisini simule etmek.
// Algoritma: For dongusu ile 3 ardışık olay yaratilir.
void tehlike_serisi_simulasyonu(Karakter *k) {
    printf("\n%s !!! (F) KOMUTU: BOLGEDE KAOS VAR (3 Olay) !!! %s\n", SARI, RESET);

    // Mantiksal Operator: Hem siginak var HEM DE kilitli degilse korunuyordur.
    int koruma = (k->siginak_bulundu == 1 && k->siginak_kilitli == 0);

    for (int i = 1; i <= 3; i++) {
        printf("\n--- OLAY DALGASI %d ---\n", i);

        // rand() fonksiyonu, 0 ile RAND_MAX (genelde 32767) arasinda bir tamsayi uretir.
        // Bu devasa sayinin 5'e bolumunden kalani (%) alarak, sonucun sadece 0, 1, 2, 3 veya 4 olmasini garantileriz.
        // Boylece olay listemizdeki case'lerden birini secmis oluruz.
        int tip = rand() % 5;

        switch (tip) {
            case 0: // Cevre Felaketi
                printf("%s[OLAY] SIDDETLI ASIT YAGMURU!%s\n", KIRMIZI, RESET);
                if (koruma) {
                    printf("%s -> Siginaktasin. (-5 Enerji)%s\n", YESIL, RESET);
                    k->enerji -= 5; // Struct pointer erisimi '->' operatoru ile yapilir.
                } else {
                    printf("%s -> Disaridasin! Cildin eriyor (-25 Saglik)%s\n", KIRMIZI, RESET);
                    k->saglik -= 25;
                }
                break;
            case 1: // Dusman Saldirisi
                printf("%s[OLAY] VAHSI KURT SURUSU!%s\n", KIRMIZI, RESET);
                if (koruma) {
                    printf("%s -> Kapiyi zorladilar ama giremediler.%s\n", YESIL, RESET);
                } else {
                    printf("%s -> Fena isirildin! (-35 Saglik)%s\n", KIRMIZI, RESET);
                    k->saglik -= 35;
                }
                break;
            case 2: // Esya Bulma
                printf("%s[SANS] YARIM BIR SANDVIC BULDUN (+1 Yemek)%s\n", YESIL, RESET);
                k->yemek += 1;
                break;
            case 3: // Enerji
                printf("%s[SANS] KAHVE BULDUN! (+10 Enerji)%s\n", YESIL, RESET);
                k->enerji += 10;
                break;
            default: // kotu hava
                printf("%s[OLAY] DONDURUCU RUZGAR.%s\n", MAVI, RESET);
                printf("%s -> Kemiklerin sızlıyor... (-15 Enerji)%s\n", KIRMIZI, RESET);
                k->enerji -= 15;
                break;
        }

        sinirlari_duzelt(k); // Her olay sonrasi sınır kontrolü

        //  Eger oyuncu olurse dongu biter.
        if (k->saglik <= 0) {
            printf("%sBu olay seni bitirdi...%s\n", KIRMIZI, RESET);
            break;
        }
    }

    printf("\n...Olaylar bitti. Cok hirpalandin (-20 Enerji)...\n");
    k->enerji -= 20;
    sinirlari_duzelt(k);
}

//  Dogru cevap verilene kadar donen do-while dongusu.
void sifreli_ilerleme(Karakter *k) {
    // On Kosul Kontrolleri (Guard Clauses)
    if (k->siginak_bulundu == 0) {
        printf("\n Ortada bir siginak yok ki sifresini cozesin!\n");
        k->enerji += 5; sinirlari_duzelt(k);
        return;
    }
    if (k->siginak_kilitli == 0) {
        printf("\n Siginak zaten acik.\n");
        k->enerji += 5; sinirlari_duzelt(k);
        return;
    }

    // Rastgele soru uretimi
    int s1 = rand() % 9 + 1;
    int s2 = rand() % 9 + 1;
    int dogru = s1 + s2;
    int cevap;

    printf("\n%s P: KILIDI KIRMAK ICIN SIFREYI GİR!! %s\n", SARI, RESET);
    printf("SORU: %d + %d = ?\n", s1, s2);

    // Kullanici dogru bilene kadar veya ölene kadar sorar
    do {
        printf("Cevap: ");
        scanf("%d", &cevap);

        if (cevap != dogru) {
            printf("%sYANLIS! Kilit mekanizmasi seni çarptı (-15 Enerji)%s\n", KIRMIZI, RESET);
            k->enerji -= 15;
            sinirlari_duzelt(k);
        }

        if (k->enerji <= 0) {
            printf("%sYorgunluktan bayildin, kilit acilamadi.%s\n", KIRMIZI, RESET);
            break;
        }
    } while (cevap != dogru);

    if (cevap == dogru) {
        k->siginak_kilitli = 0;
        printf("%sBASARILI KILIT ACILDI. ARTIK GUVENDESIN. !!!%s\n", YESIL, RESET);
        k->enerji += 10;
        sinirlari_duzelt(k);
    }
}

int main() {
    // Program her calistiginda farkli sayilar uretsin diye zaman referans alinir.
    srand(time(NULL));

    // Yerel degiskenler
    int hedef_tur = 0;
    int zorluk = 0;
    int secim_hakki = 0;
    char komut;

    // Oyuncu struct'inin baslatilmasi
    Karakter oyuncu = {100, 100, 2, 0, 0, 0};

    printf("%s   KARAKTER TABANLI HAYATTA KALMA SIMULATORU    %s\n", SARI, RESET);

    // zorluk secenegi
    do {
        printf("\nZORLUK SEC:\n1-Kolay (10 Gun)\n2-Orta (15 Gun)\n3-Zor (20 Gun)\nSecim: ");
        scanf("%d", &zorluk);
        if (zorluk == 1) hedef_tur = 10;
        else if (zorluk == 2) hedef_tur = 15;
        else if (zorluk == 3) hedef_tur = 20;
        else printf("%sHatali secim!%s\n", KIRMIZI, RESET);
    } while (hedef_tur == 0);

    //  OYUN DONGUSU
    // Oyun bitme kosullari saglanana kadar devam eder.
    do {
        oyuncu.tur_sayaci++;
        secim_hakki = 0; // Her gun eylem hakki sifirlanir

        printf("\n             %sGUN %d BASLIYOR...%s           \n", MAVI, oyuncu.tur_sayaci, RESET);

        // Oyun sonu kontrolleri
        if (oyuncu.saglik <= 0) break;
        if (oyuncu.tur_sayaci > hedef_tur) break;

        //  Oyuncuya 3 hamle hakki verdik.
        while (secim_hakki < 3) {
            durumu_yazdir(oyuncu);

            printf(" EYLEM HAKKI %d/3 \n", secim_hakki + 1);
            printf("[A]vlan  [S]iginak  [R]Dinlen(+Yemek Ye)  [E]nvanter\n");
            printf("[F]Tehlike/Olay!    [P]Kilit Ac           [X]cikis\n");
            printf("Ne yapacaksin?: ");

            // Buffer temizligi icin bosluk birakildi: " %c"
            scanf(" %c", &komut);

            // Buyuk/Kucuk harf
            if(komut >= 'a' && komut <= 'z') komut -= 32;

            if (komut == 'X') break;

            // Eylemler.
            switch (komut) {
                case 'A': // Avlanma Mekanigi
                    printf("\n>>> ORMANDA AVLANMAYA CIKTIN... (-25 Enerji)\n");
                    oyuncu.enerji -= 25;

                    // Olasilik %40 ihtimalle yemek bulunur
                    if (rand() % 100 < 40) {
                        int bul = 1;
                        oyuncu.yemek += bul;
                        printf("%sBASARILI! Zor da olsa bir av yakaladin. +%d Yemek.%s\n", YESIL, bul, RESET);
                    } else {
                        printf("%sBASARISIZ. Hicbir sey bulamadin ve cok yoruldun.%s\n", KIRMIZI, RESET);
                    }
                    secim_hakki++;
                    break;

                case 'S': // Siginak
                    if (oyuncu.siginak_bulundu) {
                        printf("\n> Zaten siginagin var!\n");
                    } else {
                        printf("\n>>> SIGINAK ARIYORSUN (-25 Enerji)...\n");
                        oyuncu.enerji -= 25;

                        if (oyuncu.enerji > 0 && rand() % 100 < 40) {
                            oyuncu.siginak_bulundu = 1;
                            printf("%sHARIKA! MAGARA BULDUN!%s\n", YESIL, RESET);
                            // %50 ihtimalle kilitli cikar
                            if (rand() % 2 == 0) {
                                oyuncu.siginak_kilitli = 1;
                                printf("%sAma kapisi kilitli! (P) ile acmalisin.%s\n", KIRMIZI, RESET);
                            } else {
                                oyuncu.siginak_kilitli = 0;
                                printf("%sKapisi acik, yerlesebilirsin.%s\n", YESIL, RESET);
                            }
                        } else {
                            printf("%sMaalesef guvenli bir yer bulamadin.%s\n", KIRMIZI, RESET);
                        }
                        secim_hakki++;
                    }
                    break;

                case 'R': // yemek yeme ve dinlenme
                    printf("\n>>> DINLENME MODU <<<\n");
                    oyuncu.enerji += 10;
                    if (oyuncu.yemek > 0) {
                        oyuncu.yemek--;
                        oyuncu.saglik += 10;
                        printf("%sMola verdin. 1 Yemek yedin. (+10 Saglik)%s\n", YESIL, RESET);
                    } else {
                        oyuncu.saglik += 5;
                        printf("%sYiyecegin yok. Sadece uyuyarak dinlendin. (+5 Saglik)%s\n", MAVI, RESET);
                    }
                    secim_hakki++;
                    break;

                case 'F': // olaylar burada oluyor.
                    tehlike_serisi_simulasyonu(&oyuncu); // Adres gonderiliyor (&)
                    secim_hakki++;
                    break;

                case 'P':
                    sifreli_ilerleme(&oyuncu);
                    secim_hakki++;
                    break;

                case 'E': // envanter
                    printf("\n CANTA ICERIGI \n");
                    printf("YEMEK SAYISI: %d adet\n", oyuncu.yemek);
                    if(oyuncu.yemek == 0) printf("%sUYARI: HiC yemegin kalmamis! Acilen avlanmalisin (A).%s\n", KIRMIZI, RESET);
                    else printf("%sDurum: Yemek stogun iyi gorunuyor.%s\n", YESIL, RESET);
                    break;

                default:
                    printf("Gecersiz tus! Listeye bakarak sec.\n");
            }

            // eylem sonrasi sinir kontrolu
            sinirlari_duzelt(&oyuncu);

            if (oyuncu.saglik <= 0) break;
        }

        if (komut == 'X' || oyuncu.saglik <= 0) break;

        printf("\n GECE OLDU \n");
        oyuncu.enerji += 5;

        if (oyuncu.siginak_bulundu == 1 && oyuncu.siginak_kilitli == 0) {
            printf("%sGUVENLI UYKU: Siginaktasin. +5 Saglik.%s\n", YESIL, RESET);
            oyuncu.saglik += 5;
        } else {
            printf("%sTEHLIKELI UYKU: Disaridasin! Dondurucu soguk. -45 Saglik!%s\n", KIRMIZI, RESET);
            oyuncu.saglik -= 45;
        }

        // Aclik Kontrolu
        if (oyuncu.yemek == 0) {
            printf("%sACLIK: Miden kaziniyor... -15 Saglik.%s\n", KIRMIZI, RESET);
            oyuncu.saglik -= 15;
        }

        sinirlari_duzelt(&oyuncu);

    } while (oyuncu.saglik > 0 && komut != 'X');
    //  Oyun Sonu

    // Sonuc Ekrani
    if (oyuncu.saglik <= 0) printf("\n%sMAALESEF OLDUNUZ... %d gun dayanabildiniz.%s\n", KIRMIZI, oyuncu.tur_sayaci, RESET);
    else if (oyuncu.tur_sayaci > hedef_tur) {
        printf("\n%sKAZANDINIZ! Kurtarma ekibi geldi sizi kurtardi.%s\n", YESIL, RESET);
        printf("%sToplam %d gun hayatta kaldiniz.%s\n", YESIL, hedef_tur, RESET);
    } else printf("\n%sOyundan kendi isteginizle ciktiniz.%s\n", SARI, RESET);

    return 0;
}