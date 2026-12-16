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
void err_fun(double *nom_x, double *delta_x, double *out_4586609405055559837) {
   out_4586609405055559837[0] = delta_x[0] + nom_x[0];
   out_4586609405055559837[1] = delta_x[1] + nom_x[1];
   out_4586609405055559837[2] = delta_x[2] + nom_x[2];
   out_4586609405055559837[3] = delta_x[3] + nom_x[3];
   out_4586609405055559837[4] = delta_x[4] + nom_x[4];
   out_4586609405055559837[5] = delta_x[5] + nom_x[5];
   out_4586609405055559837[6] = delta_x[6] + nom_x[6];
   out_4586609405055559837[7] = delta_x[7] + nom_x[7];
   out_4586609405055559837[8] = delta_x[8] + nom_x[8];
   out_4586609405055559837[9] = delta_x[9] + nom_x[9];
   out_4586609405055559837[10] = delta_x[10] + nom_x[10];
   out_4586609405055559837[11] = delta_x[11] + nom_x[11];
   out_4586609405055559837[12] = delta_x[12] + nom_x[12];
   out_4586609405055559837[13] = delta_x[13] + nom_x[13];
   out_4586609405055559837[14] = delta_x[14] + nom_x[14];
   out_4586609405055559837[15] = delta_x[15] + nom_x[15];
   out_4586609405055559837[16] = delta_x[16] + nom_x[16];
   out_4586609405055559837[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8452442168489085399) {
   out_8452442168489085399[0] = -nom_x[0] + true_x[0];
   out_8452442168489085399[1] = -nom_x[1] + true_x[1];
   out_8452442168489085399[2] = -nom_x[2] + true_x[2];
   out_8452442168489085399[3] = -nom_x[3] + true_x[3];
   out_8452442168489085399[4] = -nom_x[4] + true_x[4];
   out_8452442168489085399[5] = -nom_x[5] + true_x[5];
   out_8452442168489085399[6] = -nom_x[6] + true_x[6];
   out_8452442168489085399[7] = -nom_x[7] + true_x[7];
   out_8452442168489085399[8] = -nom_x[8] + true_x[8];
   out_8452442168489085399[9] = -nom_x[9] + true_x[9];
   out_8452442168489085399[10] = -nom_x[10] + true_x[10];
   out_8452442168489085399[11] = -nom_x[11] + true_x[11];
   out_8452442168489085399[12] = -nom_x[12] + true_x[12];
   out_8452442168489085399[13] = -nom_x[13] + true_x[13];
   out_8452442168489085399[14] = -nom_x[14] + true_x[14];
   out_8452442168489085399[15] = -nom_x[15] + true_x[15];
   out_8452442168489085399[16] = -nom_x[16] + true_x[16];
   out_8452442168489085399[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_2949309945490857742) {
   out_2949309945490857742[0] = 1.0;
   out_2949309945490857742[1] = 0.0;
   out_2949309945490857742[2] = 0.0;
   out_2949309945490857742[3] = 0.0;
   out_2949309945490857742[4] = 0.0;
   out_2949309945490857742[5] = 0.0;
   out_2949309945490857742[6] = 0.0;
   out_2949309945490857742[7] = 0.0;
   out_2949309945490857742[8] = 0.0;
   out_2949309945490857742[9] = 0.0;
   out_2949309945490857742[10] = 0.0;
   out_2949309945490857742[11] = 0.0;
   out_2949309945490857742[12] = 0.0;
   out_2949309945490857742[13] = 0.0;
   out_2949309945490857742[14] = 0.0;
   out_2949309945490857742[15] = 0.0;
   out_2949309945490857742[16] = 0.0;
   out_2949309945490857742[17] = 0.0;
   out_2949309945490857742[18] = 0.0;
   out_2949309945490857742[19] = 1.0;
   out_2949309945490857742[20] = 0.0;
   out_2949309945490857742[21] = 0.0;
   out_2949309945490857742[22] = 0.0;
   out_2949309945490857742[23] = 0.0;
   out_2949309945490857742[24] = 0.0;
   out_2949309945490857742[25] = 0.0;
   out_2949309945490857742[26] = 0.0;
   out_2949309945490857742[27] = 0.0;
   out_2949309945490857742[28] = 0.0;
   out_2949309945490857742[29] = 0.0;
   out_2949309945490857742[30] = 0.0;
   out_2949309945490857742[31] = 0.0;
   out_2949309945490857742[32] = 0.0;
   out_2949309945490857742[33] = 0.0;
   out_2949309945490857742[34] = 0.0;
   out_2949309945490857742[35] = 0.0;
   out_2949309945490857742[36] = 0.0;
   out_2949309945490857742[37] = 0.0;
   out_2949309945490857742[38] = 1.0;
   out_2949309945490857742[39] = 0.0;
   out_2949309945490857742[40] = 0.0;
   out_2949309945490857742[41] = 0.0;
   out_2949309945490857742[42] = 0.0;
   out_2949309945490857742[43] = 0.0;
   out_2949309945490857742[44] = 0.0;
   out_2949309945490857742[45] = 0.0;
   out_2949309945490857742[46] = 0.0;
   out_2949309945490857742[47] = 0.0;
   out_2949309945490857742[48] = 0.0;
   out_2949309945490857742[49] = 0.0;
   out_2949309945490857742[50] = 0.0;
   out_2949309945490857742[51] = 0.0;
   out_2949309945490857742[52] = 0.0;
   out_2949309945490857742[53] = 0.0;
   out_2949309945490857742[54] = 0.0;
   out_2949309945490857742[55] = 0.0;
   out_2949309945490857742[56] = 0.0;
   out_2949309945490857742[57] = 1.0;
   out_2949309945490857742[58] = 0.0;
   out_2949309945490857742[59] = 0.0;
   out_2949309945490857742[60] = 0.0;
   out_2949309945490857742[61] = 0.0;
   out_2949309945490857742[62] = 0.0;
   out_2949309945490857742[63] = 0.0;
   out_2949309945490857742[64] = 0.0;
   out_2949309945490857742[65] = 0.0;
   out_2949309945490857742[66] = 0.0;
   out_2949309945490857742[67] = 0.0;
   out_2949309945490857742[68] = 0.0;
   out_2949309945490857742[69] = 0.0;
   out_2949309945490857742[70] = 0.0;
   out_2949309945490857742[71] = 0.0;
   out_2949309945490857742[72] = 0.0;
   out_2949309945490857742[73] = 0.0;
   out_2949309945490857742[74] = 0.0;
   out_2949309945490857742[75] = 0.0;
   out_2949309945490857742[76] = 1.0;
   out_2949309945490857742[77] = 0.0;
   out_2949309945490857742[78] = 0.0;
   out_2949309945490857742[79] = 0.0;
   out_2949309945490857742[80] = 0.0;
   out_2949309945490857742[81] = 0.0;
   out_2949309945490857742[82] = 0.0;
   out_2949309945490857742[83] = 0.0;
   out_2949309945490857742[84] = 0.0;
   out_2949309945490857742[85] = 0.0;
   out_2949309945490857742[86] = 0.0;
   out_2949309945490857742[87] = 0.0;
   out_2949309945490857742[88] = 0.0;
   out_2949309945490857742[89] = 0.0;
   out_2949309945490857742[90] = 0.0;
   out_2949309945490857742[91] = 0.0;
   out_2949309945490857742[92] = 0.0;
   out_2949309945490857742[93] = 0.0;
   out_2949309945490857742[94] = 0.0;
   out_2949309945490857742[95] = 1.0;
   out_2949309945490857742[96] = 0.0;
   out_2949309945490857742[97] = 0.0;
   out_2949309945490857742[98] = 0.0;
   out_2949309945490857742[99] = 0.0;
   out_2949309945490857742[100] = 0.0;
   out_2949309945490857742[101] = 0.0;
   out_2949309945490857742[102] = 0.0;
   out_2949309945490857742[103] = 0.0;
   out_2949309945490857742[104] = 0.0;
   out_2949309945490857742[105] = 0.0;
   out_2949309945490857742[106] = 0.0;
   out_2949309945490857742[107] = 0.0;
   out_2949309945490857742[108] = 0.0;
   out_2949309945490857742[109] = 0.0;
   out_2949309945490857742[110] = 0.0;
   out_2949309945490857742[111] = 0.0;
   out_2949309945490857742[112] = 0.0;
   out_2949309945490857742[113] = 0.0;
   out_2949309945490857742[114] = 1.0;
   out_2949309945490857742[115] = 0.0;
   out_2949309945490857742[116] = 0.0;
   out_2949309945490857742[117] = 0.0;
   out_2949309945490857742[118] = 0.0;
   out_2949309945490857742[119] = 0.0;
   out_2949309945490857742[120] = 0.0;
   out_2949309945490857742[121] = 0.0;
   out_2949309945490857742[122] = 0.0;
   out_2949309945490857742[123] = 0.0;
   out_2949309945490857742[124] = 0.0;
   out_2949309945490857742[125] = 0.0;
   out_2949309945490857742[126] = 0.0;
   out_2949309945490857742[127] = 0.0;
   out_2949309945490857742[128] = 0.0;
   out_2949309945490857742[129] = 0.0;
   out_2949309945490857742[130] = 0.0;
   out_2949309945490857742[131] = 0.0;
   out_2949309945490857742[132] = 0.0;
   out_2949309945490857742[133] = 1.0;
   out_2949309945490857742[134] = 0.0;
   out_2949309945490857742[135] = 0.0;
   out_2949309945490857742[136] = 0.0;
   out_2949309945490857742[137] = 0.0;
   out_2949309945490857742[138] = 0.0;
   out_2949309945490857742[139] = 0.0;
   out_2949309945490857742[140] = 0.0;
   out_2949309945490857742[141] = 0.0;
   out_2949309945490857742[142] = 0.0;
   out_2949309945490857742[143] = 0.0;
   out_2949309945490857742[144] = 0.0;
   out_2949309945490857742[145] = 0.0;
   out_2949309945490857742[146] = 0.0;
   out_2949309945490857742[147] = 0.0;
   out_2949309945490857742[148] = 0.0;
   out_2949309945490857742[149] = 0.0;
   out_2949309945490857742[150] = 0.0;
   out_2949309945490857742[151] = 0.0;
   out_2949309945490857742[152] = 1.0;
   out_2949309945490857742[153] = 0.0;
   out_2949309945490857742[154] = 0.0;
   out_2949309945490857742[155] = 0.0;
   out_2949309945490857742[156] = 0.0;
   out_2949309945490857742[157] = 0.0;
   out_2949309945490857742[158] = 0.0;
   out_2949309945490857742[159] = 0.0;
   out_2949309945490857742[160] = 0.0;
   out_2949309945490857742[161] = 0.0;
   out_2949309945490857742[162] = 0.0;
   out_2949309945490857742[163] = 0.0;
   out_2949309945490857742[164] = 0.0;
   out_2949309945490857742[165] = 0.0;
   out_2949309945490857742[166] = 0.0;
   out_2949309945490857742[167] = 0.0;
   out_2949309945490857742[168] = 0.0;
   out_2949309945490857742[169] = 0.0;
   out_2949309945490857742[170] = 0.0;
   out_2949309945490857742[171] = 1.0;
   out_2949309945490857742[172] = 0.0;
   out_2949309945490857742[173] = 0.0;
   out_2949309945490857742[174] = 0.0;
   out_2949309945490857742[175] = 0.0;
   out_2949309945490857742[176] = 0.0;
   out_2949309945490857742[177] = 0.0;
   out_2949309945490857742[178] = 0.0;
   out_2949309945490857742[179] = 0.0;
   out_2949309945490857742[180] = 0.0;
   out_2949309945490857742[181] = 0.0;
   out_2949309945490857742[182] = 0.0;
   out_2949309945490857742[183] = 0.0;
   out_2949309945490857742[184] = 0.0;
   out_2949309945490857742[185] = 0.0;
   out_2949309945490857742[186] = 0.0;
   out_2949309945490857742[187] = 0.0;
   out_2949309945490857742[188] = 0.0;
   out_2949309945490857742[189] = 0.0;
   out_2949309945490857742[190] = 1.0;
   out_2949309945490857742[191] = 0.0;
   out_2949309945490857742[192] = 0.0;
   out_2949309945490857742[193] = 0.0;
   out_2949309945490857742[194] = 0.0;
   out_2949309945490857742[195] = 0.0;
   out_2949309945490857742[196] = 0.0;
   out_2949309945490857742[197] = 0.0;
   out_2949309945490857742[198] = 0.0;
   out_2949309945490857742[199] = 0.0;
   out_2949309945490857742[200] = 0.0;
   out_2949309945490857742[201] = 0.0;
   out_2949309945490857742[202] = 0.0;
   out_2949309945490857742[203] = 0.0;
   out_2949309945490857742[204] = 0.0;
   out_2949309945490857742[205] = 0.0;
   out_2949309945490857742[206] = 0.0;
   out_2949309945490857742[207] = 0.0;
   out_2949309945490857742[208] = 0.0;
   out_2949309945490857742[209] = 1.0;
   out_2949309945490857742[210] = 0.0;
   out_2949309945490857742[211] = 0.0;
   out_2949309945490857742[212] = 0.0;
   out_2949309945490857742[213] = 0.0;
   out_2949309945490857742[214] = 0.0;
   out_2949309945490857742[215] = 0.0;
   out_2949309945490857742[216] = 0.0;
   out_2949309945490857742[217] = 0.0;
   out_2949309945490857742[218] = 0.0;
   out_2949309945490857742[219] = 0.0;
   out_2949309945490857742[220] = 0.0;
   out_2949309945490857742[221] = 0.0;
   out_2949309945490857742[222] = 0.0;
   out_2949309945490857742[223] = 0.0;
   out_2949309945490857742[224] = 0.0;
   out_2949309945490857742[225] = 0.0;
   out_2949309945490857742[226] = 0.0;
   out_2949309945490857742[227] = 0.0;
   out_2949309945490857742[228] = 1.0;
   out_2949309945490857742[229] = 0.0;
   out_2949309945490857742[230] = 0.0;
   out_2949309945490857742[231] = 0.0;
   out_2949309945490857742[232] = 0.0;
   out_2949309945490857742[233] = 0.0;
   out_2949309945490857742[234] = 0.0;
   out_2949309945490857742[235] = 0.0;
   out_2949309945490857742[236] = 0.0;
   out_2949309945490857742[237] = 0.0;
   out_2949309945490857742[238] = 0.0;
   out_2949309945490857742[239] = 0.0;
   out_2949309945490857742[240] = 0.0;
   out_2949309945490857742[241] = 0.0;
   out_2949309945490857742[242] = 0.0;
   out_2949309945490857742[243] = 0.0;
   out_2949309945490857742[244] = 0.0;
   out_2949309945490857742[245] = 0.0;
   out_2949309945490857742[246] = 0.0;
   out_2949309945490857742[247] = 1.0;
   out_2949309945490857742[248] = 0.0;
   out_2949309945490857742[249] = 0.0;
   out_2949309945490857742[250] = 0.0;
   out_2949309945490857742[251] = 0.0;
   out_2949309945490857742[252] = 0.0;
   out_2949309945490857742[253] = 0.0;
   out_2949309945490857742[254] = 0.0;
   out_2949309945490857742[255] = 0.0;
   out_2949309945490857742[256] = 0.0;
   out_2949309945490857742[257] = 0.0;
   out_2949309945490857742[258] = 0.0;
   out_2949309945490857742[259] = 0.0;
   out_2949309945490857742[260] = 0.0;
   out_2949309945490857742[261] = 0.0;
   out_2949309945490857742[262] = 0.0;
   out_2949309945490857742[263] = 0.0;
   out_2949309945490857742[264] = 0.0;
   out_2949309945490857742[265] = 0.0;
   out_2949309945490857742[266] = 1.0;
   out_2949309945490857742[267] = 0.0;
   out_2949309945490857742[268] = 0.0;
   out_2949309945490857742[269] = 0.0;
   out_2949309945490857742[270] = 0.0;
   out_2949309945490857742[271] = 0.0;
   out_2949309945490857742[272] = 0.0;
   out_2949309945490857742[273] = 0.0;
   out_2949309945490857742[274] = 0.0;
   out_2949309945490857742[275] = 0.0;
   out_2949309945490857742[276] = 0.0;
   out_2949309945490857742[277] = 0.0;
   out_2949309945490857742[278] = 0.0;
   out_2949309945490857742[279] = 0.0;
   out_2949309945490857742[280] = 0.0;
   out_2949309945490857742[281] = 0.0;
   out_2949309945490857742[282] = 0.0;
   out_2949309945490857742[283] = 0.0;
   out_2949309945490857742[284] = 0.0;
   out_2949309945490857742[285] = 1.0;
   out_2949309945490857742[286] = 0.0;
   out_2949309945490857742[287] = 0.0;
   out_2949309945490857742[288] = 0.0;
   out_2949309945490857742[289] = 0.0;
   out_2949309945490857742[290] = 0.0;
   out_2949309945490857742[291] = 0.0;
   out_2949309945490857742[292] = 0.0;
   out_2949309945490857742[293] = 0.0;
   out_2949309945490857742[294] = 0.0;
   out_2949309945490857742[295] = 0.0;
   out_2949309945490857742[296] = 0.0;
   out_2949309945490857742[297] = 0.0;
   out_2949309945490857742[298] = 0.0;
   out_2949309945490857742[299] = 0.0;
   out_2949309945490857742[300] = 0.0;
   out_2949309945490857742[301] = 0.0;
   out_2949309945490857742[302] = 0.0;
   out_2949309945490857742[303] = 0.0;
   out_2949309945490857742[304] = 1.0;
   out_2949309945490857742[305] = 0.0;
   out_2949309945490857742[306] = 0.0;
   out_2949309945490857742[307] = 0.0;
   out_2949309945490857742[308] = 0.0;
   out_2949309945490857742[309] = 0.0;
   out_2949309945490857742[310] = 0.0;
   out_2949309945490857742[311] = 0.0;
   out_2949309945490857742[312] = 0.0;
   out_2949309945490857742[313] = 0.0;
   out_2949309945490857742[314] = 0.0;
   out_2949309945490857742[315] = 0.0;
   out_2949309945490857742[316] = 0.0;
   out_2949309945490857742[317] = 0.0;
   out_2949309945490857742[318] = 0.0;
   out_2949309945490857742[319] = 0.0;
   out_2949309945490857742[320] = 0.0;
   out_2949309945490857742[321] = 0.0;
   out_2949309945490857742[322] = 0.0;
   out_2949309945490857742[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_688354017847554201) {
   out_688354017847554201[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_688354017847554201[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_688354017847554201[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_688354017847554201[3] = dt*state[12] + state[3];
   out_688354017847554201[4] = dt*state[13] + state[4];
   out_688354017847554201[5] = dt*state[14] + state[5];
   out_688354017847554201[6] = state[6];
   out_688354017847554201[7] = state[7];
   out_688354017847554201[8] = state[8];
   out_688354017847554201[9] = state[9];
   out_688354017847554201[10] = state[10];
   out_688354017847554201[11] = state[11];
   out_688354017847554201[12] = state[12];
   out_688354017847554201[13] = state[13];
   out_688354017847554201[14] = state[14];
   out_688354017847554201[15] = state[15];
   out_688354017847554201[16] = state[16];
   out_688354017847554201[17] = state[17];
}
void F_fun(double *state, double dt, double *out_2431278990710728298) {
   out_2431278990710728298[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2431278990710728298[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2431278990710728298[2] = 0;
   out_2431278990710728298[3] = 0;
   out_2431278990710728298[4] = 0;
   out_2431278990710728298[5] = 0;
   out_2431278990710728298[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2431278990710728298[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2431278990710728298[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2431278990710728298[9] = 0;
   out_2431278990710728298[10] = 0;
   out_2431278990710728298[11] = 0;
   out_2431278990710728298[12] = 0;
   out_2431278990710728298[13] = 0;
   out_2431278990710728298[14] = 0;
   out_2431278990710728298[15] = 0;
   out_2431278990710728298[16] = 0;
   out_2431278990710728298[17] = 0;
   out_2431278990710728298[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2431278990710728298[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2431278990710728298[20] = 0;
   out_2431278990710728298[21] = 0;
   out_2431278990710728298[22] = 0;
   out_2431278990710728298[23] = 0;
   out_2431278990710728298[24] = 0;
   out_2431278990710728298[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2431278990710728298[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2431278990710728298[27] = 0;
   out_2431278990710728298[28] = 0;
   out_2431278990710728298[29] = 0;
   out_2431278990710728298[30] = 0;
   out_2431278990710728298[31] = 0;
   out_2431278990710728298[32] = 0;
   out_2431278990710728298[33] = 0;
   out_2431278990710728298[34] = 0;
   out_2431278990710728298[35] = 0;
   out_2431278990710728298[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2431278990710728298[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2431278990710728298[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2431278990710728298[39] = 0;
   out_2431278990710728298[40] = 0;
   out_2431278990710728298[41] = 0;
   out_2431278990710728298[42] = 0;
   out_2431278990710728298[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2431278990710728298[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2431278990710728298[45] = 0;
   out_2431278990710728298[46] = 0;
   out_2431278990710728298[47] = 0;
   out_2431278990710728298[48] = 0;
   out_2431278990710728298[49] = 0;
   out_2431278990710728298[50] = 0;
   out_2431278990710728298[51] = 0;
   out_2431278990710728298[52] = 0;
   out_2431278990710728298[53] = 0;
   out_2431278990710728298[54] = 0;
   out_2431278990710728298[55] = 0;
   out_2431278990710728298[56] = 0;
   out_2431278990710728298[57] = 1;
   out_2431278990710728298[58] = 0;
   out_2431278990710728298[59] = 0;
   out_2431278990710728298[60] = 0;
   out_2431278990710728298[61] = 0;
   out_2431278990710728298[62] = 0;
   out_2431278990710728298[63] = 0;
   out_2431278990710728298[64] = 0;
   out_2431278990710728298[65] = 0;
   out_2431278990710728298[66] = dt;
   out_2431278990710728298[67] = 0;
   out_2431278990710728298[68] = 0;
   out_2431278990710728298[69] = 0;
   out_2431278990710728298[70] = 0;
   out_2431278990710728298[71] = 0;
   out_2431278990710728298[72] = 0;
   out_2431278990710728298[73] = 0;
   out_2431278990710728298[74] = 0;
   out_2431278990710728298[75] = 0;
   out_2431278990710728298[76] = 1;
   out_2431278990710728298[77] = 0;
   out_2431278990710728298[78] = 0;
   out_2431278990710728298[79] = 0;
   out_2431278990710728298[80] = 0;
   out_2431278990710728298[81] = 0;
   out_2431278990710728298[82] = 0;
   out_2431278990710728298[83] = 0;
   out_2431278990710728298[84] = 0;
   out_2431278990710728298[85] = dt;
   out_2431278990710728298[86] = 0;
   out_2431278990710728298[87] = 0;
   out_2431278990710728298[88] = 0;
   out_2431278990710728298[89] = 0;
   out_2431278990710728298[90] = 0;
   out_2431278990710728298[91] = 0;
   out_2431278990710728298[92] = 0;
   out_2431278990710728298[93] = 0;
   out_2431278990710728298[94] = 0;
   out_2431278990710728298[95] = 1;
   out_2431278990710728298[96] = 0;
   out_2431278990710728298[97] = 0;
   out_2431278990710728298[98] = 0;
   out_2431278990710728298[99] = 0;
   out_2431278990710728298[100] = 0;
   out_2431278990710728298[101] = 0;
   out_2431278990710728298[102] = 0;
   out_2431278990710728298[103] = 0;
   out_2431278990710728298[104] = dt;
   out_2431278990710728298[105] = 0;
   out_2431278990710728298[106] = 0;
   out_2431278990710728298[107] = 0;
   out_2431278990710728298[108] = 0;
   out_2431278990710728298[109] = 0;
   out_2431278990710728298[110] = 0;
   out_2431278990710728298[111] = 0;
   out_2431278990710728298[112] = 0;
   out_2431278990710728298[113] = 0;
   out_2431278990710728298[114] = 1;
   out_2431278990710728298[115] = 0;
   out_2431278990710728298[116] = 0;
   out_2431278990710728298[117] = 0;
   out_2431278990710728298[118] = 0;
   out_2431278990710728298[119] = 0;
   out_2431278990710728298[120] = 0;
   out_2431278990710728298[121] = 0;
   out_2431278990710728298[122] = 0;
   out_2431278990710728298[123] = 0;
   out_2431278990710728298[124] = 0;
   out_2431278990710728298[125] = 0;
   out_2431278990710728298[126] = 0;
   out_2431278990710728298[127] = 0;
   out_2431278990710728298[128] = 0;
   out_2431278990710728298[129] = 0;
   out_2431278990710728298[130] = 0;
   out_2431278990710728298[131] = 0;
   out_2431278990710728298[132] = 0;
   out_2431278990710728298[133] = 1;
   out_2431278990710728298[134] = 0;
   out_2431278990710728298[135] = 0;
   out_2431278990710728298[136] = 0;
   out_2431278990710728298[137] = 0;
   out_2431278990710728298[138] = 0;
   out_2431278990710728298[139] = 0;
   out_2431278990710728298[140] = 0;
   out_2431278990710728298[141] = 0;
   out_2431278990710728298[142] = 0;
   out_2431278990710728298[143] = 0;
   out_2431278990710728298[144] = 0;
   out_2431278990710728298[145] = 0;
   out_2431278990710728298[146] = 0;
   out_2431278990710728298[147] = 0;
   out_2431278990710728298[148] = 0;
   out_2431278990710728298[149] = 0;
   out_2431278990710728298[150] = 0;
   out_2431278990710728298[151] = 0;
   out_2431278990710728298[152] = 1;
   out_2431278990710728298[153] = 0;
   out_2431278990710728298[154] = 0;
   out_2431278990710728298[155] = 0;
   out_2431278990710728298[156] = 0;
   out_2431278990710728298[157] = 0;
   out_2431278990710728298[158] = 0;
   out_2431278990710728298[159] = 0;
   out_2431278990710728298[160] = 0;
   out_2431278990710728298[161] = 0;
   out_2431278990710728298[162] = 0;
   out_2431278990710728298[163] = 0;
   out_2431278990710728298[164] = 0;
   out_2431278990710728298[165] = 0;
   out_2431278990710728298[166] = 0;
   out_2431278990710728298[167] = 0;
   out_2431278990710728298[168] = 0;
   out_2431278990710728298[169] = 0;
   out_2431278990710728298[170] = 0;
   out_2431278990710728298[171] = 1;
   out_2431278990710728298[172] = 0;
   out_2431278990710728298[173] = 0;
   out_2431278990710728298[174] = 0;
   out_2431278990710728298[175] = 0;
   out_2431278990710728298[176] = 0;
   out_2431278990710728298[177] = 0;
   out_2431278990710728298[178] = 0;
   out_2431278990710728298[179] = 0;
   out_2431278990710728298[180] = 0;
   out_2431278990710728298[181] = 0;
   out_2431278990710728298[182] = 0;
   out_2431278990710728298[183] = 0;
   out_2431278990710728298[184] = 0;
   out_2431278990710728298[185] = 0;
   out_2431278990710728298[186] = 0;
   out_2431278990710728298[187] = 0;
   out_2431278990710728298[188] = 0;
   out_2431278990710728298[189] = 0;
   out_2431278990710728298[190] = 1;
   out_2431278990710728298[191] = 0;
   out_2431278990710728298[192] = 0;
   out_2431278990710728298[193] = 0;
   out_2431278990710728298[194] = 0;
   out_2431278990710728298[195] = 0;
   out_2431278990710728298[196] = 0;
   out_2431278990710728298[197] = 0;
   out_2431278990710728298[198] = 0;
   out_2431278990710728298[199] = 0;
   out_2431278990710728298[200] = 0;
   out_2431278990710728298[201] = 0;
   out_2431278990710728298[202] = 0;
   out_2431278990710728298[203] = 0;
   out_2431278990710728298[204] = 0;
   out_2431278990710728298[205] = 0;
   out_2431278990710728298[206] = 0;
   out_2431278990710728298[207] = 0;
   out_2431278990710728298[208] = 0;
   out_2431278990710728298[209] = 1;
   out_2431278990710728298[210] = 0;
   out_2431278990710728298[211] = 0;
   out_2431278990710728298[212] = 0;
   out_2431278990710728298[213] = 0;
   out_2431278990710728298[214] = 0;
   out_2431278990710728298[215] = 0;
   out_2431278990710728298[216] = 0;
   out_2431278990710728298[217] = 0;
   out_2431278990710728298[218] = 0;
   out_2431278990710728298[219] = 0;
   out_2431278990710728298[220] = 0;
   out_2431278990710728298[221] = 0;
   out_2431278990710728298[222] = 0;
   out_2431278990710728298[223] = 0;
   out_2431278990710728298[224] = 0;
   out_2431278990710728298[225] = 0;
   out_2431278990710728298[226] = 0;
   out_2431278990710728298[227] = 0;
   out_2431278990710728298[228] = 1;
   out_2431278990710728298[229] = 0;
   out_2431278990710728298[230] = 0;
   out_2431278990710728298[231] = 0;
   out_2431278990710728298[232] = 0;
   out_2431278990710728298[233] = 0;
   out_2431278990710728298[234] = 0;
   out_2431278990710728298[235] = 0;
   out_2431278990710728298[236] = 0;
   out_2431278990710728298[237] = 0;
   out_2431278990710728298[238] = 0;
   out_2431278990710728298[239] = 0;
   out_2431278990710728298[240] = 0;
   out_2431278990710728298[241] = 0;
   out_2431278990710728298[242] = 0;
   out_2431278990710728298[243] = 0;
   out_2431278990710728298[244] = 0;
   out_2431278990710728298[245] = 0;
   out_2431278990710728298[246] = 0;
   out_2431278990710728298[247] = 1;
   out_2431278990710728298[248] = 0;
   out_2431278990710728298[249] = 0;
   out_2431278990710728298[250] = 0;
   out_2431278990710728298[251] = 0;
   out_2431278990710728298[252] = 0;
   out_2431278990710728298[253] = 0;
   out_2431278990710728298[254] = 0;
   out_2431278990710728298[255] = 0;
   out_2431278990710728298[256] = 0;
   out_2431278990710728298[257] = 0;
   out_2431278990710728298[258] = 0;
   out_2431278990710728298[259] = 0;
   out_2431278990710728298[260] = 0;
   out_2431278990710728298[261] = 0;
   out_2431278990710728298[262] = 0;
   out_2431278990710728298[263] = 0;
   out_2431278990710728298[264] = 0;
   out_2431278990710728298[265] = 0;
   out_2431278990710728298[266] = 1;
   out_2431278990710728298[267] = 0;
   out_2431278990710728298[268] = 0;
   out_2431278990710728298[269] = 0;
   out_2431278990710728298[270] = 0;
   out_2431278990710728298[271] = 0;
   out_2431278990710728298[272] = 0;
   out_2431278990710728298[273] = 0;
   out_2431278990710728298[274] = 0;
   out_2431278990710728298[275] = 0;
   out_2431278990710728298[276] = 0;
   out_2431278990710728298[277] = 0;
   out_2431278990710728298[278] = 0;
   out_2431278990710728298[279] = 0;
   out_2431278990710728298[280] = 0;
   out_2431278990710728298[281] = 0;
   out_2431278990710728298[282] = 0;
   out_2431278990710728298[283] = 0;
   out_2431278990710728298[284] = 0;
   out_2431278990710728298[285] = 1;
   out_2431278990710728298[286] = 0;
   out_2431278990710728298[287] = 0;
   out_2431278990710728298[288] = 0;
   out_2431278990710728298[289] = 0;
   out_2431278990710728298[290] = 0;
   out_2431278990710728298[291] = 0;
   out_2431278990710728298[292] = 0;
   out_2431278990710728298[293] = 0;
   out_2431278990710728298[294] = 0;
   out_2431278990710728298[295] = 0;
   out_2431278990710728298[296] = 0;
   out_2431278990710728298[297] = 0;
   out_2431278990710728298[298] = 0;
   out_2431278990710728298[299] = 0;
   out_2431278990710728298[300] = 0;
   out_2431278990710728298[301] = 0;
   out_2431278990710728298[302] = 0;
   out_2431278990710728298[303] = 0;
   out_2431278990710728298[304] = 1;
   out_2431278990710728298[305] = 0;
   out_2431278990710728298[306] = 0;
   out_2431278990710728298[307] = 0;
   out_2431278990710728298[308] = 0;
   out_2431278990710728298[309] = 0;
   out_2431278990710728298[310] = 0;
   out_2431278990710728298[311] = 0;
   out_2431278990710728298[312] = 0;
   out_2431278990710728298[313] = 0;
   out_2431278990710728298[314] = 0;
   out_2431278990710728298[315] = 0;
   out_2431278990710728298[316] = 0;
   out_2431278990710728298[317] = 0;
   out_2431278990710728298[318] = 0;
   out_2431278990710728298[319] = 0;
   out_2431278990710728298[320] = 0;
   out_2431278990710728298[321] = 0;
   out_2431278990710728298[322] = 0;
   out_2431278990710728298[323] = 1;
}
void h_4(double *state, double *unused, double *out_3011764227530726563) {
   out_3011764227530726563[0] = state[6] + state[9];
   out_3011764227530726563[1] = state[7] + state[10];
   out_3011764227530726563[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8797391752242816463) {
   out_8797391752242816463[0] = 0;
   out_8797391752242816463[1] = 0;
   out_8797391752242816463[2] = 0;
   out_8797391752242816463[3] = 0;
   out_8797391752242816463[4] = 0;
   out_8797391752242816463[5] = 0;
   out_8797391752242816463[6] = 1;
   out_8797391752242816463[7] = 0;
   out_8797391752242816463[8] = 0;
   out_8797391752242816463[9] = 1;
   out_8797391752242816463[10] = 0;
   out_8797391752242816463[11] = 0;
   out_8797391752242816463[12] = 0;
   out_8797391752242816463[13] = 0;
   out_8797391752242816463[14] = 0;
   out_8797391752242816463[15] = 0;
   out_8797391752242816463[16] = 0;
   out_8797391752242816463[17] = 0;
   out_8797391752242816463[18] = 0;
   out_8797391752242816463[19] = 0;
   out_8797391752242816463[20] = 0;
   out_8797391752242816463[21] = 0;
   out_8797391752242816463[22] = 0;
   out_8797391752242816463[23] = 0;
   out_8797391752242816463[24] = 0;
   out_8797391752242816463[25] = 1;
   out_8797391752242816463[26] = 0;
   out_8797391752242816463[27] = 0;
   out_8797391752242816463[28] = 1;
   out_8797391752242816463[29] = 0;
   out_8797391752242816463[30] = 0;
   out_8797391752242816463[31] = 0;
   out_8797391752242816463[32] = 0;
   out_8797391752242816463[33] = 0;
   out_8797391752242816463[34] = 0;
   out_8797391752242816463[35] = 0;
   out_8797391752242816463[36] = 0;
   out_8797391752242816463[37] = 0;
   out_8797391752242816463[38] = 0;
   out_8797391752242816463[39] = 0;
   out_8797391752242816463[40] = 0;
   out_8797391752242816463[41] = 0;
   out_8797391752242816463[42] = 0;
   out_8797391752242816463[43] = 0;
   out_8797391752242816463[44] = 1;
   out_8797391752242816463[45] = 0;
   out_8797391752242816463[46] = 0;
   out_8797391752242816463[47] = 1;
   out_8797391752242816463[48] = 0;
   out_8797391752242816463[49] = 0;
   out_8797391752242816463[50] = 0;
   out_8797391752242816463[51] = 0;
   out_8797391752242816463[52] = 0;
   out_8797391752242816463[53] = 0;
}
void h_10(double *state, double *unused, double *out_1180352346527744074) {
   out_1180352346527744074[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_1180352346527744074[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_1180352346527744074[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6930277319809042482) {
   out_6930277319809042482[0] = 0;
   out_6930277319809042482[1] = 9.8100000000000005*cos(state[1]);
   out_6930277319809042482[2] = 0;
   out_6930277319809042482[3] = 0;
   out_6930277319809042482[4] = -state[8];
   out_6930277319809042482[5] = state[7];
   out_6930277319809042482[6] = 0;
   out_6930277319809042482[7] = state[5];
   out_6930277319809042482[8] = -state[4];
   out_6930277319809042482[9] = 0;
   out_6930277319809042482[10] = 0;
   out_6930277319809042482[11] = 0;
   out_6930277319809042482[12] = 1;
   out_6930277319809042482[13] = 0;
   out_6930277319809042482[14] = 0;
   out_6930277319809042482[15] = 1;
   out_6930277319809042482[16] = 0;
   out_6930277319809042482[17] = 0;
   out_6930277319809042482[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6930277319809042482[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6930277319809042482[20] = 0;
   out_6930277319809042482[21] = state[8];
   out_6930277319809042482[22] = 0;
   out_6930277319809042482[23] = -state[6];
   out_6930277319809042482[24] = -state[5];
   out_6930277319809042482[25] = 0;
   out_6930277319809042482[26] = state[3];
   out_6930277319809042482[27] = 0;
   out_6930277319809042482[28] = 0;
   out_6930277319809042482[29] = 0;
   out_6930277319809042482[30] = 0;
   out_6930277319809042482[31] = 1;
   out_6930277319809042482[32] = 0;
   out_6930277319809042482[33] = 0;
   out_6930277319809042482[34] = 1;
   out_6930277319809042482[35] = 0;
   out_6930277319809042482[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6930277319809042482[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6930277319809042482[38] = 0;
   out_6930277319809042482[39] = -state[7];
   out_6930277319809042482[40] = state[6];
   out_6930277319809042482[41] = 0;
   out_6930277319809042482[42] = state[4];
   out_6930277319809042482[43] = -state[3];
   out_6930277319809042482[44] = 0;
   out_6930277319809042482[45] = 0;
   out_6930277319809042482[46] = 0;
   out_6930277319809042482[47] = 0;
   out_6930277319809042482[48] = 0;
   out_6930277319809042482[49] = 0;
   out_6930277319809042482[50] = 1;
   out_6930277319809042482[51] = 0;
   out_6930277319809042482[52] = 0;
   out_6930277319809042482[53] = 1;
}
void h_13(double *state, double *unused, double *out_6563962308688603576) {
   out_6563962308688603576[0] = state[3];
   out_6563962308688603576[1] = state[4];
   out_6563962308688603576[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5585117926910483662) {
   out_5585117926910483662[0] = 0;
   out_5585117926910483662[1] = 0;
   out_5585117926910483662[2] = 0;
   out_5585117926910483662[3] = 1;
   out_5585117926910483662[4] = 0;
   out_5585117926910483662[5] = 0;
   out_5585117926910483662[6] = 0;
   out_5585117926910483662[7] = 0;
   out_5585117926910483662[8] = 0;
   out_5585117926910483662[9] = 0;
   out_5585117926910483662[10] = 0;
   out_5585117926910483662[11] = 0;
   out_5585117926910483662[12] = 0;
   out_5585117926910483662[13] = 0;
   out_5585117926910483662[14] = 0;
   out_5585117926910483662[15] = 0;
   out_5585117926910483662[16] = 0;
   out_5585117926910483662[17] = 0;
   out_5585117926910483662[18] = 0;
   out_5585117926910483662[19] = 0;
   out_5585117926910483662[20] = 0;
   out_5585117926910483662[21] = 0;
   out_5585117926910483662[22] = 1;
   out_5585117926910483662[23] = 0;
   out_5585117926910483662[24] = 0;
   out_5585117926910483662[25] = 0;
   out_5585117926910483662[26] = 0;
   out_5585117926910483662[27] = 0;
   out_5585117926910483662[28] = 0;
   out_5585117926910483662[29] = 0;
   out_5585117926910483662[30] = 0;
   out_5585117926910483662[31] = 0;
   out_5585117926910483662[32] = 0;
   out_5585117926910483662[33] = 0;
   out_5585117926910483662[34] = 0;
   out_5585117926910483662[35] = 0;
   out_5585117926910483662[36] = 0;
   out_5585117926910483662[37] = 0;
   out_5585117926910483662[38] = 0;
   out_5585117926910483662[39] = 0;
   out_5585117926910483662[40] = 0;
   out_5585117926910483662[41] = 1;
   out_5585117926910483662[42] = 0;
   out_5585117926910483662[43] = 0;
   out_5585117926910483662[44] = 0;
   out_5585117926910483662[45] = 0;
   out_5585117926910483662[46] = 0;
   out_5585117926910483662[47] = 0;
   out_5585117926910483662[48] = 0;
   out_5585117926910483662[49] = 0;
   out_5585117926910483662[50] = 0;
   out_5585117926910483662[51] = 0;
   out_5585117926910483662[52] = 0;
   out_5585117926910483662[53] = 0;
}
void h_14(double *state, double *unused, double *out_6074491141629457224) {
   out_6074491141629457224[0] = state[6];
   out_6074491141629457224[1] = state[7];
   out_6074491141629457224[2] = state[8];
}
void H_14(double *state, double *unused, double *out_4834150895903331934) {
   out_4834150895903331934[0] = 0;
   out_4834150895903331934[1] = 0;
   out_4834150895903331934[2] = 0;
   out_4834150895903331934[3] = 0;
   out_4834150895903331934[4] = 0;
   out_4834150895903331934[5] = 0;
   out_4834150895903331934[6] = 1;
   out_4834150895903331934[7] = 0;
   out_4834150895903331934[8] = 0;
   out_4834150895903331934[9] = 0;
   out_4834150895903331934[10] = 0;
   out_4834150895903331934[11] = 0;
   out_4834150895903331934[12] = 0;
   out_4834150895903331934[13] = 0;
   out_4834150895903331934[14] = 0;
   out_4834150895903331934[15] = 0;
   out_4834150895903331934[16] = 0;
   out_4834150895903331934[17] = 0;
   out_4834150895903331934[18] = 0;
   out_4834150895903331934[19] = 0;
   out_4834150895903331934[20] = 0;
   out_4834150895903331934[21] = 0;
   out_4834150895903331934[22] = 0;
   out_4834150895903331934[23] = 0;
   out_4834150895903331934[24] = 0;
   out_4834150895903331934[25] = 1;
   out_4834150895903331934[26] = 0;
   out_4834150895903331934[27] = 0;
   out_4834150895903331934[28] = 0;
   out_4834150895903331934[29] = 0;
   out_4834150895903331934[30] = 0;
   out_4834150895903331934[31] = 0;
   out_4834150895903331934[32] = 0;
   out_4834150895903331934[33] = 0;
   out_4834150895903331934[34] = 0;
   out_4834150895903331934[35] = 0;
   out_4834150895903331934[36] = 0;
   out_4834150895903331934[37] = 0;
   out_4834150895903331934[38] = 0;
   out_4834150895903331934[39] = 0;
   out_4834150895903331934[40] = 0;
   out_4834150895903331934[41] = 0;
   out_4834150895903331934[42] = 0;
   out_4834150895903331934[43] = 0;
   out_4834150895903331934[44] = 1;
   out_4834150895903331934[45] = 0;
   out_4834150895903331934[46] = 0;
   out_4834150895903331934[47] = 0;
   out_4834150895903331934[48] = 0;
   out_4834150895903331934[49] = 0;
   out_4834150895903331934[50] = 0;
   out_4834150895903331934[51] = 0;
   out_4834150895903331934[52] = 0;
   out_4834150895903331934[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_4586609405055559837) {
  err_fun(nom_x, delta_x, out_4586609405055559837);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8452442168489085399) {
  inv_err_fun(nom_x, true_x, out_8452442168489085399);
}
void pose_H_mod_fun(double *state, double *out_2949309945490857742) {
  H_mod_fun(state, out_2949309945490857742);
}
void pose_f_fun(double *state, double dt, double *out_688354017847554201) {
  f_fun(state,  dt, out_688354017847554201);
}
void pose_F_fun(double *state, double dt, double *out_2431278990710728298) {
  F_fun(state,  dt, out_2431278990710728298);
}
void pose_h_4(double *state, double *unused, double *out_3011764227530726563) {
  h_4(state, unused, out_3011764227530726563);
}
void pose_H_4(double *state, double *unused, double *out_8797391752242816463) {
  H_4(state, unused, out_8797391752242816463);
}
void pose_h_10(double *state, double *unused, double *out_1180352346527744074) {
  h_10(state, unused, out_1180352346527744074);
}
void pose_H_10(double *state, double *unused, double *out_6930277319809042482) {
  H_10(state, unused, out_6930277319809042482);
}
void pose_h_13(double *state, double *unused, double *out_6563962308688603576) {
  h_13(state, unused, out_6563962308688603576);
}
void pose_H_13(double *state, double *unused, double *out_5585117926910483662) {
  H_13(state, unused, out_5585117926910483662);
}
void pose_h_14(double *state, double *unused, double *out_6074491141629457224) {
  h_14(state, unused, out_6074491141629457224);
}
void pose_H_14(double *state, double *unused, double *out_4834150895903331934) {
  H_14(state, unused, out_4834150895903331934);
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
