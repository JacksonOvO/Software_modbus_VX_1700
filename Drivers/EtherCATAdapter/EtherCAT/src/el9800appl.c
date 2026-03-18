/** 
\defgroup el9800 el9800.c: EL9800 specific process data functions
\brief V4.30 : create file 


\version 4.30
\date    13.11.2009
*/

//---------------------------------------------------------------------------------------
/**
\ingroup el9800appl
\file el9800appl.c
\brief Implementation.
*/
//---------------------------------------------------------------------------------------

/*-----------------------------------------------------------------------------------------
------    
------    Includes
------ 
-----------------------------------------------------------------------------------------*/
#include "ecat_def.h"

#if EL9800_APPLICATION

#include "objdef.h"
#include "ecatslv.h"

#include "el9800hw.h"
    
#define _EVALBOARD_
#include "el9800appl.h"
#undef _EVALBOARD_


void EL9800_Application(void)
{
#if _PIC18    
    UINT16 analogValue;
#endif
    LED_1                       = sDOOutputs.bLED1;
    LED_2                       = sDOOutputs.bLED2;
    LED_3                        = sDOOutputs.bLED3;
    LED_4                        = sDOOutputs.bLED4;
#if _PIC24
    LED_5                        = sDOOutputs.bLED5;
    LED_7                        = sDOOutputs.bLED7;
    LED_6                        = sDOOutputs.bLED6;
    LED_8                        = sDOOutputs.bLED8;
#endif


     sDIInputs.bSwitch1 = SWITCH_1;
    sDIInputs.bSwitch2    = SWITCH_2;
    sDIInputs.bSwitch3    = SWITCH_3;
    sDIInputs.bSwitch4    = SWITCH_4;
#if _PIC24
    sDIInputs.bSwitch5    = SWITCH_5;
    sDIInputs.bSwitch6    = SWITCH_6;
    sDIInputs.bSwitch7    = SWITCH_7;
    sDIInputs.bSwitch8    = SWITCH_8;
#endif

    /* start the conversion of the A/D converter */

#if _PIC24
AD1CON1bits.SAMP = 0; // start Converting
while (!AD1CON1bits.DONE);// conversion done?
sAIInputs.i16Analoginput = ADC1BUF0; // yes then get ADC value
#else
    GODONE=1;
    while(GODONE);

    /* store the analog value */
    ((UINT8 *) &analogValue)[0] = ADRESL;
    ((UINT8 *) &analogValue)[1] = ADRESH;

    sAIInputs.i16Analoginput = analogValue;
#endif

    /* we toggle the TxPDO Toggle after updating the data of the corresponding TxPDO */
    sAIInputs.bTxPDOToggle ^= 1;

    /* we simulate a problem of the analog input, if the Switch4 is on in this example,
       in this case the TxPDO State has to set to indicate the problem to the master */
    if ( sDIInputs.bSwitch4 )
        sAIInputs.bTxPDOState = 1;
    else
        sAIInputs.bTxPDOState = 0;
}
#endif //#if EL9800_APPLICATION

/** @} */
