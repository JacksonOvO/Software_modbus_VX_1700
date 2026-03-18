/** 
\defgroup bootmode bootmode.c: Bootmode dummy functions
\brief V4.20: File created\n

\version 4.20
\date    15.06.2009
*/

//---------------------------------------------------------------------------------------
/**
\ingroup bootmode    
\file    bootmode.c
\brief Implementation.
*/
//---------------------------------------------------------------------------------------

/*--------------------------------------------------------------------------------------
------    
------    Includes
------ 
--------------------------------------------------------------------------------------*/
#include "ecat_def.h"
#if BOOTSTRAPMODE_SUPPORTED

#define    _BOOTMODE_ 1
#include "bootmode.h"
#undef _BOOTMODE_

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param    State        Current state

 \brief Dummy BL_Start function
*////////////////////////////////////////////////////////////////////////////////////////
void BL_Start( UINT8 State)
{
    #warning "Implement Bootload start"
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param    password    download password

 \brief Dummy BL_StartDownload function
*////////////////////////////////////////////////////////////////////////////////////////
void BL_StartDownload(UINT32 password)
{
#warning "Implement Bootload start download"
}
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param    pData    Data pointer
 \param    Size    Data Length


 \return    FoE error code

 \brief Dummy BL_Data function
*////////////////////////////////////////////////////////////////////////////////////////
UINT16 BL_Data(UINT16 *pData,UINT16 Size)
{
#warning "Implement Bootload Data"
    return 0;
}
#endif //BOOTSTRAPMODE_SUPPORTED
/** @} */
