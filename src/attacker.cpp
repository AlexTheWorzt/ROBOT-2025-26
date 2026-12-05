#include <Arduino.h>
#include <stdbool.h>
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


static int last_attack_angle = 0;


int get_last_attack_angle()
{
     leggi_palla();
     unsigned long tempo = 0;
     int ritardo = 15;
     if(millis() - tempo > ritardo)
     {
          last_attack_angle = passa_angolo_palla();
          tempo = millis();
     }
     return last_attack_angle;
}

void tremolio()
{
     unsigned long tempo = 0;
     int ritardo = 100;
     // leggi_palla();
     // int attack_angle = passa_angolo_palla();
     // bool ball_in_mouth = mouth_sens();
     // bool ball_is_real = palla_Vista();
     // float goal_angle = get_angolo_porta_attacco();

     // while((attack_angle >=330 && attack_angle <=46) && ball_is_real == false)
     // {
          
     // }
     tempo = millis();
     while(millis() - tempo < ritardo)
     {
          loopDriverCtrl_distortion(90, speed);
     }
     tempo = millis();
     while(millis() - tempo < ritardo)
     {
          loopDriverCtrl(270, speed);
     }
     tempo = millis();
}



void attacker()
{
     leggi_palla();
     int attack_angle = passa_angolo_palla();
     bool ball_in_mouth = mouth_sens();
     bool ball_is_real = palla_Vista();
     float goal_angle = get_angolo_porta_attacco();

     
     if (ball_is_real == false)
     {
          loopDriverCtrl(180, 65);
     }
     else
     {
     if (ball_in_mouth)
          {
               // unsigned long tempo = millis();
               loopDriverCtrl(/*goal_angle*/ 0, speed);
               // if (millis() - tempo > 50)
               // {
                    // float dist_attack_goal = get_distanza_porta_attacco();
                    // if (dist_attack_goal > 200)
                    // {
                         // kicker_fire();
               // }
               // }
          }

     else
     {
          if
               (attack_angle >= 350 || attack_angle <= 16)
               {
                    loopDriverCtrl(0, speed);    
               }
               // else if(attack_angle >= 11 && attack_angle <= 46)
               // {
               //      attack_angle *= 3;
               //      loopDriverCtrl(attack_angle, speed);
               // }
               else if(attack_angle >= 7 && attack_angle <= 25)
               {
                    attack_angle *= 3;
                    loopDriverCtrl(attack_angle, speed - 50);
               }
               else if(attack_angle >= 26 && attack_angle <= 46)
               {
                    attack_angle *= 2;
                    loopDriverCtrl(attack_angle, speed - 25);
               }
               else if (attack_angle >= 47 && attack_angle <= 140)
               {
                    attack_angle *= 1.8;
                    loopDriverCtrl (attack_angle, speed);
               }
               else if (attack_angle >= 141 && attack_angle <= 180)
               {
                    attack_angle *= 1.5;
                    loopDriverCtrl (attack_angle, speed);
               }
               else if (attack_angle >= 181 && attack_angle <= 270)
               {
                    attack_angle /= 1.35;
                    loopDriverCtrl (attack_angle, speed);
               }
               else if (attack_angle >= 271 && attack_angle <= 351)
               {
                    attack_angle /= 1.25 ;
                    loopDriverCtrl (attack_angle, speed - 50);
               }
          else loopDriverCtrl(attack_angle, speed);
          // Serial.println(attack_angle);
     }    
     }
     
}


void attacker_cam()
{
     leggi_palla();
     int attack_angle = passa_angolo_palla();
     bool ball_in_mouth = mouth_sens();
     bool ball_is_real = palla_Vista();
     float goal_angle = get_angolo_porta_attacco();

     if (ball_is_real == false)
     {
          loopDriverCtrl(180, 150);
     }
     else
     {
if (ball_in_mouth)
          {
               // unsigned long tempo = millis();
               loopDriverCtrl(goal_angle, speed);
               // if (millis() - tempo > 50)
               // {
                    // float dist_attack_goal = get_distanza_porta_attacco();
                    // if (dist_attack_goal > 200)
                    // {
                         // kicker_fire();
               // }
               // }
          }
       
          else 
          {
               // if (last_attack_angle > 270 && (attack_angle > 0 && attack_angle < 30))
               // {
               //      loopDriverCtrl_distortion(270, speed);
               // }
               if(attack_angle >= 0 && attack_angle <= 20)
               {
                    attack_angle /= 1.05;
                    loopDriverCtrl_distortion(attack_angle, speed);

               }
               if (attack_angle >= 352 && attack_angle <= 360)
               {
                    attack_angle = 350;
                    loopDriverCtrl_distortion(attack_angle, speed);
               }
               else if (attack_angle >= 21 && attack_angle <= 90)
               {
                    attack_angle *= 1.9;
                    loopDriverCtrl_distortion(attack_angle, speed);
               }
               else if (attack_angle >= 91 && attack_angle <= 150)
               {
                    attack_angle *= 1.6;
                    loopDriverCtrl_distortion (attack_angle, speed);
               }
               else if (attack_angle >= 151 && attack_angle <= 195)
               {
                    attack_angle *= 1.6;
                    loopDriverCtrl_distortion (attack_angle, speed);
               }
               else if (attack_angle >= 196 && attack_angle <= 270)
               {
                    attack_angle /= 1.3;
                    loopDriverCtrl_distortion (attack_angle, speed);
               }
               else if (attack_angle >= 271 && attack_angle <= 350)
               {
                    attack_angle /= 1.35;
                    loopDriverCtrl_distortion (attack_angle, speed);
               }
          else loopDriverCtrl(attack_angle, speed);
          // last_attack_angle = passa_angolo_palla();
          Serial.println(attack_angle);  

          }
     }
}
























void attacker_cam_morena()
{
     int tempo = 20;
     int attack_angle_unmodified;
     int last_attack_angle;
     last_attack_angle = get_last_attack_angle();
     last_attack_angle = (last_attack_angle > 180) ? last_attack_angle - 360 : last_attack_angle;
     // Serial.println(last_attack_angle);
     if (millis() - tempo > 20)
     {
     leggi_palla();
     attack_angle_unmodified = passa_angolo_palla();
     attack_angle_unmodified = (attack_angle_unmodified > 180) ? attack_angle_unmodified - 360 : attack_angle_unmodified;
     }
     int attack_angle = (last_attack_angle + attack_angle_unmodified) / 2;
     Serial.println(attack_angle);
     bool ball_in_mouth = mouth_sens();
     bool ball_is_real = palla_Vista();
     float goal_angle = get_angolo_porta_attacco();

     
     if (ball_is_real == false)
     {
          loopDriverCtrl(180, 65);
     }
     else
     {
     if (ball_in_mouth)
          {
               // unsigned long tempo = millis();
               loopDriverCtrl(goal_angle, speed_morena);
               // if (millis() - tempo > 50)
               // {
                    // float dist_attack_goal = get_distanza_porta_attacco();
                    // if (dist_attack_goal > 200)
                    // {
                         // kicker_fire();
               // }
               // }
          }

     else
     {
          if
                (attack_angle >= -4 && attack_angle <= 20)
               {
                    loopDriverCtrl(attack_angle, speed_morena);
               }
               else if (attack_angle >= 21 && attack_angle <= 90)
               {
                    attack_angle *= 1.6;
                    loopDriverCtrl(attack_angle, speed_morena);
               }
               else if (attack_angle >= 91 && attack_angle <= 150)
               {
                    attack_angle *= 1.35;
                    loopDriverCtrl (attack_angle, speed_morena);
               }
               else if (attack_angle >= 151 && attack_angle <= -165)
               {
                    attack_angle *= 1.1;
                    loopDriverCtrl (attack_angle, speed_morena);
               }
               else if (attack_angle >= -164 && attack_angle <= -90)
               {
                    attack_angle /= 1.15;
                    loopDriverCtrl (attack_angle, speed_morena);
               }
               else if (attack_angle >= -89 && attack_angle <= -5)
               {
                    attack_angle /= 1.3;
                    loopDriverCtrl (attack_angle, speed_morena);
               }
          else loopDriverCtrl(attack_angle, speed_morena);
          // last_attack_angle = passa_angolo_palla();
          // Serial.println(attack_angle);
     }    
     }
}