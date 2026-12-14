#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_5561329034868160303);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3247301176936270278);
void car_H_mod_fun(double *state, double *out_1272264466719258336);
void car_f_fun(double *state, double dt, double *out_6946428470439599216);
void car_F_fun(double *state, double dt, double *out_1620834033491777393);
void car_h_25(double *state, double *unused, double *out_4381107810241131423);
void car_H_25(double *state, double *unused, double *out_6540212583997805738);
void car_h_24(double *state, double *unused, double *out_3289909290269064236);
void car_H_24(double *state, double *unused, double *out_5695215975214110339);
void car_h_30(double *state, double *unused, double *out_743658281987109073);
void car_H_30(double *state, double *unused, double *out_4021879625490557111);
void car_h_26(double *state, double *unused, double *out_2293127769457223612);
void car_H_26(double *state, double *unused, double *out_8165028170837689654);
void car_h_27(double *state, double *unused, double *out_3777791925564653906);
void car_H_27(double *state, double *unused, double *out_1798285554306613894);
void car_h_29(double *state, double *unused, double *out_140342397310631556);
void car_H_29(double *state, double *unused, double *out_3511648281176164927);
void car_h_28(double *state, double *unused, double *out_5686982976138056945);
void car_H_28(double *state, double *unused, double *out_8594047298245695501);
void car_h_31(double *state, double *unused, double *out_3079450954007756902);
void car_H_31(double *state, double *unused, double *out_6509566622120845310);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}