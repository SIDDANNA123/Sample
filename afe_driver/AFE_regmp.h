/*
 * afe_regmp.h
 *
 *  Created on: Jun 28, 2024
 */
/** @file afe_regmp.h
 *  @brief Register map structure declaration of AFE1594.
 *
 *      This file contains the declaration for the AFE1594's parameter.
 */
#ifndef AFE_REGMP_H
#define AFE_REGMP_H

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#if __has_include("AFE159x.h")
#include "AFE159x.h"
#else
#endif


// **Local buffer for storing the register content of the two AFE's. If '1', then local buffer is created, else it is not created.**
#define LOCAL_BUFFER 1
#define AFES_ON_BOARD 1   //user defined 

#if LOCAL_BUFFER
	#define memory 1023
	#ifdef memory
		extern uint32_t afe1_reg[memory];
		extern uint32_t afe2_reg[memory];
	#else
	#endif
#endif

#define COUNT_MS      600 //1 ms

struct afeparameter
{
    uint16_t address;
    uint8_t msb;
    uint8_t lsb;
};
typedef struct afeparameter afeparameter;

struct tagword_param
{
    uint8_t msb;
    uint8_t lsb;
};
typedef struct tagword_param tagword_param;

struct AFE_RegMap
{
    afeparameter SPI_REG_READ;
    afeparameter RW_CONT;
    afeparameter DIS_CHIP_ADDR;
    afeparameter GBL_SW_RESET;
    afeparameter CHIP_SW_RESET;
    afeparameter ADVANCE_SDOUT;
    afeparameter SEL_ADC_FREQ;
    afeparameter MODE_SUPPLY_SENSE;
    afeparameter PDN_AFE;
    afeparameter PDN_FAST;
    afeparameter EN_WCT1;
    afeparameter EN_WCT2;
    afeparameter EN_WCT3;
    afeparameter EN_CM_IN;
    afeparameter EN_SHIELD_DRIVER;
    afeparameter EN_RLD_AMP;
    afeparameter EN_AC_LOD_TX;
    afeparameter EN_IBIAS_LOD;
    afeparameter EN_ULP_LOD;
    afeparameter EN_COMP_LOD;
    afeparameter EN_SUPPLY_SENSE;
    afeparameter EN_DAC_BASED_TX;
    afeparameter EN_MIXER_BASED_TX;
    afeparameter EN_ECG_CH1;
    afeparameter EN_ECG_CH2;
    afeparameter EN_ECG_CH3;
    afeparameter EN_ECG_CH4;
    afeparameter EN_RESP_RX;
    afeparameter EN_AC_LEAD_DET_ECG_CH1;
    afeparameter EN_AC_LEAD_DET_ECG_CH2;
    afeparameter EN_AC_LEAD_DET_ECG_CH3;
    afeparameter EN_AC_LEAD_DET_ECG_CH4;
    afeparameter SEL_EXT_SYNC;
    afeparameter GEN_SYNC;
    afeparameter MODE_SYNC_IO;
    afeparameter RST_FIRST_SYNC;
    afeparameter RST_SYNC_COUNTER;
    afeparameter CLK_MODE;
    afeparameter DIV_FB_PLL;
    afeparameter MODE_CLK_IO;
    afeparameter PROG_BG_RES;
    afeparameter SEL_IN_WCT1;
    afeparameter SEL_IN_WCT2;
    afeparameter SEL_IN_WCT3;
    afeparameter WCT1_TO_WCT;
    afeparameter WCT2_TO_WCT;
    afeparameter WCT3_TO_WCT;
    afeparameter WCT2_TO_GCT1;
    afeparameter WCT3_TO_GCT1;
    afeparameter WCT3_TO_GCT2;
    afeparameter WCT1_TO_GCT2;
    afeparameter WCT1_TO_GCT3;
    afeparameter WCT2_TO_GCT3;
    afeparameter DISCON_WCT_FROM_PIN;
    afeparameter CONNECT_TO_CM_IN_E1;
    afeparameter CONNECT_TO_CM_IN_E2;
    afeparameter CONNECT_TO_CM_IN_E3;
    afeparameter CONNECT_TO_CM_IN_E4;
    afeparameter CONNECT_TO_CM_IN_E5;
    afeparameter CONNECT_TO_CM_IN_E6;
    afeparameter ELECTRODE_AVG_ON_CM_PIN;
    afeparameter SEL_RLD_AMP_REF;
    afeparameter PROG_RIN_RLD_AMP;
    afeparameter CONFIG_RLD_AMP_AS_UGB;
    afeparameter SEL_CM_IN;
    afeparameter CONNECT_OUT_N_RESP;
    afeparameter CONNECT_OUT_P_RESP;
    afeparameter EN_OUT_GND_SHORT_RESP;
    afeparameter PROG_ROUT_TX_RESP;
    afeparameter PROG_CLOAD_TX_RESP;
    afeparameter PROG_ATTEN_TX_RESP;
    afeparameter SEL_RESP_FREQ;
    afeparameter SEL_SINE_SQUARE;
    afeparameter TR_SQUARE;
    afeparameter SEL_AC_DC;
    afeparameter TEST_PAT_DC_CODE;
    afeparameter EN_DIV_TEST_PAT;
    afeparameter DIV_FACTOR_TEST_PAT;
    afeparameter PHASE_STEP_SINE_SQUARE;
    afeparameter SET_FREQ_USING_PHASE;
    afeparameter CONNECT_INA_P_RESP;
    afeparameter CONNECT_INA_N_RESP;
    afeparameter CONNECT_RESP_IN1_TO_E7;
    afeparameter CONNECT_RESP_IN2_TO_E8;
    afeparameter BYP_RES_EMI_RESP;
    afeparameter PROG_HPF_CAP_RESP;
    afeparameter PROG_HPF_RES_RESP;
    afeparameter PROG_GAIN_INA_RESP;
    afeparameter INC_RESP_HPF_CORNER;
    afeparameter PROG_GAIN_PGA_RESP;
    afeparameter RESP_PHASE_COMPARE_EN;
    afeparameter RESP_PHASE_COMPARE_NUMAV;
    afeparameter RESP_PHASE_RECALCULATE;
    afeparameter DIS_RESP_PHASE_MONITOR;
    afeparameter RESP_CLK_PHASE_ERROR_THR;
    afeparameter RESP_BASELINE_ESTIMATE_EN;
    afeparameter RESP_BASELINE_NUMAV;
    afeparameter RESP_BASELINE_RECALCULATE;
    afeparameter RESP_DR_SEL;
    afeparameter RESP_LPF3_ATTN_INC;
    afeparameter RESP_EN_GLITCH_FILT;
    afeparameter RESP_EN_8Hz_LPF;
    afeparameter RESP_SAT_DET_EN;
    afeparameter RESP_SAT_DET_THR;
    afeparameter RESP_SAT_OBS_TIME;
    afeparameter CONNECT_INA_N_ECG_CH1;
    afeparameter CONNECT_INA_P_ECG_CH1;
    afeparameter PROG_GAIN_INA_ECG_CH1;
    afeparameter CONNECT_INA_N_ECG_CH2;
    afeparameter CONNECT_INA_P_ECG_CH2;
    afeparameter PROG_GAIN_INA_ECG_CH2;
    afeparameter CONNECT_INA_N_ECG_CH3;
    afeparameter CONNECT_INA_P_ECG_CH3;
    afeparameter PROG_GAIN_INA_ECG_CH3;
    afeparameter CONNECT_INA_N_ECG_CH4;
    afeparameter CONNECT_INA_P_ECG_CH4;
    afeparameter PROG_GAIN_INA_ECG_CH4;
    afeparameter ECG_DIG_LPF_SEL;
    afeparameter ECG_DR_SEL;
    afeparameter ECG_LPF3_ATTN_INC;
    afeparameter EN_ECG_2CH_AVG;
    afeparameter SAT_DET_EN_ECG_CH1;
    afeparameter SAT_DET_EN_ECG_CH2;
    afeparameter SAT_DET_EN_ECG_CH3;
    afeparameter SAT_DET_EN_ECG_CH4;
    afeparameter SAT_DET_THR_CHOOSE_ECG_CH1;
    afeparameter SAT_DET_THR_CHOOSE_ECG_CH2;
    afeparameter SAT_DET_THR_CHOOSE_ECG_CH3;
    afeparameter SAT_DET_THR_CHOOSE_ECG_CH4;
    afeparameter ECG_SAT1_DET_THR;
    afeparameter ECG_SAT2_DET_THR;
    afeparameter ECG_SAT_OBS_TIME;
    afeparameter HS_SAT_DET_EN;
    afeparameter HS_SAT_DET_WIDTH;
    afeparameter HS_SAT_DET_THR;
    afeparameter HS_SAT_DET_THR_HYT;
    afeparameter DIGITAL_CLAMP_EN;
    afeparameter DIGITAL_CLAMP_THR;
    afeparameter DIS_CHOP_ECG_SAT_MUX_SEL;
    afeparameter DIS_PACE_ECG_SAT_MUX_SEL;
    afeparameter DIS_CHOP_ON_DC_LOD;
    afeparameter DIS_CHOP_ON_AC_LOD;
    afeparameter DIS_CHOP_ON_ECG_SAT;
    afeparameter DIS_PACE_ON_DC_LOD;
    afeparameter DIS_PACE_ON_AC_LOD;
    afeparameter DIS_PACE_ON_ECG_SAT;
    afeparameter COMP_SEL_DCLOD_E1;
    afeparameter COMP_SEL_DCLOD_E2;
    afeparameter COMP_SEL_DCLOD_E3;
    afeparameter COMP_SEL_DCLOD_E4;
    afeparameter COMP_SEL_DCLOD_E5;
    afeparameter COMP_SEL_DCLOD_E6;
    afeparameter COMP_SEL_DCLOD_CM;
    afeparameter COMP_SEL_DCLOD_RLD;
    afeparameter PROG_LVL_LO_RBIAS_LOD;
    afeparameter PROG_LVL_HI_RBIAS_LOD;
    afeparameter PROG_THR_LOW_COMP_RBIAS_LOD;
    afeparameter PROG_THR_HIGH_COMP_RBIAS_LOD;
    afeparameter PROG_EMI_FILT_R;
    afeparameter PROG_EMI_FILT_C;
    afeparameter PROG_RBIAS;
    afeparameter SEL_RBIAS_CONN_E1;
    afeparameter SEL_RBIAS_CONN_E2;
    afeparameter SEL_RBIAS_CONN_E3;
    afeparameter SEL_RBIAS_CONN_E4;
    afeparameter SEL_RBIAS_CONN_E5;
    afeparameter SEL_RBIAS_CONN_E6;
    afeparameter SEL_IBIAS_CONN_E1;
    afeparameter SEL_IBIAS_CONN_E2;
    afeparameter SEL_IBIAS_CONN_E3;
    afeparameter SEL_IBIAS_CONN_E4;
    afeparameter SEL_IBIAS_CONN_E5;
    afeparameter SEL_IBIAS_CONN_E6;
    afeparameter PROG_IBIAS_LOD;
    afeparameter PROG_DOWN_CURR_ON_RLD;
    afeparameter PROG_THR_HIGH_COMP_IBIAS_LOD;
    afeparameter PROG_THR_LOW_COMP_IBIAS_LOD;
    afeparameter PROG_THR_HIGH_COMP_CM_LOD;
    afeparameter PROG_THR_LOW_COMP_CM_LOD;
    afeparameter PROG_THR_HIGH_COMP_RLD_LOD;
    afeparameter PROG_THR_LOW_COMP_RLD_LOD;
    afeparameter SWITCH_VDD_THR;
    afeparameter LEAD_DCLOD_DET_WIDTH;
    afeparameter SEL_AC_LEAD_BIAS_CONN_E1;
    afeparameter SEL_AC_LEAD_BIAS_CONN_E2;
    afeparameter SEL_AC_LEAD_BIAS_CONN_E3;
    afeparameter SEL_AC_LEAD_BIAS_CONN_E4;
    afeparameter SEL_AC_LEAD_BIAS_CONN_E5;
    afeparameter SEL_AC_LEAD_BIAS_CONN_E6;
    afeparameter PROG_AC_LEAD_CAP;
    afeparameter PROG_AC_LEAD_EXC_AMPL;
    afeparameter AC_LEAD_ON_TEST_PIN;
    afeparameter AC_LEAD_USING_RES;
    afeparameter AC_LEAD_GAIN;
    afeparameter AC_LEAD_DEC_FACTOR;
    afeparameter AC_LEAD_OBS_TIME;
    afeparameter DIV_FACTOR_AC_LEAD_CLK;
    afeparameter AC_LEAD_AMPL_THR_H;
    afeparameter AC_LEAD_AMPL_THR_L;
    afeparameter PHASE_STEP_AC_LEAD;
    afeparameter SET_AC_LEAD_FREQ_USING_PHASE;
    afeparameter INPUT_SEL_PACE_CH1;
    afeparameter INPUT_SEL_PACE_CH2;
    afeparameter AC_LEAD_NOTCH_EN_PACE_CH1;
    afeparameter AC_LEAD_NOTCH_EN_PACE_CH2;
    afeparameter INT_EN_PACE_CH1;
    afeparameter INT_EN_PACE_CH2;
    afeparameter EXT_OUT_EN_PACE_CH1;
    afeparameter EXT_OUT_EN_PACE_CH2;
    afeparameter PACE_EXT_DR_SEL;
    afeparameter T_OBS_PACE_EDGE;
    afeparameter AD_EDGE_THR_REG;
    afeparameter SR1;
    afeparameter SR2;
    afeparameter SR3;
    afeparameter SR4;
    afeparameter SR5;
    afeparameter SR6;
    afeparameter FOM_THR_REG1;
    afeparameter FOM_THR_REG2;
    afeparameter FOM_THR_REG3;
    afeparameter NTR_MAX;
    afeparameter NTR_TIMEOUT;
    afeparameter SLOPE_BASE_LVL_SCALE;
    afeparameter DYN_FOM_THR_SCALE;
    afeparameter DYN_AMPL_THR_SCALE;
    afeparameter T_PW_PACE_MIN;
    afeparameter T_PW_PACE_MAX;
    afeparameter T_PACE_WINDOW;
    afeparameter T_PW_PACE1;
    afeparameter T_PW_PACE2;
    afeparameter T_PW_PACE3;
    afeparameter T_PW_PACE4;
    afeparameter T_PW_PACE5;
    afeparameter T_PW_PACE6;
    afeparameter T_PW_PACE7;
    afeparameter T_PW_PACE8;
    afeparameter AMPL_THR_PACE1;
    afeparameter AMPL_THR_PACE2;
    afeparameter AMPL_THR_PACE3;
    afeparameter AMPL_THR_PACE4;
    afeparameter AMPL_THR_PACE5;
    afeparameter AMPL_THR_PACE6;
    afeparameter AMPL_THR_PACE7;
    afeparameter AMPL_THR_PACE8;
    afeparameter NW_BW;
    afeparameter NW_RW1;
    afeparameter NW_RW2;
    afeparameter NW_RW3;
    afeparameter HYST_RW1;
    afeparameter HYST_RW2;
    afeparameter HYST_RW3;
    afeparameter NUM_PACE_VALID_COMBINE;
    afeparameter WINDOW_PACE_VALID_COMBINE;
    afeparameter SCALE_PACE_AMPL;
    afeparameter SCALE_PACE_WIDTH;
    afeparameter EN_PACE_FIFO;
    afeparameter REG_WM_PACE_FIFO;
    afeparameter EN_TIMESTAMP_WORD_PACE_FIFO;
    afeparameter EN_CHKSUM_WORD_PACE_FIFO;
    afeparameter EN_DATA_TAG_PACE_FIFO;
    afeparameter FIFO_POINTER_DIFF_OUT_PACE_FIFO;
    afeparameter FREEZE_WRITE_POINTER_PACE_FIFO;
    afeparameter EN_MAIN_FIFO;
    afeparameter REG_WM_MAIN_FIFO;
    afeparameter MERGE_FIFO;
    afeparameter FIFO_POINTER_DIFF_OUT_MAIN_FIFO;
    afeparameter FREEZE_WRITE_POINTER_MAIN_FIFO;
    afeparameter EN_TAG_WORD;
    afeparameter EN_TIMESTAMP_WORD_IN_MAIN_FIFO;
    afeparameter MASK_OUT_ECG_CH1;
    afeparameter MASK_OUT_ECG_CH2;
    afeparameter MASK_OUT_ECG_CH3;
    afeparameter MASK_OUT_ECG_CH4;
    afeparameter EN_PACE_WORDS;
    afeparameter EN_ONE_PACE_WORD;
    afeparameter MASK_OUT_PACE_WORD1;
    afeparameter MASK_OUT_PACE_WORD2;
    afeparameter EN_RESP_WORD;
    afeparameter EN_RESP_WORD_AUX;
    afeparameter EN_CHKSUM_WORD_MAIN_FIFO;
    afeparameter EN_ONLY_PACE_VALID;
    afeparameter EN_TAG_WORD2;
    afeparameter EN_DATA_TAG_MAIN_FIFO;
    afeparameter SDOUT_EN_OPEN_DRAIN;
    afeparameter SDOUT_HALF_DRV_STRENGTH;
    afeparameter MODE_GPIO1;
    afeparameter MODE_GPIO2;
    afeparameter MODE_GPIO3;
    afeparameter MODE_GPIO4;
    afeparameter MODE_GPIO5;
    afeparameter SEL_INT_GPIO1;
    afeparameter SEL_INT_GPIO2;
    afeparameter SEL_INT_GPIO3;
    afeparameter SEL_INT_GPIO4;
    afeparameter SEL_INT_GPIO5;
    afeparameter SEL_INT_FOR_ALARM_GPIO1;
    afeparameter SEL_INT_FOR_ALARM_GPIO2;
    afeparameter SEL_INT_FOR_ALARM_GPIO3;
    afeparameter SEL_INT_FOR_ALARM_GPIO4;
    afeparameter SEL_INT_FOR_ALARM_GPIO5;
    afeparameter HS_SAT_COMP_H_ECG_CH1;
    afeparameter HS_SAT_COMP_H_ECG_CH2;
    afeparameter HS_SAT_COMP_H_ECG_CH3;
    afeparameter HS_SAT_COMP_H_ECG_CH4;
    afeparameter HS_SAT_COMP_L_ECG_CH1;
    afeparameter HS_SAT_COMP_L_ECG_CH2;
    afeparameter HS_SAT_COMP_L_ECG_CH3;
    afeparameter HS_SAT_COMP_L_ECG_CH4;
    afeparameter HS_SAT_STATUS_ECG_CH1;
    afeparameter HS_SAT_STATUS_ECG_CH2;
    afeparameter HS_SAT_STATUS_ECG_CH3;
    afeparameter HS_SAT_STATUS_ECG_CH4;
    afeparameter RESP_CLK_PHASE_ERROR_FLAG;
    afeparameter RESP_PHASE_CALC;
    afeparameter RESP_BASELINE_WORD;
    afeparameter RESP_SAT_COMP_H;
    afeparameter RESP_SAT_COMP_L;
    afeparameter RESP_SAT_STATUS;
    afeparameter SAT1_COMP_H_ECG_CH1;
    afeparameter SAT1_COMP_H_ECG_CH2;
    afeparameter SAT1_COMP_H_ECG_CH3;
    afeparameter SAT1_COMP_H_ECG_CH4;
    afeparameter SAT1_COMP_L_ECG_CH1;
    afeparameter SAT1_COMP_L_ECG_CH2;
    afeparameter SAT1_COMP_L_ECG_CH3;
    afeparameter SAT1_COMP_L_ECG_CH4;
    afeparameter SAT1_STATUS_ECG_CH1;
    afeparameter SAT1_STATUS_ECG_CH2;
    afeparameter SAT1_STATUS_ECG_CH3;
    afeparameter SAT1_STATUS_ECG_CH4;
    afeparameter SAT2_COMP_H_ECG_CH1;
    afeparameter SAT2_COMP_H_ECG_CH2;
    afeparameter SAT2_COMP_H_ECG_CH3;
    afeparameter SAT2_COMP_H_ECG_CH4;
    afeparameter SAT2_COMP_L_ECG_CH1;
    afeparameter SAT2_COMP_L_ECG_CH2;
    afeparameter SAT2_COMP_L_ECG_CH3;
    afeparameter SAT2_COMP_L_ECG_CH4;
    afeparameter SAT2_STATUS_ECG_CH1;
    afeparameter SAT2_STATUS_ECG_CH2;
    afeparameter SAT2_STATUS_ECG_CH3;
    afeparameter SAT2_STATUS_ECG_CH4;
    afeparameter CM_DCLOD_COMP_L;
    afeparameter RLD_DCLOD_COMP_L;
    afeparameter ECG_DCLOD_COMP_L_E1;
    afeparameter ECG_DCLOD_COMP_L_E2;
    afeparameter ECG_DCLOD_COMP_L_E3;
    afeparameter ECG_DCLOD_COMP_L_E4;
    afeparameter ECG_DCLOD_COMP_L_E5;
    afeparameter ECG_DCLOD_COMP_L_E6;
    afeparameter CM_DCLOD_COMP_H;
    afeparameter RLD_DCLOD_COMP_H;
    afeparameter ECG_DCLOD_COMP_H_E1;
    afeparameter ECG_DCLOD_COMP_H_E2;
    afeparameter ECG_DCLOD_COMP_H_E3;
    afeparameter ECG_DCLOD_COMP_H_E4;
    afeparameter ECG_DCLOD_COMP_H_E5;
    afeparameter ECG_DCLOD_COMP_H_E6;
    afeparameter CM_DCLOD_STATUS;
    afeparameter RLD_DCLOD_STATUS;
    afeparameter ECG_DCLOD_STATUS_E1;
    afeparameter ECG_DCLOD_STATUS_E2;
    afeparameter ECG_DCLOD_STATUS_E3;
    afeparameter ECG_DCLOD_STATUS_E4;
    afeparameter ECG_DCLOD_STATUS_E5;
    afeparameter ECG_DCLOD_STATUS_E6;
    afeparameter AC_LEADS_ON_STATUS;
    afeparameter DC_LEADS_ON_STATUS;
    afeparameter AC_LEAD_STATUS_H_ECG_CH1;
    afeparameter AC_LEAD_STATUS_H_ECG_CH2;
    afeparameter AC_LEAD_STATUS_H_ECG_CH3;
    afeparameter AC_LEAD_STATUS_H_ECG_CH4;
    afeparameter AC_LEAD_STATUS_L_ECG_CH1;
    afeparameter AC_LEAD_STATUS_L_ECG_CH2;
    afeparameter AC_LEAD_STATUS_L_ECG_CH3;
    afeparameter AC_LEAD_STATUS_L_ECG_CH4;
    afeparameter AC_LEAD_STATUS_ECG_CH1;
    afeparameter AC_LEAD_STATUS_ECG_CH2;
    afeparameter AC_LEAD_STATUS_ECG_CH3;
    afeparameter AC_LEAD_STATUS_ECG_CH4;
    afeparameter AC_LEAD_AMPL_ECG_CH1;
    afeparameter AC_LEAD_AMPL_ECG_CH2;
    afeparameter AC_LEAD_AMPL_ECG_CH3;
    afeparameter AC_LEAD_AMPL_ECG_CH4;
    afeparameter AC_LEAD_PHASE_ECG_CH1;
    afeparameter AC_LEAD_PHASE_ECG_CH2;
    afeparameter AC_LEAD_PHASE_ECG_CH3;
    afeparameter AC_LEAD_PHASE_ECG_CH4;
    afeparameter POINTER_DIFF_PACE_FIFO;
    afeparameter PACE_FIFO_EMPTY;
    afeparameter PACE_FIFO_OFLOW;
    afeparameter POINTER_DIFF_MAIN_FIFO;
    afeparameter MAIN_FIFO_EMPTY;
    afeparameter MAIN_FIFO_OFLOW;
    afeparameter REG_READ_ALARM;
    afeparameter DESIGN_ID;
    afeparameter PACE_FIFO_READOUT_ADDR;
    afeparameter MAIN_FIFO_READOUT_ADDR;
};
typedef struct AFE_RegMap AFE_RegMap;

struct tag_word
{
    tagword_param CM_detect;
    tagword_param PACE_VALID_CH1;
    tagword_param PACE_VALID_CH2;
    tagword_param PACE_INVALID_CH1;
    tagword_param PACE_INVALID_CH2;;
    tagword_param RLD_DETECT;
    tagword_param DC_LEAD_STATUS_E1;
    tagword_param DC_LEAD_STATUS_E2;
    tagword_param DC_LEAD_STATUS_E3;
    tagword_param DC_LEAD_STATUS_E4;
    tagword_param DC_LEAD_STATUS_E5;
    tagword_param DC_LEAD_STATUS_E6;
    tagword_param AC_LEAD_DETECT_CH1;
    tagword_param AC_LEAD_DETECT_CH2;
    tagword_param AC_LEAD_DETECT_CH3;
    tagword_param AC_LEAD_DETECT_CH4;
    tagword_param RESP_CLK_PHASE_ERROR;
    tagword_param ECG_DIG_SAT;
    tagword_param RESP_DIG_SAT;
};
typedef struct tag_word tag_word;

struct tag_word2
{
    tagword_param DC_LEAD_LOWCOMP_E1;
    tagword_param DC_LEAD_LOWCOMP_E2;
    tagword_param DC_LEAD_LOWCOMP_E3;
    tagword_param DC_LEAD_LOWCOMP_E4;
    tagword_param DC_LEAD_LOWCOMP_E5;
    tagword_param DC_LEAD_LOWCOMP_E6;
    tagword_param DC_LEAD_LOWCOMP_E7;
    tagword_param DC_LEAD_LOWCOMP_E8;
    tagword_param DC_LEAD_LOWCOMP_E9;
    tagword_param DC_LEAD_LOWCOMP_E10;
    tagword_param RLD_LOWCOMP;
    tagword_param CM_LOWCOMP;
    tagword_param DC_LEAD_DETECT_E7;
    tagword_param DC_LEAD_DETECT_E8;
    tagword_param DC_LEAD_DETECT_E9;
    tagword_param DC_LEAD_DETECT_E10;
    tagword_param ECG_DIG_SAT_CH1;
    tagword_param ECG_DIG_SAT_CH2;
    tagword_param ECG_DIG_SAT_CH3;
    tagword_param ECG_DIG_SAT_CH4;
    tagword_param RESP_DIG_SAT_FLAG;
};
typedef struct tag_word2 tag_word2;

extern AFE_RegMap afe;

// **GLOBAL VARIABLES DECLARATION**
extern uint8_t afe_num;
extern bool writebar_store;
extern uint16_t last_address;
extern uint32_t last_reg_value;
extern uint8_t pv_writebar_store;
extern uint8_t pv_afe_num;


/** @brief Assigns the register map to the AFE
 *
 *  @param None
 *
 *  @return None
 */
void AFE_assignRegMap(AFE_RegMap *AFE);

/** @brief Resets the local buffer values for storing register data of AFE1 & AFE2 along with the global parameters such as last_reg_value, last_address, pv_afenum, pv_writebar_store
 *
 *  @param None
 *
 *  @return None
 */
void reset_afe();

void sw_reset();

/** @brief Writes the value to a particular bit in a register given the register parameter and value
 *
 *  @param afe_num: 1, 2
 *  @param param: Register bit field name which needs to be written
 *  @param data: Data to be written to the register bit
 *  @param writebar_store: 1, 0
 *
 *  @return None
 */
void AFE_writeRegGlobal(uint8_t afe_num, afeparameter *param, uint32_t data, bool writebar_store);

/** @brief Initiates SPI read from the register given its address and AFE number
(NOTE:**User needs to update this function definition according to the host's firmware they are using)
 *
 *  @param addresss: register address
 *  @param afe_num: 1, 2
 *
 *  @return Integer value
 */
uint32_t AFE_ReadReg(uint8_t afe_num, uint16_t address);

/** @brief Initiates SPI write in a register given its address and AFE number
(NOTE:**User needs to update this function definition according to the host's firmware they are using)
 *
 * @param afe_num: 1, 2
 * @param register_address: Address of the register as per the register map
 * @param value: Value to be written
 *
 * @return None
 */
void AFE_WriteReg(uint8_t afe_num, uint16_t register_address, uint32_t value);

/**
 * @brief Defines whether to write values in the register or store them locally
 * @param 1: Store values locally till the address of the register to be written changes, 0: Writes values to the register without any condition
 * @return None
 */
void write_or_store(bool r);

/**
 * @brief Programs a delay in the MCU
 * @param dl: in ms
 * @return None
 */
// void delay_in_ms(float dl);

/**
 * @brief Gives the status of the required parameter from tagword
 * @param word: Tagword to be passed
 * @param param: parameter whose status is to be recorded
 * @return Status of the required parameter
 */
uint32_t tagword_decode(uint32_t word, tagword_param *param);

/**
 * @brief assigns MSB and LSB values to Tagword bit fields
 * @param tgw: bit fields name
 * @return None
 */
void assign_tagword(tag_word *tgw);

/**
 * @brief assigns MSB and LSB values to Tagword2 bit fields
 * @param tgw2: bit fields name
 * @return None
 */
void assign_tagword2(tag_word2 *tgw2);

#endif
