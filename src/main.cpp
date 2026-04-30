#include <Arduino.h>

// put function declarations here:
int myFunction(int, int);

void setup() {
  // put your setup code here, to run once:
  int result = myFunction(2, 3);
}

void loop() {
  // put your main code here, to run repeatedly:
}

// put function definitions here:#include <Arduino.h>

#define PULS 4
int l[7]={12,14,27,26,25,33,32};
volatile int aviso=0;
volatile int puntos=0, pulsado=0;
volatile int tiempo=1000;




 void IRAM_ATTR cambioAn(){
    pulsado=1;
    if(aviso==1){
        puntos++;
        tiempo=tiempo*0.7;
        aviso=0;
    } else {
    puntos=0;
    tiempo=1000;
    }    
} 
int an[7][7]={
    {1,0,0,0,0,0,0},
    {0,1,0,0,0,0,0},
    {0,0,1,0,0,0,0},
    {0,0,0,1,0,0,0},
    {0,0,0,0,1,0,0},
    {0,0,0,0,0,1,0},
    {0,0,0,0,0,0,1}
};
void setup(){
    pinMode(PULS,INPUT_PULLDOWN);
    attachInterrupt(digitalPinToInterrupt(PULS),cambioAn,RISING);
    for(int i=0;i<7;i++){
        pinMode(l[i],OUTPUT);
    }

    Serial.begin(115200); 
}
void loop(){
     for(int f=0;f<7;f++){
        for(int c=0;c<7;c++){
            digitalWrite(l[c],an[f][c]);
            if( an[f][3])  aviso=1;
            else aviso=0;
            }if(pulsado){
                pulsado=0;
                Serial.print("El puntaje es");
                Serial.print(puntos);
                Serial.println("");
                
            } 
            delay(tiempo);
        }
        for(int f=5;f>0;f--){
            for(int c=0;c<7;c++){
                digitalWrite(l[c],an[f][c]);
                if( an[f][3])  aviso=1;
                else aviso=0;
            }
            if(pulsado){
                pulsado=0;
                Serial.print("El puntaje es");
                Serial.print(puntos);
                Serial.println("");
                
            } 
            delay(tiempo);
        } 
    }
    
int myFunction(int x, int y) {
  return x + y;
}