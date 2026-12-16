#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_4586609405055559837);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8452442168489085399);
void pose_H_mod_fun(double *state, double *out_2949309945490857742);
void pose_f_fun(double *state, double dt, double *out_688354017847554201);
void pose_F_fun(double *state, double dt, double *out_2431278990710728298);
void pose_h_4(double *state, double *unused, double *out_3011764227530726563);
void pose_H_4(double *state, double *unused, double *out_8797391752242816463);
void pose_h_10(double *state, double *unused, double *out_1180352346527744074);
void pose_H_10(double *state, double *unused, double *out_6930277319809042482);
void pose_h_13(double *state, double *unused, double *out_6563962308688603576);
void pose_H_13(double *state, double *unused, double *out_5585117926910483662);
void pose_h_14(double *state, double *unused, double *out_6074491141629457224);
void pose_H_14(double *state, double *unused, double *out_4834150895903331934);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}