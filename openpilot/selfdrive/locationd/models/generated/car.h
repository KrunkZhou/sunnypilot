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
void car_err_fun(double *nom_x, double *delta_x, double *out_7282621875379745482);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3638127935907352116);
void car_H_mod_fun(double *state, double *out_4599145055958831633);
void car_f_fun(double *state, double dt, double *out_7710178183249109033);
void car_F_fun(double *state, double dt, double *out_8925671518440874116);
void car_h_25(double *state, double *unused, double *out_137639840904554549);
void car_H_25(double *state, double *unused, double *out_4654410791838482746);
void car_h_24(double *state, double *unused, double *out_2527177060523599469);
void car_H_24(double *state, double *unused, double *out_92098535128026288);
void car_h_30(double *state, double *unused, double *out_3499809687349467801);
void car_H_30(double *state, double *unused, double *out_7172743750345731373);
void car_h_26(double *state, double *unused, double *out_7511790951931383002);
void car_H_26(double *state, double *unused, double *out_912907472964426522);
void car_h_27(double *state, double *unused, double *out_7393783557998006258);
void car_H_27(double *state, double *unused, double *out_9050406252179877026);
void car_h_29(double *state, double *unused, double *out_2556299834447805366);
void car_H_29(double *state, double *unused, double *out_7682975094660123557);
void car_h_28(double *state, double *unused, double *out_323299548645398174);
void car_H_28(double *state, double *unused, double *out_2600576077590592983);
void car_h_31(double *state, double *unused, double *out_5776093185766193824);
void car_H_31(double *state, double *unused, double *out_4685056753715443174);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}