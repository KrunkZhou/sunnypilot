#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_5891560590594581898);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7761252489124044596);
void pose_H_mod_fun(double *state, double *out_1018043402412673693);
void pose_f_fun(double *state, double dt, double *out_6214929349101319712);
void pose_F_fun(double *state, double dt, double *out_4386307674259557842);
void pose_h_4(double *state, double *unused, double *out_3126001575664981097);
void pose_H_4(double *state, double *unused, double *out_4789850612256581265);
void pose_h_10(double *state, double *unused, double *out_4097020883137602558);
void pose_H_10(double *state, double *unused, double *out_695231348792170373);
void pose_h_13(double *state, double *unused, double *out_6462684705881441707);
void pose_H_13(double *state, double *unused, double *out_6046262253136269422);
void pose_h_14(double *state, double *unused, double *out_4462570922434704054);
void pose_H_14(double *state, double *unused, double *out_8753091468596065794);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}