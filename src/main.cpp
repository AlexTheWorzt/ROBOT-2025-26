#include <Arduino.h>
#include "pins.h"
#include "motori.h"
#include "imu.h"
#include "moto.h"
#include "ball.h"
#include "linee.h"
#include "attacker.h"
#include "cam.h"
#include "mouth.h"
#include "kicker.h"



void setup(){
  Serial.begin(9600);
  init_palla();
  motori_init();
  init_imu();
  init_DriverCtrl();
  line_init();
  init_cam();
  init_mouth();
  init_kicker();
}

void loop(){
  // get_last_attack_angle();
  attacker();
  // attacker_cam();
  // attacker_cam_morena();
  // Get_Out_Line();
  // tremolio();


  // MOT_test_4ruote();
  // MOT_test_diagonali();
  // MOT_test_quadrato();
  // Serial.println(read_imu());
  // read_imu();
  // Serial.println("oooo");
  // loopDriverCtrl(0, 0);
  // test_imu();
  // test_inter_imu();
  // read_imu();
  // test_diagonali();
  //test_quadrato();
  // test_line();
  // loopDriverCtrl(0, 65);
  // test_palla();
  // test_sensori();

  // leggi_palla();
  // int attack_angle = passa_angolo_palla();
  // loopDriverCtrl(attack_angle, 80);
  
  //test_porta();
  // test_mouth();
  // Serial.println(mouth_sens());
  // kicker_test(); 
  // kicker_test_mouth();
  // loopDriverCtrl_distortion(0, 150);
}


/*                                                 CAMBIAMENTI EFFETTUATI



*/