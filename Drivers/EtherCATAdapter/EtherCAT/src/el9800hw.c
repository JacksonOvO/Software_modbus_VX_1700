/** 
\defgroup el9800hw el9800hw.c: EL9800 hardware abstraction
\brief Hardware access implementation for EL9800 onboard PIC18/PIC24 connected via SPI to ESC\n
\brief Changes to version V4.30:\n
\brief V4.40 : File renamed from spihw.c to el9800hw.c
\brief Changes to version V4.20:\n
\brief V4.30 ESM: if mailbox Syncmanger is disabled and bMbxRunning is true the SyncManger settings need to be revalidate  
\brief V4.30 EL9800: EL9800_x hardware initialization is moved to el9800.c
\brief V4.30 SYNC: change synchronisation control function. Add usage of 0x1C32:12 [SM missed counter]. 
\brief Calculate bus cycle time (0x1C32:02 ; 0x1C33:02) CalcSMCycleTime()
\brief V4.30 PDO: rename PDO specific functions (COE_xxMapping -> PDO_xxMapping and COE_Application -> ECAT_Application)
\brief V4.30 ESC: change requested address in GetInterruptRegister() to prevent acknowledge events. 
\brief (e.g. reading an SM config register acknowledge SM change event)
\brief GENERIC: renamed several variables to indentify used SPI if multiple interfaces are available
\brief V4.20 MBX 1: Add Mailbox queue support
\brief V4.20 SPI 1: include SPI RxBuffer dummy read
\brief V4.20 DC 1: Add Sync0 Handling
\brief V4.20 PIC24: Add EL9800_4 (PIC24) required source code
\brief V4.08 ECAT 3: The AlStatusCode is changed as parameter of the function AL_ControlInd\n
\brief Changes to version V4.02:\n
\brief V4.03 SPI 1: In ISR_GetInterruptRegister the NOP-command should be used.\n
\brief Changes to version V4.01:\n
\brief V4.02 SPI 1: In HW_OutputMapping the variable u16OldTimer shall not be set,
\brief              otherwise the watchdog might exceed too early.\n
\brief Changes to version V4.00:\n
\brief V4.01 SPI 1: DI and DO were changed (DI is now an input for the uC, DO is now an output for the uC)\n
\brief V4.01 SPI 2: The SPI has to operate with Late-Sample = FALSE on the Eva-Board\n
\brief Changes to version V3.20:\n
\brief V4.00 ECAT 1: The handling of the Sync Manager Parameter was included according to
\brief               the EtherCAT Guidelines and Protocol Enhancements Specification\n
\brief V4.00 APPL 1: The watchdog checking should be done by a microcontroller
\brief                  timer because the watchdog trigger of the ESC will be reset too
\brief                  if only a part of the sync manager data is written\n
\brief V4.00 APPL 4: The EEPROM access through the ESC is added\n 


\version 4.40
\date    22.11.2010
*/

//---------------------------------------------------------------------------------------
/**
\ingroup el9800hw    
\file    el9800hw.c
\brief Implementation.
*/

//---------------------------------------------------------------------------------------
/**
\addtogroup el9800hw    
@{
*/
//---------------------------------------------------------------------------------------

/*--------------------------------------------------------------------------------------
------    
------    Includes
------ 
--------------------------------------------------------------------------------------*/
#include "ecat_def.h"

#include "ecatslv.h"


#include "el9800hw.h"

#include "mailbox.h"
#include "ecatappl.h"
#include "esc.h"
//#include "stm32f2xx_gpio.h"
//#include "stm32f2xx_spi.h"
//#include "misc.h"
//#include "os.h"
/** @} */

/*--------------------------------------------------------------------------------------
------    
------    internal Types and Defines
------    
--------------------------------------------------------------------------------------*/

typedef    union STRUCT_PACKED
{
    unsigned short    Word;
    unsigned char    Byte[2];
} UBYTETOWORD;

uint8_t SPIBUFF;
uint8_t ET_SPI_RXBUF[3]={0};
uint8_t ET_SPI_TXBUF[3]={0};


typedef union
{
    uint32_t Val;
    uint16_t w[2];
    uint8_t  v[4];
    struct
    {
        uint16_t LW;
        uint16_t HW;
    } word;
    struct
    {
        uint8_t LB;
        uint8_t HB;
        uint8_t UB;
        uint8_t MB;
    } byte;
} UINT32_UNION;


#define Bank1_SRAM1_ADDR_SEC    ((uint32_t)0x60000000) 
#define LAN9252_BASE_ADDR        Bank1_SRAM1_ADDR_SEC


#define ADDR_ECAT_BYTE_TEST   			 0x064
/*包含了需要操作的数据*/
#define ADDR_ECAT_CSR_DATA   			 0x300
/*包含了需要操作的寄存器地址，长度*/
#define ADDR_ECAT_CSR_CMD     			 0x304
/*包含了读RAM的地址和长度*/
#define ADDR_ECAT_PRAM_RD_ADDR_LEN  	 0x308
/*包含了读RAM的命令*/
#define ADDR_ECAT_PRAM_RD_CMD  			 0x30C
/*包含了写RAM的地址和长度*/
#define ADDR_ECAT_PRAM_WR_ADDR_LEN  	 0x310
/*包含了写RAM的命令*/
#define ADDR_ECAT_PRAM_WR_CMD  			 0x314


//#define INIT_ECAT_TIMER         { u8IsEnableECATTimer = 1; u16ECATTimer=0;}


 UINT32 FSMCReadDWord(UINT16 Address );
static void FSMCWriteDWord(UINT16 Address,UINT32 Value );
void Lan9252WriteRegister( UINT8 *WriteBuffer, UINT16 Address, UINT8 Count);
void Lan9252ReadRegister(UINT8 *ReadBuffer, UINT16 Address, UINT8 Count);

static void Lan9252WritePDRamRegister(UINT8 *WriteBuffer, UINT16 Address, UINT16 Count);
static void Lan9252ReadPDRamRegister(UINT8 *ReadBuffer, UINT16 Address, UINT16 Count);


/*-----------------------------------------------------------------------------------------
------  
------    SPI defines/macros
------    
-----------------------------------------------------------------------------------------*/
#define SPI1_BUF        (SPI1->DR)
#define WAIT_SPI_IF     (SPI1->SR & SPI_I2S_FLAG_TXE)
#define SPI1_IF                (SPI1->SR )//(SPI1->SR = (uint16_t)~SPI_I2S_FLAG_TXE)            
#define RESERVED_MASK_ET1100           (uint32_t)0x0F7D0F7D  

//static uint8_t  IsEppromLoaded(void);

#define AL_EVENT_REQUEST_REGISTER_0       0x0220
#define AL_EVENT_REQUEST_REGISTER_1       0x0221
#define AL_EVENT_REQUEST_REGISTER_LENGTH      1


GPIO_InitTypeDef GPIO_InitOutStructure = {DATA_PIN,GPIO_Mode_OUT,GPIO_Speed_100MHz,GPIO_OType_PP,GPIO_PuPd_NOPULL};
GPIO_InitTypeDef GPIO_InitInStructure = {DATA_PIN,GPIO_Mode_IN,GPIO_Speed_100MHz,GPIO_OType_PP,GPIO_PuPd_NOPULL};

#define DATA_BUS_OUTPUT_MODER   (0x00005555)
#define DATA_BUS_INPUT_MODER   (0x00000000)
//static uint8_t  IsEppromLoaded(void);

/*-----------------------------------------------------------------------------------------
------  
------    Hardware timer 
------    
-----------------------------------------------------------------------------------------*/
 
/*-----------------------------------------------------------------------------------------
------  
------    Configuration Bits
------    
-----------------------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------------------
------  
------    LED defines
------    
-----------------------------------------------------------------------------------------*/
 
/*--------------------------------------------------------------------------------------
------    
------    internal Variables
------    
--------------------------------------------------------------------------------------*/
UALEVENT        EscALEvent;            //contains the content of the ALEvent register (0x220), this variable is updated on each Access to the Esc
UINT16            nAlEventMask;        //current ALEventMask (content of register 0x204:0x205)
TSYNCMAN        TmpSyncMan;            

/*--------------------------------------------------------------------------------------
------  
------    internal functions
------    
--------------------------------------------------------------------------------------*/

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \brief  The function operates a SPI access without addressing. 
 
        The first two bytes of an access to the EtherCAT ASIC always deliver the AL_Event register (0x220).
        It will be saved in the global "EscALEvent"
*////////////////////////////////////////////////////////////////////////////////////////
static void GetInterruptRegister(void)
{
      HW_EscRead(&EscALEvent.Byte[0],AL_EVENT_REQUEST_REGISTER_0,AL_EVENT_REQUEST_REGISTER_LENGTH);      
      HW_EscRead(&EscALEvent.Byte[1],AL_EVENT_REQUEST_REGISTER_1,AL_EVENT_REQUEST_REGISTER_LENGTH); 
}
/*******************************************************************************
  Function:
    void HW_ResetALEventMask(UINT16 intMask)

  Summary:
    This function makes an logical and with the AL Event Mask register (0x204)

  Description:
    Input param: intMask - interrupt mask (disabled interrupt shall be zero)
  *****************************************************************************/

void HW_ResetALEventMask(UINT16 intMask)
{
    UINT16 mask;

    HW_EscReadWord(mask, ESC_AL_EVENTMASK_OFFSET);

    mask &= intMask;
    HW_EscWriteWord(mask, ESC_AL_EVENTMASK_OFFSET);
    HW_EscReadWord(nAlEventMask, ESC_AL_EVENTMASK_OFFSET);
}


/*******************************************************************************
  Function:
    void HW_SetALEventMask(UINT16 intMask)

  Summary:
    This function makes an logical or with the AL Event Mask register (0x204)

  Description:
    Input param: intMask - interrupt mask (disabled interrupt shall be zero)
  *****************************************************************************/

void HW_SetALEventMask(UINT16 intMask)
{
    UINT16 mask;

    HW_EscReadWord(mask, ESC_AL_EVENTMASK_OFFSET);

    mask |= intMask;
    HW_EscWriteWord(mask, ESC_AL_EVENTMASK_OFFSET);
    HW_EscReadWord(nAlEventMask, ESC_AL_EVENTMASK_OFFSET);
}

#if 0
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \brief  The function operates a SPI access without addressing. 
        Shall be implemented if interrups are supported else this function is equl to "GetInterruptRegsiter()"
 
        The first two bytes of an access to the EtherCAT ASIC always deliver the AL_Event register (0x220).
        It will be saved in the global "EscALEvent"
*////////////////////////////////////////////////////////////////////////////////////////
void ISR_GetInterruptRegister(void)
{ 
    
    GPIO_SetBits(GPIOA, GPIO_Pin_4);
    
    CPU_TS   ts = 0;
    OS_ERR   Rerr;
    GPIO_ResetBits(GPIOA, GPIO_Pin_4);

    DMA_Cmd(DMA2_Stream0, DISABLE);
    DMA_Cmd(DMA2_Stream3, DISABLE);
    DMA_SetCurrDataCounter(DMA2_Stream3,2);
    DMA_SetCurrDataCounter(DMA2_Stream0,2);

    ET_SPI_TXBUF[0] = 0;
    ET_SPI_TXBUF[1] = 0;

    GPIO_ResetBits(GPIOA, GPIO_Pin_4);

    DMA_Cmd(DMA2_Stream0, ENABLE);
    DMA_Cmd(DMA2_Stream3, ENABLE);
    

    (void)OSSemPend (&semET1100DriverRx,
                  1000,
                   OS_OPT_PEND_BLOCKING,
                   &ts,
                   &Rerr);
    GPIO_SetBits(GPIOA, GPIO_Pin_4);
           
    /* �ж��Ƿ�ȵ��ź���*/
    if (OS_ERR_NONE != Rerr)
    {
       return;
    }

    EscALEvent.Byte[0] = ET_SPI_RXBUF[0];
    EscALEvent.Byte[1] = ET_SPI_RXBUF[1];

    GPIO_SetBits(GPIOA, GPIO_Pin_4);
}
 //#else #if !INTERRUPTS_SUPPORTED
#endif
/*--------------------------------------------------------------------------------------
------  
------    exported hardware access functions
------    
--------------------------------------------------------------------------------------*/


/////////////////////////////////////////////////////////////////////////////////////////
/**
\return     0 if initialization was successful 

 \brief    This function intializes the Process Data Interface (PDI) and the host controller.
*////////////////////////////////////////////////////////////////////////////////////////
UINT8 HW_Init(void)
{
    UINT8 i;
    UINT16 intMask;
	
    UINT32 data;
    //while(0 == IsEppromLoaded());
 /* 省去地址值判断可能不需要*/
    do
    {
                 
        data = 0;
		data = FSMCReadDWord(ADDR_ECAT_BYTE_TEST);
//		intMask = 0x93;
//		FSMCWriteDWord(0x300,0x5a5aa5a5);
//        
//        HW_EscReadWord(intMask, ESC_AL_EVENTMASK_OFFSET);
                          
                
    } while (data != 0x87654321);

    /* 关闭SPI读写测试*/
//    do
//    {
//        intMask = 0x96;
///*ECATCHANGE_START(V4.40) HW0*/
//        HW_EscWriteWord(intMask, ESC_AL_EVENTMASK_OFFSET);
//        intMask = 0;
//        HW_EscReadWord(intMask, ESC_AL_EVENTMASK_OFFSET);
///*ECATCHANGE_START(V4.40) HW0*/
//    } while (intMask != 0x96);

/* 
*添加by lv 增加station slias 判断对地址进行判断
*/
    data = 1;

    FSMCWriteDWord(0x103, data);
    
    
  /******************************************************************************/
  
    /* 关闭没有使用到的中断*/
    
    //IRQ enable,IRQ polarity, IRQ buffer type in Interrupt Configuration register.
    //Wrte 0x54 - 0x00000111    
//    data = 0x00000111;
//
//    FSMCWriteDWord(0x54, data);
//
//	
//    //Write in Interrupt Enable register -->  使能Ethercat中断
//    //Write 0x5c - 0x00000001
//    data = 0x00000001;
//    FSMCWriteDWord(0x5C, data);
//
//	//Read Interrupt Status register
//	//Read 0x58.
//
//	data = FSMCReadDWord(0x58);

         /* 关闭没有使用到的中断*/
#ifdef DC_SUPPORTED
		//INIT_SYNC0_INT
	
	 //   INIT_SYNC1_INT
	
		//ENABLE_SYNC0_INT;
	//	  ENABLE_SYNC1_INT;
#endif
		//INIT_ECAT_TIMER;
		//START_ECAT_TIMER;
	
		//INIT_ESC_INT;


    HW_ResetALEventMask(0);

    /* disable all Sync Manager channels */
    for (i = 0; i < MAX_NO_OF_SYNC_MAN; i++)
        HW_DisableSyncManChannel(i);

    return 0;
}


/////////////////////////////////////////////////////////////////////////////////////////
/**
 \brief    This function shall be implemented if hardware resources need to be release 
        when the sample application stops
*////////////////////////////////////////////////////////////////////////////////////////
void HW_Release(void)
{

}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \return    first two Bytes of ALEvent register (0x220)

 \brief  This function gets the current content of ALEvent register
*////////////////////////////////////////////////////////////////////////////////////////
UINT16 HW_GetALEventRegister(void)
{
    GetInterruptRegister();

    return EscALEvent.Word[0];
}

#if LEDS_SUPPORTED
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param RunLed            desired EtherCAT Run led state
 \param ErrLed            desired EtherCAT Error led state

  \brief    This function updates the EtherCAT run and error led
*////////////////////////////////////////////////////////////////////////////////////////
void HW_SetLed(UINT8 RunLed,UINT8 ErrLed)
{

}
#endif //#if LEDS_SUPPORTED
/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param pData        Pointer to a byte array which holds data to write or saves read data.
 \param Address     EtherCAT ASIC address ( upper limit is 0x1FFF )    for access.
 \param Len            Access size in Bytes.

 \brief  This function operates the SPI read access to the EtherCAT ASIC.
*////////////////////////////////////////////////////////////////////////////////////////
void HW_EscRead( UINT8 *pData, UINT16 Address, UINT16 Len )
{   
    UINT16 i;
    UINT8 *pTmpData = (UINT8 *)pData;

    /* loop for all bytes to be read */
    while ( Len > 0 )
    {

        i= (Len > 4) ? 4 : Len;

        if(Address & 01)
        {
           i=1;
        }
        else if (Address & 02)
        {
           i= (i&1) ? 1:2;
        }
        else if (i == 03)
        {
            i=1;
        }

        //DISABLE_AL_EVENT_INT;
		//u8StartLan9252ReadRegister++;
		Lan9252ReadRegister(pTmpData,Address,i);
	//	u8StartLan9252ReadRegister--;
      
        //ENABLE_AL_EVENT_INT;

        Len -= i;
        pTmpData += i;
        Address += i;
    }

}
/////////////////////////////////////////////////////////////////////////////////////////
/*******************************************************************************
  Function:
    void HW_EscWrite( MEM_ADDR *pData, UINT16 Address, UINT16 Len )

  Summary:
    This function operates the SPI write access to the EtherCAT ASIC.

  Description:
    Input param:
    pData          - Pointer to a byte array which holds data to write or saves write data.
    param Address  - EtherCAT ASIC address ( upper limit is 0x1FFF ) for access.
    param Len      - Access size in Bytes.
  *****************************************************************************/

void HW_EscWrite( MEM_ADDR *pData, UINT16 Address, UINT16 Len )
{

    UINT16 i;
    UINT8 *pTmpData = (UINT8 *)pData;

    /* loop for all bytes to be written */
    while ( Len )
    {

        i= (Len>4) ? 4:Len;

        if(Address & 01)
        {
           i=1;
        }
        else if (Address & 02)
        {
           i= (i&1) ? 1:2;
        }
        else if (i == 03)
        {
            i=1;
        }
	//��ʹ���жϴ��������������
        //DISABLE_AL_EVENT_INT;
       
        /* start transmission */
        Lan9252WriteRegister(pTmpData, Address, i);

        //ENABLE_AL_EVENT_INT;
   
        /* next address */
        Len -= i;
        pTmpData += i;
        Address += i;

    }

}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     channel        Sync Manager channel

 \brief    This function disables a Sync Manager channel
*////////////////////////////////////////////////////////////////////////////////////////

void HW_DisableSyncManChannel(UINT8 channel)
{
    UINT8 value = 1;
    /* HBu 13.02.06: the offset of the Sync manager settings had to be added */ 
/*ECATCHANGE_START(V4.40) HW0*/
    HW_EscWriteByte(value, ESC_ADDR_SYNCMAN+sizeof(TSYNCMAN)*channel+ESC_OFFS_SMSETTINGS+ESC_OFFS_PDIDISABLE);
/*ECATCHANGE_END(V4.40) HW0*/
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param     channel        Sync Manager channel

 \brief    This function enables a Sync Manager channel
*////////////////////////////////////////////////////////////////////////////////////////

void HW_EnableSyncManChannel(UINT8 channel)
{
    UINT8 value = 0;
    /* HBu 13.02.06: the offset of the Sync manager settings had to be added */ 
/*ECATCHANGE_START(V4.40) HW0*/
    HW_EscWriteByte(value, ESC_ADDR_SYNCMAN+sizeof(TSYNCMAN)*channel+ESC_OFFS_SMSETTINGS+ESC_OFFS_PDIDISABLE);
/*ECATCHANGE_END(V4.40) HW0*/
}

/////////////////////////////////////////////////////////////////////////////////////////
/**
 \param channel    requested Sync Manger channel information

 \return    Pointer to the SYNC Manager channel description

 \brief  This function is called to read the SYNC Manager channel descriptions of the 
             process data SYNC Managers.
*////////////////////////////////////////////////////////////////////////////////////////

TSYNCMAN * HW_GetSyncMan(UINT8 channel)
{
    // get a temporary structure of the Sync Manager:
    HW_EscRead( (UINT8 *) &TmpSyncMan, ESC_ADDR_SYNCMAN + (channel * sizeof(TSYNCMAN)), sizeof(TSYNCMAN) );
#if MOTOROLA_FORMAT
    TmpSyncMan.PhysicalStartAddress = SWAPWORD(TmpSyncMan.PhysicalStartAddress);
    TmpSyncMan.Length = SWAPWORD(TmpSyncMan.Length);
#endif

    return &TmpSyncMan;
}

#if 0 //LAN9252���ṩEEPROM LOAD�ܽ�
/** @} */
/******************************************************************
*��������:
*��������:
*�������:
*�������:
*����ֵ:
*����˵��:
*�޸�����    �汾��   �޸���    �޸�����
*---------------------------------------------------
*2014/12/24                              panyong we033
******************************************************************/
static uint8_t  IsEppromLoaded(void)
{
    if(GPIO_ReadInputDataBit(ET1100_ROM_LOADED_GPIO,ET1100_ROM_LOADED_PIN) == Bit_RESET)
    {
        return 0;
    }
    else
    {
        return 1;
    }
}
#endif
//
//
//
//  ���·�װ��д�ӿ�
//
//


UINT32 FSMCReadDWord(UINT16 Address )
{
	UINT32_UNION u32Temp_u = {0};
	u32Temp_u.w[0] = *((volatile uint16_t *)(LAN9252_BASE_ADDR+ Address));
	u32Temp_u.w[1] = *((volatile uint16_t *)(LAN9252_BASE_ADDR+ Address+2));
	return u32Temp_u.Val;

}


void FSMCWriteDWord(UINT16 Address,UINT32 u32Value )
{
	UINT32_UNION* p32Temp = (UINT32_UNION*)&u32Value;
	*((volatile UINT16 *)(LAN9252_BASE_ADDR+ Address)) = p32Temp->w[0];
	*((volatile UINT16 *)(LAN9252_BASE_ADDR+ Address+2)) = p32Temp->w[1];

}

/*用于读寄存器接口*/
void Lan9252ReadRegister(UINT8 *ReadBuffer, UINT16 Address, UINT8 Count)
{
    UINT32_UNION u32Temp_u = {0};
    UINT8 i = 0;

    u32Temp_u.w[0] = Address;
    u32Temp_u.v[2] = Count;
    u32Temp_u.v[3] = 0xC0;
#ifdef HBI_INDEXED_MODE
    FSMCWriteDWord(0,ADDR_ECAT_CSR_CMD);
    FSMCWriteDWord(4,u32Temp_u.Val);
#else
    FSMCWriteDWord(ADDR_ECAT_CSR_CMD, u32Temp_u.Val);
#endif

    do
    {
#ifdef HBI_INDEXED_MODE
        u32Temp_u.Val = FSMCReadDWord(4);
#else
        u32Temp_u.Val = FSMCReadDWord(ADDR_ECAT_CSR_CMD);
#endif
    }while(u32Temp_u.v[3] &0x80);

#ifdef HBI_INDEXED_MODE
    FSMCWriteDWord(0,ADDR_ECAT_CSR_DATA);
    u32Temp_u.Val = FSMCReadDWord(4);
#else
    u32Temp_u.Val = FSMCReadDWord(ADDR_ECAT_CSR_DATA);
#endif
    
     for(i=0;i<Count;i++)
         ReadBuffer[i] = u32Temp_u.v[i];
	
    return;
}
/*用于写寄存器接口*/
void Lan9252WriteRegister( UINT8 *WriteBuffer, UINT16 Address, UINT8 Count)
{
    UINT32_UNION u32Temp_u = {0};
    UINT8 i = 0;


    for(i=0;i<Count;i++)
         u32Temp_u.v[i] = WriteBuffer[i];

#ifdef HBI_INDEXED_MODE
    FSMCWriteDWord(0,ADDR_ECAT_CSR_DATA);
    FSMCWriteDWord(4,u32Temp_u.Val);
#else
    FSMCWriteDWord(ADDR_ECAT_CSR_DATA, u32Temp_u.Val);
#endif

    u32Temp_u.w[0] = Address;
    u32Temp_u.v[2] = Count;
    u32Temp_u.v[3] = 0x80;

#ifdef HBI_INDEXED_MODE
    FSMCWriteDWord(0,ADDR_ECAT_CSR_CMD);
    FSMCWriteDWord(4,u32Temp_u.Val);
#else
    FSMCWriteDWord(ADDR_ECAT_CSR_CMD, u32Temp_u.Val);
#endif

    do
    {

#ifdef HBI_INDEXED_MODE
        u32Temp_u.Val = FSMCReadDWord(4);
#else
        u32Temp_u.Val = FSMCReadDWord(ADDR_ECAT_CSR_CMD);
#endif
    }while(u32Temp_u.v[3] &0x80);
	
    return;
}


void HW_EscReadIsr_PDO( MEM_ADDR *pData, UINT16 Address, UINT16 Len )
{
	/* send the address and command to the ESC */

	/* loop for all bytes to be read */

	Lan9252ReadPDRamRegister((UINT8 *)pData, Address,Len);

}

void HW_EscWriteIsr_PDO( MEM_ADDR *pData, UINT16 Address, UINT16 Len )
{
	Lan9252WritePDRamRegister((UINT8 *)pData, Address, Len);

}


void Lan9252ReadPDRamRegister(UINT8 *ReadBuffer, UINT16 Address, UINT16 Count)
{
    UINT32_UNION u32Temp_u = {0};
    UINT8 i = 0,nlength, nBytePosition;

    /*Reset/Abort any previous commands.*/
    u32Temp_u.Val = 0x40000000;                                                 /*TODO:replace with #defines*/

    
#ifdef HBI_INDEXED_MODE
    /*Set index register 8 for 0x30c.*/
    FSMCWriteDWord(0x08,ADDR_ECAT_PRAM_RD_CMD);
    FSMCWriteDWord(0x0C,u32Temp_u.Val);
#else
    FSMCWriteDWord(ADDR_ECAT_PRAM_RD_CMD, u32Temp_u.Val);
#endif

    /*The host should not modify this field unless the PRAM Read Busy
    (PRAM_READ_BUSY) bit is a 0.*/
    do
    {

#ifdef HBI_INDEXED_MODE
      //  FSMCWriteDWord(0,ADDR_ECAT_PRAM_RD_CMD);
        u32Temp_u.Val = FSMCReadDWord(0x0C);
#else
        u32Temp_u.Val = FSMCReadDWord(ADDR_ECAT_PRAM_RD_CMD);
#endif
    }while((u32Temp_u.v[3] &0x80));

    /*Write address and length in the EtherCAT Process RAM Read Address and
     * Length Register (ECAT_PRAM_RD_ADDR_LEN)*/
    u32Temp_u.w[0] = Address;
    u32Temp_u.w[1] = Count;

    

#ifdef HBI_INDEXED_MODE
    /*Set index register 0x10 for 0x308*/
    FSMCWriteDWord(0x10,ADDR_ECAT_PRAM_RD_ADDR_LEN);
    FSMCWriteDWord(0x14,u32Temp_u.Val);
#else
    FSMCWriteDWord(ADDR_ECAT_PRAM_RD_ADDR_LEN, u32Temp_u.Val);
#endif

    u32Temp_u.Val = FSMCReadDWord(0x14);
    /*Set PRAM Read Busy (PRAM_READ_BUSY) bit(-EtherCAT Process RAM Read Command Register)
     *  to start read operatrion*/

    u32Temp_u.Val = 0x80000000; /*TODO:replace with #defines*/
  
#ifdef HBI_INDEXED_MODE
   // FSMCWriteDWord(0,ADDR_ECAT_PRAM_RD_CMD);
    FSMCWriteDWord(0x0C,u32Temp_u.Val);
#else
    FSMCWriteDWord(ADDR_ECAT_PRAM_RD_CMD, u32Temp_u.Val);
#endif

    /*Read PRAM Read Data Available (PRAM_READ_AVAIL) bit is set*/
    do
    {
#ifdef HBI_INDEXED_MODE
        u32Temp_u.Val = FSMCReadDWord(0x0C);
#else
        u32Temp_u.Val = FSMCReadDWord(ADDR_ECAT_PRAM_RD_CMD);
#endif
    }while(!(u32Temp_u.v[0] &0x01));


    /*Read data register(FIFO) */
#ifdef HBI_INDEXED_MODE
    /*Set index register 0 for Read FIFO register 0*/
    FSMCWriteDWord(0,0x0);
#endif

    /*Fifo registers are aliased address. In indexed it will read indexed data reg 0x04, but it will point to reg 0
     In other modes read 0x04 FIFO register since all registers are aliased*/

    /*get the byte lenth for first read*/
    u32Temp_u.Val = FSMCReadDWord(4);
    nBytePosition = (Address & 0x03);
    nlength = (4-nBytePosition) > Count ? Count:(4-nBytePosition);
    memcpy(ReadBuffer ,&u32Temp_u.v[nBytePosition],nlength);
    Count-=nlength;
    i=nlength;
    
    while(Count)
    {
        u32Temp_u.Val = FSMCReadDWord(4);
       
        nlength = Count > 4 ? 4: Count;
        memcpy((ReadBuffer+i) ,&u32Temp_u,nlength);

        i+=nlength;
        Count-=nlength;
    }
   
    return;
}


void Lan9252WritePDRamRegister(UINT8 *WriteBuffer, UINT16 Address, UINT16 Count)
{
    UINT32_UNION u32Temp_u = {0};
    UINT8 i = 0,nlength, nBytePosition,nWrtSpcAvlCount;

    /*Reset or Abort any previous commands.*/
    u32Temp_u.Val = 0x40000000;                                                 /*TODO:replace with #defines*/

    FSMCWriteDWord(ADDR_ECAT_PRAM_WR_CMD, u32Temp_u.Val);
	

    /*Make sure there is no previous write is pending
    (PRAM Write Busy) bit is a 0 */
    do
    {
        u32Temp_u.Val = FSMCReadDWord(ADDR_ECAT_PRAM_WR_CMD);

    }while((u32Temp_u.v[3] &0x80));
    
    /*Write Address and Length Register (ECAT_PRAM_WR_ADDR_LEN) with the
    starting byte address and length)*/
    u32Temp_u.w[0] = Address;
    u32Temp_u.w[1] = Count;

    FSMCWriteDWord(ADDR_ECAT_PRAM_WR_ADDR_LEN, u32Temp_u.Val);


    /*write to the EtherCAT Process RAM Write Command Register (ECAT_PRAM_WR_CMD) with the  PRAM Write Busy
    (PRAM_WRITE_BUSY) bit set*/

    u32Temp_u.Val = 0x80000000; /*TODO:replace with #defines*/

    FSMCWriteDWord(ADDR_ECAT_PRAM_WR_CMD, u32Temp_u.Val);


    /*Read PRAM write Data Available (PRAM_READ_AVAIL) bit is set*/
    do
    {
        u32Temp_u.Val = FSMCReadDWord(ADDR_ECAT_PRAM_WR_CMD);
    }while(!(u32Temp_u.v[0] &0x01));

    /*Check write data available count 可写数据的长度*/
    nWrtSpcAvlCount = u32Temp_u.v[1];

    /*Write data to Write FIFO) */ 
    /*get the byte lenth for first read*/
    nBytePosition = (Address & 0x03);

    nlength = (4-nBytePosition) > Count ? Count:(4-nBytePosition);

    u32Temp_u.Val = 0;
    memcpy(&u32Temp_u.v[nBytePosition],WriteBuffer, nlength);

    FSMCWriteDWord(0x20,u32Temp_u.Val);

    Count-=nlength;
    i=nlength;
    nWrtSpcAvlCount--;

    while(Count)
    {
		/*这里可以屏蔽，结果测试LAN2952和EtherCATCore接口FIFO的操作速度快于我们MCU与这个接口操作的速度，所以FIFO不可能被填满，统一读也不需要判断FIFO的有效长度了*/
#if 0
                                                                                /*TODO: Check this code is needed.*/
        while(0 == nWrtSpcAvlCount)
        {
            /*Wait till space is available*/
            do
            {

                u32Temp_u.Val = FSMCReadDWord(ADDR_ECAT_PRAM_WR_CMD);

            }while(!(u32Temp_u.v[0] &0x01));

            /*Check write data available count*/
            nWrtSpcAvlCount = u32Temp_u.v[1];

        }
#endif
               
        nlength = Count > 4 ? 4: Count;
        memcpy(&u32Temp_u, (WriteBuffer+i), nlength);

        FSMCWriteDWord(0x20,u32Temp_u.Val);

        i+=nlength;
        Count-=nlength;
        nWrtSpcAvlCount--;
    }

    return;
 }


