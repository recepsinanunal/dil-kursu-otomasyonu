#include <iomanip>
#include <cstring>
#include <cctype>
#include <stdlib.h>
#include <conio.h>
#include <stdio.h>
#include <fstream>
#include <iostream>
#include <locale.h>

using namespace std;

struct Ogrenci {
    int ogrenciNo;
    char ad[80];
    char soyad[80];
    char telefon[20];
    char dil[40];
    char seviye[10];
    int sureHafta;
    int ucret;
};

void OgrenciEkle();
void OgrenciListeleme();
void OgrenciArama();
void OgrenciSil();
void OgrenciDuzenle();
void DileGoreFiltrele();

bool MetinEsit(const char* a, const char* b);
bool OgrenciNoVarMi(int no);
void OgrenciYazdir(const Ogrenci& ogr, int sira);
void SayiOku(int& deger, const char* mesaj);

const char* DOSYA_ADI = "dilkursu.dat";
const char* YEDEK_DOSYA = "yedek.dat";

int main() {
    setlocale(LC_ALL, "Turkish");
    char anamenu = 'a';

    do {
        system("cls");

        cout << "|------------------------------------------|" << endl;
        cout << "|          DIL KURSU OTOMASYONU            |" << endl;
        cout << "|              Secim Yapiniz               |" << endl;
        cout << "|------------------------------------------|" << endl;
        cout << "|   1- Ogrenci Kayit Ekleme                |" << endl;
        cout << "|   2- Ogrenci Listeleme                   |" << endl;
        cout << "|   3- Ogrenci Arama                       |" << endl;
        cout << "|   4- Ogrenci Kayit Silme                 |" << endl;
        cout << "|   5- Ogrenci Kayit Duzenleme             |" << endl;
        cout << "|   6- Dile Gore Listeleme                 |" << endl;
        cout << "|   7- Cikis                               |" << endl;
        cout << "|------------------------------------------|" << endl;
        cout << "Seciminiz: ";

        char secim;
        cin >> secim;
        cin.ignore(1000, '\n');

        system("cls");

        switch (secim) {
            case '1':
                OgrenciEkle();
                break;
            case '2':
                OgrenciListeleme();
                break;
            case '3':
                OgrenciArama();
                break;
            case '4':
                OgrenciSil();
                break;
            case '5':
                OgrenciDuzenle();
                break;
            case '6':
                DileGoreFiltrele();
                break;
            case '7':
                cout << "Programdan cikiliyor. Iyi gunler!" << endl;
                return 0;
            default:
                cout << "Gecersiz secim yaptiniz!" << endl;
                break;
        }

        cout << endl;
        cout << "Ana menuye donmek icin 'a', cikmak icin 'c' tusuna basiniz: ";
        anamenu = getche();
        cout << endl;

    } while (anamenu == 'a' || anamenu == 'A');

    cout << "Program sonlandirildi." << endl;
    return 0;
}

bool MetinEsit(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) {
            return false;
        }
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

bool OgrenciNoVarMi(int no) {
    ifstream oku(DOSYA_ADI, ios::binary);
    if (!oku) {
        return false;
    }
    Ogrenci temp;
    while (oku.read((char*)&temp, sizeof(temp))) {
        if (temp.ogrenciNo == no) {
            oku.close();
            return true;
        }
    }
    oku.close();
    return false;
}

void SayiOku(int& deger, const char* mesaj) {
    while (true) {
        cout << mesaj;
        if (cin >> deger) {
            cin.ignore(1000, '\n');
            break;
        } else {
            cout << "Hatali giris! Lutfen sayisal bir deger giriniz." << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }
}

void OgrenciYazdir(const Ogrenci& ogr, int sira) {
    cout << "--------------------------------------------" << endl;
    cout << sira << ". Ogrenci Bilgileri" << endl;
    cout << "Ogrenci No   : " << ogr.ogrenciNo << endl;
    cout << "Ad           : " << ogr.ad << endl;
    cout << "Soyad        : " << ogr.soyad << endl;
    cout << "Telefon      : " << ogr.telefon << endl;
    cout << "Kurs Dili    : " << ogr.dil << endl;
    cout << "Seviye       : " << ogr.seviye << endl;
    cout << "Egitim Suresi: " << ogr.sureHafta << " hafta" << endl;
    cout << "Kurs Ucreti  : " << ogr.ucret << " TL" << endl;
}

void OgrenciEkle() {
    cout << "=== OGRENCI KAYIT EKLEME ===" << endl;
    ofstream yaz(DOSYA_ADI, ios::binary | ios::app);
    if (!yaz) {
        cout << "Dosya acilamadi!" << endl;
        return;
    }

    Ogrenci ogr;
    char secim;
    int adet = 0;

    do {
        cout << endl;
        while (true) {
            SayiOku(ogr.ogrenciNo, "Ogrenci Numarasi Giriniz: ");
            if (ogr.ogrenciNo <= 0) {
                cout << "Ogrenci numarasi pozitif bir sayi olmalidir." << endl;
            } else if (OgrenciNoVarMi(ogr.ogrenciNo)) {
                cout << "Bu ogrenci numarasi zaten kayitli! Baska bir numara giriniz." << endl;
            } else {
                break;
            }
        }

        cout << "Ogrenci Adini Giriniz: ";
        cin.getline(ogr.ad, 80);

        cout << "Ogrenci Soyadini Giriniz: ";
        cin.getline(ogr.soyad, 80);

        cout << "Telefon Numarasini Giriniz: ";
        cin.getline(ogr.telefon, 20);

        cout << "Kurs Dilini Giriniz (Ingilizce, Almanca, Fransizca vb.): ";
        cin.getline(ogr.dil, 40);

        cout << "Kur Seviyesini Giriniz (A1, A2, B1, B2, C1, C2): ";
        cin.getline(ogr.seviye, 10);

        SayiOku(ogr.sureHafta, "Egitim Suresini Giriniz (hafta): ");
        SayiOku(ogr.ucret, "Kurs Ucretini Giriniz (TL): ");

        yaz.write((char*)&ogr, sizeof(ogr));
        yaz.flush();
        adet++;

        cout << "\nKayit basariyla eklendi!" << endl;
        cout << "Baska kayit eklemek ister misiniz? (E/H): ";
        secim = getche();
        cout << endl;
    } while (secim == 'e' || secim == 'E');

    cout << "\nToplam " << adet << " adet ogrenci kaydi eklendi." << endl;
    yaz.close();
}

void OgrenciListeleme() {
    cout << "=== OGRENCI LISTELEME ===" << endl;
    ifstream oku(DOSYA_ADI, ios::binary);
    if (!oku) {
        cout << "Kayit dosyasi bulunamadi. Henuz kayit eklenmemis." << endl;
        return;
    }

    Ogrenci ogr;
    oku.seekg(0, ios::end);
    int kayitSayisi = (int)(oku.tellg() / sizeof(ogr));
    cout << "Toplam Kayitli Ogrenci Sayisi: " << kayitSayisi << endl;

    if (kayitSayisi > 0) {
        int toplamUcret = 0;
        cout << "----------------------------------------------------------------------------------" << endl;
        cout << left
             << setw(7)  << "No"
             << setw(14) << "Ad"
             << setw(14) << "Soyad"
             << setw(14) << "Telefon"
             << setw(13) << "Dil"
             << setw(7)  << "Sev."
             << setw(7)  << "Hafta"
             << setw(9)  << "Ucret" << endl;
        cout << "----------------------------------------------------------------------------------" << endl;

        oku.seekg(0, ios::beg);
        while (oku.read((char*)&ogr, sizeof(ogr))) {
            cout << left
                 << setw(7)  << ogr.ogrenciNo
                 << setw(14) << ogr.ad
                 << setw(14) << ogr.soyad
                 << setw(14) << ogr.telefon
                 << setw(13) << ogr.dil
                 << setw(7)  << ogr.seviye
                 << setw(7)  << ogr.sureHafta
                 << setw(9)  << ogr.ucret << endl;
            toplamUcret += ogr.ucret;
        }
        cout << "----------------------------------------------------------------------------------" << endl;
        cout << "Toplam Kurs Geliri: " << toplamUcret << " TL" << endl;
    } else {
        cout << "Kayit bulunamadi..." << endl;
    }

    oku.close();
}

void OgrenciArama() {
    cout << "=== OGRENCI ARAMA ===" << endl;
    ifstream oku(DOSYA_ADI, ios::binary);
    if (!oku) {
        cout << "Kayit dosyasi bulunamadi." << endl;
        return;
    }

    cout << "1- Ogrenci Numarasina Gore Ara" << endl;
    cout << "2- Ada Gore Ara" << endl;
    cout << "Seciminiz: ";
    char aramaSecim;
    cin >> aramaSecim;
    cin.ignore(1000, '\n');

    Ogrenci ogr;
    bool bulundu = false;
    int sira = 0;

    if (aramaSecim == '1') {
        int arananNo;
        SayiOku(arananNo, "Aranan Ogrenci Numarasini Giriniz: ");

        while (oku.read((char*)&ogr, sizeof(ogr))) {
            if (ogr.ogrenciNo == arananNo) {
                bulundu = true;
                sira++;
                OgrenciYazdir(ogr, sira);
                break;
            }
        }
    } else if (aramaSecim == '2') {
        char arananAd[80];
        cout << "Aranan Ogrenci Adini Giriniz: ";
        cin.getline(arananAd, 80);

        while (oku.read((char*)&ogr, sizeof(ogr))) {
            if (MetinEsit(ogr.ad, arananAd)) {
                bulundu = true;
                sira++;
                OgrenciYazdir(ogr, sira);
            }
        }
    } else {
        cout << "Gecersiz arama secimi!" << endl;
        oku.close();
        return;
    }

    if (!bulundu) {
        cout << "Aradiginiz kriterlere uygun kayit bulunamadi." << endl;
    } else {
        cout << "--------------------------------------------" << endl;
        cout << "Toplam " << sira << " kayit bulundu." << endl;
    }

    oku.close();
}

void OgrenciSil() {
    cout << "=== OGRENCI KAYIT SILME ===" << endl;
    ifstream oku(DOSYA_ADI, ios::binary);
    if (!oku) {
        cout << "Kayit dosyasi bulunamadi." << endl;
        return;
    }

    int silNo;
    SayiOku(silNo, "Silmek Istediginiz Ogrenci Numarasini Giriniz: ");

    ofstream yaz(YEDEK_DOSYA, ios::binary);
    if (!yaz) {
        cout << "Yedek dosya olusturulamadi!" << endl;
        oku.close();
        return;
    }

    Ogrenci ogr;
    bool bulundu = false;
    bool iptal = false;
    while (oku.read((char*)&ogr, sizeof(ogr))) {
        if (ogr.ogrenciNo != silNo) {
            yaz.write((char*)&ogr, sizeof(ogr));
        } else {
            bulundu = true;
            cout << "Silinecek Kayit:" << endl;
            OgrenciYazdir(ogr, 1);
            cout << "--------------------------------------------" << endl;
            cout << "Bu kaydi silmek istediginize emin misiniz? (E/H): ";
            char onay = getche();
            cout << endl;
            if (onay != 'e' && onay != 'E') {
                yaz.write((char*)&ogr, sizeof(ogr));
                iptal = true;
            }
        }
    }

    oku.close();
    yaz.close();

    remove(DOSYA_ADI);
    rename(YEDEK_DOSYA, DOSYA_ADI);

    if (iptal) {
        cout << "Silme islemi iptal edildi." << endl;
    } else if (bulundu) {
        cout << "Kayit basariyla silindi." << endl;
    } else {
        cout << "Silinecek kayit bulunamadi." << endl;
    }
}

void OgrenciDuzenle() {
    cout << "=== OGRENCI KAYIT DUZENLEME ===" << endl;
    ifstream oku(DOSYA_ADI, ios::binary);
    if (!oku) {
        cout << "Kayit dosyasi bulunamadi." << endl;
        return;
    }

    int duzenleNo;
    SayiOku(duzenleNo, "Duzenlemek Istediginiz Ogrenci Numarasini Giriniz: ");

    ofstream yaz(YEDEK_DOSYA, ios::binary);
    if (!yaz) {
        cout << "Yedek dosya olusturulamadi!" << endl;
        oku.close();
        return;
    }

    Ogrenci ogr;
    bool bulundu = false;
    while (oku.read((char*)&ogr, sizeof(ogr))) {
        if (ogr.ogrenciNo == duzenleNo) {
            bulundu = true;
            cout << "Mevcut Kayit Bilgileri:" << endl;
            OgrenciYazdir(ogr, 1);
            cout << "--------------------------------------------" << endl;
            cout << "Yeni Bilgileri Giriniz:" << endl;

            cout << "Yeni Ad: ";
            cin.getline(ogr.ad, 80);

            cout << "Yeni Soyad: ";
            cin.getline(ogr.soyad, 80);

            cout << "Yeni Telefon: ";
            cin.getline(ogr.telefon, 20);

            cout << "Yeni Kurs Dili: ";
            cin.getline(ogr.dil, 40);

            cout << "Yeni Seviye: ";
            cin.getline(ogr.seviye, 10);

            SayiOku(ogr.sureHafta, "Yeni Egitim Suresi (hafta): ");
            SayiOku(ogr.ucret, "Yeni Kurs Ucreti (TL): ");
        }
        yaz.write((char*)&ogr, sizeof(ogr));
    }

    oku.close();
    yaz.close();

    remove(DOSYA_ADI);
    rename(YEDEK_DOSYA, DOSYA_ADI);

    if (bulundu) {
        cout << "\nKayit basariyla duzenlendi." << endl;
    } else {
        cout << "\nDuzenlenecek kayit bulunamadi." << endl;
    }
}

void DileGoreFiltrele() {
    cout << "=== DILE GORE LISTELEME ===" << endl;
    ifstream oku(DOSYA_ADI, ios::binary);
    if (!oku) {
        cout << "Kayit dosyasi bulunamadi." << endl;
        return;
    }

    char arananDil[40];
    cout << "Listelemek Istediginiz Kurs Dilini Giriniz: ";
    cin.getline(arananDil, 40);

    Ogrenci ogr;
    int sira = 0;
    int toplamUcret = 0;

    while (oku.read((char*)&ogr, sizeof(ogr))) {
        if (MetinEsit(ogr.dil, arananDil)) {
            sira++;
            OgrenciYazdir(ogr, sira);
            toplamUcret += ogr.ucret;
        }
    }

    if (sira > 0) {
        cout << "--------------------------------------------" << endl;
        cout << arananDil << " dilinde toplam " << sira << " ogrenci kayitli." << endl;
        cout << "Bu dildeki toplam kurs geliri: " << toplamUcret << " TL" << endl;
    } else {
        cout << arananDil << " dilinde kayitli ogrenci bulunamadi." << endl;
    }

    oku.close();
}
