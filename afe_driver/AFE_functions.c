/*
 * afe_functions.c
 *
 *  Created on: Jul 5, 2024
 */

/** @file afe_functions.c
 *  @brief Function definations for AFE1594 device
 *
 * 			This file contains the function definations for various functionality of AFE1594 device
 *
 */
 
#include "AFE_functions.h"
#include "AFE_regmp.h"
#include <math.h>
uint8_t afe_num = 1;
bool writebar_store = 0;
AFE_RegMap afe;

void afe_config_regmap()
{
    printf("Configuring AFE register map\n");
    AFE_assignRegMap(&afe);
}


void sel_afe(uint8_t num)
{
    uint8_t target_afe = (num == 1) ? 1 : 2;
    if (afe_num != target_afe) {
        printf("Selecting AFE%d for configuration\n", target_afe);
    }
    afe_num = target_afe;
}


void power_down(enum enum_POWERDOWN powerdown)
{
    switch (powerdown)
    {
    case FAST_PDN:
        AFE_writeRegGlobal(afe_num, &afe.PDN_FAST, true, writebar_store);
        break;
    case SOFT_PDN:
        AFE_writeRegGlobal(afe_num, &afe.PDN_AFE, true, writebar_store);
        break;
    default:
        printf("unknown command pls use : fast_pdn/soft_pdn\n");
        break;
    }
}

void ADC_mode(enum enum_SEL_ADC_FREQ ADCmode)
{
    AFE_writeRegGlobal(afe_num, &afe.SEL_ADC_FREQ, ADCmode, writebar_store);
}

void config_BG()
{
    AFE_writeRegGlobal(afe_num, &afe.PROG_BG_RES, DEF_BG_RES, writebar_store);
}

void afe_config_clkmode(enum CLOCKMODE clockmode)
{

#if AFES_ON_BOARD == 2

	// AFE2 generates sync for both the AFE1 and AFE2
	AFE_writeRegGlobal(2, &afe.MODE_SYNC_IO, CMOS_SYNC_OUTPUT, writebar_store);
	AFE_writeRegGlobal(1, &afe.MODE_SYNC_IO, CMOS_SYNC_INPUT, writebar_store);
	AFE_writeRegGlobal(1, &afe.SEL_EXT_SYNC, EXTERNAL_SYNC, writebar_store);

    switch (clockmode)
    {
    case INT_OSCILLATOR:
		// This mode can be used only when 1 AFE is present in the system
        AFE_writeRegGlobal(2, &afe.CLK_MODE, INTERNAL_OSCILLATOR_MODE, writebar_store);
        AFE_writeRegGlobal(2, &afe.MODE_CLK_IO, CMOS_CLK_TRISTATE, writebar_store);

        AFE_writeRegGlobal(1, &afe.CLK_MODE, INTERNAL_OSCILLATOR_MODE, writebar_store);
        AFE_writeRegGlobal(1, &afe.MODE_CLK_IO, CMOS_CLK_TRISTATE, writebar_store);
        break;

    case CLK_FOLLOWER:
        AFE_writeRegGlobal(2, &afe.CLK_MODE, INTERNAL_OSCILLATOR_MODE, writebar_store);
        AFE_writeRegGlobal(2, &afe.MODE_CLK_IO, CMOS_CLK_OUTPUT, writebar_store);   

        AFE_writeRegGlobal(1, &afe.CLK_MODE, EXTERNAL_CLOCK_MODE, writebar_store);
        AFE_writeRegGlobal(1, &afe.MODE_CLK_IO, CMOS_CLK_INPUT, writebar_store);
        break;

    case PLL:
        AFE_writeRegGlobal(2, &afe.CLK_MODE, PLL_MODE, writebar_store);
        AFE_writeRegGlobal(2, &afe.MODE_CLK_IO, CMOS_CLK_INPUT, writebar_store);

        AFE_writeRegGlobal(1, &afe.CLK_MODE, PLL_MODE, writebar_store);
        AFE_writeRegGlobal(1, &afe.MODE_CLK_IO, CMOS_CLK_INPUT, writebar_store);
        break;

    case HS_INPUT_CLK:
        AFE_writeRegGlobal(2, &afe.CLK_MODE, EXTERNAL_CLOCK_MODE, writebar_store);
        AFE_writeRegGlobal(2, &afe.MODE_CLK_IO, CMOS_CLK_INPUT, writebar_store);

        AFE_writeRegGlobal(1, &afe.CLK_MODE, EXTERNAL_CLOCK_MODE, writebar_store);
        AFE_writeRegGlobal(1, &afe.MODE_CLK_IO, CMOS_CLK_INPUT, writebar_store);
        break;

    default: // HS_INPUT_CLK
        AFE_writeRegGlobal(2, &afe.CLK_MODE, EXTERNAL_CLOCK_MODE, writebar_store);
        AFE_writeRegGlobal(2, &afe.MODE_CLK_IO, CMOS_CLK_INPUT, writebar_store);

        AFE_writeRegGlobal(1, &afe.CLK_MODE, EXTERNAL_CLOCK_MODE, writebar_store);
        AFE_writeRegGlobal(1, &afe.MODE_CLK_IO, CMOS_CLK_INPUT, writebar_store);
        break;
    }

#endif

#if AFES_ON_BOARD == 1

    // AFE1 generates sync internally

    AFE_writeRegGlobal(1, &afe.MODE_SYNC_IO, CMOS_SYNC_TRISTATE, writebar_store);
    AFE_writeRegGlobal(1, &afe.SEL_EXT_SYNC, INTERNAL_SYNC, writebar_store);

    switch (clockmode)
    {
    case INT_OSCILLATOR:
        // This mode can be used only when 1 AFE is present in the system
        AFE_writeRegGlobal(1, &afe.CLK_MODE, INTERNAL_OSCILLATOR_MODE, writebar_store);
        AFE_writeRegGlobal(1, &afe.MODE_CLK_IO, CMOS_CLK_TRISTATE, writebar_store);
        break;

    case CLK_FOLLOWER:
        AFE_writeRegGlobal(1, &afe.CLK_MODE, EXTERNAL_CLOCK_MODE, writebar_store);
        AFE_writeRegGlobal(1, &afe.MODE_CLK_IO, CMOS_CLK_INPUT, writebar_store);
        break;

    case PLL:
        AFE_writeRegGlobal(1, &afe.CLK_MODE, AFE_PLL_MODE, writebar_store);
        AFE_writeRegGlobal(1, &afe.MODE_CLK_IO, CMOS_CLK_INPUT, writebar_store);
        break;

    case HS_INPUT_CLK:
        AFE_writeRegGlobal(1, &afe.CLK_MODE, EXTERNAL_CLOCK_MODE, writebar_store);
        AFE_writeRegGlobal(1, &afe.MODE_CLK_IO, CMOS_CLK_INPUT, writebar_store);
        break;

    default: // HS_INPUT_CLK
        AFE_writeRegGlobal(1, &afe.CLK_MODE, EXTERNAL_CLOCK_MODE, writebar_store);
        AFE_writeRegGlobal(1, &afe.MODE_CLK_IO, CMOS_CLK_INPUT, writebar_store);
        break;
    }


#endif


}

void config_ECG_channel(enum enum_CHno ch_no, enum CH_STATE state, enum enum_PROG_GAIN_INA_ECG ina_gain, enum enum_CONNECT_INA_P_ECG ina_p, enum enum_CONNECT_INA_N_ECG ina_n)
{
    switch (ch_no)
    {
    case CH1:
        AFE_writeRegGlobal(afe_num, &afe.EN_ECG_CH1, state, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.PROG_GAIN_INA_ECG_CH1, ina_gain, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.CONNECT_INA_P_ECG_CH1, ina_p, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.CONNECT_INA_N_ECG_CH1, ina_n, writebar_store);
        break;
    case CH2:
        AFE_writeRegGlobal(afe_num, &afe.EN_ECG_CH2, state, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.PROG_GAIN_INA_ECG_CH2, ina_gain, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.CONNECT_INA_P_ECG_CH2, ina_p, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.CONNECT_INA_N_ECG_CH2, ina_n, writebar_store);
        break;
    case CH3:
        AFE_writeRegGlobal(afe_num, &afe.EN_ECG_CH3, state, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.PROG_GAIN_INA_ECG_CH3, ina_gain, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.CONNECT_INA_P_ECG_CH3, ina_p, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.CONNECT_INA_N_ECG_CH3, ina_n, writebar_store);
        break;
    case CH4:
        AFE_writeRegGlobal(afe_num, &afe.EN_ECG_CH4, state, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.PROG_GAIN_INA_ECG_CH4, ina_gain, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.CONNECT_INA_P_ECG_CH4, ina_p, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.CONNECT_INA_N_ECG_CH4, ina_n, writebar_store);
        break;
    default:
        printf("unknown ECG configuration\n");
        break;
    }
}

void config_wct(enum ELECTRODES electrode_sel_wct1, enum ELECTRODES electrode_sel_wct2, enum ELECTRODES electrode_sel_wct3, enum enum_DISCONNECT_WCT_FROM_PIN disconnect_wct)
{
    if(electrode_sel_wct1 != RLD_REF)
	{
        AFE_writeRegGlobal(afe_num, &afe.EN_WCT1, true, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.SEL_IN_WCT1, electrode_sel_wct1, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.WCT1_TO_WCT, true, writebar_store);
    }
    else
	{
        AFE_writeRegGlobal(afe_num, &afe.EN_WCT1, false, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.SEL_IN_WCT1, RLD_REF, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.WCT1_TO_WCT, false, writebar_store);
    }

    if(electrode_sel_wct2 != RLD_REF)
	{
        AFE_writeRegGlobal(afe_num, &afe.EN_WCT2, true, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.SEL_IN_WCT2, electrode_sel_wct2, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.WCT2_TO_WCT, true, writebar_store);
    }
    else
	{
        AFE_writeRegGlobal(afe_num, &afe.EN_WCT2, false, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.SEL_IN_WCT2, RLD_REF, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.WCT2_TO_WCT, false, writebar_store);
    }

    if(electrode_sel_wct3 != RLD_REF)
	{
        AFE_writeRegGlobal(afe_num, &afe.EN_WCT3, true, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.SEL_IN_WCT3, electrode_sel_wct3, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.WCT3_TO_WCT, true, writebar_store);
    }
    else
	{
        AFE_writeRegGlobal(afe_num, &afe.EN_WCT3, false, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.SEL_IN_WCT3, RLD_REF, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.WCT3_TO_WCT, false, writebar_store);
    }
    
    AFE_writeRegGlobal(afe_num, &afe.DISCON_WCT_FROM_PIN, disconnect_wct, writebar_store);
}

void config_rld(enum ELECTRODES sel_rld_e_no, enum enum_CONNECT_TO_CM_IN E1_CONN, enum enum_CONNECT_TO_CM_IN E2_CONN, enum enum_CONNECT_TO_CM_IN E3_CONN, enum enum_CONNECT_TO_CM_IN E4_CONN, enum enum_CONNECT_TO_CM_IN E5_CONN, enum enum_CONNECT_TO_CM_IN E6_CONN, enum enum_PROG_RIN_RLD_AMP rld_res)
{
    AFE_writeRegGlobal(afe_num, &afe.EN_CM_IN, true, writebar_store);

    AFE_writeRegGlobal(afe_num, &afe.CONNECT_TO_CM_IN_E1, E1_CONN, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.CONNECT_TO_CM_IN_E2, E2_CONN, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.CONNECT_TO_CM_IN_E3, E3_CONN, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.CONNECT_TO_CM_IN_E4, E4_CONN, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.CONNECT_TO_CM_IN_E5, E5_CONN, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.CONNECT_TO_CM_IN_E6, E6_CONN, writebar_store);
    
    switch (sel_rld_e_no)
    {
    case EL1:
        AFE_writeRegGlobal(afe_num, &afe.SEL_AC_LEAD_BIAS_CONN_E1, RLD_IN_AC_LEAD, writebar_store);
        break;
    case EL2:
        AFE_writeRegGlobal(afe_num, &afe.SEL_AC_LEAD_BIAS_CONN_E2, RLD_IN_AC_LEAD, writebar_store);
        break;
    case EL3:
        AFE_writeRegGlobal(afe_num, &afe.SEL_AC_LEAD_BIAS_CONN_E3, RLD_IN_AC_LEAD, writebar_store);
        break;
    case EL4:
        AFE_writeRegGlobal(afe_num, &afe.SEL_AC_LEAD_BIAS_CONN_E4, RLD_IN_AC_LEAD, writebar_store);
        break;
    case EL5:
        AFE_writeRegGlobal(afe_num, &afe.SEL_AC_LEAD_BIAS_CONN_E5, RLD_IN_AC_LEAD, writebar_store);
        break;
    case EL6:
        AFE_writeRegGlobal(afe_num, &afe.SEL_AC_LEAD_BIAS_CONN_E6, RLD_IN_AC_LEAD, writebar_store);
        break;
    default:
		AFE_writeRegGlobal(afe_num, &afe.SEL_AC_LEAD_BIAS_CONN_E5, RLD_IN_AC_LEAD, writebar_store);
        break;
    }

    AFE_writeRegGlobal(afe_num, &afe.EN_SHIELD_DRIVER, true, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.EN_RLD_AMP, true, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.PROG_RIN_RLD_AMP, rld_res, writebar_store);
}

void config_ECG_digital(enum enum_ECG_DIG_LPF_SEL ecg_lpf_sel, enum enum_ECG_DR_SEL ecg_datarate_sel, uint8_t sat_threshold, float obs_time, enum ECG_DATA_RATE_VAL ecg_datarate_val)
{
    //Setting the filters and datarate for the ECG signal chain
    AFE_writeRegGlobal(afe_num, &afe.ECG_DIG_LPF_SEL, ecg_lpf_sel, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.ECG_DR_SEL, ecg_datarate_sel, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.ECG_LPF3_ATTN_INC, true, writebar_store);

    //Enable and configure digital Clamp
    config_digital_clamp();

    //Configuring saturation detection for all 4 ECG channels
    config_output_saturation(AFE_ENABLE, AFE_ENABLE, AFE_ENABLE, AFE_ENABLE, sat_threshold, obs_time, ecg_datarate_val);

    //Configuring high speed saturation detection
    config_high_speed_sat();
}

void config_digital_clamp()
{
    AFE_writeRegGlobal(afe_num, &afe.DIGITAL_CLAMP_EN, 1, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.DIGITAL_CLAMP_THR, 354, writebar_store);
}

void config_high_speed_sat()
{
    AFE_writeRegGlobal(afe_num, &afe.HS_SAT_DET_EN, true, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.HS_SAT_DET_THR, 372, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.HS_SAT_DET_THR_HYT, 9, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.HS_SAT_DET_WIDTH, 14, writebar_store);
}

void config_output_saturation(enum CH_STATE ch1, enum CH_STATE ch2, enum CH_STATE ch3, enum CH_STATE ch4, uint8_t sat_threshold, float obs_time, enum ECG_DATA_RATE_VAL ECG_DATA_RATE)
{   

    uint32_t width = (uint32_t) (obs_time*ECG_DATA_RATE/1000.0);

    AFE_writeRegGlobal(afe_num, &afe.SAT_DET_EN_ECG_CH1, ch1, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.SAT_DET_EN_ECG_CH2, ch2, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.SAT_DET_EN_ECG_CH3, ch3, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.SAT_DET_EN_ECG_CH4, ch4, writebar_store);
    
    // Configure saturation detection if the feature is enabled for any channel
    if((ch1 == AFE_ENABLE) || (ch2 == AFE_ENABLE) || (ch3 == AFE_ENABLE) || (ch4 == AFE_ENABLE))
	{
    AFE_writeRegGlobal(afe_num, &afe.ECG_SAT1_DET_THR, sat_threshold, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.ECG_SAT_OBS_TIME, width, writebar_store);
    }
    else
	{
    AFE_writeRegGlobal(afe_num, &afe.ECG_SAT1_DET_THR, 0, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.ECG_SAT_OBS_TIME, 0, writebar_store);
    }
}

void dis_chop_on_lod()
{
    AFE_writeRegGlobal(afe_num, &afe.DIS_CHOP_ON_DC_LOD, true, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.DIS_CHOP_ON_AC_LOD, true, writebar_store);
}

void dis_chop_on_sat()
{
    AFE_writeRegGlobal(afe_num, &afe.DIS_CHOP_ON_ECG_SAT, 15, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.DIS_CHOP_ECG_SAT_MUX_SEL, false, writebar_store);
}

void config_dc_lead_current(enum enum_PROG_IBIAS_LOD sel_current_val, enum enum_PROG_DOWN_CURR_ON_RLD sink_current, enum enum_SEL_IBIAS_LEAD_CONN e1_dclod, enum enum_SEL_IBIAS_LEAD_CONN e2_dclod, enum enum_SEL_IBIAS_LEAD_CONN e3_dclod, enum enum_SEL_IBIAS_LEAD_CONN e4_dclod, enum enum_SEL_IBIAS_LEAD_CONN e5_dclod, enum enum_SEL_IBIAS_LEAD_CONN e6_dclod)
{
    AFE_writeRegGlobal(afe_num, &afe.EN_IBIAS_LOD, true, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.SEL_IBIAS_CONN_E1, e1_dclod, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.SEL_IBIAS_CONN_E2, e2_dclod, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.SEL_IBIAS_CONN_E3, e3_dclod, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.SEL_IBIAS_CONN_E4, e4_dclod, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.SEL_IBIAS_CONN_E5, e5_dclod, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.SEL_IBIAS_CONN_E6, e6_dclod, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.PROG_IBIAS_LOD, sel_current_val, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.PROG_DOWN_CURR_ON_RLD, sink_current, writebar_store);
}

void config_dc_lod_comp(enum enum_COMP_SEL_DCLOD dc_comp_sel_e1, enum enum_COMP_SEL_DCLOD dc_comp_sel_e2, enum enum_COMP_SEL_DCLOD dc_comp_sel_e3, enum enum_COMP_SEL_DCLOD dc_comp_sel_e4, enum enum_COMP_SEL_DCLOD dc_comp_sel_e5, enum enum_COMP_SEL_DCLOD dc_comp_sel_e6, enum enum_COMP_SEL_DCLOD dc_comp_sel_e_cm, enum enum_COMP_SEL_DCLOD dc_comp_sel_e_rld)
{
    AFE_writeRegGlobal(afe_num, &afe.EN_COMP_LOD, true, writebar_store);

    AFE_writeRegGlobal(afe_num, &afe.COMP_SEL_DCLOD_E1, dc_comp_sel_e1, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.COMP_SEL_DCLOD_E2, dc_comp_sel_e2, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.COMP_SEL_DCLOD_E3, dc_comp_sel_e3, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.COMP_SEL_DCLOD_E4, dc_comp_sel_e4, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.COMP_SEL_DCLOD_E5, dc_comp_sel_e5, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.COMP_SEL_DCLOD_E6, dc_comp_sel_e6, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.COMP_SEL_DCLOD_RLD, dc_comp_sel_e_rld, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.COMP_SEL_DCLOD_CM, dc_comp_sel_e_cm, writebar_store);
}

void config_dc_lod_comp_thr(enum enum_PROG_THR_HIGH_COMP_IBIAS_LOD high_comp_ibias_lod, enum enum_PROG_THR_LOW_COMP_IBIAS_LOD low_comp_ibias_lod, enum enum_PROG_THR_HIGH_COMP_CM_LOD high_comp_cm_lod, enum enum_PROG_THR_LOW_COMP_CM_LOD low_comp_cm_lod, enum enum_PROG_THR_HIGH_COMP_RLD_LOD high_comp_rld_lod, enum enum_PROG_THR_LOW_COMP_RLD_LOD low_comp_rld_lod, float width)
{
    uint32_t dc_lod_det_width = (uint32_t)(width/0.5);

    AFE_writeRegGlobal(afe_num, &afe.PROG_THR_HIGH_COMP_IBIAS_LOD, high_comp_ibias_lod, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.PROG_THR_LOW_COMP_IBIAS_LOD, low_comp_ibias_lod, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.PROG_THR_HIGH_COMP_CM_LOD, high_comp_cm_lod, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.PROG_THR_LOW_COMP_CM_LOD, low_comp_cm_lod, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.PROG_THR_HIGH_COMP_RLD_LOD, high_comp_rld_lod, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.PROG_THR_LOW_COMP_RLD_LOD, low_comp_rld_lod, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.LEAD_DCLOD_DET_WIDTH, dc_lod_det_width, writebar_store);
}

void config_dc_rbias(enum enum_PROG_RBIAS rbias, enum enum_SEL_RBIAS_LEAD_CONN sel_e1_rbias, enum enum_SEL_RBIAS_LEAD_CONN sel_e2_rbias, enum enum_SEL_RBIAS_LEAD_CONN sel_e3_rbias, enum enum_SEL_RBIAS_LEAD_CONN sel_e4_rbias, enum enum_SEL_RBIAS_LEAD_CONN sel_e5_rbias, enum enum_SEL_RBIAS_LEAD_CONN sel_e6_rbias)
{
    AFE_writeRegGlobal(afe_num, &afe.PROG_RBIAS, rbias, writebar_store);

    AFE_writeRegGlobal(afe_num, &afe.SEL_RBIAS_CONN_E1, sel_e1_rbias, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.SEL_RBIAS_CONN_E2, sel_e2_rbias, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.SEL_RBIAS_CONN_E3, sel_e3_rbias, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.SEL_RBIAS_CONN_E4, sel_e4_rbias, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.SEL_RBIAS_CONN_E5, sel_e5_rbias, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.SEL_RBIAS_CONN_E6, sel_e6_rbias, writebar_store);
}

void config_rbias_lvl(enum enum_PROG_LVL_HI_RBIAS_LOD hi_rbias, enum enum_PROG_LVL_LO_RBIAS_LOD lo_rbias)
{
    AFE_writeRegGlobal(afe_num, &afe.PROG_LVL_HI_RBIAS_LOD, hi_rbias, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.PROG_LVL_LO_RBIAS_LOD, lo_rbias, writebar_store);
}

void config_dc_rbias_thr(enum enum_PROG_THR_HIGH_COMP_RBIAS_LOD hicmp_thr, enum enum_PROG_THR_LOW_COMP_RBIAS_LOD locmp_thr)
{
    AFE_writeRegGlobal(afe_num, &afe.SWITCH_VDD_THR, true, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.EN_ULP_LOD, true, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.PROG_THR_HIGH_COMP_RBIAS_LOD, hicmp_thr, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.PROG_THR_LOW_COMP_RBIAS_LOD, locmp_thr, writebar_store);
}

void config_wavegen(uint8_t test_patter_div_factor, uint32_t phase_step_sine_square)
{
    AFE_writeRegGlobal(afe_num, &afe.EN_DIV_TEST_PAT, true, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.DIV_FACTOR_TEST_PAT, test_patter_div_factor, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.PHASE_STEP_SINE_SQUARE, phase_step_sine_square, writebar_store);
}

void config_ac_lod_digital(enum AVDD AVDD, enum enum_AC_LEAD_DEC_FACTOR dec_fact, float obs_time, uint8_t ac_gain, float ac_lead_threshold_high, float ac_lead_threshold_low, float INA_GAIN)
{
    uint32_t OBS_TIME;
    OBS_TIME = (uint32_t) (obs_time*2 - 1); //in codes

    AFE_writeRegGlobal(afe_num, &afe.AC_LEAD_DEC_FACTOR, dec_fact, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.AC_LEAD_OBS_TIME, OBS_TIME, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.AC_LEAD_GAIN, ac_gain, writebar_store);

    AFE_writeRegGlobal(afe_num, &afe.AC_LEAD_AMPL_THR_H, ac_threshold_calc(AVDD, ac_lead_threshold_high, INA_GAIN), writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.AC_LEAD_AMPL_THR_L, ac_threshold_calc(AVDD, ac_lead_threshold_low, INA_GAIN), writebar_store);
}

void config_ac_lod_ecg_ch(enum CH_STATE ecg_ch1, enum CH_STATE ecg_ch2, enum CH_STATE ecg_ch3, enum CH_STATE ecg_ch4)
{
	AFE_writeRegGlobal(afe_num, &afe.EN_AC_LEAD_DET_ECG_CH1, ecg_ch1, writebar_store);
	AFE_writeRegGlobal(afe_num, &afe.EN_AC_LEAD_DET_ECG_CH2, ecg_ch2, writebar_store);
	AFE_writeRegGlobal(afe_num, &afe.EN_AC_LEAD_DET_ECG_CH3, ecg_ch3, writebar_store);
	AFE_writeRegGlobal(afe_num, &afe.EN_AC_LEAD_DET_ECG_CH4, ecg_ch4, writebar_store);
}

void config_ac_lod_bias(enum enum_PROG_AC_LEAD_EXC_AMPL amplitude, enum enum_SEL_AC_LEAD_BIAS_CONN ac_conn_e1, enum enum_SEL_AC_LEAD_BIAS_CONN ac_conn_e2, enum enum_SEL_AC_LEAD_BIAS_CONN ac_conn_e3, enum enum_SEL_AC_LEAD_BIAS_CONN ac_conn_e4, enum enum_SEL_AC_LEAD_BIAS_CONN ac_conn_e5, enum enum_SEL_AC_LEAD_BIAS_CONN ac_conn_e6)
{
    AFE_writeRegGlobal(afe_num, &afe.EN_AC_LOD_TX, true, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.PROG_AC_LEAD_EXC_AMPL, amplitude, writebar_store);

    AFE_writeRegGlobal(afe_num, &afe.SEL_AC_LEAD_BIAS_CONN_E1, ac_conn_e1, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.SEL_AC_LEAD_BIAS_CONN_E2, ac_conn_e2, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.SEL_AC_LEAD_BIAS_CONN_E3, ac_conn_e3, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.SEL_AC_LEAD_BIAS_CONN_E4, ac_conn_e4, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.SEL_AC_LEAD_BIAS_CONN_E5, ac_conn_e5, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.SEL_AC_LEAD_BIAS_CONN_E6, ac_conn_e6, writebar_store);
}

uint32_t ac_threshold_calc(enum AVDD avdd, float thr, float INA_GAIN)
{
    float ADC_LSB, ALPHA;
    uint32_t REG_LEAD_GAIN;
    REG_LEAD_GAIN = AFE_ReadReg(afe_num,264);
    REG_LEAD_GAIN = REG_LEAD_GAIN & (0x00000E);

    if (avdd == 0)
    {
        ADC_LSB = (0.3365) * (pow(10, (-6)));
    }
    if (avdd == 1)
        ADC_LSB = (0.673) * (pow(10, (-6)));

    ALPHA = 0.52 * INA_GAIN;

    return (uint32_t) (ALPHA * (thr / (ADC_LSB * (pow(2, (12 - REG_LEAD_GAIN))))));
}


void fifo_reinitialization(void){

    AFE_writeRegGlobal(1, &afe.EN_MAIN_FIFO, false, writebar_store);
	
    AFE_writeRegGlobal(1, &afe.GEN_SYNC, false, writebar_store);
    AFE_writeRegGlobal(1, &afe.RST_SYNC_COUNTER, false, writebar_store);
    AFE_writeRegGlobal(1, &afe.RST_FIRST_SYNC, false, writebar_store);
    
    AFE_writeRegGlobal(1, &afe.RST_SYNC_COUNTER, true, writebar_store);
    AFE_writeRegGlobal(1, &afe.RST_FIRST_SYNC, true, writebar_store);
    
    AFE_writeRegGlobal(1, &afe.RST_SYNC_COUNTER, false, writebar_store);
    AFE_writeRegGlobal(1, &afe.RST_FIRST_SYNC, false, writebar_store);
    
    AFE_writeRegGlobal(1, &afe.EN_MAIN_FIFO, true, writebar_store);

#if AFES_ON_BOARD == 2
    AFE_writeRegGlobal(2, &afe.EN_MAIN_FIFO, false, writebar_store);
    AFE_writeRegGlobal(2, &afe.GEN_SYNC, false, writebar_store);
    AFE_writeRegGlobal(2, &afe.RST_SYNC_COUNTER, false, writebar_store);
    AFE_writeRegGlobal(2, &afe.RST_FIRST_SYNC, false, writebar_store);
    
    AFE_writeRegGlobal(2, &afe.RST_SYNC_COUNTER, true, writebar_store);
    AFE_writeRegGlobal(2, &afe.RST_FIRST_SYNC, true, writebar_store);
    
    AFE_writeRegGlobal(2, &afe.RST_SYNC_COUNTER, false, writebar_store);
    AFE_writeRegGlobal(2, &afe.RST_FIRST_SYNC, false, writebar_store);
    
    AFE_writeRegGlobal(2, &afe.EN_MAIN_FIFO, true, writebar_store);
    AFE_writeRegGlobal(2, &afe.GEN_SYNC, true, writebar_store);  //  AFE2 gets a GEN_SYNC, and it is assumed that AFE1 will get the SYNC signal from the AFE2 through the SYNC_IO pin.

#else
    AFE_writeRegGlobal(1, &afe.GEN_SYNC, true, writebar_store);  // AFE1 gets the GEN_SYNC.
#endif
}


void config_main_fifo(uint16_t wm_lvl)
{
    AFE_writeRegGlobal(afe_num, &afe.REG_WM_MAIN_FIFO, wm_lvl, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.MERGE_FIFO, true, writebar_store); // set to false if using pace fifo
}

void config_main_fifo_for_ecg(enum CH_STATE ecg_ch1, enum CH_STATE ecg_ch2, enum CH_STATE ecg_ch3, enum CH_STATE ecg_ch4)
{
	AFE_writeRegGlobal(afe_num, &afe.MASK_OUT_ECG_CH1, !(ecg_ch1), writebar_store);
	AFE_writeRegGlobal(afe_num, &afe.MASK_OUT_ECG_CH2, !(ecg_ch2), writebar_store);
	AFE_writeRegGlobal(afe_num, &afe.MASK_OUT_ECG_CH3, !(ecg_ch3), writebar_store);
	AFE_writeRegGlobal(afe_num, &afe.MASK_OUT_ECG_CH4, !(ecg_ch4), writebar_store);
        
    enable_tag_words();
}

void enable_main_fifo_only(void)
{
    AFE_writeRegGlobal(1, &afe.EN_MAIN_FIFO, true, writebar_store);
#if AFES_ON_BOARD == 2
    AFE_writeRegGlobal(2, &afe.EN_MAIN_FIFO, true, writebar_store);
#endif
}

void trigger_gen_sync(void)
{
#if AFES_ON_BOARD == 2
    AFE_writeRegGlobal(2, &afe.GEN_SYNC, true, writebar_store);
#else
    AFE_writeRegGlobal(1, &afe.GEN_SYNC, true, writebar_store);
#endif
}


void enable_tag_words()
{
    AFE_writeRegGlobal(afe_num, &afe.EN_TAG_WORD, true, writebar_store);
    AFE_writeRegGlobal(afe_num, &afe.EN_TAG_WORD2, true, writebar_store);
}


void config_gpio(enum GPIO_PIN sel_gpio, enum enum_GPIO_MODE gpio_mode, enum enum_SEL_INT_GPIO sel_gpio_intr, int16_t alrm_intr)
{
    switch (sel_gpio)
    {
    case AFE_GPIO1:
        AFE_writeRegGlobal(afe_num, &afe.MODE_GPIO1, gpio_mode, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.SEL_INT_GPIO1, sel_gpio_intr, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.SEL_INT_FOR_ALARM_GPIO1, alrm_intr, writebar_store);
        break;
    case AFE_GPIO2:
        AFE_writeRegGlobal(afe_num, &afe.MODE_GPIO2, gpio_mode, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.SEL_INT_GPIO2, sel_gpio_intr, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.SEL_INT_FOR_ALARM_GPIO2, alrm_intr, writebar_store);
        break;
    case AFE_GPIO3:
        AFE_writeRegGlobal(afe_num, &afe.MODE_GPIO3, gpio_mode, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.SEL_INT_GPIO3, sel_gpio_intr, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.SEL_INT_FOR_ALARM_GPIO3, alrm_intr, writebar_store);
        break;
    case AFE_GPIO4:
        AFE_writeRegGlobal(afe_num, &afe.MODE_GPIO4, gpio_mode, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.SEL_INT_GPIO4, sel_gpio_intr, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.SEL_INT_FOR_ALARM_GPIO4, alrm_intr, writebar_store);
        break;
    default:
        AFE_writeRegGlobal(afe_num, &afe.MODE_GPIO2, gpio_mode, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.SEL_INT_GPIO2, sel_gpio_intr, writebar_store);
        AFE_writeRegGlobal(afe_num, &afe.SEL_INT_FOR_ALARM_GPIO2, alrm_intr, writebar_store);
        break;
    }
}

// void delay(float delay)
// {
//     //Replace this functIon with the delay funciton of the MCU used for the project
//     delay_in_ms(delay);
// }

void delay(float delay_ms)
{
    volatile uint32_t count = (uint32_t)(delay_ms * 20000.0f);
    while (count-- > 0U) {
        __asm volatile("nop");
    }
}

static uint32_t field_mask(const afeparameter *param)
{
    uint32_t width = (uint32_t)(param->msb - param->lsb + 1U);
    uint32_t mask = (width >= 32U) ? 0xFFFFFFFFU : ((1U << width) - 1U);
    return (mask << param->lsb);
}

bool afe_local_buffer_self_test(void)
{
    bool pass = true;
    uint32_t reg_val = 0;

    printf("AFE local-buffer self-test: START\n");

    // Test 1: Single field pack (PROG_BG_RES @ reg 64[1:0]).
    AFE_WriteReg(1, afe.PROG_BG_RES.address, 0U);
    AFE_writeRegGlobal(1, &afe.PROG_BG_RES, 2U, writebar_store);
    reg_val = AFE_ReadReg(1, afe.PROG_BG_RES.address);
    if ((reg_val & field_mask(&afe.PROG_BG_RES)) != (2U << afe.PROG_BG_RES.lsb)) {
        printf("AFE local-buffer self-test: FAIL (PROG_BG_RES)\n");
        pass = false;
    }

    // Test 2: Multi-field RMW pack on same register (SEL_ADC_FREQ + MODE_SUPPLY_SENSE).
    AFE_WriteReg(1, afe.SEL_ADC_FREQ.address, 0U);
    AFE_writeRegGlobal(1, &afe.SEL_ADC_FREQ, 1U, writebar_store);
    AFE_writeRegGlobal(1, &afe.MODE_SUPPLY_SENSE, 1U, writebar_store);
    reg_val = AFE_ReadReg(1, afe.SEL_ADC_FREQ.address);
    if ((reg_val & field_mask(&afe.SEL_ADC_FREQ)) != (1U << afe.SEL_ADC_FREQ.lsb)) {
        printf("AFE local-buffer self-test: FAIL (SEL_ADC_FREQ)\n");
        pass = false;
    }
    if ((reg_val & field_mask(&afe.MODE_SUPPLY_SENSE)) != (1U << afe.MODE_SUPPLY_SENSE.lsb)) {
        printf("AFE local-buffer self-test: FAIL (MODE_SUPPLY_SENSE)\n");
        pass = false;
    }

    // Test 3: Per-AFE isolation in local buffer.
    AFE_WriteReg(1, afe.PDN_AFE.address, 0U);
    AFE_WriteReg(2, afe.PDN_AFE.address, 0U);
    AFE_writeRegGlobal(1, &afe.PDN_AFE, 1U, writebar_store);
    if ((AFE_ReadReg(1, afe.PDN_AFE.address) & field_mask(&afe.PDN_AFE)) == 0U) {
        printf("AFE local-buffer self-test: FAIL (AFE1 write)\n");
        pass = false;
    }
    if ((AFE_ReadReg(2, afe.PDN_AFE.address) & field_mask(&afe.PDN_AFE)) != 0U) {
        printf("AFE local-buffer self-test: FAIL (AFE isolation)\n");
        pass = false;
    }

    printf("AFE local-buffer self-test: %s\n", pass ? "PASS" : "FAIL");
    return pass;
}

