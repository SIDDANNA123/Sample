/*
 * AFE_toplevel_functions.c
 *
 *  Created on: August 29, 2024
 */
 
/** @file AFE_toplevel_functions.c
 *  @brief Top level function definations for AFE1594's signal chain.
 *
 *         This file contains the top level function defination for different signal chains in AFE1594 device
 */
#include "AFE_toplevel_functions.h"
#include "AFE_functions.h"
#include <math.h>

bool __attribute__((weak)) afe_hw_reset_pulse(void)
{
    return false;
}

void configure_12Lead_system()
{   
    printf("STEP2: Wait 100 ms after power rails ramp.\n");
    // Table 10-2 step 2: wait after rails ramp to exit hardware powerdown.
    delay(100.0f);

    // Table 10-2 step 3/4: apply reset and wait 1 ms.
    printf("STEP3: Apply hardware RESETZ pulse.\n");
    if (!afe_hw_reset_pulse()) {
        printf("STEP3 WARN: Hardware RESETZ hook not implemented, using software reset.\n");
        sw_reset();
    }
    printf("STEP4: Wait 1 ms after reset.\n");
    delay(1.0f);

    // Table 10-2 step 5: start SPI register writes and program clock mode bits.
    printf("STEP5: Configure clock mode and ADC mode.\n");
    sel_afe(1);
    afe_config_clkmode(HS_INPUT_CLK);
    ADC_mode(MODE_x2);
#if AFES_ON_BOARD == 2
    sel_afe(2);
    afe_config_clkmode(HS_INPUT_CLK);
    ADC_mode(MODE_x2);
#endif

    // Table 10-2 step 6: wait 10 ms.
    printf("STEP6: Wait 10 ms for clock settling.\n");
    delay(10.0f);

    // Table 10-2 step 7: write PROG_BG_RES default.
    printf("STEP7: Program PROG_BG_RES default write.\n");
    sel_afe(1);
    config_BG();
#if AFES_ON_BOARD == 2
    sel_afe(2);
    config_BG();
#endif

    // Table 10-2 step 8: configure active signal chains.
    printf("STEP8: Configure ECG chain and lead-off blocks.\n");
    configure_12_Lead_ECG();
    configure_DC_LOD();
    //configure_AC_LOD();    // uncomment if using AC LOD

    sel_afe(1);
    config_gpio(AFE_GPIO2, CMOS_OUTPUT, SINGLE_PIN_INTERRUPT, MAIN_FIFO_FULL); // To bring multiple interrupts on the same GPIO, add the values in the alrm_intr field. eg. MAIN_FIFO_FULL + PACE_FIFO_FULL + RLD_STATUS_CHANGE
    config_main_fifo(1000);

#if AFES_ON_BOARD == 2

    sel_afe(2);
    config_gpio(AFE_GPIO2, CMOS_OUTPUT, SINGLE_PIN_INTERRUPT, MAIN_FIFO_FULL);
    config_main_fifo(1000);

#endif

    // Table 10-2 step 9: enable FIFO(s) before sync.
    printf("STEP9: Enable main FIFO(s).\n");
    enable_main_fifo_only();
    // Table 10-2 step 10: generate sync to start deterministic streaming.
    printf("STEP10: Trigger GEN_SYNC to start deterministic frames.\n");
    trigger_gen_sync();

    // Table 10-2 step 11: wait for lead status to settle (ECG-only flow).
    printf("STEP11: Wait for lead stabilization window.\n");
    delay(200.0f);
    printf("Power-up sequence complete.\n");
}

void configure_3Lead_EMG_system(void)
{
    printf("EMG STEP2: Wait 100 ms after power rails ramp.\n");
    delay(100.0f);

    printf("EMG STEP3: Apply hardware RESETZ pulse.\n");
    if (!afe_hw_reset_pulse()) {
        printf("EMG STEP3 WARN: Hardware RESETZ hook not implemented, using software reset.\n");
        sw_reset();
    }
    printf("EMG STEP4: Wait 1 ms after reset.\n");
    delay(1.0f);

    printf("EMG STEP5: Configure clock mode and ADC mode.\n");
    sel_afe(1);
    afe_config_clkmode(HS_INPUT_CLK);
    ADC_mode(MODE_x2);

    printf("EMG STEP6: Wait 10 ms for clock settling.\n");
    delay(10.0f);

    printf("EMG STEP7: Program PROG_BG_RES default write.\n");
    sel_afe(1);
    config_BG();

    printf("EMG STEP8: Configure 3-lead EMG chain (+, -, REF).\n");
    // CH1 is used as EMG differential channel: E1(+) and E2(-).
    config_ECG_channel(CH1, AFE_ENABLE, GAIN_4, EL_P_IN1, EL_N_IN2);
    // Unused channels are disabled for cleaner FIFO output.
    config_ECG_channel(CH2, AFE_DISABLE, GAIN_4, EL_P_IN1, EL_N_IN2);
    config_ECG_channel(CH3, AFE_DISABLE, GAIN_4, EL_P_IN1, EL_N_IN2);
    config_ECG_channel(CH4, AFE_DISABLE, GAIN_4, EL_P_IN1, EL_N_IN2);
    // Disconnect WCT path for 3-lead EMG flow.
    config_wct(RLD_REF, RLD_REF, RLD_REF, DISCONN_WCT_YES);
    // Use E3 as REF/RLD electrode.
    config_rld(EL3, CONNECTED, CONNECTED, CONNECTED, DISCONNECTED, DISCONNECTED, DISCONNECTED, RES_50K);
    config_ECG_digital(LPF_5kHz, DATART_ECG_2kSPS, 163, 100, ECG_2KSPS);
    dis_chop_on_sat();
    config_main_fifo_for_ecg(AFE_ENABLE, AFE_DISABLE, AFE_DISABLE, AFE_DISABLE);
    config_gpio(AFE_GPIO2, CMOS_OUTPUT, SINGLE_PIN_INTERRUPT, MAIN_FIFO_FULL);
    config_main_fifo(32);

    printf("EMG STEP9: Enable main FIFO.\n");
    enable_main_fifo_only();
    printf("EMG STEP10: Trigger GEN_SYNC.\n");
    trigger_gen_sync();

    printf("EMG STEP11: Wait for stabilization.\n");
    delay(50.0f);
    printf("EMG power-up sequence complete.\n");
}

void configure_12_Lead_ECG()
{
    sel_afe(1);
    config_ECG_channel(CH1, AFE_ENABLE, GAIN_4, EL_P_IN1, EL_N_IN2); //RA-LA
    config_ECG_channel(CH2, AFE_ENABLE, GAIN_4, EL_P_IN1, EL_N_IN3); //RA-LL
    config_ECG_channel(CH3, AFE_ENABLE, GAIN_4, WCT, EL_N_IN4);      //WCT-V1
    config_ECG_channel(CH4, AFE_ENABLE, GAIN_4, WCT, EL_N_IN6);      //WCT-V6
    config_wct(EL1, EL2, EL3, DISCONN_WCT_NO);                   //Configure WCT as average of E1,E2,E3 and connect this net to the WCT pin of AFE1
    config_rld(EL5, CONNECTED, CONNECTED, CONNECTED, DISCONNECTED, DISCONNECTED, DISCONNECTED, RES_50K);                 //Configuring E5 as RLD
    config_ECG_digital(LPF_5kHz, DATART_ECG_2kSPS, 163, 100, ECG_2KSPS);             //Configuring ECG data rate to be 2KSPS and digital LPF's corner as 10KHz
    dis_chop_on_sat();
    config_main_fifo_for_ecg(AFE_ENABLE, AFE_ENABLE, AFE_ENABLE, AFE_ENABLE);

#if AFES_ON_BOARD == 2

    sel_afe(2);
    config_ECG_channel(CH1, AFE_ENABLE, GAIN_4, WCT, EL_N_IN6); // WCT-V2
    config_ECG_channel(CH2, AFE_ENABLE, GAIN_4, WCT, EL_N_IN5); // WCT-V3
    config_ECG_channel(CH3, AFE_ENABLE, GAIN_4, WCT, EL_N_IN4); // WCT-V4
    config_ECG_channel(CH4, AFE_ENABLE, GAIN_4, WCT, EL_N_IN3); // WCT-V5
    config_ECG_digital(LPF_5kHz, DATART_ECG_2kSPS, 163, 100, ECG_2KSPS);
    dis_chop_on_sat();
    config_main_fifo_for_ecg(AFE_ENABLE, AFE_ENABLE, AFE_ENABLE, AFE_ENABLE);

#endif

}

void configure_DC_LOD()
{
    sel_afe(1);
    config_dc_lead_current(I_15pt63nA, I_0pt25uA, I_SOURCE_CONNECTED, I_SOURCE_CONNECTED, I_SOURCE_CONNECTED, I_SOURCE_CONNECTED, I_SOURCE_DISCONNECTED, I_SOURCE_CONNECTED);
    config_dc_lod_comp(HIGH_COMP, HIGH_COMP, HIGH_COMP, HIGH_COMP, NO_COMP, HIGH_COMP, NO_COMP, NO_COMP);
    config_dc_lod_comp_thr(MAX_MINUS_0pt1V, MIN_PLUS_0pt1V, SUP_3V_1pt65, SUP_3V_pt75, AVDD_MINUS_pt3V, pt3V, 100);

    dis_chop_on_lod();
    enable_tag_words();

#if AFES_ON_BOARD == 2

    sel_afe(2);
    config_dc_lead_current(I_15pt63nA, NO_CURRENT, I_SOURCE_DISCONNECTED, I_SOURCE_DISCONNECTED, I_SOURCE_CONNECTED, I_SOURCE_CONNECTED, I_SOURCE_CONNECTED, I_SOURCE_CONNECTED);
    config_dc_lod_comp(NO_COMP, NO_COMP, HIGH_COMP, HIGH_COMP, HIGH_COMP, HIGH_COMP, NO_COMP, NO_COMP);
    config_dc_lod_comp_thr(MAX_MINUS_0pt1V, MIN_PLUS_0pt1V, SUP_3V_1pt65, SUP_3V_pt75, AVDD_MINUS_pt3V, pt3V, 100);

    dis_chop_on_lod();
    enable_tag_words();

#endif

}

void configure_AC_LOD()
{
    sel_afe(1);
    config_ac_lod_digital(AVDD_5V, DEC_16, 100, 2, 0.05, 0.0025, 4);
    config_ac_lod_ecg_ch(AFE_ENABLE, AFE_ENABLE, AFE_ENABLE, AFE_ENABLE);
    config_ac_lod_bias(Vpp_4, POSITIVE_PHASE, NEGATIVE_PHASE, POSITIVE_PHASE, POSITIVE_PHASE, RLD_IN_AC_LEAD, NEGATIVE_PHASE);
    enable_tag_words();

#if AFES_ON_BOARD == 2

    sel_afe(2);
    config_ac_lod_digital(AVDD_5V, DEC_16, 100, 2, 0.05, 0.0025, 4);
    config_ac_lod_ecg_ch(AFE_ENABLE, AFE_ENABLE, AFE_ENABLE, AFE_ENABLE);
    config_ac_lod_bias(Vpp_4, NOT_CONNECTTED, NOT_CONNECTTED, NEGATIVE_PHASE, NEGATIVE_PHASE, NEGATIVE_PHASE, NEGATIVE_PHASE);
    enable_tag_words();

#endif

}

void afe_initialisation(enum enum_SEL_ADC_FREQ ADCmode, enum CLOCKMODE clockmode)
{    
    sel_afe(1);
    config_BG();
    afe_config_clkmode(clockmode);
    ADC_mode(ADCmode);

#if AFES_ON_BOARD == 2
    sel_afe(2);
    config_BG();
    afe_config_clkmode(clockmode);
    ADC_mode(ADCmode);
#endif

}


