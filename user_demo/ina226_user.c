/**
 * @file ina226_user.c
 * @author wwyyy (1046685883@qq.com)
 * @brief 
 * @version 0.1
 * @date 2026-01-22
 * 
 * @copyright Copyright (c) 2015-2026 oldking-ecu, All rights reserved
 * 
 */
#include "ina226_user.h"
#include "i2c_gpio_user.h"
#include "public.h"
#include "task.h"

/**
 * @brief ÊµÀýÅäÖÃ
 * 
 */
static const Ina226_InsCfgType Ina226_InsCfg[] = {
	{I2C_GPIO_INS_INA226, 0x80, 5000},
};
/**
 * @brief ÊµÀý×´Ì¬(¿ª±ÙRAM)
 * 
 */
static Ina226_InsInfType Ina226_InsInf[ARRAY_SIZE(Ina226_InsCfg)];

/**
 * @brief 
 * 
 */
void Ina226_UserInit(void)
{
	Ina226_CfgType Ina226_Config = {0};
	Ina226_Config.InsCfgPtr = Ina226_InsCfg;
	Ina226_Config.InsInfPtr = Ina226_InsInf;
	Ina226_Config.InsNum = ARRAY_SIZE(Ina226_InsCfg);
	Ina226_Config.I2cStartFuncPtr = I2cGpio_Start;
	Ina226_Config.I2cWrDatChkAckFuncPtr = I2cGpio_WrDatChkAck;
	Ina226_Config.I2cRdDatSendAckFuncPtr = I2cGpio_RdDatSendAck;
	Ina226_Config.I2cStopFuncPtr = I2cGpio_Stop;
	Ina226_Init(&Ina226_Config);
	Task_Creat(TASK_NOR, Ina226_Main, 5);
}
