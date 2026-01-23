/**
 * @file ina226.c
 * @author wwyyy (1046685883@qq.com)
 * @brief 
 * @version 0.1
 * @date 2026-01-22
 * 
 * @copyright Copyright (c) 2015-2026 oldking-ecu, All rights reserved
 * 
 */
#include "ina226.h"
#include "public.h"
#include "string.h"

/**
 * @brief 
 * 
 */
Ina226_InfType Ina226_Info;

/**
 * @brief 
 * 
 */
#ifdef MINIMUM_RAM__
	#define Ina226Config      (Ina226_Info.CfgPtr)
	#define Ina226Cfg(Member) (Ina226Config->Member)
#else
	#define Ina226Config      (Ina226_Info.Config)
	#define Ina226Cfg(Member) (Ina226Config.Member)
#endif
#define Ina226InsCfg(Member) ((Ina226Cfg(InsCfgPtr) + ins)->Member)
#define Ina226InsInf(Member) ((Ina226Cfg(InsInfPtr) + ins)->Member)

/**
 * @brief 
 * 
 */
typedef enum {
	INA226_ADDR_CONFIG = 0x00,
	INA226_ADDR_SHUNT_VOLT = 0x01,
	INA226_ADDR_BUS_VOLT = 0x02,
	INA226_ADDR_POWER = 0x03,
	INA226_ADDR_CURRENT = 0x04,
	INA226_ADDR_CALIB = 0x05,
	INA226_ADDR_MASK = 0x06,
	INA226_ADDR_ALERT = 0x07,
	INA226_ADDR_MAN_ID = 0xFE,
	INA226_ADDR_DIE_ID = 0xFF,
} INA226_ADDR_ID;

/**
 * @brief 
 * 
 * @param ins 
 * @param addr 
 * @param wdata 
 * @return uint8 
 */
static uint8 Ina226_Write(uint8 ins, uint8 addr, uint16 wdata)
{
	Ina226Cfg(I2cStartFuncPtr)(Ina226InsCfg(I2cInsId));
	if (!Ina226Cfg(I2cWrDatChkAckFuncPtr)(Ina226InsCfg(I2cInsId), Ina226InsCfg(DevAddr))) {
		Ina226Cfg(I2cStopFuncPtr)(Ina226InsCfg(I2cInsId));
		return 1;
	}
	if (!Ina226Cfg(I2cWrDatChkAckFuncPtr)(Ina226InsCfg(I2cInsId), addr)) {
		Ina226Cfg(I2cStopFuncPtr)(Ina226InsCfg(I2cInsId));
		return 1;
	}
	if (!Ina226Cfg(I2cWrDatChkAckFuncPtr)(Ina226InsCfg(I2cInsId), wdata >> 8)) {
		Ina226Cfg(I2cStopFuncPtr)(Ina226InsCfg(I2cInsId));
		return 1;
	}
	if (!Ina226Cfg(I2cWrDatChkAckFuncPtr)(Ina226InsCfg(I2cInsId), wdata)) {
		Ina226Cfg(I2cStopFuncPtr)(Ina226InsCfg(I2cInsId));
		return 1;
	}
	Ina226Cfg(I2cStopFuncPtr)(Ina226InsCfg(I2cInsId));
	return 0;
}

/**
 * @brief 
 * 
 * @param ins 
 * @param addr 
 * @param rdata 
 * @return uint8 
 */
static uint8 Ina226_Read(uint8 ins, uint8 addr, uint16 *rdata)
{
	Ina226Cfg(I2cStartFuncPtr)(Ina226InsCfg(I2cInsId));
	if (!Ina226Cfg(I2cWrDatChkAckFuncPtr)(Ina226InsCfg(I2cInsId), Ina226InsCfg(DevAddr))) {
		Ina226Cfg(I2cStopFuncPtr)(Ina226InsCfg(I2cInsId));
		return 1;
	}
	if (!Ina226Cfg(I2cWrDatChkAckFuncPtr)(Ina226InsCfg(I2cInsId), addr)) {
		Ina226Cfg(I2cStopFuncPtr)(Ina226InsCfg(I2cInsId));
		return 1;
	}
	Ina226Cfg(I2cStartFuncPtr)(Ina226InsCfg(I2cInsId));
	if (!Ina226Cfg(I2cWrDatChkAckFuncPtr)(Ina226InsCfg(I2cInsId), Ina226InsCfg(DevAddr) | 0x01)) {
		Ina226Cfg(I2cStopFuncPtr)(Ina226InsCfg(I2cInsId));
		return 1;
	}
	*rdata = Ina226Cfg(I2cRdDatSendAckFuncPtr)(Ina226InsCfg(I2cInsId), TRUE);
	*rdata <<= 8;
	*rdata |= Ina226Cfg(I2cRdDatSendAckFuncPtr)(Ina226InsCfg(I2cInsId), FALS);
	Ina226Cfg(I2cStopFuncPtr)(Ina226InsCfg(I2cInsId));
	return 0;
}

/**
 * @brief 
 * 
 * @param ins 
 * @param addr 
 * @param wdata 
 * @return uint8 
 */
static uint8 Ina226_WrAndRead(uint8 ins, uint8 addr, uint16 wdata)
{
	uint16 rdata;
	if (Ina226_Write(ins, addr, wdata)) {
		return 1;
	}
	if (Ina226_Read(ins, addr, &rdata)) {
		return 1;
	}
	return wdata != rdata;
}

/**
 * @brief 初始化
 * 
 * @param cfgPtr 
 */
void Ina226_Init(const Ina226_CfgType *cfgPtr)
{
	uint8 ins;
	uint8 initOkNum = 0;

	memset(&Ina226_Info, 0, sizeof(Ina226_Info));
	if (NULL == cfgPtr)
		return;
#ifdef MINIMUM_RAM__
	Ina226Config = cfgPtr;
#else
	memcpy((void *)&Ina226Config, cfgPtr, sizeof(Ina226_CfgType));
#endif
	memset((void *)Ina226Cfg(InsInfPtr), 0, sizeof(Ina226_InsInfType) * Ina226Cfg(InsNum));
	for (ins = 0; ins < Ina226Cfg(InsNum); ins++) {
		Ina226InsInf(InitOk) = FALS;
		if (Ina226_Write(ins, INA226_ADDR_CONFIG, 0x8000)) {
			continue;
		}
		if (Ina226_Read(ins, INA226_ADDR_MAN_ID, &Ina226InsInf(MainId)) || Ina226InsInf(MainId) != 0x5449) {
			continue;
		}
		if (Ina226_Read(ins, INA226_ADDR_DIE_ID, &Ina226InsInf(DieId)) || Ina226InsInf(DieId) != 0x2260) {
			continue;
		}
		Ina226InsInf(ExpectMaxCur) = 81920 * 1000 / Ina226InsCfg(ShuntRes);
		/* CAL = 0.00512/(Current_LSB*R)
			Current_LSB = ExpectMaxCur/32768
			CAL = 5120*32768/(ExpectMaxCur * R)=5120*32768/81920=2048 */
		if (Ina226_WrAndRead(ins, INA226_ADDR_CALIB, 5120 * 32768 / (Ina226InsInf(ExpectMaxCur) * Ina226InsCfg(ShuntRes) / 1000))) {
			continue;
		}
		// 转换时间=(VBUSCT+VSHCT)*AVG
		if (Ina226_WrAndRead(ins, INA226_ADDR_CONFIG,\
												  (uint16)0x7/*Shunt and Bus, Continuous*/ << 0\
												| (uint16)0x4/*VSHCT=1.1ms*/ << 3\
												| (uint16)0x4/*VBUSCT=1.1ms*/ << 6\
												| (uint16)0x1/*AVG=1*/ << 9\
												| (uint16)0x1/*FIX=1*/ << 14)) {
			continue;
		}
		Ina226InsInf(InitOk) = TRUE;
		initOkNum++;
	}
	if (initOkNum >= Ina226Cfg(InsNum))
		Ina226_Info.GlobalOk = TRUE;
}

/**
 * @brief 周期函数，回读芯片中分流器两端原始电压(并计算出软件电流)、BUS电流、电压、功率
 * 
 */
void Ina226_Main(void)
{
	uint8 ins;
	uint16 tmp;

	for (ins = 0; ins < Ina226Cfg(InsNum); ins++) {
		if (!Ina226InsInf(InitOk)) {
			continue;
		}
		if (Ina226_Read(ins, INA226_ADDR_SHUNT_VOLT, &tmp)) {
			continue;
		}
		Ina226InsInf(ShuntVolt) = (int32)((int16)tmp) * 2500;
		if (Ina226_Read(ins, INA226_ADDR_BUS_VOLT, &tmp)) {
			continue;
		}
		Ina226InsInf(BusVolt) = (uint32)tmp * 1250 / 1000;
		if (Ina226_Read(ins, INA226_ADDR_POWER, &tmp)) {
			continue;
		}
		Ina226InsInf(Power) = (uint32)tmp * 25 * Ina226InsInf(ExpectMaxCur) / 32768;
		if (Ina226_Read(ins, INA226_ADDR_CURRENT, &tmp)) {
			continue;
		}
		Ina226InsInf(Current) = (int32)((int16)tmp) * Ina226InsInf(ExpectMaxCur) / 32768;
		Ina226InsInf(CurrentCalc) = Ina226InsInf(ShuntVolt) / Ina226InsCfg(ShuntRes);
		UpdateRollCount16(&Ina226InsInf(UpdateRc));    // 更新roll count计数器
	}
}

 /**
  * @brief 返回某一实例的配置
  * 
  * @param ins 
  * @return const Ina226_InsCfgType* 
  */
const Ina226_InsCfgType *Ina226_GetInsCfgPtr(uint8 ins)
{
	if (NULL == Ina226Cfg(InsCfgPtr) || ins > Ina226Cfg(InsNum))
		return NULL;
	return Ina226Cfg(InsCfgPtr) + ins;
}

 /**
  * @brief 返回某一实例的状态
  * 
  * @param ins 
  * @return Ina226_InsInfType* 
  */
Ina226_InsInfType *Ina226_GetInsInfPtr(uint8 ins)
{
	if (NULL == Ina226Cfg(InsInfPtr) || ins > Ina226Cfg(InsNum))
		return NULL;
	return Ina226Cfg(InsInfPtr) + ins;
}
