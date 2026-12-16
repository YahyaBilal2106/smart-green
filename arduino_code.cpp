const int potPin = A0;  //Potansiyometre
const int ldrPin = A1;  //LDR
const int ntcPin = A2;  //NTC
const int ptcPin = A3;  //PTC
const int ledLDR = 2;   //LDR sensörüne bağlı LED
const int ledNTC = 3;   //NTC sensörüne bağlı LED
const int ledPTC = 4;   //PTC sensörüne bağlı LED
const int buzzer = 5;   //Sesli uyarı için Buzzer

void setup() {
    Serial.begin(9600);  //Serial portu 9600 baud hızında başlatır
    pinMode(ledLDR, OUTPUT);  //LDR LED'ini çıkış olarak ayarlar
    pinMode(ledNTC, OUTPUT);  //NTC LED'ini çıkış olarak ayarlar
    pinMode(ledPTC, OUTPUT);  //PTC LED'ini çıkış olarak ayarlar
    pinMode(buzzer, OUTPUT);  //Buzzer'ı çıkış olarak ayarlar
}

void loop() {

    int potVal = analogRead(potPin);  //Potansiyometrenin analog değerini okur
    int ldrVal = analogRead(ldrPin);  //LDR sensörünün analog değerini okur
    int ntcVal = analogRead(ntcPin);  //NTC sensörünün analog değerini okur
    int ptcVal = analogRead(ptcPin);  //PTC sensörünün analog değerini okur

    float esikKatsayisi = 0.5 + (potVal / 1023.0);  //Potansiyometre değerine göre sistemin eşik katsayısı belirlenir

    Serial.print("POT: ");     //"POT:" serial monitör'e basılır
    Serial.print(potVal);      //potVal serial moniter'e basılır
    Serial.print(" | LDR: ");  //"LDR:" serial monitör'e basılır
    Serial.print(ldrVal);      //ldrVal serial monitör'e basılır
    Serial.print(" | NTC: ");  //"NTC:" serial monitör'e basılır
    Serial.print(ntcVal);      //ntcVal serial monitör'e basılır
    Serial.print(" | PTC: ");  //"PTC:" serial monitör'e basılır
    Serial.println(ptcVal);    //ptcVal serial monitör'e basılır ve bir satır aşağıya geçilir



    if (ldrVal < (500 * esikKatsayisi)) {  //ldrVal değerinin kontrolü
        digitalWrite(ledLDR, HIGH);  //Işık arttıkça A1 gerilimi artırılır
    }

    else {
        digitalWrite(ledLDR, LOW);  //Işık azaldıkça A1 gerilimi düşürülür
    }



    if (ntcVal < (700 * esikKatsayisi)) {  //ntcVal değerinin kontrolü
        digitalWrite(ledNTC, HIGH);  //Isındıkça NTC direnci düşer, A2 yükseltilir
        tone(buzzer, 1000, 100);  //Sıcaklık belli bir değerin üzerine çıktığında buzzer ötmeye başlar
    }

    else {
        digitalWrite(ledNTC, LOW); //Soğudukça NTC direnci artar, A2 düşürülür
    }



    if (ptcVal < (1000 * esikKatsayisi)) {  //ptcVal değerinin kontrolü
        digitalWrite(ledPTC, HIGH);  //Soğudukça PTC direnci düşer, A3 yükseltilir
    }

    else {
        digitalWrite(ledPTC, LOW); //Isındıkça PTC direnci artar, A3 düşürülür
    }


    delay(250); //Ölçümler arası gecikme

}
