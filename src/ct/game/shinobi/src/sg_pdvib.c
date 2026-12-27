// sg_pdvib.c -- the rumble of the controller, with the functions of the arcade board's library

#include "common.h"

/*
================
pdVibIsReady

TRUE if the first controller is one that can rumble (a DUALSHOCK 2). The port is ignored.
================
*/
Sint32 pdVibIsReady(Uint32 port)
{
    sInput *pPad = Inp_GetDevice(0, 0);                     // our name

    return pPad->type == 7;
}

/*
================
pdVibSetStopTime

Only stops the motors.
================
*/
Sint32 pdVibSetStopTime(Uint32 port, Uint8 *unit, Uint8 *time, Uint32 num)
{
    sInput *pPad = Inp_GetDevice(0, 0);                     // our name

    Inp_PadSetMotors(pPad, 0, 0);
    return 1;
}

/*
================
pdVibStart

Lets the first controller rumble. A power is -7 to 7; the sign, which way the arcade board's motor turned first, makes no difference here.
================
*/
Sint32 pdVibStart(Uint32 port, PDS_VIBPARAM *param, Uint32 numunits)
{
    sInput *pPad;
    s32 motor1;

    pPad = Inp_GetDevice(0, 0);
    if (!pPad) {
        return -3;
    }

    motor1 = param->power * 36;
    if (motor1 < 0) {
        motor1 = -motor1;
    }
    Inp_PadSetMotors(pPad, 0, motor1);
    return 0;
}
