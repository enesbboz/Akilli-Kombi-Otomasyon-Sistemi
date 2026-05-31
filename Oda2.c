#include <16F877A.h>
#device ADC=10
#fuses XT,NOWDT,NOPROTECT,NOBROWNOUT,NOLVP
#use delay(clock=4000000)
#use rs232(baud=9600, xmit=PIN_C6, rcv=PIN_C7, stream=UART_PORT)

#define GLCD_CS1     PIN_B0
#define GLCD_CS2     PIN_B1
#define GLCD_DI      PIN_B2 
#define GLCD_RW      PIN_B3
#define GLCD_E       PIN_B4
#define GLCD_RST     PIN_B5

#include <HDM64GS12.c>
#include <graphics.c>

// ... [Kütüphaneler ve GLCD Tanýmlamalarý Yukarýdakiyle Ayný] ...

// ODA 2 AYARLARI (Gecikme 1300ms yapýldý ki çakýþmasýn)
#define ODA_KIMLIGI "O2"     
#define ODA_NO "2"            
#define GONDERME_PERIYODU 13  

// ... [Kalan tüm `int8 anlik_sicaklik = 0;` ile baþlayan main() ve while döngüsü kýsýmlarý ODA 1'in tamamen aynýsýdýr] ...

int8 anlik_sicaklik = 0;
int8 set_sicaklik = 22;      
int16 uart_sayac = 0;

void main() {
    delay_ms(100); 
    
    glcd_init(ON);
    glcd_fillScreen(0); 
    
    setup_adc_ports(ALL_ANALOG); 
    setup_adc(ADC_CLOCK_DIV_32);
    
    char yazi_baslik[15];
    char yazi_anlik[20];
    char yazi_set[20];

    int8 eski_anlik = 255; 
    int8 eski_set = 255;
    
    while(TRUE) {
        set_adc_channel(0); // LM35
        delay_us(20); 
        anlik_sicaklik = (read_adc() * 500) / 1023; 

        set_adc_channel(1); // Potansiyometre
        delay_us(20);
        int32 pot_deger = read_adc(); 
        set_sicaklik = 15 + ((pot_deger * 20) / 1023); 

        if(anlik_sicaklik != eski_anlik || set_sicaklik != eski_set) {
            glcd_fillScreen(0);
            sprintf(yazi_baslik, "ODA MODULU %s", ODA_NO);
            glcd_text57(25, 5, yazi_baslik, 1, 1);
            
            sprintf(yazi_anlik, "Anlik Isi: %02d C", anlik_sicaklik);
            glcd_text57(10, 25, yazi_anlik, 1, 1);
            
            sprintf(yazi_set, "Hedef Isi: %02d C", set_sicaklik);
            glcd_text57(10, 45, yazi_set, 1, 1);

            eski_anlik = anlik_sicaklik;
            eski_set = set_sicaklik;
        }

        uart_sayac++;
        if(uart_sayac >= GONDERME_PERIYODU) { 
            fprintf(UART_PORT, "%s,%02u,%02u\n", ODA_KIMLIGI, anlik_sicaklik, set_sicaklik);
            uart_sayac = 0;
        }
        
        delay_ms(100); 
    }
}
