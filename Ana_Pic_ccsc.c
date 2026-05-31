#include <16F877A.h>
#fuses XT,NOWDT,NOPROTECT,NOBROWNOUT,NOLVP
#use delay(clock=4000000)
#use rs232(baud=9600, xmit=PIN_C6, rcv=PIN_C7, stream=UART_PORT)

#include <stdlib.h>
#include <string.h>

// --- GLCD PÝN TANIMLAMALARI ---
#define GLCD_CS1     PIN_B0
#define GLCD_CS2     PIN_B1
#define GLCD_DI      PIN_B2
#define GLCD_RW      PIN_B3
#define GLCD_E       PIN_B4
#define GLCD_RST     PIN_B5

#include <HDM64GS12.c>
#include <graphics.c>

// Röle Çýkýþlarý (PORTA - Dijital)
#define ROLE_KOMBI PIN_A0
#define ROLE_VANA1 PIN_A1
#define ROLE_VANA2 PIN_A2
#define ROLE_VANA3 PIN_A3
#define ROLE_VANA4 PIN_A5 // RA4 yerine RA5 yapýldý

int8 oda_anlik[4] = {22,22,22,22}; 
int8 oda_set[4] = {22,22,22,22};
int1 vana_durum[4] = {0,0,0,0}; 

// +++ EKRAN TÝTREMESÝNÝ ÖNLEYEN HAFIZA DEÐÝÞKENLERÝ +++
int8 eski_anlik[4] = {255,255,255,255}; 
int8 eski_set[4] = {255,255,255,255};
int1 eski_vana[4] = {2,2,2,2};

char gelen_veri[20];
int8 indeks = 0;
int1 yeni_veri_var = 0;

// Kesme: Veri Alýmý ve Taþma Korumasý
#int_rda
void kesme_uart_al() {
    char c = getc();
    if(c == '\n' || c == '\r') {
        if(indeks > 0) {
            gelen_veri[indeks] = '\0';
            yeni_veri_var = 1;
        }
        indeks = 0;
    } else {
        if(indeks < 19) {
            gelen_veri[indeks] = c;
            indeks++;
        } else {
            indeks = 0; 
        }
    }
}

// Histerezis (±1 Derece)
void histerezis_uygula(int8 oda_id) {
    if(oda_anlik[oda_id] <= (oda_set[oda_id] - 1)) {
        vana_durum[oda_id] = 1; 
    } else if (oda_anlik[oda_id] >= (oda_set[oda_id] + 1)) {
        vana_durum[oda_id] = 0; 
    }
}

void main() {
    delay_ms(100); 
    setup_adc_ports(NO_ANALOGS); // PORTA'yý dijitale çevir
    
    glcd_init(ON);
    glcd_fillScreen(0);
    
    enable_interrupts(INT_RDA);
    enable_interrupts(GLOBAL);
    
    output_low(ROLE_KOMBI);
    output_low(ROLE_VANA1);
    output_low(ROLE_VANA2);
    output_low(ROLE_VANA3);
    output_low(ROLE_VANA4);

    char baslik1[] = "BALIKESIR UNI.";
    char baslik2[] = "ELK-ELK MUH.";
    char kombi_aktif[] = "KOMBI: CALISIYOR";
    char kombi_pasif[] = "KOMBI: BEKLEMEDE";
    
    char yazi_o1[15], yazi_o2[15], yazi_o3[15], yazi_o4[15];
    int1 ekrani_ciz = 1; // Ýlk açýlýþta ekraný çizdirmek için tetikleyici bayrak

    while(TRUE) {
        
        // 1. Gelen Veriyi Ayrýþtýrma
        if(yeni_veri_var) {
            int8 len = strlen(gelen_veri);
            
            // Paket Doðrulama (Format: O1,22,25 -> Toplam 8 karakter olmalý)
            if(len == 8 && gelen_veri[0] == 'O' && gelen_veri[2] == ',' && gelen_veri[5] == ',') {
                int8 gelen_oda = gelen_veri[1] - '1'; 
                
                if(gelen_oda >= 0 && gelen_oda <= 3) {
                    char str_anlik[3], str_set[3];
                    
                    str_anlik[0] = gelen_veri[3];
                    str_anlik[1] = gelen_veri[4];
                    str_anlik[2] = '\0';
                    
                    str_set[0] = gelen_veri[6];
                    str_set[1] = gelen_veri[7]; 
                    str_set[2] = '\0';
                    
                    oda_anlik[gelen_oda] = atoi(str_anlik);
                    oda_set[gelen_oda] = atoi(str_set);
                    
                    histerezis_uygula(gelen_oda);
                }
            }
            yeni_veri_var = 0; 
        }

        // 2. Herhangi Bir Veride Deðiþim Olup Olmadýðýný Kontrol Et
        for(int8 k = 0; k < 4; k++) {
            if(oda_anlik[k] != eski_anlik[k] || oda_set[k] != eski_set[k] || vana_durum[k] != eski_vana[k]) {
                ekrani_ciz = 1; // Deðiþim var, ekraný çizmeye hazýrlan
                eski_anlik[k] = oda_anlik[k];
                eski_set[k] = oda_set[k];
                eski_vana[k] = vana_durum[k];
            }
        }

        // 3. Sadece Deðiþim Varsa Ekraný Sil ve Yeniden Çiz (Titremeyi Engeller)
        if(ekrani_ciz) {
            glcd_fillScreen(0);
            
            glcd_text57(22, 0, baslik1, 1, 1);
            glcd_text57(28, 10, baslik2, 1, 1);
            glcd_line(0, 19, 127, 19, 1); 
            
            char d0 = vana_durum[0] ? 'A' : 'K';
            char d1 = vana_durum[1] ? 'A' : 'K';
            char d2 = vana_durum[2] ? 'A' : 'K';
            char d3 = vana_durum[3] ? 'A' : 'K';
            
            sprintf(yazi_o1, "1:%02d/%02d %c", oda_anlik[0], oda_set[0], d0);
            sprintf(yazi_o2, "2:%02d/%02d %c", oda_anlik[1], oda_set[1], d1);
            glcd_text57(0, 25, yazi_o1, 1, 1);   
            glcd_text57(64, 25, yazi_o2, 1, 1);  
            
            sprintf(yazi_o3, "3:%02d/%02d %c", oda_anlik[2], oda_set[2], d2);
            sprintf(yazi_o4, "4:%02d/%02d %c", oda_anlik[3], oda_set[3], d3);
            glcd_text57(0, 35, yazi_o3, 1, 1);   
            glcd_text57(64, 35, yazi_o4, 1, 1);  
            
            glcd_line(0, 45, 127, 45, 1); 
            
            if(vana_durum[0] || vana_durum[1] || vana_durum[2] || vana_durum[3]) {
                glcd_text57(15, 52, kombi_aktif, 1, 1);
            } else {
                glcd_text57(15, 52, kombi_pasif, 1, 1);
            }
            
            ekrani_ciz = 0; // Çizim bitti, bayraðý indir
        }

        // 4. Röleleri Fiziksel Olarak Sürekli Güncelle
        output_bit(ROLE_VANA1, vana_durum[0]);
        output_bit(ROLE_VANA2, vana_durum[1]);
        output_bit(ROLE_VANA3, vana_durum[2]);
        output_bit(ROLE_VANA4, vana_durum[3]);
        
        if(vana_durum[0] || vana_durum[1] || vana_durum[2] || vana_durum[3]) {
            output_high(ROLE_KOMBI);
        } else {
            output_low(ROLE_KOMBI);
        }
    }
}
