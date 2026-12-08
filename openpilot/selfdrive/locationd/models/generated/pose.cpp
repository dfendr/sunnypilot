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
void err_fun(double *nom_x, double *delta_x, double *out_7100525137542057400) {
   out_7100525137542057400[0] = delta_x[0] + nom_x[0];
   out_7100525137542057400[1] = delta_x[1] + nom_x[1];
   out_7100525137542057400[2] = delta_x[2] + nom_x[2];
   out_7100525137542057400[3] = delta_x[3] + nom_x[3];
   out_7100525137542057400[4] = delta_x[4] + nom_x[4];
   out_7100525137542057400[5] = delta_x[5] + nom_x[5];
   out_7100525137542057400[6] = delta_x[6] + nom_x[6];
   out_7100525137542057400[7] = delta_x[7] + nom_x[7];
   out_7100525137542057400[8] = delta_x[8] + nom_x[8];
   out_7100525137542057400[9] = delta_x[9] + nom_x[9];
   out_7100525137542057400[10] = delta_x[10] + nom_x[10];
   out_7100525137542057400[11] = delta_x[11] + nom_x[11];
   out_7100525137542057400[12] = delta_x[12] + nom_x[12];
   out_7100525137542057400[13] = delta_x[13] + nom_x[13];
   out_7100525137542057400[14] = delta_x[14] + nom_x[14];
   out_7100525137542057400[15] = delta_x[15] + nom_x[15];
   out_7100525137542057400[16] = delta_x[16] + nom_x[16];
   out_7100525137542057400[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3626089512132862590) {
   out_3626089512132862590[0] = -nom_x[0] + true_x[0];
   out_3626089512132862590[1] = -nom_x[1] + true_x[1];
   out_3626089512132862590[2] = -nom_x[2] + true_x[2];
   out_3626089512132862590[3] = -nom_x[3] + true_x[3];
   out_3626089512132862590[4] = -nom_x[4] + true_x[4];
   out_3626089512132862590[5] = -nom_x[5] + true_x[5];
   out_3626089512132862590[6] = -nom_x[6] + true_x[6];
   out_3626089512132862590[7] = -nom_x[7] + true_x[7];
   out_3626089512132862590[8] = -nom_x[8] + true_x[8];
   out_3626089512132862590[9] = -nom_x[9] + true_x[9];
   out_3626089512132862590[10] = -nom_x[10] + true_x[10];
   out_3626089512132862590[11] = -nom_x[11] + true_x[11];
   out_3626089512132862590[12] = -nom_x[12] + true_x[12];
   out_3626089512132862590[13] = -nom_x[13] + true_x[13];
   out_3626089512132862590[14] = -nom_x[14] + true_x[14];
   out_3626089512132862590[15] = -nom_x[15] + true_x[15];
   out_3626089512132862590[16] = -nom_x[16] + true_x[16];
   out_3626089512132862590[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_1562503635878324362) {
   out_1562503635878324362[0] = 1.0;
   out_1562503635878324362[1] = 0.0;
   out_1562503635878324362[2] = 0.0;
   out_1562503635878324362[3] = 0.0;
   out_1562503635878324362[4] = 0.0;
   out_1562503635878324362[5] = 0.0;
   out_1562503635878324362[6] = 0.0;
   out_1562503635878324362[7] = 0.0;
   out_1562503635878324362[8] = 0.0;
   out_1562503635878324362[9] = 0.0;
   out_1562503635878324362[10] = 0.0;
   out_1562503635878324362[11] = 0.0;
   out_1562503635878324362[12] = 0.0;
   out_1562503635878324362[13] = 0.0;
   out_1562503635878324362[14] = 0.0;
   out_1562503635878324362[15] = 0.0;
   out_1562503635878324362[16] = 0.0;
   out_1562503635878324362[17] = 0.0;
   out_1562503635878324362[18] = 0.0;
   out_1562503635878324362[19] = 1.0;
   out_1562503635878324362[20] = 0.0;
   out_1562503635878324362[21] = 0.0;
   out_1562503635878324362[22] = 0.0;
   out_1562503635878324362[23] = 0.0;
   out_1562503635878324362[24] = 0.0;
   out_1562503635878324362[25] = 0.0;
   out_1562503635878324362[26] = 0.0;
   out_1562503635878324362[27] = 0.0;
   out_1562503635878324362[28] = 0.0;
   out_1562503635878324362[29] = 0.0;
   out_1562503635878324362[30] = 0.0;
   out_1562503635878324362[31] = 0.0;
   out_1562503635878324362[32] = 0.0;
   out_1562503635878324362[33] = 0.0;
   out_1562503635878324362[34] = 0.0;
   out_1562503635878324362[35] = 0.0;
   out_1562503635878324362[36] = 0.0;
   out_1562503635878324362[37] = 0.0;
   out_1562503635878324362[38] = 1.0;
   out_1562503635878324362[39] = 0.0;
   out_1562503635878324362[40] = 0.0;
   out_1562503635878324362[41] = 0.0;
   out_1562503635878324362[42] = 0.0;
   out_1562503635878324362[43] = 0.0;
   out_1562503635878324362[44] = 0.0;
   out_1562503635878324362[45] = 0.0;
   out_1562503635878324362[46] = 0.0;
   out_1562503635878324362[47] = 0.0;
   out_1562503635878324362[48] = 0.0;
   out_1562503635878324362[49] = 0.0;
   out_1562503635878324362[50] = 0.0;
   out_1562503635878324362[51] = 0.0;
   out_1562503635878324362[52] = 0.0;
   out_1562503635878324362[53] = 0.0;
   out_1562503635878324362[54] = 0.0;
   out_1562503635878324362[55] = 0.0;
   out_1562503635878324362[56] = 0.0;
   out_1562503635878324362[57] = 1.0;
   out_1562503635878324362[58] = 0.0;
   out_1562503635878324362[59] = 0.0;
   out_1562503635878324362[60] = 0.0;
   out_1562503635878324362[61] = 0.0;
   out_1562503635878324362[62] = 0.0;
   out_1562503635878324362[63] = 0.0;
   out_1562503635878324362[64] = 0.0;
   out_1562503635878324362[65] = 0.0;
   out_1562503635878324362[66] = 0.0;
   out_1562503635878324362[67] = 0.0;
   out_1562503635878324362[68] = 0.0;
   out_1562503635878324362[69] = 0.0;
   out_1562503635878324362[70] = 0.0;
   out_1562503635878324362[71] = 0.0;
   out_1562503635878324362[72] = 0.0;
   out_1562503635878324362[73] = 0.0;
   out_1562503635878324362[74] = 0.0;
   out_1562503635878324362[75] = 0.0;
   out_1562503635878324362[76] = 1.0;
   out_1562503635878324362[77] = 0.0;
   out_1562503635878324362[78] = 0.0;
   out_1562503635878324362[79] = 0.0;
   out_1562503635878324362[80] = 0.0;
   out_1562503635878324362[81] = 0.0;
   out_1562503635878324362[82] = 0.0;
   out_1562503635878324362[83] = 0.0;
   out_1562503635878324362[84] = 0.0;
   out_1562503635878324362[85] = 0.0;
   out_1562503635878324362[86] = 0.0;
   out_1562503635878324362[87] = 0.0;
   out_1562503635878324362[88] = 0.0;
   out_1562503635878324362[89] = 0.0;
   out_1562503635878324362[90] = 0.0;
   out_1562503635878324362[91] = 0.0;
   out_1562503635878324362[92] = 0.0;
   out_1562503635878324362[93] = 0.0;
   out_1562503635878324362[94] = 0.0;
   out_1562503635878324362[95] = 1.0;
   out_1562503635878324362[96] = 0.0;
   out_1562503635878324362[97] = 0.0;
   out_1562503635878324362[98] = 0.0;
   out_1562503635878324362[99] = 0.0;
   out_1562503635878324362[100] = 0.0;
   out_1562503635878324362[101] = 0.0;
   out_1562503635878324362[102] = 0.0;
   out_1562503635878324362[103] = 0.0;
   out_1562503635878324362[104] = 0.0;
   out_1562503635878324362[105] = 0.0;
   out_1562503635878324362[106] = 0.0;
   out_1562503635878324362[107] = 0.0;
   out_1562503635878324362[108] = 0.0;
   out_1562503635878324362[109] = 0.0;
   out_1562503635878324362[110] = 0.0;
   out_1562503635878324362[111] = 0.0;
   out_1562503635878324362[112] = 0.0;
   out_1562503635878324362[113] = 0.0;
   out_1562503635878324362[114] = 1.0;
   out_1562503635878324362[115] = 0.0;
   out_1562503635878324362[116] = 0.0;
   out_1562503635878324362[117] = 0.0;
   out_1562503635878324362[118] = 0.0;
   out_1562503635878324362[119] = 0.0;
   out_1562503635878324362[120] = 0.0;
   out_1562503635878324362[121] = 0.0;
   out_1562503635878324362[122] = 0.0;
   out_1562503635878324362[123] = 0.0;
   out_1562503635878324362[124] = 0.0;
   out_1562503635878324362[125] = 0.0;
   out_1562503635878324362[126] = 0.0;
   out_1562503635878324362[127] = 0.0;
   out_1562503635878324362[128] = 0.0;
   out_1562503635878324362[129] = 0.0;
   out_1562503635878324362[130] = 0.0;
   out_1562503635878324362[131] = 0.0;
   out_1562503635878324362[132] = 0.0;
   out_1562503635878324362[133] = 1.0;
   out_1562503635878324362[134] = 0.0;
   out_1562503635878324362[135] = 0.0;
   out_1562503635878324362[136] = 0.0;
   out_1562503635878324362[137] = 0.0;
   out_1562503635878324362[138] = 0.0;
   out_1562503635878324362[139] = 0.0;
   out_1562503635878324362[140] = 0.0;
   out_1562503635878324362[141] = 0.0;
   out_1562503635878324362[142] = 0.0;
   out_1562503635878324362[143] = 0.0;
   out_1562503635878324362[144] = 0.0;
   out_1562503635878324362[145] = 0.0;
   out_1562503635878324362[146] = 0.0;
   out_1562503635878324362[147] = 0.0;
   out_1562503635878324362[148] = 0.0;
   out_1562503635878324362[149] = 0.0;
   out_1562503635878324362[150] = 0.0;
   out_1562503635878324362[151] = 0.0;
   out_1562503635878324362[152] = 1.0;
   out_1562503635878324362[153] = 0.0;
   out_1562503635878324362[154] = 0.0;
   out_1562503635878324362[155] = 0.0;
   out_1562503635878324362[156] = 0.0;
   out_1562503635878324362[157] = 0.0;
   out_1562503635878324362[158] = 0.0;
   out_1562503635878324362[159] = 0.0;
   out_1562503635878324362[160] = 0.0;
   out_1562503635878324362[161] = 0.0;
   out_1562503635878324362[162] = 0.0;
   out_1562503635878324362[163] = 0.0;
   out_1562503635878324362[164] = 0.0;
   out_1562503635878324362[165] = 0.0;
   out_1562503635878324362[166] = 0.0;
   out_1562503635878324362[167] = 0.0;
   out_1562503635878324362[168] = 0.0;
   out_1562503635878324362[169] = 0.0;
   out_1562503635878324362[170] = 0.0;
   out_1562503635878324362[171] = 1.0;
   out_1562503635878324362[172] = 0.0;
   out_1562503635878324362[173] = 0.0;
   out_1562503635878324362[174] = 0.0;
   out_1562503635878324362[175] = 0.0;
   out_1562503635878324362[176] = 0.0;
   out_1562503635878324362[177] = 0.0;
   out_1562503635878324362[178] = 0.0;
   out_1562503635878324362[179] = 0.0;
   out_1562503635878324362[180] = 0.0;
   out_1562503635878324362[181] = 0.0;
   out_1562503635878324362[182] = 0.0;
   out_1562503635878324362[183] = 0.0;
   out_1562503635878324362[184] = 0.0;
   out_1562503635878324362[185] = 0.0;
   out_1562503635878324362[186] = 0.0;
   out_1562503635878324362[187] = 0.0;
   out_1562503635878324362[188] = 0.0;
   out_1562503635878324362[189] = 0.0;
   out_1562503635878324362[190] = 1.0;
   out_1562503635878324362[191] = 0.0;
   out_1562503635878324362[192] = 0.0;
   out_1562503635878324362[193] = 0.0;
   out_1562503635878324362[194] = 0.0;
   out_1562503635878324362[195] = 0.0;
   out_1562503635878324362[196] = 0.0;
   out_1562503635878324362[197] = 0.0;
   out_1562503635878324362[198] = 0.0;
   out_1562503635878324362[199] = 0.0;
   out_1562503635878324362[200] = 0.0;
   out_1562503635878324362[201] = 0.0;
   out_1562503635878324362[202] = 0.0;
   out_1562503635878324362[203] = 0.0;
   out_1562503635878324362[204] = 0.0;
   out_1562503635878324362[205] = 0.0;
   out_1562503635878324362[206] = 0.0;
   out_1562503635878324362[207] = 0.0;
   out_1562503635878324362[208] = 0.0;
   out_1562503635878324362[209] = 1.0;
   out_1562503635878324362[210] = 0.0;
   out_1562503635878324362[211] = 0.0;
   out_1562503635878324362[212] = 0.0;
   out_1562503635878324362[213] = 0.0;
   out_1562503635878324362[214] = 0.0;
   out_1562503635878324362[215] = 0.0;
   out_1562503635878324362[216] = 0.0;
   out_1562503635878324362[217] = 0.0;
   out_1562503635878324362[218] = 0.0;
   out_1562503635878324362[219] = 0.0;
   out_1562503635878324362[220] = 0.0;
   out_1562503635878324362[221] = 0.0;
   out_1562503635878324362[222] = 0.0;
   out_1562503635878324362[223] = 0.0;
   out_1562503635878324362[224] = 0.0;
   out_1562503635878324362[225] = 0.0;
   out_1562503635878324362[226] = 0.0;
   out_1562503635878324362[227] = 0.0;
   out_1562503635878324362[228] = 1.0;
   out_1562503635878324362[229] = 0.0;
   out_1562503635878324362[230] = 0.0;
   out_1562503635878324362[231] = 0.0;
   out_1562503635878324362[232] = 0.0;
   out_1562503635878324362[233] = 0.0;
   out_1562503635878324362[234] = 0.0;
   out_1562503635878324362[235] = 0.0;
   out_1562503635878324362[236] = 0.0;
   out_1562503635878324362[237] = 0.0;
   out_1562503635878324362[238] = 0.0;
   out_1562503635878324362[239] = 0.0;
   out_1562503635878324362[240] = 0.0;
   out_1562503635878324362[241] = 0.0;
   out_1562503635878324362[242] = 0.0;
   out_1562503635878324362[243] = 0.0;
   out_1562503635878324362[244] = 0.0;
   out_1562503635878324362[245] = 0.0;
   out_1562503635878324362[246] = 0.0;
   out_1562503635878324362[247] = 1.0;
   out_1562503635878324362[248] = 0.0;
   out_1562503635878324362[249] = 0.0;
   out_1562503635878324362[250] = 0.0;
   out_1562503635878324362[251] = 0.0;
   out_1562503635878324362[252] = 0.0;
   out_1562503635878324362[253] = 0.0;
   out_1562503635878324362[254] = 0.0;
   out_1562503635878324362[255] = 0.0;
   out_1562503635878324362[256] = 0.0;
   out_1562503635878324362[257] = 0.0;
   out_1562503635878324362[258] = 0.0;
   out_1562503635878324362[259] = 0.0;
   out_1562503635878324362[260] = 0.0;
   out_1562503635878324362[261] = 0.0;
   out_1562503635878324362[262] = 0.0;
   out_1562503635878324362[263] = 0.0;
   out_1562503635878324362[264] = 0.0;
   out_1562503635878324362[265] = 0.0;
   out_1562503635878324362[266] = 1.0;
   out_1562503635878324362[267] = 0.0;
   out_1562503635878324362[268] = 0.0;
   out_1562503635878324362[269] = 0.0;
   out_1562503635878324362[270] = 0.0;
   out_1562503635878324362[271] = 0.0;
   out_1562503635878324362[272] = 0.0;
   out_1562503635878324362[273] = 0.0;
   out_1562503635878324362[274] = 0.0;
   out_1562503635878324362[275] = 0.0;
   out_1562503635878324362[276] = 0.0;
   out_1562503635878324362[277] = 0.0;
   out_1562503635878324362[278] = 0.0;
   out_1562503635878324362[279] = 0.0;
   out_1562503635878324362[280] = 0.0;
   out_1562503635878324362[281] = 0.0;
   out_1562503635878324362[282] = 0.0;
   out_1562503635878324362[283] = 0.0;
   out_1562503635878324362[284] = 0.0;
   out_1562503635878324362[285] = 1.0;
   out_1562503635878324362[286] = 0.0;
   out_1562503635878324362[287] = 0.0;
   out_1562503635878324362[288] = 0.0;
   out_1562503635878324362[289] = 0.0;
   out_1562503635878324362[290] = 0.0;
   out_1562503635878324362[291] = 0.0;
   out_1562503635878324362[292] = 0.0;
   out_1562503635878324362[293] = 0.0;
   out_1562503635878324362[294] = 0.0;
   out_1562503635878324362[295] = 0.0;
   out_1562503635878324362[296] = 0.0;
   out_1562503635878324362[297] = 0.0;
   out_1562503635878324362[298] = 0.0;
   out_1562503635878324362[299] = 0.0;
   out_1562503635878324362[300] = 0.0;
   out_1562503635878324362[301] = 0.0;
   out_1562503635878324362[302] = 0.0;
   out_1562503635878324362[303] = 0.0;
   out_1562503635878324362[304] = 1.0;
   out_1562503635878324362[305] = 0.0;
   out_1562503635878324362[306] = 0.0;
   out_1562503635878324362[307] = 0.0;
   out_1562503635878324362[308] = 0.0;
   out_1562503635878324362[309] = 0.0;
   out_1562503635878324362[310] = 0.0;
   out_1562503635878324362[311] = 0.0;
   out_1562503635878324362[312] = 0.0;
   out_1562503635878324362[313] = 0.0;
   out_1562503635878324362[314] = 0.0;
   out_1562503635878324362[315] = 0.0;
   out_1562503635878324362[316] = 0.0;
   out_1562503635878324362[317] = 0.0;
   out_1562503635878324362[318] = 0.0;
   out_1562503635878324362[319] = 0.0;
   out_1562503635878324362[320] = 0.0;
   out_1562503635878324362[321] = 0.0;
   out_1562503635878324362[322] = 0.0;
   out_1562503635878324362[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_6690912079451008905) {
   out_6690912079451008905[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_6690912079451008905[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_6690912079451008905[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_6690912079451008905[3] = dt*state[12] + state[3];
   out_6690912079451008905[4] = dt*state[13] + state[4];
   out_6690912079451008905[5] = dt*state[14] + state[5];
   out_6690912079451008905[6] = state[6];
   out_6690912079451008905[7] = state[7];
   out_6690912079451008905[8] = state[8];
   out_6690912079451008905[9] = state[9];
   out_6690912079451008905[10] = state[10];
   out_6690912079451008905[11] = state[11];
   out_6690912079451008905[12] = state[12];
   out_6690912079451008905[13] = state[13];
   out_6690912079451008905[14] = state[14];
   out_6690912079451008905[15] = state[15];
   out_6690912079451008905[16] = state[16];
   out_6690912079451008905[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4759088084955103408) {
   out_4759088084955103408[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4759088084955103408[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4759088084955103408[2] = 0;
   out_4759088084955103408[3] = 0;
   out_4759088084955103408[4] = 0;
   out_4759088084955103408[5] = 0;
   out_4759088084955103408[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4759088084955103408[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4759088084955103408[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4759088084955103408[9] = 0;
   out_4759088084955103408[10] = 0;
   out_4759088084955103408[11] = 0;
   out_4759088084955103408[12] = 0;
   out_4759088084955103408[13] = 0;
   out_4759088084955103408[14] = 0;
   out_4759088084955103408[15] = 0;
   out_4759088084955103408[16] = 0;
   out_4759088084955103408[17] = 0;
   out_4759088084955103408[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4759088084955103408[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4759088084955103408[20] = 0;
   out_4759088084955103408[21] = 0;
   out_4759088084955103408[22] = 0;
   out_4759088084955103408[23] = 0;
   out_4759088084955103408[24] = 0;
   out_4759088084955103408[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4759088084955103408[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4759088084955103408[27] = 0;
   out_4759088084955103408[28] = 0;
   out_4759088084955103408[29] = 0;
   out_4759088084955103408[30] = 0;
   out_4759088084955103408[31] = 0;
   out_4759088084955103408[32] = 0;
   out_4759088084955103408[33] = 0;
   out_4759088084955103408[34] = 0;
   out_4759088084955103408[35] = 0;
   out_4759088084955103408[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4759088084955103408[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4759088084955103408[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4759088084955103408[39] = 0;
   out_4759088084955103408[40] = 0;
   out_4759088084955103408[41] = 0;
   out_4759088084955103408[42] = 0;
   out_4759088084955103408[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4759088084955103408[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4759088084955103408[45] = 0;
   out_4759088084955103408[46] = 0;
   out_4759088084955103408[47] = 0;
   out_4759088084955103408[48] = 0;
   out_4759088084955103408[49] = 0;
   out_4759088084955103408[50] = 0;
   out_4759088084955103408[51] = 0;
   out_4759088084955103408[52] = 0;
   out_4759088084955103408[53] = 0;
   out_4759088084955103408[54] = 0;
   out_4759088084955103408[55] = 0;
   out_4759088084955103408[56] = 0;
   out_4759088084955103408[57] = 1;
   out_4759088084955103408[58] = 0;
   out_4759088084955103408[59] = 0;
   out_4759088084955103408[60] = 0;
   out_4759088084955103408[61] = 0;
   out_4759088084955103408[62] = 0;
   out_4759088084955103408[63] = 0;
   out_4759088084955103408[64] = 0;
   out_4759088084955103408[65] = 0;
   out_4759088084955103408[66] = dt;
   out_4759088084955103408[67] = 0;
   out_4759088084955103408[68] = 0;
   out_4759088084955103408[69] = 0;
   out_4759088084955103408[70] = 0;
   out_4759088084955103408[71] = 0;
   out_4759088084955103408[72] = 0;
   out_4759088084955103408[73] = 0;
   out_4759088084955103408[74] = 0;
   out_4759088084955103408[75] = 0;
   out_4759088084955103408[76] = 1;
   out_4759088084955103408[77] = 0;
   out_4759088084955103408[78] = 0;
   out_4759088084955103408[79] = 0;
   out_4759088084955103408[80] = 0;
   out_4759088084955103408[81] = 0;
   out_4759088084955103408[82] = 0;
   out_4759088084955103408[83] = 0;
   out_4759088084955103408[84] = 0;
   out_4759088084955103408[85] = dt;
   out_4759088084955103408[86] = 0;
   out_4759088084955103408[87] = 0;
   out_4759088084955103408[88] = 0;
   out_4759088084955103408[89] = 0;
   out_4759088084955103408[90] = 0;
   out_4759088084955103408[91] = 0;
   out_4759088084955103408[92] = 0;
   out_4759088084955103408[93] = 0;
   out_4759088084955103408[94] = 0;
   out_4759088084955103408[95] = 1;
   out_4759088084955103408[96] = 0;
   out_4759088084955103408[97] = 0;
   out_4759088084955103408[98] = 0;
   out_4759088084955103408[99] = 0;
   out_4759088084955103408[100] = 0;
   out_4759088084955103408[101] = 0;
   out_4759088084955103408[102] = 0;
   out_4759088084955103408[103] = 0;
   out_4759088084955103408[104] = dt;
   out_4759088084955103408[105] = 0;
   out_4759088084955103408[106] = 0;
   out_4759088084955103408[107] = 0;
   out_4759088084955103408[108] = 0;
   out_4759088084955103408[109] = 0;
   out_4759088084955103408[110] = 0;
   out_4759088084955103408[111] = 0;
   out_4759088084955103408[112] = 0;
   out_4759088084955103408[113] = 0;
   out_4759088084955103408[114] = 1;
   out_4759088084955103408[115] = 0;
   out_4759088084955103408[116] = 0;
   out_4759088084955103408[117] = 0;
   out_4759088084955103408[118] = 0;
   out_4759088084955103408[119] = 0;
   out_4759088084955103408[120] = 0;
   out_4759088084955103408[121] = 0;
   out_4759088084955103408[122] = 0;
   out_4759088084955103408[123] = 0;
   out_4759088084955103408[124] = 0;
   out_4759088084955103408[125] = 0;
   out_4759088084955103408[126] = 0;
   out_4759088084955103408[127] = 0;
   out_4759088084955103408[128] = 0;
   out_4759088084955103408[129] = 0;
   out_4759088084955103408[130] = 0;
   out_4759088084955103408[131] = 0;
   out_4759088084955103408[132] = 0;
   out_4759088084955103408[133] = 1;
   out_4759088084955103408[134] = 0;
   out_4759088084955103408[135] = 0;
   out_4759088084955103408[136] = 0;
   out_4759088084955103408[137] = 0;
   out_4759088084955103408[138] = 0;
   out_4759088084955103408[139] = 0;
   out_4759088084955103408[140] = 0;
   out_4759088084955103408[141] = 0;
   out_4759088084955103408[142] = 0;
   out_4759088084955103408[143] = 0;
   out_4759088084955103408[144] = 0;
   out_4759088084955103408[145] = 0;
   out_4759088084955103408[146] = 0;
   out_4759088084955103408[147] = 0;
   out_4759088084955103408[148] = 0;
   out_4759088084955103408[149] = 0;
   out_4759088084955103408[150] = 0;
   out_4759088084955103408[151] = 0;
   out_4759088084955103408[152] = 1;
   out_4759088084955103408[153] = 0;
   out_4759088084955103408[154] = 0;
   out_4759088084955103408[155] = 0;
   out_4759088084955103408[156] = 0;
   out_4759088084955103408[157] = 0;
   out_4759088084955103408[158] = 0;
   out_4759088084955103408[159] = 0;
   out_4759088084955103408[160] = 0;
   out_4759088084955103408[161] = 0;
   out_4759088084955103408[162] = 0;
   out_4759088084955103408[163] = 0;
   out_4759088084955103408[164] = 0;
   out_4759088084955103408[165] = 0;
   out_4759088084955103408[166] = 0;
   out_4759088084955103408[167] = 0;
   out_4759088084955103408[168] = 0;
   out_4759088084955103408[169] = 0;
   out_4759088084955103408[170] = 0;
   out_4759088084955103408[171] = 1;
   out_4759088084955103408[172] = 0;
   out_4759088084955103408[173] = 0;
   out_4759088084955103408[174] = 0;
   out_4759088084955103408[175] = 0;
   out_4759088084955103408[176] = 0;
   out_4759088084955103408[177] = 0;
   out_4759088084955103408[178] = 0;
   out_4759088084955103408[179] = 0;
   out_4759088084955103408[180] = 0;
   out_4759088084955103408[181] = 0;
   out_4759088084955103408[182] = 0;
   out_4759088084955103408[183] = 0;
   out_4759088084955103408[184] = 0;
   out_4759088084955103408[185] = 0;
   out_4759088084955103408[186] = 0;
   out_4759088084955103408[187] = 0;
   out_4759088084955103408[188] = 0;
   out_4759088084955103408[189] = 0;
   out_4759088084955103408[190] = 1;
   out_4759088084955103408[191] = 0;
   out_4759088084955103408[192] = 0;
   out_4759088084955103408[193] = 0;
   out_4759088084955103408[194] = 0;
   out_4759088084955103408[195] = 0;
   out_4759088084955103408[196] = 0;
   out_4759088084955103408[197] = 0;
   out_4759088084955103408[198] = 0;
   out_4759088084955103408[199] = 0;
   out_4759088084955103408[200] = 0;
   out_4759088084955103408[201] = 0;
   out_4759088084955103408[202] = 0;
   out_4759088084955103408[203] = 0;
   out_4759088084955103408[204] = 0;
   out_4759088084955103408[205] = 0;
   out_4759088084955103408[206] = 0;
   out_4759088084955103408[207] = 0;
   out_4759088084955103408[208] = 0;
   out_4759088084955103408[209] = 1;
   out_4759088084955103408[210] = 0;
   out_4759088084955103408[211] = 0;
   out_4759088084955103408[212] = 0;
   out_4759088084955103408[213] = 0;
   out_4759088084955103408[214] = 0;
   out_4759088084955103408[215] = 0;
   out_4759088084955103408[216] = 0;
   out_4759088084955103408[217] = 0;
   out_4759088084955103408[218] = 0;
   out_4759088084955103408[219] = 0;
   out_4759088084955103408[220] = 0;
   out_4759088084955103408[221] = 0;
   out_4759088084955103408[222] = 0;
   out_4759088084955103408[223] = 0;
   out_4759088084955103408[224] = 0;
   out_4759088084955103408[225] = 0;
   out_4759088084955103408[226] = 0;
   out_4759088084955103408[227] = 0;
   out_4759088084955103408[228] = 1;
   out_4759088084955103408[229] = 0;
   out_4759088084955103408[230] = 0;
   out_4759088084955103408[231] = 0;
   out_4759088084955103408[232] = 0;
   out_4759088084955103408[233] = 0;
   out_4759088084955103408[234] = 0;
   out_4759088084955103408[235] = 0;
   out_4759088084955103408[236] = 0;
   out_4759088084955103408[237] = 0;
   out_4759088084955103408[238] = 0;
   out_4759088084955103408[239] = 0;
   out_4759088084955103408[240] = 0;
   out_4759088084955103408[241] = 0;
   out_4759088084955103408[242] = 0;
   out_4759088084955103408[243] = 0;
   out_4759088084955103408[244] = 0;
   out_4759088084955103408[245] = 0;
   out_4759088084955103408[246] = 0;
   out_4759088084955103408[247] = 1;
   out_4759088084955103408[248] = 0;
   out_4759088084955103408[249] = 0;
   out_4759088084955103408[250] = 0;
   out_4759088084955103408[251] = 0;
   out_4759088084955103408[252] = 0;
   out_4759088084955103408[253] = 0;
   out_4759088084955103408[254] = 0;
   out_4759088084955103408[255] = 0;
   out_4759088084955103408[256] = 0;
   out_4759088084955103408[257] = 0;
   out_4759088084955103408[258] = 0;
   out_4759088084955103408[259] = 0;
   out_4759088084955103408[260] = 0;
   out_4759088084955103408[261] = 0;
   out_4759088084955103408[262] = 0;
   out_4759088084955103408[263] = 0;
   out_4759088084955103408[264] = 0;
   out_4759088084955103408[265] = 0;
   out_4759088084955103408[266] = 1;
   out_4759088084955103408[267] = 0;
   out_4759088084955103408[268] = 0;
   out_4759088084955103408[269] = 0;
   out_4759088084955103408[270] = 0;
   out_4759088084955103408[271] = 0;
   out_4759088084955103408[272] = 0;
   out_4759088084955103408[273] = 0;
   out_4759088084955103408[274] = 0;
   out_4759088084955103408[275] = 0;
   out_4759088084955103408[276] = 0;
   out_4759088084955103408[277] = 0;
   out_4759088084955103408[278] = 0;
   out_4759088084955103408[279] = 0;
   out_4759088084955103408[280] = 0;
   out_4759088084955103408[281] = 0;
   out_4759088084955103408[282] = 0;
   out_4759088084955103408[283] = 0;
   out_4759088084955103408[284] = 0;
   out_4759088084955103408[285] = 1;
   out_4759088084955103408[286] = 0;
   out_4759088084955103408[287] = 0;
   out_4759088084955103408[288] = 0;
   out_4759088084955103408[289] = 0;
   out_4759088084955103408[290] = 0;
   out_4759088084955103408[291] = 0;
   out_4759088084955103408[292] = 0;
   out_4759088084955103408[293] = 0;
   out_4759088084955103408[294] = 0;
   out_4759088084955103408[295] = 0;
   out_4759088084955103408[296] = 0;
   out_4759088084955103408[297] = 0;
   out_4759088084955103408[298] = 0;
   out_4759088084955103408[299] = 0;
   out_4759088084955103408[300] = 0;
   out_4759088084955103408[301] = 0;
   out_4759088084955103408[302] = 0;
   out_4759088084955103408[303] = 0;
   out_4759088084955103408[304] = 1;
   out_4759088084955103408[305] = 0;
   out_4759088084955103408[306] = 0;
   out_4759088084955103408[307] = 0;
   out_4759088084955103408[308] = 0;
   out_4759088084955103408[309] = 0;
   out_4759088084955103408[310] = 0;
   out_4759088084955103408[311] = 0;
   out_4759088084955103408[312] = 0;
   out_4759088084955103408[313] = 0;
   out_4759088084955103408[314] = 0;
   out_4759088084955103408[315] = 0;
   out_4759088084955103408[316] = 0;
   out_4759088084955103408[317] = 0;
   out_4759088084955103408[318] = 0;
   out_4759088084955103408[319] = 0;
   out_4759088084955103408[320] = 0;
   out_4759088084955103408[321] = 0;
   out_4759088084955103408[322] = 0;
   out_4759088084955103408[323] = 1;
}
void h_4(double *state, double *unused, double *out_4600009795345263941) {
   out_4600009795345263941[0] = state[6] + state[9];
   out_4600009795345263941[1] = state[7] + state[10];
   out_4600009795345263941[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4836725714669273615) {
   out_4836725714669273615[0] = 0;
   out_4836725714669273615[1] = 0;
   out_4836725714669273615[2] = 0;
   out_4836725714669273615[3] = 0;
   out_4836725714669273615[4] = 0;
   out_4836725714669273615[5] = 0;
   out_4836725714669273615[6] = 1;
   out_4836725714669273615[7] = 0;
   out_4836725714669273615[8] = 0;
   out_4836725714669273615[9] = 1;
   out_4836725714669273615[10] = 0;
   out_4836725714669273615[11] = 0;
   out_4836725714669273615[12] = 0;
   out_4836725714669273615[13] = 0;
   out_4836725714669273615[14] = 0;
   out_4836725714669273615[15] = 0;
   out_4836725714669273615[16] = 0;
   out_4836725714669273615[17] = 0;
   out_4836725714669273615[18] = 0;
   out_4836725714669273615[19] = 0;
   out_4836725714669273615[20] = 0;
   out_4836725714669273615[21] = 0;
   out_4836725714669273615[22] = 0;
   out_4836725714669273615[23] = 0;
   out_4836725714669273615[24] = 0;
   out_4836725714669273615[25] = 1;
   out_4836725714669273615[26] = 0;
   out_4836725714669273615[27] = 0;
   out_4836725714669273615[28] = 1;
   out_4836725714669273615[29] = 0;
   out_4836725714669273615[30] = 0;
   out_4836725714669273615[31] = 0;
   out_4836725714669273615[32] = 0;
   out_4836725714669273615[33] = 0;
   out_4836725714669273615[34] = 0;
   out_4836725714669273615[35] = 0;
   out_4836725714669273615[36] = 0;
   out_4836725714669273615[37] = 0;
   out_4836725714669273615[38] = 0;
   out_4836725714669273615[39] = 0;
   out_4836725714669273615[40] = 0;
   out_4836725714669273615[41] = 0;
   out_4836725714669273615[42] = 0;
   out_4836725714669273615[43] = 0;
   out_4836725714669273615[44] = 1;
   out_4836725714669273615[45] = 0;
   out_4836725714669273615[46] = 0;
   out_4836725714669273615[47] = 1;
   out_4836725714669273615[48] = 0;
   out_4836725714669273615[49] = 0;
   out_4836725714669273615[50] = 0;
   out_4836725714669273615[51] = 0;
   out_4836725714669273615[52] = 0;
   out_4836725714669273615[53] = 0;
}
void h_10(double *state, double *unused, double *out_1078140747691640449) {
   out_1078140747691640449[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_1078140747691640449[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_1078140747691640449[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4329661892110444332) {
   out_4329661892110444332[0] = 0;
   out_4329661892110444332[1] = 9.8100000000000005*cos(state[1]);
   out_4329661892110444332[2] = 0;
   out_4329661892110444332[3] = 0;
   out_4329661892110444332[4] = -state[8];
   out_4329661892110444332[5] = state[7];
   out_4329661892110444332[6] = 0;
   out_4329661892110444332[7] = state[5];
   out_4329661892110444332[8] = -state[4];
   out_4329661892110444332[9] = 0;
   out_4329661892110444332[10] = 0;
   out_4329661892110444332[11] = 0;
   out_4329661892110444332[12] = 1;
   out_4329661892110444332[13] = 0;
   out_4329661892110444332[14] = 0;
   out_4329661892110444332[15] = 1;
   out_4329661892110444332[16] = 0;
   out_4329661892110444332[17] = 0;
   out_4329661892110444332[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4329661892110444332[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4329661892110444332[20] = 0;
   out_4329661892110444332[21] = state[8];
   out_4329661892110444332[22] = 0;
   out_4329661892110444332[23] = -state[6];
   out_4329661892110444332[24] = -state[5];
   out_4329661892110444332[25] = 0;
   out_4329661892110444332[26] = state[3];
   out_4329661892110444332[27] = 0;
   out_4329661892110444332[28] = 0;
   out_4329661892110444332[29] = 0;
   out_4329661892110444332[30] = 0;
   out_4329661892110444332[31] = 1;
   out_4329661892110444332[32] = 0;
   out_4329661892110444332[33] = 0;
   out_4329661892110444332[34] = 1;
   out_4329661892110444332[35] = 0;
   out_4329661892110444332[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4329661892110444332[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4329661892110444332[38] = 0;
   out_4329661892110444332[39] = -state[7];
   out_4329661892110444332[40] = state[6];
   out_4329661892110444332[41] = 0;
   out_4329661892110444332[42] = state[4];
   out_4329661892110444332[43] = -state[3];
   out_4329661892110444332[44] = 0;
   out_4329661892110444332[45] = 0;
   out_4329661892110444332[46] = 0;
   out_4329661892110444332[47] = 0;
   out_4329661892110444332[48] = 0;
   out_4329661892110444332[49] = 0;
   out_4329661892110444332[50] = 1;
   out_4329661892110444332[51] = 0;
   out_4329661892110444332[52] = 0;
   out_4329661892110444332[53] = 1;
}
void h_13(double *state, double *unused, double *out_3134188056711661210) {
   out_3134188056711661210[0] = state[3];
   out_3134188056711661210[1] = state[4];
   out_3134188056711661210[2] = state[5];
}
void H_13(double *state, double *unused, double *out_1624451889336940814) {
   out_1624451889336940814[0] = 0;
   out_1624451889336940814[1] = 0;
   out_1624451889336940814[2] = 0;
   out_1624451889336940814[3] = 1;
   out_1624451889336940814[4] = 0;
   out_1624451889336940814[5] = 0;
   out_1624451889336940814[6] = 0;
   out_1624451889336940814[7] = 0;
   out_1624451889336940814[8] = 0;
   out_1624451889336940814[9] = 0;
   out_1624451889336940814[10] = 0;
   out_1624451889336940814[11] = 0;
   out_1624451889336940814[12] = 0;
   out_1624451889336940814[13] = 0;
   out_1624451889336940814[14] = 0;
   out_1624451889336940814[15] = 0;
   out_1624451889336940814[16] = 0;
   out_1624451889336940814[17] = 0;
   out_1624451889336940814[18] = 0;
   out_1624451889336940814[19] = 0;
   out_1624451889336940814[20] = 0;
   out_1624451889336940814[21] = 0;
   out_1624451889336940814[22] = 1;
   out_1624451889336940814[23] = 0;
   out_1624451889336940814[24] = 0;
   out_1624451889336940814[25] = 0;
   out_1624451889336940814[26] = 0;
   out_1624451889336940814[27] = 0;
   out_1624451889336940814[28] = 0;
   out_1624451889336940814[29] = 0;
   out_1624451889336940814[30] = 0;
   out_1624451889336940814[31] = 0;
   out_1624451889336940814[32] = 0;
   out_1624451889336940814[33] = 0;
   out_1624451889336940814[34] = 0;
   out_1624451889336940814[35] = 0;
   out_1624451889336940814[36] = 0;
   out_1624451889336940814[37] = 0;
   out_1624451889336940814[38] = 0;
   out_1624451889336940814[39] = 0;
   out_1624451889336940814[40] = 0;
   out_1624451889336940814[41] = 1;
   out_1624451889336940814[42] = 0;
   out_1624451889336940814[43] = 0;
   out_1624451889336940814[44] = 0;
   out_1624451889336940814[45] = 0;
   out_1624451889336940814[46] = 0;
   out_1624451889336940814[47] = 0;
   out_1624451889336940814[48] = 0;
   out_1624451889336940814[49] = 0;
   out_1624451889336940814[50] = 0;
   out_1624451889336940814[51] = 0;
   out_1624451889336940814[52] = 0;
   out_1624451889336940814[53] = 0;
}
void h_14(double *state, double *unused, double *out_3114984834855651192) {
   out_3114984834855651192[0] = state[6];
   out_3114984834855651192[1] = state[7];
   out_3114984834855651192[2] = state[8];
}
void H_14(double *state, double *unused, double *out_873484858329789086) {
   out_873484858329789086[0] = 0;
   out_873484858329789086[1] = 0;
   out_873484858329789086[2] = 0;
   out_873484858329789086[3] = 0;
   out_873484858329789086[4] = 0;
   out_873484858329789086[5] = 0;
   out_873484858329789086[6] = 1;
   out_873484858329789086[7] = 0;
   out_873484858329789086[8] = 0;
   out_873484858329789086[9] = 0;
   out_873484858329789086[10] = 0;
   out_873484858329789086[11] = 0;
   out_873484858329789086[12] = 0;
   out_873484858329789086[13] = 0;
   out_873484858329789086[14] = 0;
   out_873484858329789086[15] = 0;
   out_873484858329789086[16] = 0;
   out_873484858329789086[17] = 0;
   out_873484858329789086[18] = 0;
   out_873484858329789086[19] = 0;
   out_873484858329789086[20] = 0;
   out_873484858329789086[21] = 0;
   out_873484858329789086[22] = 0;
   out_873484858329789086[23] = 0;
   out_873484858329789086[24] = 0;
   out_873484858329789086[25] = 1;
   out_873484858329789086[26] = 0;
   out_873484858329789086[27] = 0;
   out_873484858329789086[28] = 0;
   out_873484858329789086[29] = 0;
   out_873484858329789086[30] = 0;
   out_873484858329789086[31] = 0;
   out_873484858329789086[32] = 0;
   out_873484858329789086[33] = 0;
   out_873484858329789086[34] = 0;
   out_873484858329789086[35] = 0;
   out_873484858329789086[36] = 0;
   out_873484858329789086[37] = 0;
   out_873484858329789086[38] = 0;
   out_873484858329789086[39] = 0;
   out_873484858329789086[40] = 0;
   out_873484858329789086[41] = 0;
   out_873484858329789086[42] = 0;
   out_873484858329789086[43] = 0;
   out_873484858329789086[44] = 1;
   out_873484858329789086[45] = 0;
   out_873484858329789086[46] = 0;
   out_873484858329789086[47] = 0;
   out_873484858329789086[48] = 0;
   out_873484858329789086[49] = 0;
   out_873484858329789086[50] = 0;
   out_873484858329789086[51] = 0;
   out_873484858329789086[52] = 0;
   out_873484858329789086[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7100525137542057400) {
  err_fun(nom_x, delta_x, out_7100525137542057400);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3626089512132862590) {
  inv_err_fun(nom_x, true_x, out_3626089512132862590);
}
void pose_H_mod_fun(double *state, double *out_1562503635878324362) {
  H_mod_fun(state, out_1562503635878324362);
}
void pose_f_fun(double *state, double dt, double *out_6690912079451008905) {
  f_fun(state,  dt, out_6690912079451008905);
}
void pose_F_fun(double *state, double dt, double *out_4759088084955103408) {
  F_fun(state,  dt, out_4759088084955103408);
}
void pose_h_4(double *state, double *unused, double *out_4600009795345263941) {
  h_4(state, unused, out_4600009795345263941);
}
void pose_H_4(double *state, double *unused, double *out_4836725714669273615) {
  H_4(state, unused, out_4836725714669273615);
}
void pose_h_10(double *state, double *unused, double *out_1078140747691640449) {
  h_10(state, unused, out_1078140747691640449);
}
void pose_H_10(double *state, double *unused, double *out_4329661892110444332) {
  H_10(state, unused, out_4329661892110444332);
}
void pose_h_13(double *state, double *unused, double *out_3134188056711661210) {
  h_13(state, unused, out_3134188056711661210);
}
void pose_H_13(double *state, double *unused, double *out_1624451889336940814) {
  H_13(state, unused, out_1624451889336940814);
}
void pose_h_14(double *state, double *unused, double *out_3114984834855651192) {
  h_14(state, unused, out_3114984834855651192);
}
void pose_H_14(double *state, double *unused, double *out_873484858329789086) {
  H_14(state, unused, out_873484858329789086);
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
