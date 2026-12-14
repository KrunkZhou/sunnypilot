#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_5891560590594581898) {
   out_5891560590594581898[0] = delta_x[0] + nom_x[0];
   out_5891560590594581898[1] = delta_x[1] + nom_x[1];
   out_5891560590594581898[2] = delta_x[2] + nom_x[2];
   out_5891560590594581898[3] = delta_x[3] + nom_x[3];
   out_5891560590594581898[4] = delta_x[4] + nom_x[4];
   out_5891560590594581898[5] = delta_x[5] + nom_x[5];
   out_5891560590594581898[6] = delta_x[6] + nom_x[6];
   out_5891560590594581898[7] = delta_x[7] + nom_x[7];
   out_5891560590594581898[8] = delta_x[8] + nom_x[8];
   out_5891560590594581898[9] = delta_x[9] + nom_x[9];
   out_5891560590594581898[10] = delta_x[10] + nom_x[10];
   out_5891560590594581898[11] = delta_x[11] + nom_x[11];
   out_5891560590594581898[12] = delta_x[12] + nom_x[12];
   out_5891560590594581898[13] = delta_x[13] + nom_x[13];
   out_5891560590594581898[14] = delta_x[14] + nom_x[14];
   out_5891560590594581898[15] = delta_x[15] + nom_x[15];
   out_5891560590594581898[16] = delta_x[16] + nom_x[16];
   out_5891560590594581898[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7761252489124044596) {
   out_7761252489124044596[0] = -nom_x[0] + true_x[0];
   out_7761252489124044596[1] = -nom_x[1] + true_x[1];
   out_7761252489124044596[2] = -nom_x[2] + true_x[2];
   out_7761252489124044596[3] = -nom_x[3] + true_x[3];
   out_7761252489124044596[4] = -nom_x[4] + true_x[4];
   out_7761252489124044596[5] = -nom_x[5] + true_x[5];
   out_7761252489124044596[6] = -nom_x[6] + true_x[6];
   out_7761252489124044596[7] = -nom_x[7] + true_x[7];
   out_7761252489124044596[8] = -nom_x[8] + true_x[8];
   out_7761252489124044596[9] = -nom_x[9] + true_x[9];
   out_7761252489124044596[10] = -nom_x[10] + true_x[10];
   out_7761252489124044596[11] = -nom_x[11] + true_x[11];
   out_7761252489124044596[12] = -nom_x[12] + true_x[12];
   out_7761252489124044596[13] = -nom_x[13] + true_x[13];
   out_7761252489124044596[14] = -nom_x[14] + true_x[14];
   out_7761252489124044596[15] = -nom_x[15] + true_x[15];
   out_7761252489124044596[16] = -nom_x[16] + true_x[16];
   out_7761252489124044596[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_1018043402412673693) {
   out_1018043402412673693[0] = 1.0;
   out_1018043402412673693[1] = 0.0;
   out_1018043402412673693[2] = 0.0;
   out_1018043402412673693[3] = 0.0;
   out_1018043402412673693[4] = 0.0;
   out_1018043402412673693[5] = 0.0;
   out_1018043402412673693[6] = 0.0;
   out_1018043402412673693[7] = 0.0;
   out_1018043402412673693[8] = 0.0;
   out_1018043402412673693[9] = 0.0;
   out_1018043402412673693[10] = 0.0;
   out_1018043402412673693[11] = 0.0;
   out_1018043402412673693[12] = 0.0;
   out_1018043402412673693[13] = 0.0;
   out_1018043402412673693[14] = 0.0;
   out_1018043402412673693[15] = 0.0;
   out_1018043402412673693[16] = 0.0;
   out_1018043402412673693[17] = 0.0;
   out_1018043402412673693[18] = 0.0;
   out_1018043402412673693[19] = 1.0;
   out_1018043402412673693[20] = 0.0;
   out_1018043402412673693[21] = 0.0;
   out_1018043402412673693[22] = 0.0;
   out_1018043402412673693[23] = 0.0;
   out_1018043402412673693[24] = 0.0;
   out_1018043402412673693[25] = 0.0;
   out_1018043402412673693[26] = 0.0;
   out_1018043402412673693[27] = 0.0;
   out_1018043402412673693[28] = 0.0;
   out_1018043402412673693[29] = 0.0;
   out_1018043402412673693[30] = 0.0;
   out_1018043402412673693[31] = 0.0;
   out_1018043402412673693[32] = 0.0;
   out_1018043402412673693[33] = 0.0;
   out_1018043402412673693[34] = 0.0;
   out_1018043402412673693[35] = 0.0;
   out_1018043402412673693[36] = 0.0;
   out_1018043402412673693[37] = 0.0;
   out_1018043402412673693[38] = 1.0;
   out_1018043402412673693[39] = 0.0;
   out_1018043402412673693[40] = 0.0;
   out_1018043402412673693[41] = 0.0;
   out_1018043402412673693[42] = 0.0;
   out_1018043402412673693[43] = 0.0;
   out_1018043402412673693[44] = 0.0;
   out_1018043402412673693[45] = 0.0;
   out_1018043402412673693[46] = 0.0;
   out_1018043402412673693[47] = 0.0;
   out_1018043402412673693[48] = 0.0;
   out_1018043402412673693[49] = 0.0;
   out_1018043402412673693[50] = 0.0;
   out_1018043402412673693[51] = 0.0;
   out_1018043402412673693[52] = 0.0;
   out_1018043402412673693[53] = 0.0;
   out_1018043402412673693[54] = 0.0;
   out_1018043402412673693[55] = 0.0;
   out_1018043402412673693[56] = 0.0;
   out_1018043402412673693[57] = 1.0;
   out_1018043402412673693[58] = 0.0;
   out_1018043402412673693[59] = 0.0;
   out_1018043402412673693[60] = 0.0;
   out_1018043402412673693[61] = 0.0;
   out_1018043402412673693[62] = 0.0;
   out_1018043402412673693[63] = 0.0;
   out_1018043402412673693[64] = 0.0;
   out_1018043402412673693[65] = 0.0;
   out_1018043402412673693[66] = 0.0;
   out_1018043402412673693[67] = 0.0;
   out_1018043402412673693[68] = 0.0;
   out_1018043402412673693[69] = 0.0;
   out_1018043402412673693[70] = 0.0;
   out_1018043402412673693[71] = 0.0;
   out_1018043402412673693[72] = 0.0;
   out_1018043402412673693[73] = 0.0;
   out_1018043402412673693[74] = 0.0;
   out_1018043402412673693[75] = 0.0;
   out_1018043402412673693[76] = 1.0;
   out_1018043402412673693[77] = 0.0;
   out_1018043402412673693[78] = 0.0;
   out_1018043402412673693[79] = 0.0;
   out_1018043402412673693[80] = 0.0;
   out_1018043402412673693[81] = 0.0;
   out_1018043402412673693[82] = 0.0;
   out_1018043402412673693[83] = 0.0;
   out_1018043402412673693[84] = 0.0;
   out_1018043402412673693[85] = 0.0;
   out_1018043402412673693[86] = 0.0;
   out_1018043402412673693[87] = 0.0;
   out_1018043402412673693[88] = 0.0;
   out_1018043402412673693[89] = 0.0;
   out_1018043402412673693[90] = 0.0;
   out_1018043402412673693[91] = 0.0;
   out_1018043402412673693[92] = 0.0;
   out_1018043402412673693[93] = 0.0;
   out_1018043402412673693[94] = 0.0;
   out_1018043402412673693[95] = 1.0;
   out_1018043402412673693[96] = 0.0;
   out_1018043402412673693[97] = 0.0;
   out_1018043402412673693[98] = 0.0;
   out_1018043402412673693[99] = 0.0;
   out_1018043402412673693[100] = 0.0;
   out_1018043402412673693[101] = 0.0;
   out_1018043402412673693[102] = 0.0;
   out_1018043402412673693[103] = 0.0;
   out_1018043402412673693[104] = 0.0;
   out_1018043402412673693[105] = 0.0;
   out_1018043402412673693[106] = 0.0;
   out_1018043402412673693[107] = 0.0;
   out_1018043402412673693[108] = 0.0;
   out_1018043402412673693[109] = 0.0;
   out_1018043402412673693[110] = 0.0;
   out_1018043402412673693[111] = 0.0;
   out_1018043402412673693[112] = 0.0;
   out_1018043402412673693[113] = 0.0;
   out_1018043402412673693[114] = 1.0;
   out_1018043402412673693[115] = 0.0;
   out_1018043402412673693[116] = 0.0;
   out_1018043402412673693[117] = 0.0;
   out_1018043402412673693[118] = 0.0;
   out_1018043402412673693[119] = 0.0;
   out_1018043402412673693[120] = 0.0;
   out_1018043402412673693[121] = 0.0;
   out_1018043402412673693[122] = 0.0;
   out_1018043402412673693[123] = 0.0;
   out_1018043402412673693[124] = 0.0;
   out_1018043402412673693[125] = 0.0;
   out_1018043402412673693[126] = 0.0;
   out_1018043402412673693[127] = 0.0;
   out_1018043402412673693[128] = 0.0;
   out_1018043402412673693[129] = 0.0;
   out_1018043402412673693[130] = 0.0;
   out_1018043402412673693[131] = 0.0;
   out_1018043402412673693[132] = 0.0;
   out_1018043402412673693[133] = 1.0;
   out_1018043402412673693[134] = 0.0;
   out_1018043402412673693[135] = 0.0;
   out_1018043402412673693[136] = 0.0;
   out_1018043402412673693[137] = 0.0;
   out_1018043402412673693[138] = 0.0;
   out_1018043402412673693[139] = 0.0;
   out_1018043402412673693[140] = 0.0;
   out_1018043402412673693[141] = 0.0;
   out_1018043402412673693[142] = 0.0;
   out_1018043402412673693[143] = 0.0;
   out_1018043402412673693[144] = 0.0;
   out_1018043402412673693[145] = 0.0;
   out_1018043402412673693[146] = 0.0;
   out_1018043402412673693[147] = 0.0;
   out_1018043402412673693[148] = 0.0;
   out_1018043402412673693[149] = 0.0;
   out_1018043402412673693[150] = 0.0;
   out_1018043402412673693[151] = 0.0;
   out_1018043402412673693[152] = 1.0;
   out_1018043402412673693[153] = 0.0;
   out_1018043402412673693[154] = 0.0;
   out_1018043402412673693[155] = 0.0;
   out_1018043402412673693[156] = 0.0;
   out_1018043402412673693[157] = 0.0;
   out_1018043402412673693[158] = 0.0;
   out_1018043402412673693[159] = 0.0;
   out_1018043402412673693[160] = 0.0;
   out_1018043402412673693[161] = 0.0;
   out_1018043402412673693[162] = 0.0;
   out_1018043402412673693[163] = 0.0;
   out_1018043402412673693[164] = 0.0;
   out_1018043402412673693[165] = 0.0;
   out_1018043402412673693[166] = 0.0;
   out_1018043402412673693[167] = 0.0;
   out_1018043402412673693[168] = 0.0;
   out_1018043402412673693[169] = 0.0;
   out_1018043402412673693[170] = 0.0;
   out_1018043402412673693[171] = 1.0;
   out_1018043402412673693[172] = 0.0;
   out_1018043402412673693[173] = 0.0;
   out_1018043402412673693[174] = 0.0;
   out_1018043402412673693[175] = 0.0;
   out_1018043402412673693[176] = 0.0;
   out_1018043402412673693[177] = 0.0;
   out_1018043402412673693[178] = 0.0;
   out_1018043402412673693[179] = 0.0;
   out_1018043402412673693[180] = 0.0;
   out_1018043402412673693[181] = 0.0;
   out_1018043402412673693[182] = 0.0;
   out_1018043402412673693[183] = 0.0;
   out_1018043402412673693[184] = 0.0;
   out_1018043402412673693[185] = 0.0;
   out_1018043402412673693[186] = 0.0;
   out_1018043402412673693[187] = 0.0;
   out_1018043402412673693[188] = 0.0;
   out_1018043402412673693[189] = 0.0;
   out_1018043402412673693[190] = 1.0;
   out_1018043402412673693[191] = 0.0;
   out_1018043402412673693[192] = 0.0;
   out_1018043402412673693[193] = 0.0;
   out_1018043402412673693[194] = 0.0;
   out_1018043402412673693[195] = 0.0;
   out_1018043402412673693[196] = 0.0;
   out_1018043402412673693[197] = 0.0;
   out_1018043402412673693[198] = 0.0;
   out_1018043402412673693[199] = 0.0;
   out_1018043402412673693[200] = 0.0;
   out_1018043402412673693[201] = 0.0;
   out_1018043402412673693[202] = 0.0;
   out_1018043402412673693[203] = 0.0;
   out_1018043402412673693[204] = 0.0;
   out_1018043402412673693[205] = 0.0;
   out_1018043402412673693[206] = 0.0;
   out_1018043402412673693[207] = 0.0;
   out_1018043402412673693[208] = 0.0;
   out_1018043402412673693[209] = 1.0;
   out_1018043402412673693[210] = 0.0;
   out_1018043402412673693[211] = 0.0;
   out_1018043402412673693[212] = 0.0;
   out_1018043402412673693[213] = 0.0;
   out_1018043402412673693[214] = 0.0;
   out_1018043402412673693[215] = 0.0;
   out_1018043402412673693[216] = 0.0;
   out_1018043402412673693[217] = 0.0;
   out_1018043402412673693[218] = 0.0;
   out_1018043402412673693[219] = 0.0;
   out_1018043402412673693[220] = 0.0;
   out_1018043402412673693[221] = 0.0;
   out_1018043402412673693[222] = 0.0;
   out_1018043402412673693[223] = 0.0;
   out_1018043402412673693[224] = 0.0;
   out_1018043402412673693[225] = 0.0;
   out_1018043402412673693[226] = 0.0;
   out_1018043402412673693[227] = 0.0;
   out_1018043402412673693[228] = 1.0;
   out_1018043402412673693[229] = 0.0;
   out_1018043402412673693[230] = 0.0;
   out_1018043402412673693[231] = 0.0;
   out_1018043402412673693[232] = 0.0;
   out_1018043402412673693[233] = 0.0;
   out_1018043402412673693[234] = 0.0;
   out_1018043402412673693[235] = 0.0;
   out_1018043402412673693[236] = 0.0;
   out_1018043402412673693[237] = 0.0;
   out_1018043402412673693[238] = 0.0;
   out_1018043402412673693[239] = 0.0;
   out_1018043402412673693[240] = 0.0;
   out_1018043402412673693[241] = 0.0;
   out_1018043402412673693[242] = 0.0;
   out_1018043402412673693[243] = 0.0;
   out_1018043402412673693[244] = 0.0;
   out_1018043402412673693[245] = 0.0;
   out_1018043402412673693[246] = 0.0;
   out_1018043402412673693[247] = 1.0;
   out_1018043402412673693[248] = 0.0;
   out_1018043402412673693[249] = 0.0;
   out_1018043402412673693[250] = 0.0;
   out_1018043402412673693[251] = 0.0;
   out_1018043402412673693[252] = 0.0;
   out_1018043402412673693[253] = 0.0;
   out_1018043402412673693[254] = 0.0;
   out_1018043402412673693[255] = 0.0;
   out_1018043402412673693[256] = 0.0;
   out_1018043402412673693[257] = 0.0;
   out_1018043402412673693[258] = 0.0;
   out_1018043402412673693[259] = 0.0;
   out_1018043402412673693[260] = 0.0;
   out_1018043402412673693[261] = 0.0;
   out_1018043402412673693[262] = 0.0;
   out_1018043402412673693[263] = 0.0;
   out_1018043402412673693[264] = 0.0;
   out_1018043402412673693[265] = 0.0;
   out_1018043402412673693[266] = 1.0;
   out_1018043402412673693[267] = 0.0;
   out_1018043402412673693[268] = 0.0;
   out_1018043402412673693[269] = 0.0;
   out_1018043402412673693[270] = 0.0;
   out_1018043402412673693[271] = 0.0;
   out_1018043402412673693[272] = 0.0;
   out_1018043402412673693[273] = 0.0;
   out_1018043402412673693[274] = 0.0;
   out_1018043402412673693[275] = 0.0;
   out_1018043402412673693[276] = 0.0;
   out_1018043402412673693[277] = 0.0;
   out_1018043402412673693[278] = 0.0;
   out_1018043402412673693[279] = 0.0;
   out_1018043402412673693[280] = 0.0;
   out_1018043402412673693[281] = 0.0;
   out_1018043402412673693[282] = 0.0;
   out_1018043402412673693[283] = 0.0;
   out_1018043402412673693[284] = 0.0;
   out_1018043402412673693[285] = 1.0;
   out_1018043402412673693[286] = 0.0;
   out_1018043402412673693[287] = 0.0;
   out_1018043402412673693[288] = 0.0;
   out_1018043402412673693[289] = 0.0;
   out_1018043402412673693[290] = 0.0;
   out_1018043402412673693[291] = 0.0;
   out_1018043402412673693[292] = 0.0;
   out_1018043402412673693[293] = 0.0;
   out_1018043402412673693[294] = 0.0;
   out_1018043402412673693[295] = 0.0;
   out_1018043402412673693[296] = 0.0;
   out_1018043402412673693[297] = 0.0;
   out_1018043402412673693[298] = 0.0;
   out_1018043402412673693[299] = 0.0;
   out_1018043402412673693[300] = 0.0;
   out_1018043402412673693[301] = 0.0;
   out_1018043402412673693[302] = 0.0;
   out_1018043402412673693[303] = 0.0;
   out_1018043402412673693[304] = 1.0;
   out_1018043402412673693[305] = 0.0;
   out_1018043402412673693[306] = 0.0;
   out_1018043402412673693[307] = 0.0;
   out_1018043402412673693[308] = 0.0;
   out_1018043402412673693[309] = 0.0;
   out_1018043402412673693[310] = 0.0;
   out_1018043402412673693[311] = 0.0;
   out_1018043402412673693[312] = 0.0;
   out_1018043402412673693[313] = 0.0;
   out_1018043402412673693[314] = 0.0;
   out_1018043402412673693[315] = 0.0;
   out_1018043402412673693[316] = 0.0;
   out_1018043402412673693[317] = 0.0;
   out_1018043402412673693[318] = 0.0;
   out_1018043402412673693[319] = 0.0;
   out_1018043402412673693[320] = 0.0;
   out_1018043402412673693[321] = 0.0;
   out_1018043402412673693[322] = 0.0;
   out_1018043402412673693[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_6214929349101319712) {
   out_6214929349101319712[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_6214929349101319712[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_6214929349101319712[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_6214929349101319712[3] = dt*state[12] + state[3];
   out_6214929349101319712[4] = dt*state[13] + state[4];
   out_6214929349101319712[5] = dt*state[14] + state[5];
   out_6214929349101319712[6] = state[6];
   out_6214929349101319712[7] = state[7];
   out_6214929349101319712[8] = state[8];
   out_6214929349101319712[9] = state[9];
   out_6214929349101319712[10] = state[10];
   out_6214929349101319712[11] = state[11];
   out_6214929349101319712[12] = state[12];
   out_6214929349101319712[13] = state[13];
   out_6214929349101319712[14] = state[14];
   out_6214929349101319712[15] = state[15];
   out_6214929349101319712[16] = state[16];
   out_6214929349101319712[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4386307674259557842) {
   out_4386307674259557842[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4386307674259557842[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4386307674259557842[2] = 0;
   out_4386307674259557842[3] = 0;
   out_4386307674259557842[4] = 0;
   out_4386307674259557842[5] = 0;
   out_4386307674259557842[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4386307674259557842[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4386307674259557842[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4386307674259557842[9] = 0;
   out_4386307674259557842[10] = 0;
   out_4386307674259557842[11] = 0;
   out_4386307674259557842[12] = 0;
   out_4386307674259557842[13] = 0;
   out_4386307674259557842[14] = 0;
   out_4386307674259557842[15] = 0;
   out_4386307674259557842[16] = 0;
   out_4386307674259557842[17] = 0;
   out_4386307674259557842[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4386307674259557842[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4386307674259557842[20] = 0;
   out_4386307674259557842[21] = 0;
   out_4386307674259557842[22] = 0;
   out_4386307674259557842[23] = 0;
   out_4386307674259557842[24] = 0;
   out_4386307674259557842[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4386307674259557842[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4386307674259557842[27] = 0;
   out_4386307674259557842[28] = 0;
   out_4386307674259557842[29] = 0;
   out_4386307674259557842[30] = 0;
   out_4386307674259557842[31] = 0;
   out_4386307674259557842[32] = 0;
   out_4386307674259557842[33] = 0;
   out_4386307674259557842[34] = 0;
   out_4386307674259557842[35] = 0;
   out_4386307674259557842[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4386307674259557842[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4386307674259557842[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4386307674259557842[39] = 0;
   out_4386307674259557842[40] = 0;
   out_4386307674259557842[41] = 0;
   out_4386307674259557842[42] = 0;
   out_4386307674259557842[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4386307674259557842[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4386307674259557842[45] = 0;
   out_4386307674259557842[46] = 0;
   out_4386307674259557842[47] = 0;
   out_4386307674259557842[48] = 0;
   out_4386307674259557842[49] = 0;
   out_4386307674259557842[50] = 0;
   out_4386307674259557842[51] = 0;
   out_4386307674259557842[52] = 0;
   out_4386307674259557842[53] = 0;
   out_4386307674259557842[54] = 0;
   out_4386307674259557842[55] = 0;
   out_4386307674259557842[56] = 0;
   out_4386307674259557842[57] = 1;
   out_4386307674259557842[58] = 0;
   out_4386307674259557842[59] = 0;
   out_4386307674259557842[60] = 0;
   out_4386307674259557842[61] = 0;
   out_4386307674259557842[62] = 0;
   out_4386307674259557842[63] = 0;
   out_4386307674259557842[64] = 0;
   out_4386307674259557842[65] = 0;
   out_4386307674259557842[66] = dt;
   out_4386307674259557842[67] = 0;
   out_4386307674259557842[68] = 0;
   out_4386307674259557842[69] = 0;
   out_4386307674259557842[70] = 0;
   out_4386307674259557842[71] = 0;
   out_4386307674259557842[72] = 0;
   out_4386307674259557842[73] = 0;
   out_4386307674259557842[74] = 0;
   out_4386307674259557842[75] = 0;
   out_4386307674259557842[76] = 1;
   out_4386307674259557842[77] = 0;
   out_4386307674259557842[78] = 0;
   out_4386307674259557842[79] = 0;
   out_4386307674259557842[80] = 0;
   out_4386307674259557842[81] = 0;
   out_4386307674259557842[82] = 0;
   out_4386307674259557842[83] = 0;
   out_4386307674259557842[84] = 0;
   out_4386307674259557842[85] = dt;
   out_4386307674259557842[86] = 0;
   out_4386307674259557842[87] = 0;
   out_4386307674259557842[88] = 0;
   out_4386307674259557842[89] = 0;
   out_4386307674259557842[90] = 0;
   out_4386307674259557842[91] = 0;
   out_4386307674259557842[92] = 0;
   out_4386307674259557842[93] = 0;
   out_4386307674259557842[94] = 0;
   out_4386307674259557842[95] = 1;
   out_4386307674259557842[96] = 0;
   out_4386307674259557842[97] = 0;
   out_4386307674259557842[98] = 0;
   out_4386307674259557842[99] = 0;
   out_4386307674259557842[100] = 0;
   out_4386307674259557842[101] = 0;
   out_4386307674259557842[102] = 0;
   out_4386307674259557842[103] = 0;
   out_4386307674259557842[104] = dt;
   out_4386307674259557842[105] = 0;
   out_4386307674259557842[106] = 0;
   out_4386307674259557842[107] = 0;
   out_4386307674259557842[108] = 0;
   out_4386307674259557842[109] = 0;
   out_4386307674259557842[110] = 0;
   out_4386307674259557842[111] = 0;
   out_4386307674259557842[112] = 0;
   out_4386307674259557842[113] = 0;
   out_4386307674259557842[114] = 1;
   out_4386307674259557842[115] = 0;
   out_4386307674259557842[116] = 0;
   out_4386307674259557842[117] = 0;
   out_4386307674259557842[118] = 0;
   out_4386307674259557842[119] = 0;
   out_4386307674259557842[120] = 0;
   out_4386307674259557842[121] = 0;
   out_4386307674259557842[122] = 0;
   out_4386307674259557842[123] = 0;
   out_4386307674259557842[124] = 0;
   out_4386307674259557842[125] = 0;
   out_4386307674259557842[126] = 0;
   out_4386307674259557842[127] = 0;
   out_4386307674259557842[128] = 0;
   out_4386307674259557842[129] = 0;
   out_4386307674259557842[130] = 0;
   out_4386307674259557842[131] = 0;
   out_4386307674259557842[132] = 0;
   out_4386307674259557842[133] = 1;
   out_4386307674259557842[134] = 0;
   out_4386307674259557842[135] = 0;
   out_4386307674259557842[136] = 0;
   out_4386307674259557842[137] = 0;
   out_4386307674259557842[138] = 0;
   out_4386307674259557842[139] = 0;
   out_4386307674259557842[140] = 0;
   out_4386307674259557842[141] = 0;
   out_4386307674259557842[142] = 0;
   out_4386307674259557842[143] = 0;
   out_4386307674259557842[144] = 0;
   out_4386307674259557842[145] = 0;
   out_4386307674259557842[146] = 0;
   out_4386307674259557842[147] = 0;
   out_4386307674259557842[148] = 0;
   out_4386307674259557842[149] = 0;
   out_4386307674259557842[150] = 0;
   out_4386307674259557842[151] = 0;
   out_4386307674259557842[152] = 1;
   out_4386307674259557842[153] = 0;
   out_4386307674259557842[154] = 0;
   out_4386307674259557842[155] = 0;
   out_4386307674259557842[156] = 0;
   out_4386307674259557842[157] = 0;
   out_4386307674259557842[158] = 0;
   out_4386307674259557842[159] = 0;
   out_4386307674259557842[160] = 0;
   out_4386307674259557842[161] = 0;
   out_4386307674259557842[162] = 0;
   out_4386307674259557842[163] = 0;
   out_4386307674259557842[164] = 0;
   out_4386307674259557842[165] = 0;
   out_4386307674259557842[166] = 0;
   out_4386307674259557842[167] = 0;
   out_4386307674259557842[168] = 0;
   out_4386307674259557842[169] = 0;
   out_4386307674259557842[170] = 0;
   out_4386307674259557842[171] = 1;
   out_4386307674259557842[172] = 0;
   out_4386307674259557842[173] = 0;
   out_4386307674259557842[174] = 0;
   out_4386307674259557842[175] = 0;
   out_4386307674259557842[176] = 0;
   out_4386307674259557842[177] = 0;
   out_4386307674259557842[178] = 0;
   out_4386307674259557842[179] = 0;
   out_4386307674259557842[180] = 0;
   out_4386307674259557842[181] = 0;
   out_4386307674259557842[182] = 0;
   out_4386307674259557842[183] = 0;
   out_4386307674259557842[184] = 0;
   out_4386307674259557842[185] = 0;
   out_4386307674259557842[186] = 0;
   out_4386307674259557842[187] = 0;
   out_4386307674259557842[188] = 0;
   out_4386307674259557842[189] = 0;
   out_4386307674259557842[190] = 1;
   out_4386307674259557842[191] = 0;
   out_4386307674259557842[192] = 0;
   out_4386307674259557842[193] = 0;
   out_4386307674259557842[194] = 0;
   out_4386307674259557842[195] = 0;
   out_4386307674259557842[196] = 0;
   out_4386307674259557842[197] = 0;
   out_4386307674259557842[198] = 0;
   out_4386307674259557842[199] = 0;
   out_4386307674259557842[200] = 0;
   out_4386307674259557842[201] = 0;
   out_4386307674259557842[202] = 0;
   out_4386307674259557842[203] = 0;
   out_4386307674259557842[204] = 0;
   out_4386307674259557842[205] = 0;
   out_4386307674259557842[206] = 0;
   out_4386307674259557842[207] = 0;
   out_4386307674259557842[208] = 0;
   out_4386307674259557842[209] = 1;
   out_4386307674259557842[210] = 0;
   out_4386307674259557842[211] = 0;
   out_4386307674259557842[212] = 0;
   out_4386307674259557842[213] = 0;
   out_4386307674259557842[214] = 0;
   out_4386307674259557842[215] = 0;
   out_4386307674259557842[216] = 0;
   out_4386307674259557842[217] = 0;
   out_4386307674259557842[218] = 0;
   out_4386307674259557842[219] = 0;
   out_4386307674259557842[220] = 0;
   out_4386307674259557842[221] = 0;
   out_4386307674259557842[222] = 0;
   out_4386307674259557842[223] = 0;
   out_4386307674259557842[224] = 0;
   out_4386307674259557842[225] = 0;
   out_4386307674259557842[226] = 0;
   out_4386307674259557842[227] = 0;
   out_4386307674259557842[228] = 1;
   out_4386307674259557842[229] = 0;
   out_4386307674259557842[230] = 0;
   out_4386307674259557842[231] = 0;
   out_4386307674259557842[232] = 0;
   out_4386307674259557842[233] = 0;
   out_4386307674259557842[234] = 0;
   out_4386307674259557842[235] = 0;
   out_4386307674259557842[236] = 0;
   out_4386307674259557842[237] = 0;
   out_4386307674259557842[238] = 0;
   out_4386307674259557842[239] = 0;
   out_4386307674259557842[240] = 0;
   out_4386307674259557842[241] = 0;
   out_4386307674259557842[242] = 0;
   out_4386307674259557842[243] = 0;
   out_4386307674259557842[244] = 0;
   out_4386307674259557842[245] = 0;
   out_4386307674259557842[246] = 0;
   out_4386307674259557842[247] = 1;
   out_4386307674259557842[248] = 0;
   out_4386307674259557842[249] = 0;
   out_4386307674259557842[250] = 0;
   out_4386307674259557842[251] = 0;
   out_4386307674259557842[252] = 0;
   out_4386307674259557842[253] = 0;
   out_4386307674259557842[254] = 0;
   out_4386307674259557842[255] = 0;
   out_4386307674259557842[256] = 0;
   out_4386307674259557842[257] = 0;
   out_4386307674259557842[258] = 0;
   out_4386307674259557842[259] = 0;
   out_4386307674259557842[260] = 0;
   out_4386307674259557842[261] = 0;
   out_4386307674259557842[262] = 0;
   out_4386307674259557842[263] = 0;
   out_4386307674259557842[264] = 0;
   out_4386307674259557842[265] = 0;
   out_4386307674259557842[266] = 1;
   out_4386307674259557842[267] = 0;
   out_4386307674259557842[268] = 0;
   out_4386307674259557842[269] = 0;
   out_4386307674259557842[270] = 0;
   out_4386307674259557842[271] = 0;
   out_4386307674259557842[272] = 0;
   out_4386307674259557842[273] = 0;
   out_4386307674259557842[274] = 0;
   out_4386307674259557842[275] = 0;
   out_4386307674259557842[276] = 0;
   out_4386307674259557842[277] = 0;
   out_4386307674259557842[278] = 0;
   out_4386307674259557842[279] = 0;
   out_4386307674259557842[280] = 0;
   out_4386307674259557842[281] = 0;
   out_4386307674259557842[282] = 0;
   out_4386307674259557842[283] = 0;
   out_4386307674259557842[284] = 0;
   out_4386307674259557842[285] = 1;
   out_4386307674259557842[286] = 0;
   out_4386307674259557842[287] = 0;
   out_4386307674259557842[288] = 0;
   out_4386307674259557842[289] = 0;
   out_4386307674259557842[290] = 0;
   out_4386307674259557842[291] = 0;
   out_4386307674259557842[292] = 0;
   out_4386307674259557842[293] = 0;
   out_4386307674259557842[294] = 0;
   out_4386307674259557842[295] = 0;
   out_4386307674259557842[296] = 0;
   out_4386307674259557842[297] = 0;
   out_4386307674259557842[298] = 0;
   out_4386307674259557842[299] = 0;
   out_4386307674259557842[300] = 0;
   out_4386307674259557842[301] = 0;
   out_4386307674259557842[302] = 0;
   out_4386307674259557842[303] = 0;
   out_4386307674259557842[304] = 1;
   out_4386307674259557842[305] = 0;
   out_4386307674259557842[306] = 0;
   out_4386307674259557842[307] = 0;
   out_4386307674259557842[308] = 0;
   out_4386307674259557842[309] = 0;
   out_4386307674259557842[310] = 0;
   out_4386307674259557842[311] = 0;
   out_4386307674259557842[312] = 0;
   out_4386307674259557842[313] = 0;
   out_4386307674259557842[314] = 0;
   out_4386307674259557842[315] = 0;
   out_4386307674259557842[316] = 0;
   out_4386307674259557842[317] = 0;
   out_4386307674259557842[318] = 0;
   out_4386307674259557842[319] = 0;
   out_4386307674259557842[320] = 0;
   out_4386307674259557842[321] = 0;
   out_4386307674259557842[322] = 0;
   out_4386307674259557842[323] = 1;
}
void h_4(double *state, double *unused, double *out_3126001575664981097) {
   out_3126001575664981097[0] = state[6] + state[9];
   out_3126001575664981097[1] = state[7] + state[10];
   out_3126001575664981097[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4789850612256581265) {
   out_4789850612256581265[0] = 0;
   out_4789850612256581265[1] = 0;
   out_4789850612256581265[2] = 0;
   out_4789850612256581265[3] = 0;
   out_4789850612256581265[4] = 0;
   out_4789850612256581265[5] = 0;
   out_4789850612256581265[6] = 1;
   out_4789850612256581265[7] = 0;
   out_4789850612256581265[8] = 0;
   out_4789850612256581265[9] = 1;
   out_4789850612256581265[10] = 0;
   out_4789850612256581265[11] = 0;
   out_4789850612256581265[12] = 0;
   out_4789850612256581265[13] = 0;
   out_4789850612256581265[14] = 0;
   out_4789850612256581265[15] = 0;
   out_4789850612256581265[16] = 0;
   out_4789850612256581265[17] = 0;
   out_4789850612256581265[18] = 0;
   out_4789850612256581265[19] = 0;
   out_4789850612256581265[20] = 0;
   out_4789850612256581265[21] = 0;
   out_4789850612256581265[22] = 0;
   out_4789850612256581265[23] = 0;
   out_4789850612256581265[24] = 0;
   out_4789850612256581265[25] = 1;
   out_4789850612256581265[26] = 0;
   out_4789850612256581265[27] = 0;
   out_4789850612256581265[28] = 1;
   out_4789850612256581265[29] = 0;
   out_4789850612256581265[30] = 0;
   out_4789850612256581265[31] = 0;
   out_4789850612256581265[32] = 0;
   out_4789850612256581265[33] = 0;
   out_4789850612256581265[34] = 0;
   out_4789850612256581265[35] = 0;
   out_4789850612256581265[36] = 0;
   out_4789850612256581265[37] = 0;
   out_4789850612256581265[38] = 0;
   out_4789850612256581265[39] = 0;
   out_4789850612256581265[40] = 0;
   out_4789850612256581265[41] = 0;
   out_4789850612256581265[42] = 0;
   out_4789850612256581265[43] = 0;
   out_4789850612256581265[44] = 1;
   out_4789850612256581265[45] = 0;
   out_4789850612256581265[46] = 0;
   out_4789850612256581265[47] = 1;
   out_4789850612256581265[48] = 0;
   out_4789850612256581265[49] = 0;
   out_4789850612256581265[50] = 0;
   out_4789850612256581265[51] = 0;
   out_4789850612256581265[52] = 0;
   out_4789850612256581265[53] = 0;
}
void h_10(double *state, double *unused, double *out_4097020883137602558) {
   out_4097020883137602558[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_4097020883137602558[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_4097020883137602558[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_695231348792170373) {
   out_695231348792170373[0] = 0;
   out_695231348792170373[1] = 9.8100000000000005*cos(state[1]);
   out_695231348792170373[2] = 0;
   out_695231348792170373[3] = 0;
   out_695231348792170373[4] = -state[8];
   out_695231348792170373[5] = state[7];
   out_695231348792170373[6] = 0;
   out_695231348792170373[7] = state[5];
   out_695231348792170373[8] = -state[4];
   out_695231348792170373[9] = 0;
   out_695231348792170373[10] = 0;
   out_695231348792170373[11] = 0;
   out_695231348792170373[12] = 1;
   out_695231348792170373[13] = 0;
   out_695231348792170373[14] = 0;
   out_695231348792170373[15] = 1;
   out_695231348792170373[16] = 0;
   out_695231348792170373[17] = 0;
   out_695231348792170373[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_695231348792170373[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_695231348792170373[20] = 0;
   out_695231348792170373[21] = state[8];
   out_695231348792170373[22] = 0;
   out_695231348792170373[23] = -state[6];
   out_695231348792170373[24] = -state[5];
   out_695231348792170373[25] = 0;
   out_695231348792170373[26] = state[3];
   out_695231348792170373[27] = 0;
   out_695231348792170373[28] = 0;
   out_695231348792170373[29] = 0;
   out_695231348792170373[30] = 0;
   out_695231348792170373[31] = 1;
   out_695231348792170373[32] = 0;
   out_695231348792170373[33] = 0;
   out_695231348792170373[34] = 1;
   out_695231348792170373[35] = 0;
   out_695231348792170373[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_695231348792170373[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_695231348792170373[38] = 0;
   out_695231348792170373[39] = -state[7];
   out_695231348792170373[40] = state[6];
   out_695231348792170373[41] = 0;
   out_695231348792170373[42] = state[4];
   out_695231348792170373[43] = -state[3];
   out_695231348792170373[44] = 0;
   out_695231348792170373[45] = 0;
   out_695231348792170373[46] = 0;
   out_695231348792170373[47] = 0;
   out_695231348792170373[48] = 0;
   out_695231348792170373[49] = 0;
   out_695231348792170373[50] = 1;
   out_695231348792170373[51] = 0;
   out_695231348792170373[52] = 0;
   out_695231348792170373[53] = 1;
}
void h_13(double *state, double *unused, double *out_6462684705881441707) {
   out_6462684705881441707[0] = state[3];
   out_6462684705881441707[1] = state[4];
   out_6462684705881441707[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6046262253136269422) {
   out_6046262253136269422[0] = 0;
   out_6046262253136269422[1] = 0;
   out_6046262253136269422[2] = 0;
   out_6046262253136269422[3] = 1;
   out_6046262253136269422[4] = 0;
   out_6046262253136269422[5] = 0;
   out_6046262253136269422[6] = 0;
   out_6046262253136269422[7] = 0;
   out_6046262253136269422[8] = 0;
   out_6046262253136269422[9] = 0;
   out_6046262253136269422[10] = 0;
   out_6046262253136269422[11] = 0;
   out_6046262253136269422[12] = 0;
   out_6046262253136269422[13] = 0;
   out_6046262253136269422[14] = 0;
   out_6046262253136269422[15] = 0;
   out_6046262253136269422[16] = 0;
   out_6046262253136269422[17] = 0;
   out_6046262253136269422[18] = 0;
   out_6046262253136269422[19] = 0;
   out_6046262253136269422[20] = 0;
   out_6046262253136269422[21] = 0;
   out_6046262253136269422[22] = 1;
   out_6046262253136269422[23] = 0;
   out_6046262253136269422[24] = 0;
   out_6046262253136269422[25] = 0;
   out_6046262253136269422[26] = 0;
   out_6046262253136269422[27] = 0;
   out_6046262253136269422[28] = 0;
   out_6046262253136269422[29] = 0;
   out_6046262253136269422[30] = 0;
   out_6046262253136269422[31] = 0;
   out_6046262253136269422[32] = 0;
   out_6046262253136269422[33] = 0;
   out_6046262253136269422[34] = 0;
   out_6046262253136269422[35] = 0;
   out_6046262253136269422[36] = 0;
   out_6046262253136269422[37] = 0;
   out_6046262253136269422[38] = 0;
   out_6046262253136269422[39] = 0;
   out_6046262253136269422[40] = 0;
   out_6046262253136269422[41] = 1;
   out_6046262253136269422[42] = 0;
   out_6046262253136269422[43] = 0;
   out_6046262253136269422[44] = 0;
   out_6046262253136269422[45] = 0;
   out_6046262253136269422[46] = 0;
   out_6046262253136269422[47] = 0;
   out_6046262253136269422[48] = 0;
   out_6046262253136269422[49] = 0;
   out_6046262253136269422[50] = 0;
   out_6046262253136269422[51] = 0;
   out_6046262253136269422[52] = 0;
   out_6046262253136269422[53] = 0;
}
void h_14(double *state, double *unused, double *out_4462570922434704054) {
   out_4462570922434704054[0] = state[6];
   out_4462570922434704054[1] = state[7];
   out_4462570922434704054[2] = state[8];
}
void H_14(double *state, double *unused, double *out_8753091468596065794) {
   out_8753091468596065794[0] = 0;
   out_8753091468596065794[1] = 0;
   out_8753091468596065794[2] = 0;
   out_8753091468596065794[3] = 0;
   out_8753091468596065794[4] = 0;
   out_8753091468596065794[5] = 0;
   out_8753091468596065794[6] = 1;
   out_8753091468596065794[7] = 0;
   out_8753091468596065794[8] = 0;
   out_8753091468596065794[9] = 0;
   out_8753091468596065794[10] = 0;
   out_8753091468596065794[11] = 0;
   out_8753091468596065794[12] = 0;
   out_8753091468596065794[13] = 0;
   out_8753091468596065794[14] = 0;
   out_8753091468596065794[15] = 0;
   out_8753091468596065794[16] = 0;
   out_8753091468596065794[17] = 0;
   out_8753091468596065794[18] = 0;
   out_8753091468596065794[19] = 0;
   out_8753091468596065794[20] = 0;
   out_8753091468596065794[21] = 0;
   out_8753091468596065794[22] = 0;
   out_8753091468596065794[23] = 0;
   out_8753091468596065794[24] = 0;
   out_8753091468596065794[25] = 1;
   out_8753091468596065794[26] = 0;
   out_8753091468596065794[27] = 0;
   out_8753091468596065794[28] = 0;
   out_8753091468596065794[29] = 0;
   out_8753091468596065794[30] = 0;
   out_8753091468596065794[31] = 0;
   out_8753091468596065794[32] = 0;
   out_8753091468596065794[33] = 0;
   out_8753091468596065794[34] = 0;
   out_8753091468596065794[35] = 0;
   out_8753091468596065794[36] = 0;
   out_8753091468596065794[37] = 0;
   out_8753091468596065794[38] = 0;
   out_8753091468596065794[39] = 0;
   out_8753091468596065794[40] = 0;
   out_8753091468596065794[41] = 0;
   out_8753091468596065794[42] = 0;
   out_8753091468596065794[43] = 0;
   out_8753091468596065794[44] = 1;
   out_8753091468596065794[45] = 0;
   out_8753091468596065794[46] = 0;
   out_8753091468596065794[47] = 0;
   out_8753091468596065794[48] = 0;
   out_8753091468596065794[49] = 0;
   out_8753091468596065794[50] = 0;
   out_8753091468596065794[51] = 0;
   out_8753091468596065794[52] = 0;
   out_8753091468596065794[53] = 0;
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

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_5891560590594581898) {
  err_fun(nom_x, delta_x, out_5891560590594581898);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7761252489124044596) {
  inv_err_fun(nom_x, true_x, out_7761252489124044596);
}
void pose_H_mod_fun(double *state, double *out_1018043402412673693) {
  H_mod_fun(state, out_1018043402412673693);
}
void pose_f_fun(double *state, double dt, double *out_6214929349101319712) {
  f_fun(state,  dt, out_6214929349101319712);
}
void pose_F_fun(double *state, double dt, double *out_4386307674259557842) {
  F_fun(state,  dt, out_4386307674259557842);
}
void pose_h_4(double *state, double *unused, double *out_3126001575664981097) {
  h_4(state, unused, out_3126001575664981097);
}
void pose_H_4(double *state, double *unused, double *out_4789850612256581265) {
  H_4(state, unused, out_4789850612256581265);
}
void pose_h_10(double *state, double *unused, double *out_4097020883137602558) {
  h_10(state, unused, out_4097020883137602558);
}
void pose_H_10(double *state, double *unused, double *out_695231348792170373) {
  H_10(state, unused, out_695231348792170373);
}
void pose_h_13(double *state, double *unused, double *out_6462684705881441707) {
  h_13(state, unused, out_6462684705881441707);
}
void pose_H_13(double *state, double *unused, double *out_6046262253136269422) {
  H_13(state, unused, out_6046262253136269422);
}
void pose_h_14(double *state, double *unused, double *out_4462570922434704054) {
  h_14(state, unused, out_4462570922434704054);
}
void pose_H_14(double *state, double *unused, double *out_8753091468596065794) {
  H_14(state, unused, out_8753091468596065794);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
