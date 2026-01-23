/**
 * @file ina226.h
 * @author wwyyy (1046685883@qq.com)
 * @brief 
 * @version 0.1
 * @date 2026-01-22
 * 
 * @copyright Copyright (c) 2015-2026 oldking-ecu, All rights reserved
 * 
 */
#ifndef OK_INA226_H__
#define OK_INA226_H__
#include "type.h"

/**
 * @brief 实例配置
 * 
 */
typedef struct {
	uint8 I2cInsId;
	uint8 DevAddr;
	uint16 ShuntRes;    // μΩ
} Ina226_InsCfgType;

/**
 * @brief 实例状态
 * 
 */
typedef struct {
	uint8 InitOk;
	uint16 UpdateRc;
	int32 ShuntVolt;       // 芯片采样nV
	uint32 BusVolt;        // 芯片采样mV
	uint32 Power;          // 芯片采样mW
	int32 Current;         // 芯片采样mA
	int32 CurrentCalc;     // 软件根据分流器电压和电阻计算mA
	int32 ExpectMaxCur;    // 根据分流器电阻和最大adc范围计算mA
	uint16 MainId;
	uint16 DieId;
} Ina226_InsInfType;

/**
 * @brief 公共配置
 * 
 */
typedef struct {
	const Ina226_InsCfgType *InsCfgPtr;
	Ina226_InsInfType *InsInfPtr;
	uint8 InsNum;
	void (*I2cStartFuncPtr)(uint8 ins);
	uint8 (*I2cWrDatChkAckFuncPtr)(uint8 ins, uint8 wdata);
	uint8 (*I2cRdDatSendAckFuncPtr)(uint8 ins, uint8 ack);
	void (*I2cStopFuncPtr)(uint8 ins);
} Ina226_CfgType;

/**
 * @brief 全局状态
 * 
 */
typedef struct {
#ifdef MINIMUM_RAM__
	const Ina226__CfgType *CfgPtr;
#else
	const Ina226_CfgType Config;
	uint8 GlobalOk;
#endif
} Ina226_InfType;

/**
 * @brief 
 * 
 */
extern Ina226_InfType Ina226_Info;

/**
 * @brief 对外声明
 * 
 */
void Ina226_Init(const Ina226_CfgType *cfgPtr);
void Ina226_Main(void);
const Ina226_InsCfgType *Ina226_GetInsCfgPtr(uint8 ins);
Ina226_InsInfType *Ina226_GetInsInfPtr(uint8 ins);

#endif    // OK_INA226_H__