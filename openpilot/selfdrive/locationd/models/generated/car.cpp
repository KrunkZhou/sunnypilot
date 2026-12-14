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
void err_fun(double *nom_x, double *delta_x, double *out_5561329034868160303) {
   out_5561329034868160303[0] = delta_x[0] + nom_x[0];
   out_5561329034868160303[1] = delta_x[1] + nom_x[1];
   out_5561329034868160303[2] = delta_x[2] + nom_x[2];
   out_5561329034868160303[3] = delta_x[3] + nom_x[3];
   out_5561329034868160303[4] = delta_x[4] + nom_x[4];
   out_5561329034868160303[5] = delta_x[5] + nom_x[5];
   out_5561329034868160303[6] = delta_x[6] + nom_x[6];
   out_5561329034868160303[7] = delta_x[7] + nom_x[7];
   out_5561329034868160303[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3247301176936270278) {
   out_3247301176936270278[0] = -nom_x[0] + true_x[0];
   out_3247301176936270278[1] = -nom_x[1] + true_x[1];
   out_3247301176936270278[2] = -nom_x[2] + true_x[2];
   out_3247301176936270278[3] = -nom_x[3] + true_x[3];
   out_3247301176936270278[4] = -nom_x[4] + true_x[4];
   out_3247301176936270278[5] = -nom_x[5] + true_x[5];
   out_3247301176936270278[6] = -nom_x[6] + true_x[6];
   out_3247301176936270278[7] = -nom_x[7] + true_x[7];
   out_3247301176936270278[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_1272264466719258336) {
   out_1272264466719258336[0] = 1.0;
   out_1272264466719258336[1] = 0.0;
   out_1272264466719258336[2] = 0.0;
   out_1272264466719258336[3] = 0.0;
   out_1272264466719258336[4] = 0.0;
   out_1272264466719258336[5] = 0.0;
   out_1272264466719258336[6] = 0.0;
   out_1272264466719258336[7] = 0.0;
   out_1272264466719258336[8] = 0.0;
   out_1272264466719258336[9] = 0.0;
   out_1272264466719258336[10] = 1.0;
   out_1272264466719258336[11] = 0.0;
   out_1272264466719258336[12] = 0.0;
   out_1272264466719258336[13] = 0.0;
   out_1272264466719258336[14] = 0.0;
   out_1272264466719258336[15] = 0.0;
   out_1272264466719258336[16] = 0.0;
   out_1272264466719258336[17] = 0.0;
   out_1272264466719258336[18] = 0.0;
   out_1272264466719258336[19] = 0.0;
   out_1272264466719258336[20] = 1.0;
   out_1272264466719258336[21] = 0.0;
   out_1272264466719258336[22] = 0.0;
   out_1272264466719258336[23] = 0.0;
   out_1272264466719258336[24] = 0.0;
   out_1272264466719258336[25] = 0.0;
   out_1272264466719258336[26] = 0.0;
   out_1272264466719258336[27] = 0.0;
   out_1272264466719258336[28] = 0.0;
   out_1272264466719258336[29] = 0.0;
   out_1272264466719258336[30] = 1.0;
   out_1272264466719258336[31] = 0.0;
   out_1272264466719258336[32] = 0.0;
   out_1272264466719258336[33] = 0.0;
   out_1272264466719258336[34] = 0.0;
   out_1272264466719258336[35] = 0.0;
   out_1272264466719258336[36] = 0.0;
   out_1272264466719258336[37] = 0.0;
   out_1272264466719258336[38] = 0.0;
   out_1272264466719258336[39] = 0.0;
   out_1272264466719258336[40] = 1.0;
   out_1272264466719258336[41] = 0.0;
   out_1272264466719258336[42] = 0.0;
   out_1272264466719258336[43] = 0.0;
   out_1272264466719258336[44] = 0.0;
   out_1272264466719258336[45] = 0.0;
   out_1272264466719258336[46] = 0.0;
   out_1272264466719258336[47] = 0.0;
   out_1272264466719258336[48] = 0.0;
   out_1272264466719258336[49] = 0.0;
   out_1272264466719258336[50] = 1.0;
   out_1272264466719258336[51] = 0.0;
   out_1272264466719258336[52] = 0.0;
   out_1272264466719258336[53] = 0.0;
   out_1272264466719258336[54] = 0.0;
   out_1272264466719258336[55] = 0.0;
   out_1272264466719258336[56] = 0.0;
   out_1272264466719258336[57] = 0.0;
   out_1272264466719258336[58] = 0.0;
   out_1272264466719258336[59] = 0.0;
   out_1272264466719258336[60] = 1.0;
   out_1272264466719258336[61] = 0.0;
   out_1272264466719258336[62] = 0.0;
   out_1272264466719258336[63] = 0.0;
   out_1272264466719258336[64] = 0.0;
   out_1272264466719258336[65] = 0.0;
   out_1272264466719258336[66] = 0.0;
   out_1272264466719258336[67] = 0.0;
   out_1272264466719258336[68] = 0.0;
   out_1272264466719258336[69] = 0.0;
   out_1272264466719258336[70] = 1.0;
   out_1272264466719258336[71] = 0.0;
   out_1272264466719258336[72] = 0.0;
   out_1272264466719258336[73] = 0.0;
   out_1272264466719258336[74] = 0.0;
   out_1272264466719258336[75] = 0.0;
   out_1272264466719258336[76] = 0.0;
   out_1272264466719258336[77] = 0.0;
   out_1272264466719258336[78] = 0.0;
   out_1272264466719258336[79] = 0.0;
   out_1272264466719258336[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6946428470439599216) {
   out_6946428470439599216[0] = state[0];
   out_6946428470439599216[1] = state[1];
   out_6946428470439599216[2] = state[2];
   out_6946428470439599216[3] = state[3];
   out_6946428470439599216[4] = state[4];
   out_6946428470439599216[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_6946428470439599216[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6946428470439599216[7] = state[7];
   out_6946428470439599216[8] = state[8];
}
void F_fun(double *state, double dt, double *out_1620834033491777393) {
   out_1620834033491777393[0] = 1;
   out_1620834033491777393[1] = 0;
   out_1620834033491777393[2] = 0;
   out_1620834033491777393[3] = 0;
   out_1620834033491777393[4] = 0;
   out_1620834033491777393[5] = 0;
   out_1620834033491777393[6] = 0;
   out_1620834033491777393[7] = 0;
   out_1620834033491777393[8] = 0;
   out_1620834033491777393[9] = 0;
   out_1620834033491777393[10] = 1;
   out_1620834033491777393[11] = 0;
   out_1620834033491777393[12] = 0;
   out_1620834033491777393[13] = 0;
   out_1620834033491777393[14] = 0;
   out_1620834033491777393[15] = 0;
   out_1620834033491777393[16] = 0;
   out_1620834033491777393[17] = 0;
   out_1620834033491777393[18] = 0;
   out_1620834033491777393[19] = 0;
   out_1620834033491777393[20] = 1;
   out_1620834033491777393[21] = 0;
   out_1620834033491777393[22] = 0;
   out_1620834033491777393[23] = 0;
   out_1620834033491777393[24] = 0;
   out_1620834033491777393[25] = 0;
   out_1620834033491777393[26] = 0;
   out_1620834033491777393[27] = 0;
   out_1620834033491777393[28] = 0;
   out_1620834033491777393[29] = 0;
   out_1620834033491777393[30] = 1;
   out_1620834033491777393[31] = 0;
   out_1620834033491777393[32] = 0;
   out_1620834033491777393[33] = 0;
   out_1620834033491777393[34] = 0;
   out_1620834033491777393[35] = 0;
   out_1620834033491777393[36] = 0;
   out_1620834033491777393[37] = 0;
   out_1620834033491777393[38] = 0;
   out_1620834033491777393[39] = 0;
   out_1620834033491777393[40] = 1;
   out_1620834033491777393[41] = 0;
   out_1620834033491777393[42] = 0;
   out_1620834033491777393[43] = 0;
   out_1620834033491777393[44] = 0;
   out_1620834033491777393[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_1620834033491777393[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_1620834033491777393[47] = -dt*stiffness_front*state[0]/state[1];
   out_1620834033491777393[48] = -dt*stiffness_front*state[0]/state[1];
   out_1620834033491777393[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_1620834033491777393[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_1620834033491777393[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_1620834033491777393[52] = dt*stiffness_front*state[0]/state[1];
   out_1620834033491777393[53] = -9.8100000000000005*dt;
   out_1620834033491777393[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_1620834033491777393[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_1620834033491777393[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1620834033491777393[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1620834033491777393[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_1620834033491777393[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_1620834033491777393[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_1620834033491777393[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1620834033491777393[62] = 0;
   out_1620834033491777393[63] = 0;
   out_1620834033491777393[64] = 0;
   out_1620834033491777393[65] = 0;
   out_1620834033491777393[66] = 0;
   out_1620834033491777393[67] = 0;
   out_1620834033491777393[68] = 0;
   out_1620834033491777393[69] = 0;
   out_1620834033491777393[70] = 1;
   out_1620834033491777393[71] = 0;
   out_1620834033491777393[72] = 0;
   out_1620834033491777393[73] = 0;
   out_1620834033491777393[74] = 0;
   out_1620834033491777393[75] = 0;
   out_1620834033491777393[76] = 0;
   out_1620834033491777393[77] = 0;
   out_1620834033491777393[78] = 0;
   out_1620834033491777393[79] = 0;
   out_1620834033491777393[80] = 1;
}
void h_25(double *state, double *unused, double *out_4381107810241131423) {
   out_4381107810241131423[0] = state[6];
}
void H_25(double *state, double *unused, double *out_6540212583997805738) {
   out_6540212583997805738[0] = 0;
   out_6540212583997805738[1] = 0;
   out_6540212583997805738[2] = 0;
   out_6540212583997805738[3] = 0;
   out_6540212583997805738[4] = 0;
   out_6540212583997805738[5] = 0;
   out_6540212583997805738[6] = 1;
   out_6540212583997805738[7] = 0;
   out_6540212583997805738[8] = 0;
}
void h_24(double *state, double *unused, double *out_3289909290269064236) {
   out_3289909290269064236[0] = state[4];
   out_3289909290269064236[1] = state[5];
}
void H_24(double *state, double *unused, double *out_5695215975214110339) {
   out_5695215975214110339[0] = 0;
   out_5695215975214110339[1] = 0;
   out_5695215975214110339[2] = 0;
   out_5695215975214110339[3] = 0;
   out_5695215975214110339[4] = 1;
   out_5695215975214110339[5] = 0;
   out_5695215975214110339[6] = 0;
   out_5695215975214110339[7] = 0;
   out_5695215975214110339[8] = 0;
   out_5695215975214110339[9] = 0;
   out_5695215975214110339[10] = 0;
   out_5695215975214110339[11] = 0;
   out_5695215975214110339[12] = 0;
   out_5695215975214110339[13] = 0;
   out_5695215975214110339[14] = 1;
   out_5695215975214110339[15] = 0;
   out_5695215975214110339[16] = 0;
   out_5695215975214110339[17] = 0;
}
void h_30(double *state, double *unused, double *out_743658281987109073) {
   out_743658281987109073[0] = state[4];
}
void H_30(double *state, double *unused, double *out_4021879625490557111) {
   out_4021879625490557111[0] = 0;
   out_4021879625490557111[1] = 0;
   out_4021879625490557111[2] = 0;
   out_4021879625490557111[3] = 0;
   out_4021879625490557111[4] = 1;
   out_4021879625490557111[5] = 0;
   out_4021879625490557111[6] = 0;
   out_4021879625490557111[7] = 0;
   out_4021879625490557111[8] = 0;
}
void h_26(double *state, double *unused, double *out_2293127769457223612) {
   out_2293127769457223612[0] = state[7];
}
void H_26(double *state, double *unused, double *out_8165028170837689654) {
   out_8165028170837689654[0] = 0;
   out_8165028170837689654[1] = 0;
   out_8165028170837689654[2] = 0;
   out_8165028170837689654[3] = 0;
   out_8165028170837689654[4] = 0;
   out_8165028170837689654[5] = 0;
   out_8165028170837689654[6] = 0;
   out_8165028170837689654[7] = 1;
   out_8165028170837689654[8] = 0;
}
void h_27(double *state, double *unused, double *out_3777791925564653906) {
   out_3777791925564653906[0] = state[3];
}
void H_27(double *state, double *unused, double *out_1798285554306613894) {
   out_1798285554306613894[0] = 0;
   out_1798285554306613894[1] = 0;
   out_1798285554306613894[2] = 0;
   out_1798285554306613894[3] = 1;
   out_1798285554306613894[4] = 0;
   out_1798285554306613894[5] = 0;
   out_1798285554306613894[6] = 0;
   out_1798285554306613894[7] = 0;
   out_1798285554306613894[8] = 0;
}
void h_29(double *state, double *unused, double *out_140342397310631556) {
   out_140342397310631556[0] = state[1];
}
void H_29(double *state, double *unused, double *out_3511648281176164927) {
   out_3511648281176164927[0] = 0;
   out_3511648281176164927[1] = 1;
   out_3511648281176164927[2] = 0;
   out_3511648281176164927[3] = 0;
   out_3511648281176164927[4] = 0;
   out_3511648281176164927[5] = 0;
   out_3511648281176164927[6] = 0;
   out_3511648281176164927[7] = 0;
   out_3511648281176164927[8] = 0;
}
void h_28(double *state, double *unused, double *out_5686982976138056945) {
   out_5686982976138056945[0] = state[0];
}
void H_28(double *state, double *unused, double *out_8594047298245695501) {
   out_8594047298245695501[0] = 1;
   out_8594047298245695501[1] = 0;
   out_8594047298245695501[2] = 0;
   out_8594047298245695501[3] = 0;
   out_8594047298245695501[4] = 0;
   out_8594047298245695501[5] = 0;
   out_8594047298245695501[6] = 0;
   out_8594047298245695501[7] = 0;
   out_8594047298245695501[8] = 0;
}
void h_31(double *state, double *unused, double *out_3079450954007756902) {
   out_3079450954007756902[0] = state[8];
}
void H_31(double *state, double *unused, double *out_6509566622120845310) {
   out_6509566622120845310[0] = 0;
   out_6509566622120845310[1] = 0;
   out_6509566622120845310[2] = 0;
   out_6509566622120845310[3] = 0;
   out_6509566622120845310[4] = 0;
   out_6509566622120845310[5] = 0;
   out_6509566622120845310[6] = 0;
   out_6509566622120845310[7] = 0;
   out_6509566622120845310[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_5561329034868160303) {
  err_fun(nom_x, delta_x, out_5561329034868160303);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3247301176936270278) {
  inv_err_fun(nom_x, true_x, out_3247301176936270278);
}
void car_H_mod_fun(double *state, double *out_1272264466719258336) {
  H_mod_fun(state, out_1272264466719258336);
}
void car_f_fun(double *state, double dt, double *out_6946428470439599216) {
  f_fun(state,  dt, out_6946428470439599216);
}
void car_F_fun(double *state, double dt, double *out_1620834033491777393) {
  F_fun(state,  dt, out_1620834033491777393);
}
void car_h_25(double *state, double *unused, double *out_4381107810241131423) {
  h_25(state, unused, out_4381107810241131423);
}
void car_H_25(double *state, double *unused, double *out_6540212583997805738) {
  H_25(state, unused, out_6540212583997805738);
}
void car_h_24(double *state, double *unused, double *out_3289909290269064236) {
  h_24(state, unused, out_3289909290269064236);
}
void car_H_24(double *state, double *unused, double *out_5695215975214110339) {
  H_24(state, unused, out_5695215975214110339);
}
void car_h_30(double *state, double *unused, double *out_743658281987109073) {
  h_30(state, unused, out_743658281987109073);
}
void car_H_30(double *state, double *unused, double *out_4021879625490557111) {
  H_30(state, unused, out_4021879625490557111);
}
void car_h_26(double *state, double *unused, double *out_2293127769457223612) {
  h_26(state, unused, out_2293127769457223612);
}
void car_H_26(double *state, double *unused, double *out_8165028170837689654) {
  H_26(state, unused, out_8165028170837689654);
}
void car_h_27(double *state, double *unused, double *out_3777791925564653906) {
  h_27(state, unused, out_3777791925564653906);
}
void car_H_27(double *state, double *unused, double *out_1798285554306613894) {
  H_27(state, unused, out_1798285554306613894);
}
void car_h_29(double *state, double *unused, double *out_140342397310631556) {
  h_29(state, unused, out_140342397310631556);
}
void car_H_29(double *state, double *unused, double *out_3511648281176164927) {
  H_29(state, unused, out_3511648281176164927);
}
void car_h_28(double *state, double *unused, double *out_5686982976138056945) {
  h_28(state, unused, out_5686982976138056945);
}
void car_H_28(double *state, double *unused, double *out_8594047298245695501) {
  H_28(state, unused, out_8594047298245695501);
}
void car_h_31(double *state, double *unused, double *out_3079450954007756902) {
  h_31(state, unused, out_3079450954007756902);
}
void car_H_31(double *state, double *unused, double *out_6509566622120845310) {
  H_31(state, unused, out_6509566622120845310);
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
