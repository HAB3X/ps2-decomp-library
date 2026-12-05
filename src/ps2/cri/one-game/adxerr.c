/* adxerr: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against
   a second game. See ps2-one-game-functions.csv. */

// cc: ee-gcc2.9-991111-01 -O2 -g2
void ADXERR_EntryErrFunc(void (*arg0)(void*, char*), void* arg1) {
    adxerr_func = arg0;
    adxerr_obj = arg1;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
static Sint8 adxerr_msg[256] = { 0 }; 
static void (*adxerr_func)(void *obj, const Sint8 *msg);
static void *adxerr_obj;

// 100% matching! 
void ADXERR_EntryErrFunc(void (*func)(), void *obj)
{
    adxerr_func = func; 
    adxerr_obj = obj;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void SVM_SetCbErr(void (*arg0)(void*, s8*), void* arg1);                                   /* extern */

void ADXERR_EntryErrFunc(void (*arg0)(void*, s8*), void* arg1) {
    adxerr_func = arg0;
    adxerr_obj = arg1;
    SVM_SetCbErr(arg0, arg1);
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
void ADXERR_Finish(void) {
    memset(&adxerr_msg, 0, sizeof(adxerr_msg));
    adxerr_func = NULL;
    adxerr_obj = NULL;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
static Sint8 adxerr_msg[256] = { 0 }; 
static void (*adxerr_func)(void *obj, const Sint8 *msg);
static void *adxerr_obj;

// 100% matching!
void ADXERR_Finish(void) 
{
    memset(adxerr_msg, 0, sizeof(adxerr_msg));
    
    adxerr_func = NULL;
    adxerr_obj = NULL;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void* adxerr_func;
char adxerr_msg[0x100];
void* adxerr_obj;

void ADXERR_Finish() {
    memset(&adxerr_msg, 0, sizeof(adxerr_msg));
    adxerr_func = NULL;
    adxerr_obj = NULL;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2
void ADXERR_Init(void) {
    memset(&adxerr_msg, 0, sizeof(adxerr_msg));
    adxerr_func = NULL;
    adxerr_obj = NULL;
}

// cc: ee-gcc2.9-991111-01 -O2 -g2 -G4
extern void (*adxerr_func)(void* err_obj, Char8* err_msg);
extern Char8 adxerr_msg[256];
extern void* adxerr_obj;

// 100% matching!
void ADXERR_Init(void)
{
    memset(adxerr_msg, 0, sizeof(adxerr_msg));
    
    adxerr_func = NULL;
    adxerr_obj = NULL;
}

// cc: ee-gcc2.96 -O2 -G0 -g2
void* adxerr_func;
char adxerr_msg[0x100];
void* adxerr_obj;

void ADXERR_Init(void) {
    memset(&adxerr_msg, 0, sizeof(adxerr_msg));
    adxerr_func = NULL;
    adxerr_obj = NULL;
}
