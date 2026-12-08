#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7100525137542057400);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3626089512132862590);
void pose_H_mod_fun(double *state, double *out_1562503635878324362);
void pose_f_fun(double *state, double dt, double *out_6690912079451008905);
void pose_F_fun(double *state, double dt, double *out_4759088084955103408);
void pose_h_4(double *state, double *unused, double *out_4600009795345263941);
void pose_H_4(double *state, double *unused, double *out_4836725714669273615);
void pose_h_10(double *state, double *unused, double *out_1078140747691640449);
void pose_H_10(double *state, double *unused, double *out_4329661892110444332);
void pose_h_13(double *state, double *unused, double *out_3134188056711661210);
void pose_H_13(double *state, double *unused, double *out_1624451889336940814);
void pose_h_14(double *state, double *unused, double *out_3114984834855651192);
void pose_H_14(double *state, double *unused, double *out_873484858329789086);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}