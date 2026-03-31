/*
 * afe_regmp.c
 *
 *  Created on: Jun 28, 2024
 */

/** @file afe_regmp.c
 *  @brief Register map definitaion of AFE1594
 *
 *         This file contains the definition for the AFE1594's parameter.
 *         Each AFE parameter's attributes (address, msb bit and lsb bit) is defined
 *
 */

#include "AFE_regmp.h"
#include <stdbool.h>
#include <string.h>
#include "afe_spi.h"

#if LOCAL_BUFFER
uint32_t afe1_reg[memory];
uint32_t afe2_reg[memory];
#endif

void AFE_assignRegMap(AFE_RegMap *AFE)
{

    printf("Assigning AFE register map\n");

    AFE->SPI_REG_READ.address = 0;
    AFE->SPI_REG_READ.msb = 0;
    AFE->SPI_REG_READ.lsb = 0;

    AFE->RW_CONT.address = 0;
    AFE->RW_CONT.msb = 4;
    AFE->RW_CONT.lsb = 4;

    AFE->DIS_CHIP_ADDR.address = 0;
    AFE->DIS_CHIP_ADDR.msb = 16;
    AFE->DIS_CHIP_ADDR.lsb = 16;

    AFE->GBL_SW_RESET.address = 0;
    AFE->GBL_SW_RESET.msb = 23;
    AFE->GBL_SW_RESET.lsb = 23;

    AFE->CHIP_SW_RESET.address = 1;
    AFE->CHIP_SW_RESET.msb = 0;
    AFE->CHIP_SW_RESET.lsb = 0;

    AFE->ADVANCE_SDOUT.address = 1;
    AFE->ADVANCE_SDOUT.msb = 1;
    AFE->ADVANCE_SDOUT.lsb = 1;

    AFE->SEL_ADC_FREQ.address = 2;
    AFE->SEL_ADC_FREQ.msb = 1;
    AFE->SEL_ADC_FREQ.lsb = 0;

    AFE->MODE_SUPPLY_SENSE.address = 2;
    AFE->MODE_SUPPLY_SENSE.msb = 23;
    AFE->MODE_SUPPLY_SENSE.lsb = 23;

    AFE->PDN_AFE.address = 3;
    AFE->PDN_AFE.msb = 0;
    AFE->PDN_AFE.lsb = 0;

    AFE->PDN_FAST.address = 3;
    AFE->PDN_FAST.msb = 8;
    AFE->PDN_FAST.lsb = 8;

    AFE->EN_WCT1.address = 4;
    AFE->EN_WCT1.msb = 0;
    AFE->EN_WCT1.lsb = 0;

    AFE->EN_WCT2.address = 4;
    AFE->EN_WCT2.msb = 1;
    AFE->EN_WCT2.lsb = 1;

    AFE->EN_WCT3.address = 4;
    AFE->EN_WCT3.msb = 2;
    AFE->EN_WCT3.lsb = 2;

    AFE->EN_CM_IN.address = 4;
    AFE->EN_CM_IN.msb = 4;
    AFE->EN_CM_IN.lsb = 4;

    AFE->EN_SHIELD_DRIVER.address = 4;
    AFE->EN_SHIELD_DRIVER.msb = 5;
    AFE->EN_SHIELD_DRIVER.lsb = 5;

    AFE->EN_RLD_AMP.address = 4;
    AFE->EN_RLD_AMP.msb = 6;
    AFE->EN_RLD_AMP.lsb = 6;

    AFE->EN_AC_LOD_TX.address = 4;
    AFE->EN_AC_LOD_TX.msb = 8;
    AFE->EN_AC_LOD_TX.lsb = 8;

    AFE->EN_IBIAS_LOD.address = 4;
    AFE->EN_IBIAS_LOD.msb = 9;
    AFE->EN_IBIAS_LOD.lsb = 9;

    AFE->EN_ULP_LOD.address = 4;
    AFE->EN_ULP_LOD.msb = 10;
    AFE->EN_ULP_LOD.lsb = 10;

    AFE->EN_COMP_LOD.address = 4;
    AFE->EN_COMP_LOD.msb = 11;
    AFE->EN_COMP_LOD.lsb = 11;

    AFE->EN_SUPPLY_SENSE.address = 4;
    AFE->EN_SUPPLY_SENSE.msb = 12;
    AFE->EN_SUPPLY_SENSE.lsb = 12;

    AFE->EN_DAC_BASED_TX.address = 4;
    AFE->EN_DAC_BASED_TX.msb = 17;
    AFE->EN_DAC_BASED_TX.lsb = 17;

    AFE->EN_MIXER_BASED_TX.address = 4;
    AFE->EN_MIXER_BASED_TX.msb = 18;
    AFE->EN_MIXER_BASED_TX.lsb = 18;

    AFE->EN_ECG_CH1.address = 5;
    AFE->EN_ECG_CH1.msb = 0;
    AFE->EN_ECG_CH1.lsb = 0;

    AFE->EN_ECG_CH2.address = 5;
    AFE->EN_ECG_CH2.msb = 1;
    AFE->EN_ECG_CH2.lsb = 1;

    AFE->EN_ECG_CH3.address = 5;
    AFE->EN_ECG_CH3.msb = 2;
    AFE->EN_ECG_CH3.lsb = 2;

    AFE->EN_ECG_CH4.address = 5;
    AFE->EN_ECG_CH4.msb = 3;
    AFE->EN_ECG_CH4.lsb = 3;

    AFE->EN_RESP_RX.address = 5;
    AFE->EN_RESP_RX.msb = 8;
    AFE->EN_RESP_RX.lsb = 8;

    AFE->EN_AC_LEAD_DET_ECG_CH1.address = 5;
    AFE->EN_AC_LEAD_DET_ECG_CH1.msb = 16;
    AFE->EN_AC_LEAD_DET_ECG_CH1.lsb = 16;

    AFE->EN_AC_LEAD_DET_ECG_CH2.address = 5;
    AFE->EN_AC_LEAD_DET_ECG_CH2.msb = 17;
    AFE->EN_AC_LEAD_DET_ECG_CH2.lsb = 17;

    AFE->EN_AC_LEAD_DET_ECG_CH3.address = 5;
    AFE->EN_AC_LEAD_DET_ECG_CH3.msb = 18;
    AFE->EN_AC_LEAD_DET_ECG_CH3.lsb = 18;

    AFE->EN_AC_LEAD_DET_ECG_CH4.address = 5;
    AFE->EN_AC_LEAD_DET_ECG_CH4.msb = 19;
    AFE->EN_AC_LEAD_DET_ECG_CH4.lsb = 19;

    AFE->SEL_EXT_SYNC.address = 8;
    AFE->SEL_EXT_SYNC.msb = 0;
    AFE->SEL_EXT_SYNC.lsb = 0;

    AFE->GEN_SYNC.address = 8;
    AFE->GEN_SYNC.msb = 1;
    AFE->GEN_SYNC.lsb = 1;

    AFE->MODE_SYNC_IO.address = 8;
    AFE->MODE_SYNC_IO.msb = 18;
    AFE->MODE_SYNC_IO.lsb = 17;

    AFE->RST_FIRST_SYNC.address = 8;
    AFE->RST_FIRST_SYNC.msb = 21;
    AFE->RST_FIRST_SYNC.lsb = 21;

    AFE->RST_SYNC_COUNTER.address = 8;
    AFE->RST_SYNC_COUNTER.msb = 22;
    AFE->RST_SYNC_COUNTER.lsb = 22;

    AFE->CLK_MODE.address = 9;
    AFE->CLK_MODE.msb = 1;
    AFE->CLK_MODE.lsb = 0;

    AFE->DIV_FB_PLL.address = 9;
    AFE->DIV_FB_PLL.msb = 9;
    AFE->DIV_FB_PLL.lsb = 5;

    AFE->MODE_CLK_IO.address = 9;
    AFE->MODE_CLK_IO.msb = 18;
    AFE->MODE_CLK_IO.lsb = 17;

    AFE->PROG_BG_RES.address = 64;
    AFE->PROG_BG_RES.msb = 1;
    AFE->PROG_BG_RES.lsb = 0;

    AFE->SEL_IN_WCT1.address = 69;
    AFE->SEL_IN_WCT1.msb = 3;
    AFE->SEL_IN_WCT1.lsb = 0;

    AFE->SEL_IN_WCT2.address = 69;
    AFE->SEL_IN_WCT2.msb = 7;
    AFE->SEL_IN_WCT2.lsb = 4;

    AFE->SEL_IN_WCT3.address = 69;
    AFE->SEL_IN_WCT3.msb = 11;
    AFE->SEL_IN_WCT3.lsb = 8;

    AFE->WCT1_TO_WCT.address = 69;
    AFE->WCT1_TO_WCT.msb = 12;
    AFE->WCT1_TO_WCT.lsb = 12;

    AFE->WCT2_TO_WCT.address = 69;
    AFE->WCT2_TO_WCT.msb = 13;
    AFE->WCT2_TO_WCT.lsb = 13;

    AFE->WCT3_TO_WCT.address = 69;
    AFE->WCT3_TO_WCT.msb = 14;
    AFE->WCT3_TO_WCT.lsb = 14;

    AFE->WCT2_TO_GCT1.address = 69;
    AFE->WCT2_TO_GCT1.msb = 15;
    AFE->WCT2_TO_GCT1.lsb = 15;

    AFE->WCT3_TO_GCT1.address = 69;
    AFE->WCT3_TO_GCT1.msb = 16;
    AFE->WCT3_TO_GCT1.lsb = 16;

    AFE->WCT3_TO_GCT2.address = 69;
    AFE->WCT3_TO_GCT2.msb = 17;
    AFE->WCT3_TO_GCT2.lsb = 17;

    AFE->WCT1_TO_GCT2.address = 69;
    AFE->WCT1_TO_GCT2.msb = 18;
    AFE->WCT1_TO_GCT2.lsb = 18;

    AFE->WCT1_TO_GCT3.address = 69;
    AFE->WCT1_TO_GCT3.msb = 19;
    AFE->WCT1_TO_GCT3.lsb = 19;

    AFE->WCT2_TO_GCT3.address = 69;
    AFE->WCT2_TO_GCT3.msb = 20;
    AFE->WCT2_TO_GCT3.lsb = 20;

    AFE->DISCON_WCT_FROM_PIN.address = 70;
    AFE->DISCON_WCT_FROM_PIN.msb = 8;
    AFE->DISCON_WCT_FROM_PIN.lsb = 8;

    AFE->CONNECT_TO_CM_IN_E1.address = 72;
    AFE->CONNECT_TO_CM_IN_E1.msb = 0;
    AFE->CONNECT_TO_CM_IN_E1.lsb = 0;

    AFE->CONNECT_TO_CM_IN_E2.address = 72;
    AFE->CONNECT_TO_CM_IN_E2.msb = 1;
    AFE->CONNECT_TO_CM_IN_E2.lsb = 1;

    AFE->CONNECT_TO_CM_IN_E3.address = 72;
    AFE->CONNECT_TO_CM_IN_E3.msb = 2;
    AFE->CONNECT_TO_CM_IN_E3.lsb = 2;

    AFE->CONNECT_TO_CM_IN_E4.address = 72;
    AFE->CONNECT_TO_CM_IN_E4.msb = 3;
    AFE->CONNECT_TO_CM_IN_E4.lsb = 3;

    AFE->CONNECT_TO_CM_IN_E5.address = 71;
    AFE->CONNECT_TO_CM_IN_E5.msb = 0;
    AFE->CONNECT_TO_CM_IN_E5.lsb = 0;

    AFE->CONNECT_TO_CM_IN_E6.address = 71;
    AFE->CONNECT_TO_CM_IN_E6.msb = 1;
    AFE->CONNECT_TO_CM_IN_E6.lsb = 1;

    AFE->ELECTRODE_AVG_ON_CM_PIN.address = 71;
    AFE->ELECTRODE_AVG_ON_CM_PIN.msb = 6;
    AFE->ELECTRODE_AVG_ON_CM_PIN.lsb = 6;

    AFE->SEL_RLD_AMP_REF.address = 71;
    AFE->SEL_RLD_AMP_REF.msb = 7;
    AFE->SEL_RLD_AMP_REF.lsb = 7;

    AFE->PROG_RIN_RLD_AMP.address = 71;
    AFE->PROG_RIN_RLD_AMP.msb = 13;
    AFE->PROG_RIN_RLD_AMP.lsb = 10;

    AFE->CONFIG_RLD_AMP_AS_UGB.address = 71;
    AFE->CONFIG_RLD_AMP_AS_UGB.msb = 14;
    AFE->CONFIG_RLD_AMP_AS_UGB.lsb = 14;

    AFE->SEL_CM_IN.address = 71;
    AFE->SEL_CM_IN.msb = 21;
    AFE->SEL_CM_IN.lsb = 20;

    AFE->CONNECT_OUT_N_RESP.address = 129;
    AFE->CONNECT_OUT_N_RESP.msb = 18;
    AFE->CONNECT_OUT_N_RESP.lsb = 16;

    AFE->CONNECT_OUT_P_RESP.address = 129;
    AFE->CONNECT_OUT_P_RESP.msb = 21;
    AFE->CONNECT_OUT_P_RESP.lsb = 19;

    AFE->EN_OUT_GND_SHORT_RESP.address = 129;
    AFE->EN_OUT_GND_SHORT_RESP.msb = 22;
    AFE->EN_OUT_GND_SHORT_RESP.lsb = 22;

    AFE->PROG_ROUT_TX_RESP.address = 130;
    AFE->PROG_ROUT_TX_RESP.msb = 8;
    AFE->PROG_ROUT_TX_RESP.lsb = 0;

    AFE->PROG_CLOAD_TX_RESP.address = 130;
    AFE->PROG_CLOAD_TX_RESP.msb = 12;
    AFE->PROG_CLOAD_TX_RESP.lsb = 9;

    AFE->PROG_ATTEN_TX_RESP.address = 130;
    AFE->PROG_ATTEN_TX_RESP.msb = 18;
    AFE->PROG_ATTEN_TX_RESP.lsb = 13;

    AFE->SEL_RESP_FREQ.address = 131;
    AFE->SEL_RESP_FREQ.msb = 1;
    AFE->SEL_RESP_FREQ.lsb = 0;

    AFE->SEL_SINE_SQUARE.address = 131;
    AFE->SEL_SINE_SQUARE.msb = 2;
    AFE->SEL_SINE_SQUARE.lsb = 2;

    AFE->TR_SQUARE.address = 131;
    AFE->TR_SQUARE.msb = 5;
    AFE->TR_SQUARE.lsb = 3;

    AFE->SEL_AC_DC.address = 131;
    AFE->SEL_AC_DC.msb = 6;
    AFE->SEL_AC_DC.lsb = 6;

    AFE->TEST_PAT_DC_CODE.address = 131;
    AFE->TEST_PAT_DC_CODE.msb = 12;
    AFE->TEST_PAT_DC_CODE.lsb = 7;

    AFE->EN_DIV_TEST_PAT.address = 131;
    AFE->EN_DIV_TEST_PAT.msb = 19;
    AFE->EN_DIV_TEST_PAT.lsb = 19;

    AFE->DIV_FACTOR_TEST_PAT.address = 131;
    AFE->DIV_FACTOR_TEST_PAT.msb = 23;
    AFE->DIV_FACTOR_TEST_PAT.lsb = 20;

    AFE->PHASE_STEP_SINE_SQUARE.address = 132;
    AFE->PHASE_STEP_SINE_SQUARE.msb = 19;
    AFE->PHASE_STEP_SINE_SQUARE.lsb = 0;

    AFE->SET_FREQ_USING_PHASE.address = 132;
    AFE->SET_FREQ_USING_PHASE.msb = 23;
    AFE->SET_FREQ_USING_PHASE.lsb = 23;

    AFE->CONNECT_INA_P_RESP.address = 135;
    AFE->CONNECT_INA_P_RESP.msb = 2;
    AFE->CONNECT_INA_P_RESP.lsb = 0;

    AFE->CONNECT_INA_N_RESP.address = 135;
    AFE->CONNECT_INA_N_RESP.msb = 5;
    AFE->CONNECT_INA_N_RESP.lsb = 3;

    AFE->CONNECT_RESP_IN1_TO_E7.address = 135;
    AFE->CONNECT_RESP_IN1_TO_E7.msb = 6;
    AFE->CONNECT_RESP_IN1_TO_E7.lsb = 6;

    AFE->CONNECT_RESP_IN2_TO_E8.address = 135;
    AFE->CONNECT_RESP_IN2_TO_E8.msb = 7;
    AFE->CONNECT_RESP_IN2_TO_E8.lsb = 7;

    AFE->BYP_RES_EMI_RESP.address = 136;
    AFE->BYP_RES_EMI_RESP.msb = 0;
    AFE->BYP_RES_EMI_RESP.lsb = 0;

    AFE->PROG_HPF_CAP_RESP.address = 136;
    AFE->PROG_HPF_CAP_RESP.msb = 2;
    AFE->PROG_HPF_CAP_RESP.lsb = 1;

    AFE->PROG_HPF_RES_RESP.address = 136;
    AFE->PROG_HPF_RES_RESP.msb = 4;
    AFE->PROG_HPF_RES_RESP.lsb = 3;

    AFE->PROG_GAIN_INA_RESP.address = 136;
    AFE->PROG_GAIN_INA_RESP.msb = 7;
    AFE->PROG_GAIN_INA_RESP.lsb = 5;

    AFE->INC_RESP_HPF_CORNER.address = 136;
    AFE->INC_RESP_HPF_CORNER.msb = 9;
    AFE->INC_RESP_HPF_CORNER.lsb = 9;

    AFE->PROG_GAIN_PGA_RESP.address = 136;
    AFE->PROG_GAIN_PGA_RESP.msb = 18;
    AFE->PROG_GAIN_PGA_RESP.lsb = 16;

    AFE->RESP_PHASE_COMPARE_EN.address = 137;
    AFE->RESP_PHASE_COMPARE_EN.msb = 0;
    AFE->RESP_PHASE_COMPARE_EN.lsb = 0;

    AFE->RESP_PHASE_COMPARE_NUMAV.address = 137;
    AFE->RESP_PHASE_COMPARE_NUMAV.msb = 3;
    AFE->RESP_PHASE_COMPARE_NUMAV.lsb = 1;

    AFE->RESP_PHASE_RECALCULATE.address = 137;
    AFE->RESP_PHASE_RECALCULATE.msb = 5;
    AFE->RESP_PHASE_RECALCULATE.lsb = 5;

    AFE->DIS_RESP_PHASE_MONITOR.address = 137;
    AFE->DIS_RESP_PHASE_MONITOR.msb = 6;
    AFE->DIS_RESP_PHASE_MONITOR.lsb = 6;

    AFE->RESP_CLK_PHASE_ERROR_THR.address = 137;
    AFE->RESP_CLK_PHASE_ERROR_THR.msb = 22;
    AFE->RESP_CLK_PHASE_ERROR_THR.lsb = 16;

    AFE->RESP_BASELINE_ESTIMATE_EN.address = 138;
    AFE->RESP_BASELINE_ESTIMATE_EN.msb = 0;
    AFE->RESP_BASELINE_ESTIMATE_EN.lsb = 0;

    AFE->RESP_BASELINE_NUMAV.address = 138;
    AFE->RESP_BASELINE_NUMAV.msb = 3;
    AFE->RESP_BASELINE_NUMAV.lsb = 1;

    AFE->RESP_BASELINE_RECALCULATE.address = 138;
    AFE->RESP_BASELINE_RECALCULATE.msb = 5;
    AFE->RESP_BASELINE_RECALCULATE.lsb = 5;

    AFE->RESP_DR_SEL.address = 139;
    AFE->RESP_DR_SEL.msb = 2;
    AFE->RESP_DR_SEL.lsb = 0;

    AFE->RESP_LPF3_ATTN_INC.address = 139;
    AFE->RESP_LPF3_ATTN_INC.msb = 3;
    AFE->RESP_LPF3_ATTN_INC.lsb = 3;

    AFE->RESP_EN_GLITCH_FILT.address = 139;
    AFE->RESP_EN_GLITCH_FILT.msb = 5;
    AFE->RESP_EN_GLITCH_FILT.lsb = 5;

    AFE->RESP_EN_8Hz_LPF.address = 139;
    AFE->RESP_EN_8Hz_LPF.msb = 7;
    AFE->RESP_EN_8Hz_LPF.lsb = 7;

    AFE->RESP_SAT_DET_EN.address = 140;
    AFE->RESP_SAT_DET_EN.msb = 0;
    AFE->RESP_SAT_DET_EN.lsb = 0;

    AFE->RESP_SAT_DET_THR.address = 140;
    AFE->RESP_SAT_DET_THR.msb = 9;
    AFE->RESP_SAT_DET_THR.lsb = 2;

    AFE->RESP_SAT_OBS_TIME.address = 140;
    AFE->RESP_SAT_OBS_TIME.msb = 23;
    AFE->RESP_SAT_OBS_TIME.lsb = 10;

    AFE->CONNECT_INA_N_ECG_CH1.address = 195;
    AFE->CONNECT_INA_N_ECG_CH1.msb = 3;
    AFE->CONNECT_INA_N_ECG_CH1.lsb = 0;

    AFE->CONNECT_INA_P_ECG_CH1.address = 195;
    AFE->CONNECT_INA_P_ECG_CH1.msb = 7;
    AFE->CONNECT_INA_P_ECG_CH1.lsb = 4;

    AFE->PROG_GAIN_INA_ECG_CH1.address = 195;
    AFE->PROG_GAIN_INA_ECG_CH1.msb = 10;
    AFE->PROG_GAIN_INA_ECG_CH1.lsb = 8;

    AFE->CONNECT_INA_N_ECG_CH2.address = 196;
    AFE->CONNECT_INA_N_ECG_CH2.msb = 3;
    AFE->CONNECT_INA_N_ECG_CH2.lsb = 0;

    AFE->CONNECT_INA_P_ECG_CH2.address = 196;
    AFE->CONNECT_INA_P_ECG_CH2.msb = 7;
    AFE->CONNECT_INA_P_ECG_CH2.lsb = 4;

    AFE->PROG_GAIN_INA_ECG_CH2.address = 196;
    AFE->PROG_GAIN_INA_ECG_CH2.msb = 10;
    AFE->PROG_GAIN_INA_ECG_CH2.lsb = 8;

    AFE->CONNECT_INA_N_ECG_CH3.address = 197;
    AFE->CONNECT_INA_N_ECG_CH3.msb = 3;
    AFE->CONNECT_INA_N_ECG_CH3.lsb = 0;

    AFE->CONNECT_INA_P_ECG_CH3.address = 197;
    AFE->CONNECT_INA_P_ECG_CH3.msb = 7;
    AFE->CONNECT_INA_P_ECG_CH3.lsb = 4;

    AFE->PROG_GAIN_INA_ECG_CH3.address = 197;
    AFE->PROG_GAIN_INA_ECG_CH3.msb = 10;
    AFE->PROG_GAIN_INA_ECG_CH3.lsb = 8;

    AFE->CONNECT_INA_N_ECG_CH4.address = 198;
    AFE->CONNECT_INA_N_ECG_CH4.msb = 3;
    AFE->CONNECT_INA_N_ECG_CH4.lsb = 0;

    AFE->CONNECT_INA_P_ECG_CH4.address = 198;
    AFE->CONNECT_INA_P_ECG_CH4.msb = 7;
    AFE->CONNECT_INA_P_ECG_CH4.lsb = 4;

    AFE->PROG_GAIN_INA_ECG_CH4.address = 198;
    AFE->PROG_GAIN_INA_ECG_CH4.msb = 10;
    AFE->PROG_GAIN_INA_ECG_CH4.lsb = 8;

    AFE->ECG_DIG_LPF_SEL.address = 203;
    AFE->ECG_DIG_LPF_SEL.msb = 1;
    AFE->ECG_DIG_LPF_SEL.lsb = 0;

    AFE->ECG_DR_SEL.address = 203;
    AFE->ECG_DR_SEL.msb = 7;
    AFE->ECG_DR_SEL.lsb = 4;

    AFE->ECG_LPF3_ATTN_INC.address = 203;
    AFE->ECG_LPF3_ATTN_INC.msb = 9;
    AFE->ECG_LPF3_ATTN_INC.lsb = 9;

    AFE->EN_ECG_2CH_AVG.address = 203;
    AFE->EN_ECG_2CH_AVG.msb = 23;
    AFE->EN_ECG_2CH_AVG.lsb = 23;

    AFE->SAT_DET_EN_ECG_CH1.address = 204;
    AFE->SAT_DET_EN_ECG_CH1.msb = 0;
    AFE->SAT_DET_EN_ECG_CH1.lsb = 0;

    AFE->SAT_DET_EN_ECG_CH2.address = 204;
    AFE->SAT_DET_EN_ECG_CH2.msb = 1;
    AFE->SAT_DET_EN_ECG_CH2.lsb = 1;

    AFE->SAT_DET_EN_ECG_CH3.address = 204;
    AFE->SAT_DET_EN_ECG_CH3.msb = 2;
    AFE->SAT_DET_EN_ECG_CH3.lsb = 2;

    AFE->SAT_DET_EN_ECG_CH4.address = 204;
    AFE->SAT_DET_EN_ECG_CH4.msb = 3;
    AFE->SAT_DET_EN_ECG_CH4.lsb = 3;

    AFE->SAT_DET_THR_CHOOSE_ECG_CH1.address = 204;
    AFE->SAT_DET_THR_CHOOSE_ECG_CH1.msb = 8;
    AFE->SAT_DET_THR_CHOOSE_ECG_CH1.lsb = 8;

    AFE->SAT_DET_THR_CHOOSE_ECG_CH2.address = 204;
    AFE->SAT_DET_THR_CHOOSE_ECG_CH2.msb = 9;
    AFE->SAT_DET_THR_CHOOSE_ECG_CH2.lsb = 9;

    AFE->SAT_DET_THR_CHOOSE_ECG_CH3.address = 204;
    AFE->SAT_DET_THR_CHOOSE_ECG_CH3.msb = 10;
    AFE->SAT_DET_THR_CHOOSE_ECG_CH3.lsb = 10;

    AFE->SAT_DET_THR_CHOOSE_ECG_CH4.address = 204;
    AFE->SAT_DET_THR_CHOOSE_ECG_CH4.msb = 11;
    AFE->SAT_DET_THR_CHOOSE_ECG_CH4.lsb = 11;

    AFE->ECG_SAT1_DET_THR.address = 205;
    AFE->ECG_SAT1_DET_THR.msb = 7;
    AFE->ECG_SAT1_DET_THR.lsb = 0;

    AFE->ECG_SAT2_DET_THR.address = 205;
    AFE->ECG_SAT2_DET_THR.msb = 19;
    AFE->ECG_SAT2_DET_THR.lsb = 12;

    AFE->ECG_SAT_OBS_TIME.address = 206;
    AFE->ECG_SAT_OBS_TIME.msb = 13;
    AFE->ECG_SAT_OBS_TIME.lsb = 0;

    AFE->HS_SAT_DET_EN.address = 207;
    AFE->HS_SAT_DET_EN.msb = 0;
    AFE->HS_SAT_DET_EN.lsb = 0;

    AFE->HS_SAT_DET_WIDTH.address = 207;
    AFE->HS_SAT_DET_WIDTH.msb = 10;
    AFE->HS_SAT_DET_WIDTH.lsb = 1;

    AFE->HS_SAT_DET_THR.address = 207;
    AFE->HS_SAT_DET_THR.msb = 20;
    AFE->HS_SAT_DET_THR.lsb = 12;

    AFE->HS_SAT_DET_THR_HYT.address = 208;
    AFE->HS_SAT_DET_THR_HYT.msb = 8;
    AFE->HS_SAT_DET_THR_HYT.lsb = 0;

    AFE->DIGITAL_CLAMP_EN.address = 208;
    AFE->DIGITAL_CLAMP_EN.msb = 9;
    AFE->DIGITAL_CLAMP_EN.lsb = 9;

    AFE->DIGITAL_CLAMP_THR.address = 208;
    AFE->DIGITAL_CLAMP_THR.msb = 18;
    AFE->DIGITAL_CLAMP_THR.lsb = 10;

    AFE->DIS_CHOP_ECG_SAT_MUX_SEL.address = 208;
    AFE->DIS_CHOP_ECG_SAT_MUX_SEL.msb = 19;
    AFE->DIS_CHOP_ECG_SAT_MUX_SEL.lsb = 19;

    AFE->DIS_PACE_ECG_SAT_MUX_SEL.address = 208;
    AFE->DIS_PACE_ECG_SAT_MUX_SEL.msb = 20;
    AFE->DIS_PACE_ECG_SAT_MUX_SEL.lsb = 20;

    AFE->DIS_CHOP_ON_DC_LOD.address = 209;
    AFE->DIS_CHOP_ON_DC_LOD.msb = 0;
    AFE->DIS_CHOP_ON_DC_LOD.lsb = 0;

    AFE->DIS_CHOP_ON_AC_LOD.address = 209;
    AFE->DIS_CHOP_ON_AC_LOD.msb = 1;
    AFE->DIS_CHOP_ON_AC_LOD.lsb = 1;

    AFE->DIS_CHOP_ON_ECG_SAT.address = 209;
    AFE->DIS_CHOP_ON_ECG_SAT.msb = 9;
    AFE->DIS_CHOP_ON_ECG_SAT.lsb = 6;

    AFE->DIS_PACE_ON_DC_LOD.address = 209;
    AFE->DIS_PACE_ON_DC_LOD.msb = 2;
    AFE->DIS_PACE_ON_DC_LOD.lsb = 2;

    AFE->DIS_PACE_ON_AC_LOD.address = 209;
    AFE->DIS_PACE_ON_AC_LOD.msb = 3;
    AFE->DIS_PACE_ON_AC_LOD.lsb = 3;

    AFE->DIS_PACE_ON_ECG_SAT.address = 209;
    AFE->DIS_PACE_ON_ECG_SAT.msb = 4;
    AFE->DIS_PACE_ON_ECG_SAT.lsb = 4;

    AFE->COMP_SEL_DCLOD_E1.address = 255;
    AFE->COMP_SEL_DCLOD_E1.msb = 1;
    AFE->COMP_SEL_DCLOD_E1.lsb = 0;

    AFE->COMP_SEL_DCLOD_E2.address = 255;
    AFE->COMP_SEL_DCLOD_E2.msb = 3;
    AFE->COMP_SEL_DCLOD_E2.lsb = 2;

    AFE->COMP_SEL_DCLOD_E3.address = 255;
    AFE->COMP_SEL_DCLOD_E3.msb = 5;
    AFE->COMP_SEL_DCLOD_E3.lsb = 4;

    AFE->COMP_SEL_DCLOD_E4.address = 255;
    AFE->COMP_SEL_DCLOD_E4.msb = 7;
    AFE->COMP_SEL_DCLOD_E4.lsb = 6;

    AFE->COMP_SEL_DCLOD_E5.address = 255;
    AFE->COMP_SEL_DCLOD_E5.msb = 9;
    AFE->COMP_SEL_DCLOD_E5.lsb = 8;

    AFE->COMP_SEL_DCLOD_E6.address = 255;
    AFE->COMP_SEL_DCLOD_E6.msb = 11;
    AFE->COMP_SEL_DCLOD_E6.lsb = 10;

    AFE->COMP_SEL_DCLOD_CM.address = 255;
    AFE->COMP_SEL_DCLOD_CM.msb = 23;
    AFE->COMP_SEL_DCLOD_CM.lsb = 22;

    AFE->COMP_SEL_DCLOD_RLD.address = 255;
    AFE->COMP_SEL_DCLOD_RLD.msb = 21;
    AFE->COMP_SEL_DCLOD_RLD.lsb = 20;

    AFE->PROG_LVL_LO_RBIAS_LOD.address = 256;
    AFE->PROG_LVL_LO_RBIAS_LOD.msb = 1;
    AFE->PROG_LVL_LO_RBIAS_LOD.lsb = 0;

    AFE->PROG_LVL_HI_RBIAS_LOD.address = 256;
    AFE->PROG_LVL_HI_RBIAS_LOD.msb = 3;
    AFE->PROG_LVL_HI_RBIAS_LOD.lsb = 2;

    AFE->PROG_THR_LOW_COMP_RBIAS_LOD.address = 256;
    AFE->PROG_THR_LOW_COMP_RBIAS_LOD.msb = 5;
    AFE->PROG_THR_LOW_COMP_RBIAS_LOD.lsb = 4;

    AFE->PROG_THR_HIGH_COMP_RBIAS_LOD.address = 256;
    AFE->PROG_THR_HIGH_COMP_RBIAS_LOD.msb = 7;
    AFE->PROG_THR_HIGH_COMP_RBIAS_LOD.lsb = 6;

    AFE->PROG_EMI_FILT_R.address = 256;
    AFE->PROG_EMI_FILT_R.msb = 13;
    AFE->PROG_EMI_FILT_R.lsb = 12;

    AFE->PROG_EMI_FILT_C.address = 256;
    AFE->PROG_EMI_FILT_C.msb = 17;
    AFE->PROG_EMI_FILT_C.lsb = 15;

    AFE->PROG_RBIAS.address = 256;
    AFE->PROG_RBIAS.msb = 19;
    AFE->PROG_RBIAS.lsb = 18;

    AFE->SEL_RBIAS_CONN_E1.address = 257;
    AFE->SEL_RBIAS_CONN_E1.msb = 1;
    AFE->SEL_RBIAS_CONN_E1.lsb = 0;

    AFE->SEL_RBIAS_CONN_E2.address = 257;
    AFE->SEL_RBIAS_CONN_E2.msb = 3;
    AFE->SEL_RBIAS_CONN_E2.lsb = 2;

    AFE->SEL_RBIAS_CONN_E3.address = 257;
    AFE->SEL_RBIAS_CONN_E3.msb = 5;
    AFE->SEL_RBIAS_CONN_E3.lsb = 4;

    AFE->SEL_RBIAS_CONN_E4.address = 257;
    AFE->SEL_RBIAS_CONN_E4.msb = 7;
    AFE->SEL_RBIAS_CONN_E4.lsb = 6;

    AFE->SEL_RBIAS_CONN_E5.address = 257;
    AFE->SEL_RBIAS_CONN_E5.msb = 9;
    AFE->SEL_RBIAS_CONN_E5.lsb = 8;

    AFE->SEL_RBIAS_CONN_E6.address = 257;
    AFE->SEL_RBIAS_CONN_E6.msb = 11;
    AFE->SEL_RBIAS_CONN_E6.lsb = 10;

    AFE->SEL_IBIAS_CONN_E1.address = 258;
    AFE->SEL_IBIAS_CONN_E1.msb = 1;
    AFE->SEL_IBIAS_CONN_E1.lsb = 0;

    AFE->SEL_IBIAS_CONN_E2.address = 258;
    AFE->SEL_IBIAS_CONN_E2.msb = 3;
    AFE->SEL_IBIAS_CONN_E2.lsb = 2;

    AFE->SEL_IBIAS_CONN_E3.address = 258;
    AFE->SEL_IBIAS_CONN_E3.msb = 5;
    AFE->SEL_IBIAS_CONN_E3.lsb = 4;

    AFE->SEL_IBIAS_CONN_E4.address = 258;
    AFE->SEL_IBIAS_CONN_E4.msb = 7;
    AFE->SEL_IBIAS_CONN_E4.lsb = 6;

    AFE->SEL_IBIAS_CONN_E5.address = 258;
    AFE->SEL_IBIAS_CONN_E5.msb = 9;
    AFE->SEL_IBIAS_CONN_E5.lsb = 8;

    AFE->SEL_IBIAS_CONN_E6.address = 258;
    AFE->SEL_IBIAS_CONN_E6.msb = 11;
    AFE->SEL_IBIAS_CONN_E6.lsb = 10;

    AFE->PROG_IBIAS_LOD.address = 260;
    AFE->PROG_IBIAS_LOD.msb = 3;
    AFE->PROG_IBIAS_LOD.lsb = 1;

    AFE->PROG_DOWN_CURR_ON_RLD.address = 259;
    AFE->PROG_DOWN_CURR_ON_RLD.msb = 4;
    AFE->PROG_DOWN_CURR_ON_RLD.lsb = 1;

    AFE->PROG_THR_HIGH_COMP_IBIAS_LOD.address = 259;
    AFE->PROG_THR_HIGH_COMP_IBIAS_LOD.msb = 6;
    AFE->PROG_THR_HIGH_COMP_IBIAS_LOD.lsb = 5;

    AFE->PROG_THR_LOW_COMP_IBIAS_LOD.address = 259;
    AFE->PROG_THR_LOW_COMP_IBIAS_LOD.msb = 9;
    AFE->PROG_THR_LOW_COMP_IBIAS_LOD.lsb = 7;

    AFE->PROG_THR_HIGH_COMP_CM_LOD.address = 259;
    AFE->PROG_THR_HIGH_COMP_CM_LOD.msb = 11;
    AFE->PROG_THR_HIGH_COMP_CM_LOD.lsb = 10;

    AFE->PROG_THR_LOW_COMP_CM_LOD.address = 259;
    AFE->PROG_THR_LOW_COMP_CM_LOD.msb = 13;
    AFE->PROG_THR_LOW_COMP_CM_LOD.lsb = 12;

    AFE->PROG_THR_HIGH_COMP_RLD_LOD.address = 259;
    AFE->PROG_THR_HIGH_COMP_RLD_LOD.msb = 14;
    AFE->PROG_THR_HIGH_COMP_RLD_LOD.lsb = 14;

    AFE->PROG_THR_LOW_COMP_RLD_LOD.address = 259;
    AFE->PROG_THR_LOW_COMP_RLD_LOD.msb = 15;
    AFE->PROG_THR_LOW_COMP_RLD_LOD.lsb = 15;

    AFE->SWITCH_VDD_THR.address = 260;
    AFE->SWITCH_VDD_THR.msb = 16;
    AFE->SWITCH_VDD_THR.lsb = 16;

    AFE->LEAD_DCLOD_DET_WIDTH.address = 261;
    AFE->LEAD_DCLOD_DET_WIDTH.msb = 9;
    AFE->LEAD_DCLOD_DET_WIDTH.lsb = 0;

    AFE->SEL_AC_LEAD_BIAS_CONN_E1.address = 262;
    AFE->SEL_AC_LEAD_BIAS_CONN_E1.msb = 1;
    AFE->SEL_AC_LEAD_BIAS_CONN_E1.lsb = 0;

    AFE->SEL_AC_LEAD_BIAS_CONN_E2.address = 262;
    AFE->SEL_AC_LEAD_BIAS_CONN_E2.msb = 3;
    AFE->SEL_AC_LEAD_BIAS_CONN_E2.lsb = 2;

    AFE->SEL_AC_LEAD_BIAS_CONN_E3.address = 262;
    AFE->SEL_AC_LEAD_BIAS_CONN_E3.msb = 5;
    AFE->SEL_AC_LEAD_BIAS_CONN_E3.lsb = 4;

    AFE->SEL_AC_LEAD_BIAS_CONN_E4.address = 262;
    AFE->SEL_AC_LEAD_BIAS_CONN_E4.msb = 7;
    AFE->SEL_AC_LEAD_BIAS_CONN_E4.lsb = 6;

    AFE->SEL_AC_LEAD_BIAS_CONN_E5.address = 262;
    AFE->SEL_AC_LEAD_BIAS_CONN_E5.msb = 9;
    AFE->SEL_AC_LEAD_BIAS_CONN_E5.lsb = 8;

    AFE->SEL_AC_LEAD_BIAS_CONN_E6.address = 262;
    AFE->SEL_AC_LEAD_BIAS_CONN_E6.msb = 11;
    AFE->SEL_AC_LEAD_BIAS_CONN_E6.lsb = 10;

    AFE->PROG_AC_LEAD_CAP.address = 263;
    AFE->PROG_AC_LEAD_CAP.msb = 1;
    AFE->PROG_AC_LEAD_CAP.lsb = 0;

    AFE->PROG_AC_LEAD_EXC_AMPL.address = 263;
    AFE->PROG_AC_LEAD_EXC_AMPL.msb = 4;
    AFE->PROG_AC_LEAD_EXC_AMPL.lsb = 2;

    AFE->AC_LEAD_ON_TEST_PIN.address = 263;
    AFE->AC_LEAD_ON_TEST_PIN.msb = 7;
    AFE->AC_LEAD_ON_TEST_PIN.lsb = 7;

    AFE->AC_LEAD_USING_RES.address = 263;
    AFE->AC_LEAD_USING_RES.msb = 11;
    AFE->AC_LEAD_USING_RES.lsb = 11;

    AFE->AC_LEAD_GAIN.address = 264;
    AFE->AC_LEAD_GAIN.msb = 3;
    AFE->AC_LEAD_GAIN.lsb = 0;

    AFE->AC_LEAD_DEC_FACTOR.address = 264;
    AFE->AC_LEAD_DEC_FACTOR.msb = 8;
    AFE->AC_LEAD_DEC_FACTOR.lsb = 5;

    AFE->AC_LEAD_OBS_TIME.address = 264;
    AFE->AC_LEAD_OBS_TIME.msb = 19;
    AFE->AC_LEAD_OBS_TIME.lsb = 10;

    AFE->DIV_FACTOR_AC_LEAD_CLK.address = 264;
    AFE->DIV_FACTOR_AC_LEAD_CLK.msb = 23;
    AFE->DIV_FACTOR_AC_LEAD_CLK.lsb = 21;

    AFE->AC_LEAD_AMPL_THR_H.address = 265;
    AFE->AC_LEAD_AMPL_THR_H.msb = 11;
    AFE->AC_LEAD_AMPL_THR_H.lsb = 0;

    AFE->AC_LEAD_AMPL_THR_L.address = 265;
    AFE->AC_LEAD_AMPL_THR_L.msb = 23;
    AFE->AC_LEAD_AMPL_THR_L.lsb = 12;

    AFE->PHASE_STEP_AC_LEAD.address = 266;
    AFE->PHASE_STEP_AC_LEAD.msb = 19;
    AFE->PHASE_STEP_AC_LEAD.lsb = 0;

    AFE->SET_AC_LEAD_FREQ_USING_PHASE.address = 266;
    AFE->SET_AC_LEAD_FREQ_USING_PHASE.msb = 20;
    AFE->SET_AC_LEAD_FREQ_USING_PHASE.lsb = 20;

    AFE->INPUT_SEL_PACE_CH1.address = 320;
    AFE->INPUT_SEL_PACE_CH1.msb = 1;
    AFE->INPUT_SEL_PACE_CH1.lsb = 0;

    AFE->INPUT_SEL_PACE_CH2.address = 320;
    AFE->INPUT_SEL_PACE_CH2.msb = 5;
    AFE->INPUT_SEL_PACE_CH2.lsb = 4;

    AFE->AC_LEAD_NOTCH_EN_PACE_CH1.address = 321;
    AFE->AC_LEAD_NOTCH_EN_PACE_CH1.msb = 0;
    AFE->AC_LEAD_NOTCH_EN_PACE_CH1.lsb = 0;

    AFE->AC_LEAD_NOTCH_EN_PACE_CH2.address = 321;
    AFE->AC_LEAD_NOTCH_EN_PACE_CH2.msb = 1;
    AFE->AC_LEAD_NOTCH_EN_PACE_CH2.lsb = 1;

    AFE->INT_EN_PACE_CH1.address = 322;
    AFE->INT_EN_PACE_CH1.msb = 0;
    AFE->INT_EN_PACE_CH1.lsb = 0;

    AFE->INT_EN_PACE_CH2.address = 322;
    AFE->INT_EN_PACE_CH2.msb = 1;
    AFE->INT_EN_PACE_CH2.lsb = 1;

    AFE->EXT_OUT_EN_PACE_CH1.address = 322;
    AFE->EXT_OUT_EN_PACE_CH1.msb = 4;
    AFE->EXT_OUT_EN_PACE_CH1.lsb = 4;

    AFE->EXT_OUT_EN_PACE_CH2.address = 322;
    AFE->EXT_OUT_EN_PACE_CH2.msb = 5;
    AFE->EXT_OUT_EN_PACE_CH2.lsb = 5;

    AFE->PACE_EXT_DR_SEL.address = 322;
    AFE->PACE_EXT_DR_SEL.msb = 18;
    AFE->PACE_EXT_DR_SEL.lsb = 16;

    AFE->T_OBS_PACE_EDGE.address = 324;
    AFE->T_OBS_PACE_EDGE.msb = 1;
    AFE->T_OBS_PACE_EDGE.lsb = 0;

    AFE->AD_EDGE_THR_REG.address = 324;
    AFE->AD_EDGE_THR_REG.msb = 17;
    AFE->AD_EDGE_THR_REG.lsb = 4;

    AFE->SR1.address = 325;
    AFE->SR1.msb = 3;
    AFE->SR1.lsb = 0;

    AFE->SR2.address = 325;
    AFE->SR2.msb = 7;
    AFE->SR2.lsb = 4;

    AFE->SR3.address = 325;
    AFE->SR3.msb = 11;
    AFE->SR3.lsb = 8;

    AFE->SR4.address = 325;
    AFE->SR4.msb = 15;
    AFE->SR4.lsb = 12;

    AFE->SR5.address = 325;
    AFE->SR5.msb = 19;
    AFE->SR5.lsb = 16;

    AFE->SR6.address = 325;
    AFE->SR6.msb = 23;
    AFE->SR6.lsb = 20;

    AFE->FOM_THR_REG1.address = 326;
    AFE->FOM_THR_REG1.msb = 13;
    AFE->FOM_THR_REG1.lsb = 0;

    AFE->FOM_THR_REG2.address = 327;
    AFE->FOM_THR_REG2.msb = 13;
    AFE->FOM_THR_REG2.lsb = 0;

    AFE->FOM_THR_REG3.address = 328;
    AFE->FOM_THR_REG3.msb = 13;
    AFE->FOM_THR_REG3.lsb = 0;

    AFE->NTR_MAX.address = 342;
    AFE->NTR_MAX.msb = 9;
    AFE->NTR_MAX.lsb = 4;

    AFE->NTR_TIMEOUT.address = 342;
    AFE->NTR_TIMEOUT.msb = 19;
    AFE->NTR_TIMEOUT.lsb = 12;

    AFE->SLOPE_BASE_LVL_SCALE.address = 343;
    AFE->SLOPE_BASE_LVL_SCALE.msb = 4;
    AFE->SLOPE_BASE_LVL_SCALE.lsb = 0;

    AFE->DYN_FOM_THR_SCALE.address = 343;
    AFE->DYN_FOM_THR_SCALE.msb = 10;
    AFE->DYN_FOM_THR_SCALE.lsb = 8;

    AFE->DYN_AMPL_THR_SCALE.address = 343;
    AFE->DYN_AMPL_THR_SCALE.msb = 20;
    AFE->DYN_AMPL_THR_SCALE.lsb = 16;

    AFE->T_PW_PACE_MIN.address = 344;
    AFE->T_PW_PACE_MIN.msb = 9;
    AFE->T_PW_PACE_MIN.lsb = 0;

    AFE->T_PW_PACE_MAX.address = 344;
    AFE->T_PW_PACE_MAX.msb = 21;
    AFE->T_PW_PACE_MAX.lsb = 12;

    AFE->T_PACE_WINDOW.address = 345;
    AFE->T_PACE_WINDOW.msb = 9;
    AFE->T_PACE_WINDOW.lsb = 0;

    AFE->T_PW_PACE1.address = 346;
    AFE->T_PW_PACE1.msb = 9;
    AFE->T_PW_PACE1.lsb = 0;

    AFE->T_PW_PACE2.address = 347;
    AFE->T_PW_PACE2.msb = 9;
    AFE->T_PW_PACE2.lsb = 0;

    AFE->T_PW_PACE3.address = 348;
    AFE->T_PW_PACE3.msb = 9;
    AFE->T_PW_PACE3.lsb = 0;

    AFE->T_PW_PACE4.address = 349;
    AFE->T_PW_PACE4.msb = 9;
    AFE->T_PW_PACE4.lsb = 0;

    AFE->T_PW_PACE5.address = 350;
    AFE->T_PW_PACE5.msb = 9;
    AFE->T_PW_PACE5.lsb = 0;

    AFE->T_PW_PACE6.address = 351;
    AFE->T_PW_PACE6.msb = 9;
    AFE->T_PW_PACE6.lsb = 0;

    AFE->T_PW_PACE7.address = 352;
    AFE->T_PW_PACE7.msb = 9;
    AFE->T_PW_PACE7.lsb = 0;

    AFE->T_PW_PACE8.address = 353;
    AFE->T_PW_PACE8.msb = 9;
    AFE->T_PW_PACE8.lsb = 0;

    AFE->AMPL_THR_PACE1.address = 346;
    AFE->AMPL_THR_PACE1.msb = 23;
    AFE->AMPL_THR_PACE1.lsb = 10;

    AFE->AMPL_THR_PACE2.address = 347;
    AFE->AMPL_THR_PACE2.msb = 23;
    AFE->AMPL_THR_PACE2.lsb = 10;

    AFE->AMPL_THR_PACE3.address = 348;
    AFE->AMPL_THR_PACE3.msb = 23;
    AFE->AMPL_THR_PACE3.lsb = 10;

    AFE->AMPL_THR_PACE4.address = 349;
    AFE->AMPL_THR_PACE4.msb = 23;
    AFE->AMPL_THR_PACE4.lsb = 10;

    AFE->AMPL_THR_PACE5.address = 350;
    AFE->AMPL_THR_PACE5.msb = 23;
    AFE->AMPL_THR_PACE5.lsb = 10;

    AFE->AMPL_THR_PACE6.address = 351;
    AFE->AMPL_THR_PACE6.msb = 23;
    AFE->AMPL_THR_PACE6.lsb = 10;

    AFE->AMPL_THR_PACE7.address = 352;
    AFE->AMPL_THR_PACE7.msb = 23;
    AFE->AMPL_THR_PACE7.lsb = 10;

    AFE->AMPL_THR_PACE8.address = 353;
    AFE->AMPL_THR_PACE8.msb = 23;
    AFE->AMPL_THR_PACE8.lsb = 10;

    AFE->NW_BW.address = 354;
    AFE->NW_BW.msb = 13;
    AFE->NW_BW.lsb = 0;

    AFE->NW_RW1.address = 355;
    AFE->NW_RW1.msb = 13;
    AFE->NW_RW1.lsb = 0;

    AFE->NW_RW2.address = 356;
    AFE->NW_RW2.msb = 13;
    AFE->NW_RW2.lsb = 0;

    AFE->NW_RW3.address = 357;
    AFE->NW_RW3.msb = 13;
    AFE->NW_RW3.lsb = 0;

    AFE->HYST_RW1.address = 355;
    AFE->HYST_RW1.msb = 18;
    AFE->HYST_RW1.lsb = 16;

    AFE->HYST_RW2.address = 356;
    AFE->HYST_RW2.msb = 18;
    AFE->HYST_RW2.lsb = 16;

    AFE->HYST_RW3.address = 357;
    AFE->HYST_RW3.msb = 18;
    AFE->HYST_RW3.lsb = 16;

    AFE->NUM_PACE_VALID_COMBINE.address = 358;
    AFE->NUM_PACE_VALID_COMBINE.msb = 1;
    AFE->NUM_PACE_VALID_COMBINE.lsb = 0;

    AFE->WINDOW_PACE_VALID_COMBINE.address = 358;
    AFE->WINDOW_PACE_VALID_COMBINE.msb = 3;
    AFE->WINDOW_PACE_VALID_COMBINE.lsb = 2;

    AFE->SCALE_PACE_AMPL.address = 358;
    AFE->SCALE_PACE_AMPL.msb = 7;
    AFE->SCALE_PACE_AMPL.lsb = 6;

    AFE->SCALE_PACE_WIDTH.address = 358;
    AFE->SCALE_PACE_WIDTH.msb = 9;
    AFE->SCALE_PACE_WIDTH.lsb = 8;

    AFE->EN_PACE_FIFO.address = 384;
    AFE->EN_PACE_FIFO.msb = 0;
    AFE->EN_PACE_FIFO.lsb = 0;

    AFE->REG_WM_PACE_FIFO.address = 384;
    AFE->REG_WM_PACE_FIFO.msb = 14;
    AFE->REG_WM_PACE_FIFO.lsb = 4;

    AFE->EN_TIMESTAMP_WORD_PACE_FIFO.address = 384;
    AFE->EN_TIMESTAMP_WORD_PACE_FIFO.msb = 20;
    AFE->EN_TIMESTAMP_WORD_PACE_FIFO.lsb = 20;

    AFE->EN_CHKSUM_WORD_PACE_FIFO.address = 384;
    AFE->EN_CHKSUM_WORD_PACE_FIFO.msb = 21;
    AFE->EN_CHKSUM_WORD_PACE_FIFO.lsb = 21;

    AFE->EN_DATA_TAG_PACE_FIFO.address = 384;
    AFE->EN_DATA_TAG_PACE_FIFO.msb = 23;
    AFE->EN_DATA_TAG_PACE_FIFO.lsb = 23;

    AFE->FIFO_POINTER_DIFF_OUT_PACE_FIFO.address = 385;
    AFE->FIFO_POINTER_DIFF_OUT_PACE_FIFO.msb = 20;
    AFE->FIFO_POINTER_DIFF_OUT_PACE_FIFO.lsb = 20;

    AFE->FREEZE_WRITE_POINTER_PACE_FIFO.address = 385;
    AFE->FREEZE_WRITE_POINTER_PACE_FIFO.msb = 21;
    AFE->FREEZE_WRITE_POINTER_PACE_FIFO.lsb = 21;

    AFE->EN_MAIN_FIFO.address = 386;
    AFE->EN_MAIN_FIFO.msb = 0;
    AFE->EN_MAIN_FIFO.lsb = 0;

    AFE->REG_WM_MAIN_FIFO.address = 386;
    AFE->REG_WM_MAIN_FIFO.msb = 15;
    AFE->REG_WM_MAIN_FIFO.lsb = 4;

    AFE->MERGE_FIFO.address = 386;
    AFE->MERGE_FIFO.msb = 1;
    AFE->MERGE_FIFO.lsb = 1;

    AFE->FIFO_POINTER_DIFF_OUT_MAIN_FIFO.address = 387;
    AFE->FIFO_POINTER_DIFF_OUT_MAIN_FIFO.msb = 20;
    AFE->FIFO_POINTER_DIFF_OUT_MAIN_FIFO.lsb = 20;

    AFE->FREEZE_WRITE_POINTER_MAIN_FIFO.address = 387;
    AFE->FREEZE_WRITE_POINTER_MAIN_FIFO.msb = 21;
    AFE->FREEZE_WRITE_POINTER_MAIN_FIFO.lsb = 21;

    AFE->EN_TAG_WORD.address = 388;
    AFE->EN_TAG_WORD.msb = 0;
    AFE->EN_TAG_WORD.lsb = 0;

    AFE->EN_TIMESTAMP_WORD_IN_MAIN_FIFO.address = 388;
    AFE->EN_TIMESTAMP_WORD_IN_MAIN_FIFO.msb = 1;
    AFE->EN_TIMESTAMP_WORD_IN_MAIN_FIFO.lsb = 1;

    AFE->MASK_OUT_ECG_CH1.address = 388;
    AFE->MASK_OUT_ECG_CH1.msb = 2;
    AFE->MASK_OUT_ECG_CH1.lsb = 2;

    AFE->MASK_OUT_ECG_CH2.address = 388;
    AFE->MASK_OUT_ECG_CH2.msb = 3;
    AFE->MASK_OUT_ECG_CH2.lsb = 3;

    AFE->MASK_OUT_ECG_CH3.address = 388;
    AFE->MASK_OUT_ECG_CH3.msb = 4;
    AFE->MASK_OUT_ECG_CH3.lsb = 4;

    AFE->MASK_OUT_ECG_CH4.address = 388;
    AFE->MASK_OUT_ECG_CH4.msb = 5;
    AFE->MASK_OUT_ECG_CH4.lsb = 5;

    AFE->EN_PACE_WORDS.address = 388;
    AFE->EN_PACE_WORDS.msb = 10;
    AFE->EN_PACE_WORDS.lsb = 10;

    AFE->EN_ONE_PACE_WORD.address = 388;
    AFE->EN_ONE_PACE_WORD.msb = 11;
    AFE->EN_ONE_PACE_WORD.lsb = 11;

    AFE->MASK_OUT_PACE_WORD1.address = 388;
    AFE->MASK_OUT_PACE_WORD1.msb = 12;
    AFE->MASK_OUT_PACE_WORD1.lsb = 12;

    AFE->MASK_OUT_PACE_WORD2.address = 388;
    AFE->MASK_OUT_PACE_WORD2.msb = 13;
    AFE->MASK_OUT_PACE_WORD2.lsb = 13;

    AFE->EN_RESP_WORD.address = 388;
    AFE->EN_RESP_WORD.msb = 16;
    AFE->EN_RESP_WORD.lsb = 16;

    AFE->EN_RESP_WORD_AUX.address = 388;
    AFE->EN_RESP_WORD_AUX.msb = 17;
    AFE->EN_RESP_WORD_AUX.lsb = 17;

    AFE->EN_CHKSUM_WORD_MAIN_FIFO.address = 388;
    AFE->EN_CHKSUM_WORD_MAIN_FIFO.msb = 19;
    AFE->EN_CHKSUM_WORD_MAIN_FIFO.lsb = 19;

    AFE->EN_ONLY_PACE_VALID.address = 388;
    AFE->EN_ONLY_PACE_VALID.msb = 21;
    AFE->EN_ONLY_PACE_VALID.lsb = 21;

    AFE->EN_TAG_WORD2.address = 388;
    AFE->EN_TAG_WORD2.msb = 22;
    AFE->EN_TAG_WORD2.lsb = 22;

    AFE->EN_DATA_TAG_MAIN_FIFO.address = 388;
    AFE->EN_DATA_TAG_MAIN_FIFO.msb = 23;
    AFE->EN_DATA_TAG_MAIN_FIFO.lsb = 23;

    AFE->SDOUT_EN_OPEN_DRAIN.address = 448;
    AFE->SDOUT_EN_OPEN_DRAIN.msb = 0;
    AFE->SDOUT_EN_OPEN_DRAIN.lsb = 0;

    AFE->SDOUT_HALF_DRV_STRENGTH.address = 448;
    AFE->SDOUT_HALF_DRV_STRENGTH.msb = 1;
    AFE->SDOUT_HALF_DRV_STRENGTH.lsb = 1;

    AFE->MODE_GPIO1.address = 449;
    AFE->MODE_GPIO1.msb = 2;
    AFE->MODE_GPIO1.lsb = 1;

    AFE->MODE_GPIO2.address = 449;
    AFE->MODE_GPIO2.msb = 6;
    AFE->MODE_GPIO2.lsb = 5;

    AFE->MODE_GPIO3.address = 449;
    AFE->MODE_GPIO3.msb = 10;
    AFE->MODE_GPIO3.lsb = 9;

    AFE->MODE_GPIO4.address = 449;
    AFE->MODE_GPIO4.msb = 14;
    AFE->MODE_GPIO4.lsb = 13;

    AFE->MODE_GPIO5.address = 449;
    AFE->MODE_GPIO5.msb = 18;
    AFE->MODE_GPIO5.lsb = 17;

    AFE->SEL_INT_GPIO1.address = 450;
    AFE->SEL_INT_GPIO1.msb = 3;
    AFE->SEL_INT_GPIO1.lsb = 0;

    AFE->SEL_INT_GPIO2.address = 450;
    AFE->SEL_INT_GPIO2.msb = 7;
    AFE->SEL_INT_GPIO2.lsb = 4;

    AFE->SEL_INT_GPIO3.address = 450;
    AFE->SEL_INT_GPIO3.msb = 11;
    AFE->SEL_INT_GPIO3.lsb = 8;

    AFE->SEL_INT_GPIO4.address = 450;
    AFE->SEL_INT_GPIO4.msb = 15;
    AFE->SEL_INT_GPIO4.lsb = 12;

    AFE->SEL_INT_GPIO5.address = 450;
    AFE->SEL_INT_GPIO5.msb = 19;
    AFE->SEL_INT_GPIO5.lsb = 16;

    AFE->SEL_INT_FOR_ALARM_GPIO1.address = 451;
    AFE->SEL_INT_FOR_ALARM_GPIO1.msb = 23;
    AFE->SEL_INT_FOR_ALARM_GPIO1.lsb = 0;

    AFE->SEL_INT_FOR_ALARM_GPIO2.address = 452;
    AFE->SEL_INT_FOR_ALARM_GPIO2.msb = 23;
    AFE->SEL_INT_FOR_ALARM_GPIO2.lsb = 0;

    AFE->SEL_INT_FOR_ALARM_GPIO3.address = 453;
    AFE->SEL_INT_FOR_ALARM_GPIO3.msb = 23;
    AFE->SEL_INT_FOR_ALARM_GPIO3.lsb = 0;

    AFE->SEL_INT_FOR_ALARM_GPIO4.address = 454;
    AFE->SEL_INT_FOR_ALARM_GPIO4.msb = 23;
    AFE->SEL_INT_FOR_ALARM_GPIO4.lsb = 0;

    AFE->SEL_INT_FOR_ALARM_GPIO5.address = 455;
    AFE->SEL_INT_FOR_ALARM_GPIO5.msb = 23;
    AFE->SEL_INT_FOR_ALARM_GPIO5.lsb = 0;

    AFE->HS_SAT_COMP_H_ECG_CH1.address = 511;
    AFE->HS_SAT_COMP_H_ECG_CH1.msb = 0;
    AFE->HS_SAT_COMP_H_ECG_CH1.lsb = 0;

    AFE->HS_SAT_COMP_H_ECG_CH2.address = 511;
    AFE->HS_SAT_COMP_H_ECG_CH2.msb = 1;
    AFE->HS_SAT_COMP_H_ECG_CH2.lsb = 1;

    AFE->HS_SAT_COMP_H_ECG_CH3.address = 511;
    AFE->HS_SAT_COMP_H_ECG_CH3.msb = 2;
    AFE->HS_SAT_COMP_H_ECG_CH3.lsb = 2;

    AFE->HS_SAT_COMP_H_ECG_CH4.address = 511;
    AFE->HS_SAT_COMP_H_ECG_CH4.msb = 3;
    AFE->HS_SAT_COMP_H_ECG_CH4.lsb = 3;

    AFE->HS_SAT_COMP_L_ECG_CH1.address = 511;
    AFE->HS_SAT_COMP_L_ECG_CH1.msb = 8;
    AFE->HS_SAT_COMP_L_ECG_CH1.lsb = 8;

    AFE->HS_SAT_COMP_L_ECG_CH2.address = 511;
    AFE->HS_SAT_COMP_L_ECG_CH2.msb = 9;
    AFE->HS_SAT_COMP_L_ECG_CH2.lsb = 9;

    AFE->HS_SAT_COMP_L_ECG_CH3.address = 511;
    AFE->HS_SAT_COMP_L_ECG_CH3.msb = 10;
    AFE->HS_SAT_COMP_L_ECG_CH3.lsb = 10;

    AFE->HS_SAT_COMP_L_ECG_CH4.address = 511;
    AFE->HS_SAT_COMP_L_ECG_CH4.msb = 11;
    AFE->HS_SAT_COMP_L_ECG_CH4.lsb = 11;

    AFE->HS_SAT_STATUS_ECG_CH1.address = 511;
    AFE->HS_SAT_STATUS_ECG_CH1.msb = 16;
    AFE->HS_SAT_STATUS_ECG_CH1.lsb = 16;

    AFE->HS_SAT_STATUS_ECG_CH2.address = 511;
    AFE->HS_SAT_STATUS_ECG_CH2.msb = 17;
    AFE->HS_SAT_STATUS_ECG_CH2.lsb = 17;

    AFE->HS_SAT_STATUS_ECG_CH3.address = 511;
    AFE->HS_SAT_STATUS_ECG_CH3.msb = 18;
    AFE->HS_SAT_STATUS_ECG_CH3.lsb = 18;

    AFE->HS_SAT_STATUS_ECG_CH4.address = 511;
    AFE->HS_SAT_STATUS_ECG_CH4.msb = 19;
    AFE->HS_SAT_STATUS_ECG_CH4.lsb = 19;

    AFE->RESP_CLK_PHASE_ERROR_FLAG.address = 512;
    AFE->RESP_CLK_PHASE_ERROR_FLAG.msb = 8;
    AFE->RESP_CLK_PHASE_ERROR_FLAG.lsb = 8;

    AFE->RESP_PHASE_CALC.address = 512;
    AFE->RESP_PHASE_CALC.msb = 22;
    AFE->RESP_PHASE_CALC.lsb = 16;

    AFE->RESP_BASELINE_WORD.address = 513;
    AFE->RESP_BASELINE_WORD.msb = 5;
    AFE->RESP_BASELINE_WORD.lsb = 0;

    AFE->RESP_SAT_COMP_H.address = 513;
    AFE->RESP_SAT_COMP_H.msb = 16;
    AFE->RESP_SAT_COMP_H.lsb = 16;

    AFE->RESP_SAT_COMP_L.address = 513;
    AFE->RESP_SAT_COMP_L.msb = 17;
    AFE->RESP_SAT_COMP_L.lsb = 17;

    AFE->RESP_SAT_STATUS.address = 513;
    AFE->RESP_SAT_STATUS.msb = 18;
    AFE->RESP_SAT_STATUS.lsb = 18;

    AFE->SAT1_COMP_H_ECG_CH1.address = 514;
    AFE->SAT1_COMP_H_ECG_CH1.msb = 0;
    AFE->SAT1_COMP_H_ECG_CH1.lsb = 0;

    AFE->SAT1_COMP_H_ECG_CH2.address = 514;
    AFE->SAT1_COMP_H_ECG_CH2.msb = 1;
    AFE->SAT1_COMP_H_ECG_CH2.lsb = 1;

    AFE->SAT1_COMP_H_ECG_CH3.address = 514;
    AFE->SAT1_COMP_H_ECG_CH3.msb = 2;
    AFE->SAT1_COMP_H_ECG_CH3.lsb = 2;

    AFE->SAT1_COMP_H_ECG_CH4.address = 514;
    AFE->SAT1_COMP_H_ECG_CH4.msb = 3;
    AFE->SAT1_COMP_H_ECG_CH4.lsb = 3;

    AFE->SAT1_COMP_L_ECG_CH1.address = 514;
    AFE->SAT1_COMP_L_ECG_CH1.msb = 8;
    AFE->SAT1_COMP_L_ECG_CH1.lsb = 8;

    AFE->SAT1_COMP_L_ECG_CH2.address = 514;
    AFE->SAT1_COMP_L_ECG_CH2.msb = 9;
    AFE->SAT1_COMP_L_ECG_CH2.lsb = 9;

    AFE->SAT1_COMP_L_ECG_CH3.address = 514;
    AFE->SAT1_COMP_L_ECG_CH3.msb = 10;
    AFE->SAT1_COMP_L_ECG_CH3.lsb = 10;

    AFE->SAT1_COMP_L_ECG_CH4.address = 514;
    AFE->SAT1_COMP_L_ECG_CH4.msb = 11;
    AFE->SAT1_COMP_L_ECG_CH4.lsb = 11;

    AFE->SAT1_STATUS_ECG_CH1.address = 514;
    AFE->SAT1_STATUS_ECG_CH1.msb = 16;
    AFE->SAT1_STATUS_ECG_CH1.lsb = 16;

    AFE->SAT1_STATUS_ECG_CH2.address = 514;
    AFE->SAT1_STATUS_ECG_CH2.msb = 17;
    AFE->SAT1_STATUS_ECG_CH2.lsb = 17;

    AFE->SAT1_STATUS_ECG_CH3.address = 514;
    AFE->SAT1_STATUS_ECG_CH3.msb = 18;
    AFE->SAT1_STATUS_ECG_CH3.lsb = 18;

    AFE->SAT1_STATUS_ECG_CH4.address = 514;
    AFE->SAT1_STATUS_ECG_CH4.msb = 19;
    AFE->SAT1_STATUS_ECG_CH4.lsb = 19;

    AFE->SAT2_COMP_H_ECG_CH1.address = 515;
    AFE->SAT2_COMP_H_ECG_CH1.msb = 0;
    AFE->SAT2_COMP_H_ECG_CH1.lsb = 0;

    AFE->SAT2_COMP_H_ECG_CH2.address = 515;
    AFE->SAT2_COMP_H_ECG_CH2.msb = 1;
    AFE->SAT2_COMP_H_ECG_CH2.lsb = 1;

    AFE->SAT2_COMP_H_ECG_CH3.address = 515;
    AFE->SAT2_COMP_H_ECG_CH3.msb = 2;
    AFE->SAT2_COMP_H_ECG_CH3.lsb = 2;

    AFE->SAT2_COMP_H_ECG_CH4.address = 515;
    AFE->SAT2_COMP_H_ECG_CH4.msb = 3;
    AFE->SAT2_COMP_H_ECG_CH4.lsb = 3;

    AFE->SAT2_COMP_L_ECG_CH1.address = 515;
    AFE->SAT2_COMP_L_ECG_CH1.msb = 8;
    AFE->SAT2_COMP_L_ECG_CH1.lsb = 8;

    AFE->SAT2_COMP_L_ECG_CH2.address = 515;
    AFE->SAT2_COMP_L_ECG_CH2.msb = 9;
    AFE->SAT2_COMP_L_ECG_CH2.lsb = 9;

    AFE->SAT2_COMP_L_ECG_CH3.address = 515;
    AFE->SAT2_COMP_L_ECG_CH3.msb = 10;
    AFE->SAT2_COMP_L_ECG_CH3.lsb = 10;

    AFE->SAT2_COMP_L_ECG_CH4.address = 515;
    AFE->SAT2_COMP_L_ECG_CH4.msb = 11;
    AFE->SAT2_COMP_L_ECG_CH4.lsb = 11;

    AFE->SAT2_STATUS_ECG_CH1.address = 515;
    AFE->SAT2_STATUS_ECG_CH1.msb = 16;
    AFE->SAT2_STATUS_ECG_CH1.lsb = 16;

    AFE->SAT2_STATUS_ECG_CH2.address = 515;
    AFE->SAT2_STATUS_ECG_CH2.msb = 17;
    AFE->SAT2_STATUS_ECG_CH2.lsb = 17;

    AFE->SAT2_STATUS_ECG_CH3.address = 515;
    AFE->SAT2_STATUS_ECG_CH3.msb = 18;
    AFE->SAT2_STATUS_ECG_CH3.lsb = 18;

    AFE->SAT2_STATUS_ECG_CH4.address = 515;
    AFE->SAT2_STATUS_ECG_CH4.msb = 19;
    AFE->SAT2_STATUS_ECG_CH4.lsb = 19;

    AFE->CM_DCLOD_COMP_L.address = 516;
    AFE->CM_DCLOD_COMP_L.msb = 0;
    AFE->CM_DCLOD_COMP_L.lsb = 0;

    AFE->RLD_DCLOD_COMP_L.address = 516;
    AFE->RLD_DCLOD_COMP_L.msb = 1;
    AFE->RLD_DCLOD_COMP_L.lsb = 1;

    AFE->ECG_DCLOD_COMP_L_E1.address = 516;
    AFE->ECG_DCLOD_COMP_L_E1.msb = 2;
    AFE->ECG_DCLOD_COMP_L_E1.lsb = 2;

    AFE->ECG_DCLOD_COMP_L_E2.address = 516;
    AFE->ECG_DCLOD_COMP_L_E2.msb = 3;
    AFE->ECG_DCLOD_COMP_L_E2.lsb = 3;

    AFE->ECG_DCLOD_COMP_L_E3.address = 516;
    AFE->ECG_DCLOD_COMP_L_E3.msb = 4;
    AFE->ECG_DCLOD_COMP_L_E3.lsb = 4;

    AFE->ECG_DCLOD_COMP_L_E4.address = 516;
    AFE->ECG_DCLOD_COMP_L_E4.msb = 5;
    AFE->ECG_DCLOD_COMP_L_E4.lsb = 5;

    AFE->ECG_DCLOD_COMP_L_E5.address = 516;
    AFE->ECG_DCLOD_COMP_L_E5.msb = 6;
    AFE->ECG_DCLOD_COMP_L_E5.lsb = 6;

    AFE->ECG_DCLOD_COMP_L_E6.address = 516;
    AFE->ECG_DCLOD_COMP_L_E6.msb = 7;
    AFE->ECG_DCLOD_COMP_L_E6.lsb = 7;

    AFE->CM_DCLOD_COMP_H.address = 516;
    AFE->CM_DCLOD_COMP_H.msb = 12;
    AFE->CM_DCLOD_COMP_H.lsb = 12;

    AFE->RLD_DCLOD_COMP_H.address = 516;
    AFE->RLD_DCLOD_COMP_H.msb = 13;
    AFE->RLD_DCLOD_COMP_H.lsb = 13;

    AFE->ECG_DCLOD_COMP_H_E1.address = 516;
    AFE->ECG_DCLOD_COMP_H_E1.msb = 14;
    AFE->ECG_DCLOD_COMP_H_E1.lsb = 14;

    AFE->ECG_DCLOD_COMP_H_E2.address = 516;
    AFE->ECG_DCLOD_COMP_H_E2.msb = 15;
    AFE->ECG_DCLOD_COMP_H_E2.lsb = 15;

    AFE->ECG_DCLOD_COMP_H_E3.address = 516;
    AFE->ECG_DCLOD_COMP_H_E3.msb = 16;
    AFE->ECG_DCLOD_COMP_H_E3.lsb = 16;

    AFE->ECG_DCLOD_COMP_H_E4.address = 516;
    AFE->ECG_DCLOD_COMP_H_E4.msb = 17;
    AFE->ECG_DCLOD_COMP_H_E4.lsb = 17;

    AFE->ECG_DCLOD_COMP_H_E5.address = 516;
    AFE->ECG_DCLOD_COMP_H_E5.msb = 18;
    AFE->ECG_DCLOD_COMP_H_E5.lsb = 18;

    AFE->ECG_DCLOD_COMP_H_E6.address = 516;
    AFE->ECG_DCLOD_COMP_H_E6.msb = 19;
    AFE->ECG_DCLOD_COMP_H_E6.lsb = 19;

    AFE->CM_DCLOD_STATUS.address = 517;
    AFE->CM_DCLOD_STATUS.msb = 0;
    AFE->CM_DCLOD_STATUS.lsb = 0;

    AFE->RLD_DCLOD_STATUS.address = 517;
    AFE->RLD_DCLOD_STATUS.msb = 1;
    AFE->RLD_DCLOD_STATUS.lsb = 1;

    AFE->ECG_DCLOD_STATUS_E1.address = 517;
    AFE->ECG_DCLOD_STATUS_E1.msb = 2;
    AFE->ECG_DCLOD_STATUS_E1.lsb = 2;

    AFE->ECG_DCLOD_STATUS_E2.address = 517;
    AFE->ECG_DCLOD_STATUS_E2.msb = 3;
    AFE->ECG_DCLOD_STATUS_E2.lsb = 3;

    AFE->ECG_DCLOD_STATUS_E3.address = 517;
    AFE->ECG_DCLOD_STATUS_E3.msb = 4;
    AFE->ECG_DCLOD_STATUS_E3.lsb = 4;

    AFE->ECG_DCLOD_STATUS_E4.address = 517;
    AFE->ECG_DCLOD_STATUS_E4.msb = 5;
    AFE->ECG_DCLOD_STATUS_E4.lsb = 5;

    AFE->ECG_DCLOD_STATUS_E5.address = 517;
    AFE->ECG_DCLOD_STATUS_E5.msb = 6;
    AFE->ECG_DCLOD_STATUS_E5.lsb = 6;

    AFE->ECG_DCLOD_STATUS_E6.address = 517;
    AFE->ECG_DCLOD_STATUS_E6.msb = 7;
    AFE->ECG_DCLOD_STATUS_E6.lsb = 7;

    AFE->AC_LEADS_ON_STATUS.address = 517;
    AFE->AC_LEADS_ON_STATUS.msb = 22;
    AFE->AC_LEADS_ON_STATUS.lsb = 22;

    AFE->DC_LEADS_ON_STATUS.address = 517;
    AFE->DC_LEADS_ON_STATUS.msb = 23;
    AFE->DC_LEADS_ON_STATUS.lsb = 23;

    AFE->AC_LEAD_STATUS_H_ECG_CH1.address = 518;
    AFE->AC_LEAD_STATUS_H_ECG_CH1.msb = 0;
    AFE->AC_LEAD_STATUS_H_ECG_CH1.lsb = 0;

    AFE->AC_LEAD_STATUS_H_ECG_CH2.address = 518;
    AFE->AC_LEAD_STATUS_H_ECG_CH2.msb = 1;
    AFE->AC_LEAD_STATUS_H_ECG_CH2.lsb = 1;

    AFE->AC_LEAD_STATUS_H_ECG_CH3.address = 518;
    AFE->AC_LEAD_STATUS_H_ECG_CH3.msb = 2;
    AFE->AC_LEAD_STATUS_H_ECG_CH3.lsb = 2;

    AFE->AC_LEAD_STATUS_H_ECG_CH4.address = 518;
    AFE->AC_LEAD_STATUS_H_ECG_CH4.msb = 3;
    AFE->AC_LEAD_STATUS_H_ECG_CH4.lsb = 3;

    AFE->AC_LEAD_STATUS_L_ECG_CH1.address = 518;
    AFE->AC_LEAD_STATUS_L_ECG_CH1.msb = 8;
    AFE->AC_LEAD_STATUS_L_ECG_CH1.lsb = 8;

    AFE->AC_LEAD_STATUS_L_ECG_CH2.address = 518;
    AFE->AC_LEAD_STATUS_L_ECG_CH2.msb = 9;
    AFE->AC_LEAD_STATUS_L_ECG_CH2.lsb = 9;

    AFE->AC_LEAD_STATUS_L_ECG_CH3.address = 518;
    AFE->AC_LEAD_STATUS_L_ECG_CH3.msb = 10;
    AFE->AC_LEAD_STATUS_L_ECG_CH3.lsb = 10;

    AFE->AC_LEAD_STATUS_L_ECG_CH4.address = 518;
    AFE->AC_LEAD_STATUS_L_ECG_CH4.msb = 11;
    AFE->AC_LEAD_STATUS_L_ECG_CH4.lsb = 11;

    AFE->AC_LEAD_STATUS_ECG_CH1.address = 518;
    AFE->AC_LEAD_STATUS_ECG_CH1.msb = 16;
    AFE->AC_LEAD_STATUS_ECG_CH1.lsb = 16;

    AFE->AC_LEAD_STATUS_ECG_CH2.address = 518;
    AFE->AC_LEAD_STATUS_ECG_CH2.msb = 17;
    AFE->AC_LEAD_STATUS_ECG_CH2.lsb = 17;

    AFE->AC_LEAD_STATUS_ECG_CH3.address = 518;
    AFE->AC_LEAD_STATUS_ECG_CH3.msb = 18;
    AFE->AC_LEAD_STATUS_ECG_CH3.lsb = 18;

    AFE->AC_LEAD_STATUS_ECG_CH4.address = 518;
    AFE->AC_LEAD_STATUS_ECG_CH4.msb = 19;
    AFE->AC_LEAD_STATUS_ECG_CH4.lsb = 19;

    AFE->AC_LEAD_AMPL_ECG_CH1.address = 519;
    AFE->AC_LEAD_AMPL_ECG_CH1.msb = 11;
    AFE->AC_LEAD_AMPL_ECG_CH1.lsb = 0;

    AFE->AC_LEAD_AMPL_ECG_CH2.address = 520;
    AFE->AC_LEAD_AMPL_ECG_CH2.msb = 11;
    AFE->AC_LEAD_AMPL_ECG_CH2.lsb = 0;

    AFE->AC_LEAD_AMPL_ECG_CH3.address = 521;
    AFE->AC_LEAD_AMPL_ECG_CH3.msb = 11;
    AFE->AC_LEAD_AMPL_ECG_CH3.lsb = 0;

    AFE->AC_LEAD_AMPL_ECG_CH4.address = 522;
    AFE->AC_LEAD_AMPL_ECG_CH4.msb = 11;
    AFE->AC_LEAD_AMPL_ECG_CH4.lsb = 0;

    AFE->AC_LEAD_PHASE_ECG_CH1.address = 519;
    AFE->AC_LEAD_PHASE_ECG_CH1.msb = 23;
    AFE->AC_LEAD_PHASE_ECG_CH1.lsb = 12;

    AFE->AC_LEAD_PHASE_ECG_CH2.address = 520;
    AFE->AC_LEAD_PHASE_ECG_CH2.msb = 23;
    AFE->AC_LEAD_PHASE_ECG_CH2.lsb = 12;

    AFE->AC_LEAD_PHASE_ECG_CH3.address = 521;
    AFE->AC_LEAD_PHASE_ECG_CH3.msb = 23;
    AFE->AC_LEAD_PHASE_ECG_CH3.lsb = 12;

    AFE->AC_LEAD_PHASE_ECG_CH4.address = 522;
    AFE->AC_LEAD_PHASE_ECG_CH4.msb = 23;
    AFE->AC_LEAD_PHASE_ECG_CH4.lsb = 12;

    AFE->POINTER_DIFF_PACE_FIFO.address = 527;
    AFE->POINTER_DIFF_PACE_FIFO.msb = 10;
    AFE->POINTER_DIFF_PACE_FIFO.lsb = 0;

    AFE->PACE_FIFO_EMPTY.address = 527;
    AFE->PACE_FIFO_EMPTY.msb = 14;
    AFE->PACE_FIFO_EMPTY.lsb = 14;

    AFE->PACE_FIFO_OFLOW.address = 527;
    AFE->PACE_FIFO_OFLOW.msb = 15;
    AFE->PACE_FIFO_OFLOW.lsb = 15;

    AFE->POINTER_DIFF_MAIN_FIFO.address = 528;
    AFE->POINTER_DIFF_MAIN_FIFO.msb = 11;
    AFE->POINTER_DIFF_MAIN_FIFO.lsb = 0;

    AFE->MAIN_FIFO_EMPTY.address = 528;
    AFE->MAIN_FIFO_EMPTY.msb = 14;
    AFE->MAIN_FIFO_EMPTY.lsb = 14;

    AFE->MAIN_FIFO_OFLOW.address = 528;
    AFE->MAIN_FIFO_OFLOW.msb = 15;
    AFE->MAIN_FIFO_OFLOW.lsb = 15;

    AFE->REG_READ_ALARM.address = 529;
    AFE->REG_READ_ALARM.msb = 23;
    AFE->REG_READ_ALARM.lsb = 0;

    AFE->DESIGN_ID.address = 544;
    AFE->DESIGN_ID.msb = 7;
    AFE->DESIGN_ID.lsb = 0;

    AFE->PACE_FIFO_READOUT_ADDR.address = 1022;
    AFE->PACE_FIFO_READOUT_ADDR.msb = 23;
    AFE->PACE_FIFO_READOUT_ADDR.lsb = 0;

    AFE->MAIN_FIFO_READOUT_ADDR.address = 1023;
    AFE->MAIN_FIFO_READOUT_ADDR.msb = 23;
    AFE->MAIN_FIFO_READOUT_ADDR.lsb = 0;
}

void assign_tagword(tag_word *tgw)
{
    tgw->CM_detect.msb = 1;
    tgw->CM_detect.lsb = 1;

    tgw->PACE_VALID_CH1.msb = 2;
    tgw->PACE_VALID_CH1.lsb = 2;

    tgw->PACE_VALID_CH2.msb = 3;
    tgw->PACE_VALID_CH2.lsb = 3;

    tgw->PACE_INVALID_CH1.msb = 4;
    tgw->PACE_INVALID_CH1.lsb = 4;

    tgw->PACE_INVALID_CH2.msb = 5;
    tgw->PACE_INVALID_CH2.lsb = 5;

    tgw->RLD_DETECT.msb = 6;
    tgw->RLD_DETECT.lsb = 6;

    tgw->DC_LEAD_STATUS_E1.msb = 7;
    tgw->DC_LEAD_STATUS_E1.lsb = 7;

    tgw->DC_LEAD_STATUS_E2.msb = 8;
    tgw->DC_LEAD_STATUS_E2.lsb = 8;

    tgw->DC_LEAD_STATUS_E3.msb = 9;
    tgw->DC_LEAD_STATUS_E3.lsb = 9;

    tgw->DC_LEAD_STATUS_E4.msb = 10;
    tgw->DC_LEAD_STATUS_E4.lsb = 10;

    tgw->DC_LEAD_STATUS_E5.msb = 11;
    tgw->DC_LEAD_STATUS_E5.lsb = 11;

    tgw->DC_LEAD_STATUS_E6.msb = 12;
    tgw->DC_LEAD_STATUS_E6.lsb = 12;

    tgw->AC_LEAD_DETECT_CH1.msb = 13;
    tgw->AC_LEAD_DETECT_CH1.lsb = 13;

    tgw->AC_LEAD_DETECT_CH2.msb = 14;
    tgw->AC_LEAD_DETECT_CH2.lsb = 14;

    tgw->AC_LEAD_DETECT_CH3.msb = 15;
    tgw->AC_LEAD_DETECT_CH3.lsb = 15;

    tgw->AC_LEAD_DETECT_CH4.msb = 16;
    tgw->AC_LEAD_DETECT_CH4.lsb = 16;

    tgw->RESP_CLK_PHASE_ERROR.msb = 17;
    tgw->RESP_CLK_PHASE_ERROR.lsb = 17;

    tgw->ECG_DIG_SAT.msb = 18;
    tgw->ECG_DIG_SAT.lsb = 18;

}

void assign_tagword2(tag_word2 *tgw2)
{
    tgw2->DC_LEAD_LOWCOMP_E1.msb = 1;
    tgw2->DC_LEAD_LOWCOMP_E1.lsb = 1;

    tgw2->DC_LEAD_LOWCOMP_E2.msb = 2;
    tgw2->DC_LEAD_LOWCOMP_E2.lsb = 2;

    tgw2->DC_LEAD_LOWCOMP_E3.msb = 3;
    tgw2->DC_LEAD_LOWCOMP_E3.lsb = 3;

    tgw2->DC_LEAD_LOWCOMP_E4.msb = 4;
    tgw2->DC_LEAD_LOWCOMP_E4.lsb = 4;

    tgw2->DC_LEAD_LOWCOMP_E5.msb = 5;
    tgw2->DC_LEAD_LOWCOMP_E5.lsb = 5;

    tgw2->DC_LEAD_LOWCOMP_E6.msb = 6;
    tgw2->DC_LEAD_LOWCOMP_E6.lsb = 6;

    tgw2->DC_LEAD_LOWCOMP_E7.msb = 7;
    tgw2->DC_LEAD_LOWCOMP_E7.lsb = 7;

    tgw2->DC_LEAD_LOWCOMP_E8.msb = 8;
    tgw2->DC_LEAD_LOWCOMP_E8.lsb = 8;

    tgw2->DC_LEAD_LOWCOMP_E9.msb = 9;
    tgw2->DC_LEAD_LOWCOMP_E9.lsb = 9;

    tgw2->DC_LEAD_LOWCOMP_E10.msb = 10;
    tgw2->DC_LEAD_LOWCOMP_E10.lsb = 10;

    tgw2->RLD_LOWCOMP.msb = 11;
    tgw2->RLD_LOWCOMP.lsb = 11;

    tgw2->CM_LOWCOMP.msb = 12;
    tgw2->CM_LOWCOMP.lsb = 12;

    tgw2->DC_LEAD_DETECT_E7.msb = 13;
    tgw2->DC_LEAD_DETECT_E7.lsb = 13;

    tgw2->DC_LEAD_DETECT_E8.msb = 14;
    tgw2->DC_LEAD_DETECT_E8.lsb = 14;

    tgw2->DC_LEAD_DETECT_E9.msb = 15;
    tgw2->DC_LEAD_DETECT_E9.lsb = 15;

    tgw2->DC_LEAD_DETECT_E10.msb = 16;
    tgw2->DC_LEAD_DETECT_E10.lsb = 16;

    tgw2->ECG_DIG_SAT_CH1.msb = 17;
    tgw2->ECG_DIG_SAT_CH1.lsb = 17;

    tgw2->ECG_DIG_SAT_CH2.msb = 18;
    tgw2->ECG_DIG_SAT_CH2.lsb = 18;

    tgw2->ECG_DIG_SAT_CH3.msb = 19;
    tgw2->ECG_DIG_SAT_CH3.lsb = 19;

    tgw2->ECG_DIG_SAT_CH4.msb = 20;
    tgw2->ECG_DIG_SAT_CH4.lsb = 20;
}

uint16_t last_address = 0;
uint32_t last_reg_value = 0;
uint8_t pv_writebar_store = 0;
uint8_t pv_afe_num = 0;

void reset_afe()
{
#if LOCAL_BUFFER
    memset(afe1_reg, 0, sizeof(afe1_reg));
    memset(afe2_reg, 0, sizeof(afe2_reg));
#endif

    last_address = 0;
    last_reg_value = 0;
    pv_writebar_store = 0;
    pv_afe_num = 0;
}

void AFE_WriteReg(uint8_t afe_num, uint16_t register_address, uint32_t value)
{
    // Call the function used for SPI write to the AFE in this function
    // The SPI write should take care of changing the chip address to communicate to different AFEs.
    writeToAFE(afe_num, register_address, value);
}

uint32_t AFE_ReadReg(uint8_t afe_num, uint16_t register_address)
{
#if LOCAL_BUFFER
    if (afe_num == 1)
        return afe1_reg[register_address];
    else
        return afe2_reg[register_address];

#else
    uint32_t afeRegData;
    afeRegData = readFromAFE(afe_num, register_address);
    return afeRegData;
#endif
}

void AFE_writeRegGlobal(uint8_t afe_num, afeparameter *param, uint32_t data, bool writebar_store)
{
    uint16_t curr_adr = param->address;
    uint32_t mask;
    uint32_t readValue;
    uint32_t writeValue;
    uint32_t regmask;
    uint8_t size;

#if LOCAL_BUFFER
    // AFE Reset has been written
    if ((param->address == 0) && (param == &afe.GBL_SW_RESET))
    {
        memset(afe1_reg, 0, sizeof(afe1_reg));
        memset(afe2_reg, 0, sizeof(afe2_reg));
    }

    if ((curr_adr == last_address) && (afe_num == pv_afe_num))
    {
        readValue = last_reg_value;
        size = param->msb + 1 - param->lsb;
        mask = ~(((uint32_t)-1) << (size));
        writeValue = data & mask;

        regmask = (~((((uint32_t)-1) << (param->msb + 1)) ^ (((uint32_t)-1) << param->lsb))) & 0xFFFFFFFF; ///* bits masked for the data to get mapped to required bits
        writeValue = (writeValue << param->lsb) | (readValue & regmask);                                   ///* register written with required data
        last_reg_value = writeValue;                                                                       ///* new data updated
        if (writebar_store == 0)
        {
            if (afe_num == 1)
                afe1_reg[param->address] = last_reg_value;
            else
                afe2_reg[param->address] = last_reg_value;
            AFE_WriteReg(afe_num, param->address, last_reg_value); ///* Initiates SPI write to AFE
        }
    }

    else
    {
        if (pv_writebar_store == 1)
        {
            if (pv_afe_num == 1)
            {
                afe1_reg[last_address] = last_reg_value;
            }
            else
            {
                afe2_reg[last_address] = last_reg_value;
            }
            AFE_WriteReg(pv_afe_num, last_address, last_reg_value);
        }

        if (afe_num == 1)
            readValue = afe1_reg[param->address];
        else
            readValue = afe2_reg[param->address];

        size = param->msb + 1 - param->lsb;
        mask = ~(((uint32_t)-1) << (size));
        writeValue = data & mask;

        regmask = (~((((uint32_t)-1) << (param->msb + 1)) ^ (((uint32_t)-1) << param->lsb))) & 0xFFFFFFFF;
        writeValue = (writeValue << param->lsb) | (readValue & regmask);

        if (afe_num == 1)
            afe1_reg[param->address] = (writeValue) | (afe1_reg[param->address]);
        else
            afe2_reg[param->address] = (writeValue) | (afe2_reg[param->address]);

        AFE_WriteReg(afe_num, param->address, writeValue);

        last_address = curr_adr;
        pv_afe_num = afe_num;
        if (afe_num == 1)
            last_reg_value = afe1_reg[param->address];
        if (afe_num == 2)
            last_reg_value = afe2_reg[param->address];
    }

#else

    if ((curr_adr == last_address) && (afe_num == pv_afe_num))
    {
        readValue = last_reg_value;
        size = param->msb + 1 - param->lsb;
        mask = ~(((uint32_t)-1) << (size));
        writeValue = data & mask;

        regmask = (~((((uint32_t)-1) << (param->msb + 1)) ^ (((uint32_t)-1) << param->lsb))) & 0xFFFFFFFF;
        writeValue = (writeValue << param->lsb) | (readValue & regmask);
        last_reg_value = writeValue;
        if (writebar_store == 0)
            AFE_WriteReg(afe_num, param->address, last_reg_value);
    }

    else
    {
        if (pv_writebar_store == 1)
            AFE_WriteReg(pv_afe_num, last_address, last_reg_value);

        readValue = AFE_ReadReg(afe_num, param->address);
        size = param->msb + 1 - param->lsb;
        mask = ~(((uint32_t)-1) << (size));
        writeValue = data & mask;

        regmask = (~((((uint32_t)-1) << (param->msb + 1)) ^ (((uint32_t)-1) << param->lsb))) & 0xFFFFFFFF;
        writeValue = (writeValue << param->lsb) | (readValue & regmask);
        AFE_WriteReg(afe_num, param->address, writeValue);
        pv_afe_num = afe_num;
        last_address = curr_adr;
        last_reg_value = AFE_ReadReg(afe_num, param->address);
    }

#endif

    pv_writebar_store = writebar_store;
}

uint32_t tagword_decode(uint32_t word, tagword_param *param)
{
    uint32_t size, mask;
    size = param->msb + 1 - param->lsb;
    mask = ~(((uint32_t)-1) << (size));
    uint32_t value = ((word >> param->lsb) & mask);
    return value;
}

void sw_reset()
{
#if LOCAL_BUFFER
    memset(afe1_reg, 0, sizeof(afe1_reg));
    memset(afe2_reg, 0, sizeof(afe2_reg));
#endif

    last_address = 0;
    last_reg_value = 0;
    pv_writebar_store = 0;
    pv_afe_num = 0;
    AFE_writeRegGlobal(afe_num, &afe.GBL_SW_RESET, true, writebar_store);
    // Pull RESETZ pin low, 1ms delay, pull the pin back high
}

void write_or_store(bool r)
{
    writebar_store = r;
}

// void delay_in_ms(float dl)
// {
//     hwCountDowns.delay = (uint32_t)(dl * COUNT_MS);
//     while (hwCountDowns.delay != 0)
//         ;
// }
