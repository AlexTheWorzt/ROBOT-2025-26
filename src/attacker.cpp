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

void attacker()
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
     // {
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
               // if (last_attack_angle > 290 && (attack_angle > 0 && attack_angle < 30))
               // {
               //      unsigned long tempo = millis();
               //  while (millis() - tempo <= 100)
               //  {
               //      loopDriverCtrl(270, speed);
               //  }
               // }
               if
 //              else if
                (attack_angle >= 356 || attack_angle <= 20)
               {
                    loopDriverCtrl(attack_angle, speed);
               }
               else if (attack_angle >= 21 && attack_angle <= 90)
               {
                    attack_angle *= 1.9;
                    loopDriverCtrl(attack_angle, speed);
               }
               else if (attack_angle >= 91 && attack_angle <= 150)
               {
                    attack_angle *= 1.6;
                    loopDriverCtrl (attack_angle, speed);
               }
               else if (attack_angle >= 151 && attack_angle <= 195)
               {
                    attack_angle *= 1.2;
                    loopDriverCtrl (attack_angle, speed);
               }
               else if (attack_angle >= 196 && attack_angle <= 270)
               {
                    attack_angle /= 1.3;
                    loopDriverCtrl (attack_angle, speed);
               }
               else if (attack_angle >= 271 && attack_angle <= 355)
               {
                    attack_angle /= 1.5;
                    loopDriverCtrl (attack_angle, speed);
               }
          else loopDriverCtrl(attack_angle, speed);
          // last_attack_angle = passa_angolo_palla();
          Serial.println(attack_angle);  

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








int get_last_attack_angle()
{
     leggi_palla();
     int last_angle = passa_angolo_palla();
     return last_angle;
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