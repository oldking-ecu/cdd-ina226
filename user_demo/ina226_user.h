/**
 * @file ina226_user.h
 * @author wwyyy (1046685883@qq.com)
 * @brief 
 * @version 0.1
 * @date 2026-01-22
 * 
 * @copyright Copyright (c) 2015-2026 oldking-ecu, All rights reserved
 * 
 */
#ifndef INA226_USER_H__
#define INA226_USER_H__
#include "ina226.h"

/**
 * @brief 
 * 
 */
typedef enum {
	INA226_INS_ONE = 0,
	INA226_INS_TOTAL_NUM
} INA226_IINS_ENUM_TYPE;

/**
 * @brief 
 * 
 */
void Ina226_UserInit(void);

#endif    // INA226_USER_H__