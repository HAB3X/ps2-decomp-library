/* SLUS_009_21: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: psyq-4.5
void SpuSetKeyOnWithAttr(SpuVoiceAttr *arg0) {
    SpuSetVoiceAttr(arg0);
    SpuSetKey(1, arg0->voice);
}

// cc: psyq-4.5
void func_8011FA6C(s32 *arg0, s32 arg1)
{
  s32 *var_a0;
  s32 var_v0;
  unsigned short new_var;
  var_a0 = arg0;
  var_v0 = arg1 - 1;
  new_var = 4;
  if (arg1 != 0)
  {
    do
    {
      *var_a0 = 0;
      var_v0 -= (new_var = 1);
      var_a0 += new_var;
    }
    while (var_v0 != (-1));
  }
}

// cc: psyq-4.5
void func_8011FE28(s32 *arg0, s32 arg1)
{
  int new_var;
  s32 *var_a0;
  s32 var_v0;
  var_a0 = arg0;
  var_v0 = arg1 - 1;
  new_var = 4;
  if (arg1 != 0)
  {
    do
    {
      *var_a0 = 0;
      new_var = 1;
      var_v0 -= new_var;
      var_a0 += new_var;
    }
    while (var_v0 != (-1));
  }
}

// cc: psyq-4.5
s32 func_80122B40(s16 arg0, s16 arg1)
{
  unsigned int new_var;
  s32 ra_e_0;
  new_var = ((arg1 & 0x7FF) << 1) << 10;
  ra_e_0 = (arg0 & 0x7FF) | 0xE5000000;
  return new_var | ra_e_0;
}

// cc: psyq-4.5
void func_801242C8(s8 *arg0, s8 arg1, s32 arg2) {
    s32 var_v0;
    s8 *var_a0;

    var_a0 = arg0;
    var_v0 = arg2 - 1;
    if (arg2 != 0) {
        do {
            *var_a0 = arg1;
            var_v0 -= 1;
            var_a0 += 1;
        } while (var_v0 != -1);
    }
}

// cc: psyq-4.5
s32 func_801250A0(void)
{
  s32 new_var;
  s32 new_var2;
  new_var2 = CD_init();
  if (new_var2 == 0)
  {
    if (new_var2)
    {
      new_var = CD_initvol();
      return new_var == 0;
    }
    else
    {
      new_var = CD_initvol();
      return new_var == 0;
    }
  }
  return 0;
}

// cc: psyq-4.5
void func_80125104(void) {
    do { DeliverEvent(0xF0000003, 0x40); } while (0);
}

// cc: psyq-4.5
void func_8012512C(void)
{
 do { } while (0);
  DeliverEvent(-0x0FFFFFFD, 0x40);
}

// cc: psyq-4.5
void func_801282B4(void) {
    StCdInterrupt();
}

// cc: psyq-4.5
void func_8012902C(s32 *arg0, s32 *arg1, u32 arg2)
{
  s32 *var_a0;
  int new_var2;
  s32 *var_a1;
  int new_var;
  s32 temp_v0;
  u32 var_v1;
  new_var = (new_var = 4);
  var_a0 = arg0;
  var_a1 = arg1;
  var_v1 = 0;
  if (arg2 != 0)
  {
    do
    {
      new_var2 = 1;
      new_var = new_var2;
      temp_v0 = *var_a1;
      var_a1 += new_var;
      var_v1 += new_var;
      *var_a0 = temp_v0;
      var_a0 += new_var;
    }
    while (var_v1 < arg2);
  }
}

// cc: psyq-4.5
void func_8012E094(void *arg0)
{
  s32 *new_var2;
  void *new_var;
  new_var = arg0;
  *((u8 *) (((u8 *) new_var) + 0x37)) = 0x4D;
  *(((u8 *) arg0) + 0x36) = 6;
  new_var2 = (s32 *) (((u8 *) arg0) + 0x20);
  *((s32 *) (((u8 *) new_var) + 0x2c)) = (s32) (*new_var2);
}

// cc: psyq-4.5
void func_8012E2E4(void *arg0)
{
  *((u8 *) (((u8 *) arg0) + 0x37)) = 0x45;
  *((s32 *) (((u8 *) arg0) + 0x2c)) = 0;
  *(((u8 *) arg0) + 0x36) = 0;
}

// cc: psyq-4.5
void func_8012E2F8(void *arg0, char arg1)
{
  *((u8 *) (((u8 *) arg0) + 0x37)) = 0x4C;
  *((s32 *) (((u8 *) arg0) + 0x2c)) = (u32) (arg0 + 0x24);
  if (1)
  {
    *(((u8 *) arg0) + 0x24) = arg1;
    *(((u8 *) arg0) + 0x36) = 1;
  }
}

// cc: psyq-4.5
void func_8012E318(void *arg0, s8 arg1)
{
  *((u8 *) (((u8 *) arg0) + 0x37)) = 0x46;
  *((s32 *) (((u8 *) arg0) + 0x2c)) = (u32) (arg0 + 0x24);
  *(((u8 *) arg0) + 0x24) = arg1;
  *(((u8 *) arg0) + 0x36) = 1;
}

// cc: psyq-4.5
void func_8012E338(void *arg0, s8 arg1)
{
  u8 *new_var;
  new_var = (s32 *) (((u8 *) arg0) + 0x24);
  *((u8 *) (((u8 *) arg0) + 0x37)) = 0x47;
  *((s32 *) (((u8 *) arg0) + 0x2c)) = (u32) (arg0 + 0x24);
  *new_var = arg1;
  new_var = ((u8 *) arg0) + 0x36;
  *new_var = 1;
}

// cc: psyq-4.5
void func_8012E358(void *arg0)
{
  *((u8 *) (((u8 *) arg0) + 0x37)) = 0x4B;
  *((s32 *) (((u8 *) arg0) + 0x2c)) = 0;
  *(((u8 *) arg0) + 0x36) = 0;
}
