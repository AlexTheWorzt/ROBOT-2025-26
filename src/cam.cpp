#include <Arduino.h>
#include <math.h>
#include "cam.h"
#include "pins.h"

static unsigned long tempo_giallo = 0;
static unsigned long tempo_blu = 0;

// Porta gialla
static float angoloPortaGialla = VAL_ERR;
static float distanzaPortaGialla = 0;
static float ultimo_angologiallo = VAL_ERR;

// Porta blu
static float angoloPortaBlu = VAL_ERR;
static float distanzaPortaBlu = 0;
static float ultimo_angoloblu = VAL_ERR;

// Output logica robot
float angolo_porta_difesa = VAL_ERR;
float angolo_porta_attacco = VAL_ERR;
int distanza_porta_difesa = VAL_ERR;
int distanza_porta_attacco = VAL_ERR;

float angolo_robot = VAL_ERR;
float posizione_robot = VAL_ERR;

int valore_switch = 0;





void init_cam() {
  pinMode(swtch_porta, INPUT_PULLUP);
  SERIAL_CAM.begin(19200);
  SERIAL_CAM.setTimeout(10);  
  valore_switch = digitalRead(swtch_porta);
}


void leggi_telecamera() {

  if (SERIAL_CAM.available()) {

    char line[64];
    int len = SERIAL_CAM.readBytesUntil('\n', line, sizeof(line) - 1);
    if (len > 0) {
      line[len] = '\0';
      char *ptr = line;
      
      // Trova Y
      char *y_start = strchr(ptr, 'Y');
      if (y_start) {
        int angolo, area;
        if (sscanf(y_start, "Y%d,%dy", &angolo, &area) == 2) {
          if (angolo >= 0 && angolo <= 359 && area >= 0) {
            ultimo_angologiallo = angolo;
            tempo_giallo = millis(); 
          }
        }
      }
      
      // Trova B
      char *b_start = strchr(ptr, 'B');
      if (b_start) {
        int angolo, area;
        if (sscanf(b_start, "B%d,%db", &angolo, &area) == 2) {
          if (angolo >= 0 && angolo <= 359 && area >= 0) {
            ultimo_angoloblu = angolo;
            tempo_blu = millis();
          }
        }
      }
    }
  }

  // Aggiorna valori correnti (con timeout 500ms)
  if (millis() - tempo_giallo < 500) {
    angoloPortaGialla = ultimo_angologiallo;
    } else {
    angoloPortaGialla = VAL_ERR;
  }
  
  if (millis() - tempo_blu < 500) {
    angoloPortaBlu = ultimo_angoloblu;
  } else {
    angoloPortaBlu = VAL_ERR;
  }

  // Leggi switch
  valore_switch = digitalRead(swtch_porta);
  
  // Assegna ruoli
  assegnaRuoli();
}

void calcoliAggiustoCam()
{
  if (angolo_porta_attacco >= 270 && angolo_porta_attacco < 360)
  {
    angolo_porta_attacco = angolo_porta_attacco - 360;
  }
  if (angolo_porta_difesa >= 181 && angolo_porta_difesa <= 270)
  {
    angolo_porta_difesa = -1 * (angolo_porta_difesa - 180);  
  }
  if (angolo_porta_difesa >= 91 && angolo_porta_difesa <= 179)
  {
    angolo_porta_difesa = angolo_porta_difesa - 90;  
  }
}

void assegnaRuoli() {
  if (valore_switch == LOW) {
    // GIALLO = ATTACCO
    angolo_porta_attacco = ultimo_angologiallo;
    angolo_porta_difesa  = ultimo_angoloblu;
  } else {
    // BLU = ATTACCO
    angolo_porta_attacco = ultimo_angoloblu;
    angolo_porta_difesa  = ultimo_angologiallo;
  }
}

float get_angolo_porta_attacco() {
  leggi_telecamera();
  assegnaRuoli(); 
  calcoliAggiustoCam();
  return angolo_porta_attacco;}

float get_angolo_porta_difesa() {
  leggi_telecamera();
  assegnaRuoli(); 
  calcoliAggiustoCam();
  return angolo_porta_difesa;}



int triangolazioneX(int alfa, int beta)
{
  int gamma = 180 - (alfa + beta);
  int rapportoGamma = lunghezza_campo / sin(radians(gamma));
  distanza_porta_attacco = sin(radians(alfa)) * rapportoGamma;
  distanza_porta_difesa = sin(radians(beta)) * rapportoGamma;
  int hCam = distanza_porta_difesa * sin(radians(beta));
  int xCam = hCam + (larghezza_campo / 2);
  xCam = (xCam > 180) ? 180 : xCam;
  return xCam;
}

int triangolazioneY(int alfa, int beta)
{
  int gamma = 180 - (alfa + beta);
  int rapportoGamma = lunghezza_campo / sin(radians(gamma));
  distanza_porta_attacco = sin(radians(alfa)) * rapportoGamma;
  distanza_porta_difesa = sin(radians(beta)) * rapportoGamma;
  int yCam = distanza_porta_difesa * cos(radians(beta));
  return yCam;
}




void test_porta() {
  leggi_telecamera();
  assegnaRuoli();

  Serial.println("VALORI NON MODIFICATI");
  Serial.print("SWITCH: "); Serial.println(valore_switch);
  Serial.print("ANGOLO DIFESA: "); Serial.println(angolo_porta_difesa);
  Serial.print("ANGOLO ATTACCO: "); Serial.println(angolo_porta_attacco);
  Serial.println("---------------------------");

  calcoliAggiustoCam();

  Serial.println("VALORI MODIFICATI");
  Serial.print("SWITCH: "); Serial.println(valore_switch);
  Serial.print("ANGOLO DIFESA: "); Serial.println(angolo_porta_difesa);
  Serial.print("ANGOLO ATTACCO: "); Serial.println(angolo_porta_attacco);
  Serial.println("---------------------------");

  Serial.println("COORDINATE");
  Serial.print("X: "); Serial.println(triangolazioneX(angolo_porta_attacco, angolo_porta_difesa));
  Serial.print("Y: "); Serial.println(triangolazioneY(angolo_porta_attacco, angolo_porta_difesa));


  delay(1000);
}