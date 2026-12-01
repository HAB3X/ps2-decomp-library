/* common: PS1 libgcc functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: GCC 2.7.
void *__builtin_new(unsigned int size)


{










  return reservememadr((char *)0x0,(int)size,0);
}

// cc: GCC 2.7.
void __builtin_vec_delete(void *deleteMe)


{
  purgememadr(deleteMe); return;
}

// cc: GCC 2.7.
void *__builtin_vec_new(unsigned int size)


{










  return reservememadr((char *)0x0,(int)size,0);
}
