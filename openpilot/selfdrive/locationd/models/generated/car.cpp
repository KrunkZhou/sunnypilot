#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_7282621875379745482) {
   out_7282621875379745482[0] = delta_x[0] + nom_x[0];
   out_7282621875379745482[1] = delta_x[1] + nom_x[1];
   out_7282621875379745482[2] = delta_x[2] + nom_x[2];
   out_7282621875379745482[3] = delta_x[3] + nom_x[3];
   out_7282621875379745482[4] = delta_x[4] + nom_x[4];
   out_7282621875379745482[5] = delta_x[5] + nom_x[5];
   out_7282621875379745482[6] = delta_x[6] + nom_x[6];
   out_7282621875379745482[7] = delta_x[7] + nom_x[7];
   out_7282621875379745482[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3638127935907352116) {
   out_3638127935907352116[0] = -nom_x[0] + true_x[0];
   out_3638127935907352116[1] = -nom_x[1] + true_x[1];
   out_3638127935907352116[2] = -nom_x[2] + true_x[2];
   out_3638127935907352116[3] = -nom_x[3] + true_x[3];
   out_3638127935907352116[4] = -nom_x[4] + true_x[4];
   out_3638127935907352116[5] = -nom_x[5] + true_x[5];
   out_3638127935907352116[6] = -nom_x[6] + true_x[6];
   out_3638127935907352116[7] = -nom_x[7] + true_x[7];
   out_3638127935907352116[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_4599145055958831633) {
   out_4599145055958831633[0] = 1.0;
   out_4599145055958831633[1] = 0.0;
   out_4599145055958831633[2] = 0.0;
   out_4599145055958831633[3] = 0.0;
   out_4599145055958831633[4] = 0.0;
   out_4599145055958831633[5] = 0.0;
   out_4599145055958831633[6] = 0.0;
   out_4599145055958831633[7] = 0.0;
   out_4599145055958831633[8] = 0.0;
   out_4599145055958831633[9] = 0.0;
   out_4599145055958831633[10] = 1.0;
   out_4599145055958831633[11] = 0.0;
   out_4599145055958831633[12] = 0.0;
   out_4599145055958831633[13] = 0.0;
   out_4599145055958831633[14] = 0.0;
   out_4599145055958831633[15] = 0.0;
   out_4599145055958831633[16] = 0.0;
   out_4599145055958831633[17] = 0.0;
   out_4599145055958831633[18] = 0.0;
   out_4599145055958831633[19] = 0.0;
   out_4599145055958831633[20] = 1.0;
   out_4599145055958831633[21] = 0.0;
   out_4599145055958831633[22] = 0.0;
   out_4599145055958831633[23] = 0.0;
   out_4599145055958831633[24] = 0.0;
   out_4599145055958831633[25] = 0.0;
   out_4599145055958831633[26] = 0.0;
   out_4599145055958831633[27] = 0.0;
   out_4599145055958831633[28] = 0.0;
   out_4599145055958831633[29] = 0.0;
   out_4599145055958831633[30] = 1.0;
   out_4599145055958831633[31] = 0.0;
   out_4599145055958831633[32] = 0.0;
   out_4599145055958831633[33] = 0.0;
   out_4599145055958831633[34] = 0.0;
   out_4599145055958831633[35] = 0.0;
   out_4599145055958831633[36] = 0.0;
   out_4599145055958831633[37] = 0.0;
   out_4599145055958831633[38] = 0.0;
   out_4599145055958831633[39] = 0.0;
   out_4599145055958831633[40] = 1.0;
   out_4599145055958831633[41] = 0.0;
   out_4599145055958831633[42] = 0.0;
   out_4599145055958831633[43] = 0.0;
   out_4599145055958831633[44] = 0.0;
   out_4599145055958831633[45] = 0.0;
   out_4599145055958831633[46] = 0.0;
   out_4599145055958831633[47] = 0.0;
   out_4599145055958831633[48] = 0.0;
   out_4599145055958831633[49] = 0.0;
   out_4599145055958831633[50] = 1.0;
   out_4599145055958831633[51] = 0.0;
   out_4599145055958831633[52] = 0.0;
   out_4599145055958831633[53] = 0.0;
   out_4599145055958831633[54] = 0.0;
   out_4599145055958831633[55] = 0.0;
   out_4599145055958831633[56] = 0.0;
   out_4599145055958831633[57] = 0.0;
   out_4599145055958831633[58] = 0.0;
   out_4599145055958831633[59] = 0.0;
   out_4599145055958831633[60] = 1.0;
   out_4599145055958831633[61] = 0.0;
   out_4599145055958831633[62] = 0.0;
   out_4599145055958831633[63] = 0.0;
   out_4599145055958831633[64] = 0.0;
   out_4599145055958831633[65] = 0.0;
   out_4599145055958831633[66] = 0.0;
   out_4599145055958831633[67] = 0.0;
   out_4599145055958831633[68] = 0.0;
   out_4599145055958831633[69] = 0.0;
   out_4599145055958831633[70] = 1.0;
   out_4599145055958831633[71] = 0.0;
   out_4599145055958831633[72] = 0.0;
   out_4599145055958831633[73] = 0.0;
   out_4599145055958831633[74] = 0.0;
   out_4599145055958831633[75] = 0.0;
   out_4599145055958831633[76] = 0.0;
   out_4599145055958831633[77] = 0.0;
   out_4599145055958831633[78] = 0.0;
   out_4599145055958831633[79] = 0.0;
   out_4599145055958831633[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_7710178183249109033) {
   out_7710178183249109033[0] = state[0];
   out_7710178183249109033[1] = state[1];
   out_7710178183249109033[2] = state[2];
   out_7710178183249109033[3] = state[3];
   out_7710178183249109033[4] = state[4];
   out_7710178183249109033[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_7710178183249109033[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_7710178183249109033[7] = state[7];
   out_7710178183249109033[8] = state[8];
}
void F_fun(double *state, double dt, double *out_8925671518440874116) {
   out_8925671518440874116[0] = 1;
   out_8925671518440874116[1] = 0;
   out_8925671518440874116[2] = 0;
   out_8925671518440874116[3] = 0;
   out_8925671518440874116[4] = 0;
   out_8925671518440874116[5] = 0;
   out_8925671518440874116[6] = 0;
   out_8925671518440874116[7] = 0;
   out_8925671518440874116[8] = 0;
   out_8925671518440874116[9] = 0;
   out_8925671518440874116[10] = 1;
   out_8925671518440874116[11] = 0;
   out_8925671518440874116[12] = 0;
   out_8925671518440874116[13] = 0;
   out_8925671518440874116[14] = 0;
   out_8925671518440874116[15] = 0;
   out_8925671518440874116[16] = 0;
   out_8925671518440874116[17] = 0;
   out_8925671518440874116[18] = 0;
   out_8925671518440874116[19] = 0;
   out_8925671518440874116[20] = 1;
   out_8925671518440874116[21] = 0;
   out_8925671518440874116[22] = 0;
   out_8925671518440874116[23] = 0;
   out_8925671518440874116[24] = 0;
   out_8925671518440874116[25] = 0;
   out_8925671518440874116[26] = 0;
   out_8925671518440874116[27] = 0;
   out_8925671518440874116[28] = 0;
   out_8925671518440874116[29] = 0;
   out_8925671518440874116[30] = 1;
   out_8925671518440874116[31] = 0;
   out_8925671518440874116[32] = 0;
   out_8925671518440874116[33] = 0;
   out_8925671518440874116[34] = 0;
   out_8925671518440874116[35] = 0;
   out_8925671518440874116[36] = 0;
   out_8925671518440874116[37] = 0;
   out_8925671518440874116[38] = 0;
   out_8925671518440874116[39] = 0;
   out_8925671518440874116[40] = 1;
   out_8925671518440874116[41] = 0;
   out_8925671518440874116[42] = 0;
   out_8925671518440874116[43] = 0;
   out_8925671518440874116[44] = 0;
   out_8925671518440874116[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_8925671518440874116[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_8925671518440874116[47] = -dt*stiffness_front*state[0]/state[1];
   out_8925671518440874116[48] = -dt*stiffness_front*state[0]/state[1];
   out_8925671518440874116[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_8925671518440874116[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_8925671518440874116[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_8925671518440874116[52] = dt*stiffness_front*state[0]/state[1];
   out_8925671518440874116[53] = -9.8100000000000005*dt;
   out_8925671518440874116[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_8925671518440874116[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_8925671518440874116[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8925671518440874116[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8925671518440874116[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_8925671518440874116[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_8925671518440874116[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_8925671518440874116[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8925671518440874116[62] = 0;
   out_8925671518440874116[63] = 0;
   out_8925671518440874116[64] = 0;
   out_8925671518440874116[65] = 0;
   out_8925671518440874116[66] = 0;
   out_8925671518440874116[67] = 0;
   out_8925671518440874116[68] = 0;
   out_8925671518440874116[69] = 0;
   out_8925671518440874116[70] = 1;
   out_8925671518440874116[71] = 0;
   out_8925671518440874116[72] = 0;
   out_8925671518440874116[73] = 0;
   out_8925671518440874116[74] = 0;
   out_8925671518440874116[75] = 0;
   out_8925671518440874116[76] = 0;
   out_8925671518440874116[77] = 0;
   out_8925671518440874116[78] = 0;
   out_8925671518440874116[79] = 0;
   out_8925671518440874116[80] = 1;
}
void h_25(double *state, double *unused, double *out_137639840904554549) {
   out_137639840904554549[0] = state[6];
}
void H_25(double *state, double *unused, double *out_4654410791838482746) {
   out_4654410791838482746[0] = 0;
   out_4654410791838482746[1] = 0;
   out_4654410791838482746[2] = 0;
   out_4654410791838482746[3] = 0;
   out_4654410791838482746[4] = 0;
   out_4654410791838482746[5] = 0;
   out_4654410791838482746[6] = 1;
   out_4654410791838482746[7] = 0;
   out_4654410791838482746[8] = 0;
}
void h_24(double *state, double *unused, double *out_2527177060523599469) {
   out_2527177060523599469[0] = state[4];
   out_2527177060523599469[1] = state[5];
}
void H_24(double *state, double *unused, double *out_92098535128026288) {
   out_92098535128026288[0] = 0;
   out_92098535128026288[1] = 0;
   out_92098535128026288[2] = 0;
   out_92098535128026288[3] = 0;
   out_92098535128026288[4] = 1;
   out_92098535128026288[5] = 0;
   out_92098535128026288[6] = 0;
   out_92098535128026288[7] = 0;
   out_92098535128026288[8] = 0;
   out_92098535128026288[9] = 0;
   out_92098535128026288[10] = 0;
   out_92098535128026288[11] = 0;
   out_92098535128026288[12] = 0;
   out_92098535128026288[13] = 0;
   out_92098535128026288[14] = 1;
   out_92098535128026288[15] = 0;
   out_92098535128026288[16] = 0;
   out_92098535128026288[17] = 0;
}
void h_30(double *state, double *unused, double *out_3499809687349467801) {
   out_3499809687349467801[0] = state[4];
}
void H_30(double *state, double *unused, double *out_7172743750345731373) {
   out_7172743750345731373[0] = 0;
   out_7172743750345731373[1] = 0;
   out_7172743750345731373[2] = 0;
   out_7172743750345731373[3] = 0;
   out_7172743750345731373[4] = 1;
   out_7172743750345731373[5] = 0;
   out_7172743750345731373[6] = 0;
   out_7172743750345731373[7] = 0;
   out_7172743750345731373[8] = 0;
}
void h_26(double *state, double *unused, double *out_7511790951931383002) {
   out_7511790951931383002[0] = state[7];
}
void H_26(double *state, double *unused, double *out_912907472964426522) {
   out_912907472964426522[0] = 0;
   out_912907472964426522[1] = 0;
   out_912907472964426522[2] = 0;
   out_912907472964426522[3] = 0;
   out_912907472964426522[4] = 0;
   out_912907472964426522[5] = 0;
   out_912907472964426522[6] = 0;
   out_912907472964426522[7] = 1;
   out_912907472964426522[8] = 0;
}
void h_27(double *state, double *unused, double *out_7393783557998006258) {
   out_7393783557998006258[0] = state[3];
}
void H_27(double *state, double *unused, double *out_9050406252179877026) {
   out_9050406252179877026[0] = 0;
   out_9050406252179877026[1] = 0;
   out_9050406252179877026[2] = 0;
   out_9050406252179877026[3] = 1;
   out_9050406252179877026[4] = 0;
   out_9050406252179877026[5] = 0;
   out_9050406252179877026[6] = 0;
   out_9050406252179877026[7] = 0;
   out_9050406252179877026[8] = 0;
}
void h_29(double *state, double *unused, double *out_2556299834447805366) {
   out_2556299834447805366[0] = state[1];
}
void H_29(double *state, double *unused, double *out_7682975094660123557) {
   out_7682975094660123557[0] = 0;
   out_7682975094660123557[1] = 1;
   out_7682975094660123557[2] = 0;
   out_7682975094660123557[3] = 0;
   out_7682975094660123557[4] = 0;
   out_7682975094660123557[5] = 0;
   out_7682975094660123557[6] = 0;
   out_7682975094660123557[7] = 0;
   out_7682975094660123557[8] = 0;
}
void h_28(double *state, double *unused, double *out_323299548645398174) {
   out_323299548645398174[0] = state[0];
}
void H_28(double *state, double *unused, double *out_2600576077590592983) {
   out_2600576077590592983[0] = 1;
   out_2600576077590592983[1] = 0;
   out_2600576077590592983[2] = 0;
   out_2600576077590592983[3] = 0;
   out_2600576077590592983[4] = 0;
   out_2600576077590592983[5] = 0;
   out_2600576077590592983[6] = 0;
   out_2600576077590592983[7] = 0;
   out_2600576077590592983[8] = 0;
}
void h_31(double *state, double *unused, double *out_5776093185766193824) {
   out_5776093185766193824[0] = state[8];
}
void H_31(double *state, double *unused, double *out_4685056753715443174) {
   out_4685056753715443174[0] = 0;
   out_4685056753715443174[1] = 0;
   out_4685056753715443174[2] = 0;
   out_4685056753715443174[3] = 0;
   out_4685056753715443174[4] = 0;
   out_4685056753715443174[5] = 0;
   out_4685056753715443174[6] = 0;
   out_4685056753715443174[7] = 0;
   out_4685056753715443174[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_7282621875379745482) {
  err_fun(nom_x, delta_x, out_7282621875379745482);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3638127935907352116) {
  inv_err_fun(nom_x, true_x, out_3638127935907352116);
}
void car_H_mod_fun(double *state, double *out_4599145055958831633) {
  H_mod_fun(state, out_4599145055958831633);
}
void car_f_fun(double *state, double dt, double *out_7710178183249109033) {
  f_fun(state,  dt, out_7710178183249109033);
}
void car_F_fun(double *state, double dt, double *out_8925671518440874116) {
  F_fun(state,  dt, out_8925671518440874116);
}
void car_h_25(double *state, double *unused, double *out_137639840904554549) {
  h_25(state, unused, out_137639840904554549);
}
void car_H_25(double *state, double *unused, double *out_4654410791838482746) {
  H_25(state, unused, out_4654410791838482746);
}
void car_h_24(double *state, double *unused, double *out_2527177060523599469) {
  h_24(state, unused, out_2527177060523599469);
}
void car_H_24(double *state, double *unused, double *out_92098535128026288) {
  H_24(state, unused, out_92098535128026288);
}
void car_h_30(double *state, double *unused, double *out_3499809687349467801) {
  h_30(state, unused, out_3499809687349467801);
}
void car_H_30(double *state, double *unused, double *out_7172743750345731373) {
  H_30(state, unused, out_7172743750345731373);
}
void car_h_26(double *state, double *unused, double *out_7511790951931383002) {
  h_26(state, unused, out_7511790951931383002);
}
void car_H_26(double *state, double *unused, double *out_912907472964426522) {
  H_26(state, unused, out_912907472964426522);
}
void car_h_27(double *state, double *unused, double *out_7393783557998006258) {
  h_27(state, unused, out_7393783557998006258);
}
void car_H_27(double *state, double *unused, double *out_9050406252179877026) {
  H_27(state, unused, out_9050406252179877026);
}
void car_h_29(double *state, double *unused, double *out_2556299834447805366) {
  h_29(state, unused, out_2556299834447805366);
}
void car_H_29(double *state, double *unused, double *out_7682975094660123557) {
  H_29(state, unused, out_7682975094660123557);
}
void car_h_28(double *state, double *unused, double *out_323299548645398174) {
  h_28(state, unused, out_323299548645398174);
}
void car_H_28(double *state, double *unused, double *out_2600576077590592983) {
  H_28(state, unused, out_2600576077590592983);
}
void car_h_31(double *state, double *unused, double *out_5776093185766193824) {
  h_31(state, unused, out_5776093185766193824);
}
void car_H_31(double *state, double *unused, double *out_4685056753715443174) {
  H_31(state, unused, out_4685056753715443174);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
