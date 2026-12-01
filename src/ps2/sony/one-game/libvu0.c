/* libvu0: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2
/* graphics/motion/motion.h - sceRotMatrixXYZ */

/* 00171498 00000070 */ void sceRotMatrixXYZ(/* s1 17 */ sceVu0FMATRIX m0, /* a1 5 */ sceVu0FMATRIX m1, /* s0 16 */ float *rot)
{
	/* 0x0(sp) */ sceVu0FMATRIX mat;

    sceVu0CopyMatrix(mat, m1);
    sceVu0RotMatrixX(mat, mat, *rot);
    sceVu0RotMatrixY(mat, mat, rot[1]);
    sceVu0RotMatrixZ(mat, mat, rot[2]);
    sceVu0CopyMatrix(m0, mat);
}
