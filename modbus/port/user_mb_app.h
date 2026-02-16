#ifndef USER_APP
#define USER_APP
/* ----------------------- Modbus includes ----------------------------------*/
#include "mb.h"
#include "mb_m.h"
#include "mbconfig.h"
#include "mbframe.h"
#include "mbutils.h"
#include "mcSatelTask.h"
#include "mcEventServer.h"
#include "PLC/PLC_type.h"
#include "main.h"
#include "PLC/system.h"

#define DISCR_MODE		0
#define COIL_MODE		1
#define COIL_S_MODE		2
#define PSW_MODE		3
#define CMD_MODE		4
#define BUFF_MODE		5
#define REG_MODE		6

#define READ_PCB_CMD	0
#define WRITE_PCB_CMD	1

#if 0
/* -----------------------Slave Defines -------------------------------------*/
#define S_DISCRETE_INPUT_START        0
#define S_DISCRETE_INPUT_NDISCRETES   STL_IN_OUT_SIZE * 8
#define S_NMB_COIL_START              2
#define S_COIL_START1                 0
#define S_COIL_NCOILS1                STL_IN_OUT_SIZE * 8
#define S_COIL_START2                 1000
#define S_COIL_NCOILS2                EVENT_BUFF_SIZE * 8
#define S_REG_INPUT_START             0
#define S_REG_INPUT_NREGS             100
#define S_REG_HOLDING_START           0
#define S_REG_HOLDING_NREGS           100
/* salve mode: holding register's all address */
#define S_HD_RESERVE                  0
#define S_HD_CPU_USAGE_MAJOR          1
#define S_HD_CPU_USAGE_MINOR          2
/* salve mode: input register's all address */
#define S_IN_RESERVE                  0
/* salve mode: coil's all address */
#define S_CO_RESERVE                  0
/* salve mode: discrete's all address */
#define S_DI_RESERVE                  0
#endif
/* -----------------------Slave Defines -------------------------------------*/
#define S_DISCRETE_START_X        		0
#define S_DISCRETE_NDISCRETES_X   		_X_num
#define S_DISCRETE_START_ERR        	256
#define S_DISCRETE_NDISCRETES_ERR   	_X_num
#define S_COIL_START_Y                  0
#define S_COIL_NCOILS_Y                 _Y_num
#define S_COIL_START_S                  256
#define S_COIL_NCOILS_S                 _S_num

#define S_REG_INPUT_START_X         	(0)
#define S_REG_INPUT_NREGS_X				(_X_num)

#define S_REG_HOLDING_START_X         	(0)
#define S_REG_HOLDING_NREGS_X			(_X_num)
#define S_REG_HOLDING_START_Y         	(300)
#define S_REG_HOLDING_NREGS_Y			(_Y_num)
#define S_REG_HOLDING_START_S         	(600)
#define S_REG_HOLDING_NREGS_S			(_S_num)
#define S_REG_HOLDING_START_PSW        	(1000)
#define S_REG_HOLDING_NREGS_PSW			(sizeof(SysPSW_t)/2)
#define S_REG_HOLDING_START_COMM      	(1010)
#define S_REG_HOLDING_NREGS_COMM		(sizeof(MBComm_t)/2)
#define S_REG_HOLDING_START_WORK     	(1020)
#define S_REG_HOLDING_NREGS_WORK		((sizeof(PcbDIOSeting_t)/2)+1)	/* sizeof(PcbDIOSeting_t) > sizeof(RsUnitSeting_t) */
#define S_REG_HOLDING_START_BUFF     	(2000)
#define S_REG_HOLDING_NREGS_BUFF		(_D_num)

#define S_REG_HOLDING_START_PSW_BUFF    (0)
#define S_REG_HOLDING_START_COMM_BUFF	(S_REG_HOLDING_START_PSW_BUFF + S_REG_HOLDING_NREGS_PSW)
#define S_REG_HOLDING_WORK_BUFF   		(S_REG_HOLDING_START_COMM_BUFF + S_REG_HOLDING_NREGS_COMM)
//#define S_REG_HOLDING_START_BUFF_BUFF   (S_REG_HOLDING_START_COMM_BUFF + S_REG_HOLDING_NREGS_COMM)
//#define S_REG_HOLDING_NREGS_BUFF_BUFF 	(S_REG_HOLDING_NREGS_BUFF)
/* salve mode: holding register's all address */
#define S_HD_RESERVE                  0
#define S_HD_CPU_USAGE_MAJOR          1
#define S_HD_CPU_USAGE_MINOR          2
/* salve mode: input register's all address */
#define S_IN_RESERVE                  0
/* salve mode: coil's all address */
#define S_CO_RESERVE                  0
/* salve mode: discrete's all address */
#define S_DI_RESERVE                  0

/* -----------------------Master Defines -------------------------------------*/
#define M_DISCRETE_INPUT_START        0
#define M_DISCRETE_INPUT_NDISCRETES   128
#define M_COIL_START                  0
#define M_COIL_NCOILS                 255		//256
#define M_REG_NREGS           		  Unit_D
/* master mode: holding register's all address */
#define M_HD_RESERVE                  0
/* master mode: input register's all address */
#define M_IN_RESERVE                  0
/* master mode: coil's all address */
#define M_CO_RESERVE                  0
/* master mode: discrete's all address */
#define M_DI_RESERVE                  0

#endif
