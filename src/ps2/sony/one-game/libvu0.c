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

// cc: mwcps2-2.3.3-000906 -sdatathreshold 0 -O3,p -sym on
/* basic type */
typedef int		qword[4] 	__attribute__ ((aligned(16)));
typedef int		sceVu0IVECTOR[4] __attribute__((aligned (16)));
typedef float		sceVu0FVECTOR[4] __attribute__((aligned (16)));
typedef float		sceVu0FMATRIX[4][4] __attribute__((aligned (16)));

void sceVu0ITOF12Vector(sceVu0FVECTOR v0, sceVu0IVECTOR v1)
{
	asm __volatile__("
        lqc2    vf4,0x0(%1)
    	vitof12.xyzw	vf5,vf4
    	sqc2    vf5,0x0(%0)
    ": : "r" (v0) , "r" (v1));
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
/* graphics/graph2d/effect_oth.h - sceVu0RotCameraMatrix */

/* 00138f18 000000e0 */ void sceVu0RotCameraMatrix(/* s5 21 */ sceVu0FMATRIX m, /* s4 20 */ float *p, /* s1 17 */ float *zd, /* s3 19 */ float *yd, /* s0 16 */ float *rot)
{
	/* 0x0(sp) */ sceVu0FMATRIX work;
	/* 0x40(sp) */ sceVu0FVECTOR direction;
	/* 0x50(sp) */ sceVu0FVECTOR vertical;
	/* 0x60(sp) */ sceVu0FVECTOR position;
    
    sceVu0UnitMatrix(work);
    sceVu0RotMatrixX(work, work, rot[0]);
    sceVu0RotMatrixY(work, work, rot[1]);
    sceVu0RotMatrixZ(work, work, rot[2]);
    sceVu0ApplyMatrix(direction, work, zd);
    sceVu0ApplyMatrix(vertical, work, yd);
    sceVu0ApplyMatrix(position, work, p);
    sceVu0CameraMatrix(m, position, direction, vertical);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
/* graphics/graph2d/effect_oth.h - sceVu0ViewClipMatrix */

/* 00138ff8 000000cc */ void sceVu0ViewClipMatrix(/* s0 16 */ sceVu0FMATRIX vc, /* f24 62 */ float scrw, /* f23 61 */ float scrh, /* f20 58 */ float scrz, /* f22 60 */ float zmin, /* f21 59 */ float zmax)
{
    sceVu0UnitMatrix(vc);
    vc[0][0] = (scrz + scrz) / scrw;
    vc[1][1] = (scrz + scrz) / scrh;
    vc[2][2] = (zmax + zmin) / (zmax - zmin);
    vc[3][2] = (zmax * -2.0f * zmin) / (zmax - zmin);
    vc[2][3] = 1.0f;
    vc[3][3] = 0.0f;
}
