/*
 * afe_functions.h
 *
 *  Created on: Jul 8, 2024
 */

#ifndef AFE_FUNCTIONS_H_
#define AFE_FUNCTIONS_H_

/** @file afe_functions.h
 *  @brief Function declarations for AFE1594's signal chain.
 *
 *         This file contains the declarations of enums to improve readibility and functions to configure various functionality of AFE1594 device.
 */
#include "AFE_regmp.h"


/**
 * @brief Configures the register map of the AFE according to the datasheet for the driver
 * @param None
 * @return none
 */
void afe_config_regmap();

/*! \enum Defines the clocking configurations for the AFE's */
enum CLOCKMODE
{
    PLL,
    INT_OSCILLATOR,
    HS_INPUT_CLK,
    CLK_FOLLOWER
};

/*! \enum Sets clock mode */
enum enum_CLK_MODE
{
    AFE_PLL_MODE = 0,   //user defined 
    INTERNAL_OSCILLATOR_MODE,
    EXTERNAL_CLOCK_MODE    
};

/*! \enum Configures buffer for the CLK_IO pin */
enum enum_MODE_CLK_IO
{
    CMOS_CLK_INPUT = 0,
    OPEN_DRAIN_CLK_OUTPUT = 1,
    CMOS_CLK_TRISTATE = 2,
    CMOS_CLK_OUTPUT = 3
};

/*! \enum Configures buffer for the SYNC_IO pin */
enum enum_MODE_SYNC_IO
{
    CMOS_SYNC_TRISTATE = 0,
    CMOS_SYNC_OUTPUT = 1,
    CMOS_SYNC_INPUT = 2,
    OPEN_DRAIN_SYNC_OUTPUT = 3
};

/*! \enum Selects the source of the SYNC */
enum enum_SEL_EXT_SYNC
{
    INTERNAL_SYNC = 0,
    EXTERNAL_SYNC = 1,
};

/*! \enum Defines Powerdown */
enum enum_POWERDOWN
{
    FAST_PDN,
    SOFT_PDN
};

/*! \enum Defines ADC mode */
enum enum_SEL_ADC_FREQ
{
    MODE_x1 = 0,
    MODE_x2 = 1
};

/*! \enum Defines ECG channel number */
enum enum_CHno
{
    CH1,
    CH2,
    CH3,
    CH4
};

/*! \enum Defines electrode selected for the driver functions*/
enum ELECTRODES
{
    RLD_REF = 0,
    EL1 = 1,
    EL2 = 2,
    EL3 = 3,
    EL4 = 4,
    EL5 = 5,
    EL6 = 6,
    EL7 = 7,
    EL8 = 8,
    EL9 = 9,
    EL10 = 10,
    RLD = 11,
    CM = 12
};

/*! \enum Disconnects the WCT_INT net from WCT pin */
enum enum_DISCONNECT_WCT_FROM_PIN
{
    DISCONN_WCT_NO = 0,
    DISCONN_WCT_YES = 1
};

/*! \enum Defines ECG channel INA gain
(NOTE:**'pt'** represents decimal point) */
enum enum_PROG_GAIN_INA_ECG
{
    GAIN_2 = 0,
    GAIN_3 = 1,
    GAIN_1pt25 = 2,
    GAIN_1pt6 = 3,
    GAIN_6pt5 = 4,
    GAIN_9 = 5,
    GAIN_4 = 6,
    GAIN_5 = 7
};

/*! \enum Defines CONNECT_INA_P_ECG_CHx */
enum enum_CONNECT_INA_P_ECG
{
    RLD_REF_P = 0,
    EL_P_IN1 = 1,
    EL_P_IN2 = 2,
    EL_P_IN3 = 3,
    EL_P_IN4 = 4,
    EL_P_IN5 = 5,
    EL_P_IN6 = 6,
    EL_P_IN7 = 7,
    EL_P_IN8 = 8,
    EL_P_IN9 = 9,
    EL_P_IN10 = 10,
    GBT2 = 11,
    WCT = 12,
    TEST_PAT_P = 13,
    RLD_P_IN = 14,		// corresponds to RLD_IN
    SUP_SENSE1 = 15
};

/*! \enum Defines CONNECT_INA_N_ECG_CHx */
enum enum_CONNECT_INA_N_ECG
{
    RLD_REF_N = 0,
    EL_N_IN1 = 1,
    EL_N_IN2 = 2,
    EL_N_IN3 = 3,
    EL_N_IN4 = 4,
    EL_N_IN5 = 5,
    EL_N_IN6 = 6,
    EL_N_IN7 = 7,
    EL_N_IN8 = 8,
    EL_N_IN9 = 9,
    EL_N_IN10 = 10,
    GBT0 = 11,
    GBT1 = 12,
    TEST_PAT_N = 13,
    RLD_N_IN = 14,		// corresponds to RLD_IN
    SUP_SENSE0 = 15
};

/*! \enum Defines BG_RES */
enum enum_PROG_BG_RES
{
    DEF_BG_RES = 2,
};

/*! \enum Defines RLD's RIN resistor */
enum enum_PROG_RIN_RLD_AMP
{
    NO_CONNECTTION = 0,
    RES_50K = 1,
    RES_100K = 2,
    RES_33pt3K = 3,
    RES_200K = 4,
    RES_40K = 5,
    RES_66pt7K = 6,
    RES_28pt6K = 7,
    RES_400K = 8,
    RES_44pt4K = 9,
    RES_80K = 10,
    RES_30pt8K = 11,
    RES_133K = 12,
    RES_36pt4K = 13,
    RES_57pt2K = 14,
    RES_26_7K = 15
};

/*! \enum Defines LPF selected for ECG digital chain  
(NOTE:**Given values are by default for 2MSPS ADC mode, they are halved for 1MSPS ADC mode**) */
enum enum_ECG_DIG_LPF_SEL
{
    LPF_10kHz = 0,
    LPF_20kHz = 1,
    LPF_5kHz = 2
};

/*! \enum Defines the datarate selected for ECG signal chain  
(NOTE:**Given values are by default for 2MSPS ADC mode, they are halved for 1MSPS ADC mode**) */
enum enum_ECG_DR_SEL
{
    DATART_ECG_8kSPS = 0,
    DATART_ECG_4kSPS = 1,
    DATART_ECG_2kSPS = 2,
    DATART_ECG_1kSPS = 3,
    DATART_ECG_0pt5kSPS = 4,
    DATART_ECG_0pt25kSPS = 5,
    DATART_ECG_128kSPS = 8,
    DATART_ECG_64kSPS = 9,
    DATART_ECG_32kSPS = 10,
    DATART_ECG_16kSPS = 11,
};

/*! \enum Defines the datarate selected for Respiration signal chain  
(NOTE:**Respiration RX is supported only in 2MSPS ADC mode**) */
enum enum_RESP_DR_SEL
{
    DATART_RESP_8kSPS = 0,
    DATART_RESP_4kSPS = 1,
    DATART_RESP_2kSPS = 2,
    DATART_RESP_1kSPS = 3,
    DATART_RESP_0pt5kSPS = 4,
    DATART_RESP_0pt25kSPS = 5,
};

/*! \enum Defines DC lead current on each electrode */
enum enum_PROG_IBIAS_LOD
{
    I_250nA = 0,
    I_125nA = 1,
    I_62pt5nA = 2,
    I_32pt25nA = 3,
    I_15pt63nA = 4,
    I_7pt81nA = 5
};

/*! \enum Defines the sinking current on RLD_IN pin: used to sink DC lead current of all the electrodes */
enum enum_PROG_DOWN_CURR_ON_RLD
{
    NO_CURRENT = 0,
    I_0pt25uA = 1,
    I_0pt5uA = 2,
    I_0pt75uA = 3,
    I_1uA = 4,
    I_1pt25uA = 5,
    I_1pt5uA = 6,
    I_1pt75uA = 7,
    I_2uA = 8,
    I_2pt25uA = 9,
    I_2pt5uA = 10,
    I_2pt75uA = 11,
    I_3uA = 12,
    I_3pt25uA = 13,
    I_3pt5uA = 14,
    I_3pt75uA = 15,
};

/*! \enum Defines comparator select for DC lead */
enum enum_COMP_SEL_DCLOD
{
    BOTH_COMP = 0,
    HIGH_COMP = 1,
    LOW_COMP = 2,
    NO_COMP = 3
};

/*! \enum Defines comparator high threshold select for current source lead detection */
enum enum_PROG_THR_HIGH_COMP_IBIAS_LOD
{
    MAX = 0,
    MAX_MINUS_0pt2V = 1,
    MAX_MINUS_0pt1V = 2,
    MAX_PLUS_0pt1V = 3
};

/*! \enum Defines comparator low threshold select for current source lead detection */
enum enum_PROG_THR_LOW_COMP_IBIAS_LOD
{
    MIN = 0,
    MIN_PLUS_0pt2V = 1,
    MIN_PLUS_0pt1V = 2,
    MIN_MINUS_0pt1V = 3,
    MIN_PLUS_0pt3V = 4,
    MIN_PLUS_0pt7V = 5,
    MIN_PLUS_0pt6V = 6,
    MIN_PLUS_0pt4V = 7
};

/*! \enum Defines comparator high threshold select for CM_OUT  
(NOTE:**higher parameters having same integer values correspond to 5V supply**) */
enum enum_PROG_THR_HIGH_COMP_CM_LOD
{
    SUP_3V_1pt55 = 0,
    SUP_3V_1pt65 = 1,
    SUP_3V_1pt75 = 2,
    SUP_3V_1pt85 = 3,
    SUP_5V_2pt75 = 0,
    SUP_5V_2pt95 = 1,
    SUP_5V_3pt15 = 2,
    SUP_5V_3pt35 = 3
};

/*! \enum Defines comparator low threshold select for CM_OUT 
(NOTE:**higher parameters having same integer values correspond to 5V supply**) */
enum enum_PROG_THR_LOW_COMP_CM_LOD
{
    SUP_3V_pt85 = 0,
    SUP_3V_pt75 = 1,
    SUP_3V_pt65 = 2,
    SUP_3V_pt55 = 3,
    SUP_5V_1pt25 = 0,
    SUP_5V_1pt05 = 1,
    SUP_5V_pt85 = 2,
    SUP_5V_pt65 = 3
};

/*! \enum Defines comparator high threshold select for RLD */
enum enum_PROG_THR_HIGH_COMP_RLD_LOD
{
    AVDD_MINUS_pt3V = 0,
    AVDD_MINUS_pt4V = 1
};

/*! \enum Defines comparator low threshold select for RLD */
enum enum_PROG_THR_LOW_COMP_RLD_LOD
{
    pt3V = 0,
    pt4V = 1
};

/*! \enum Defines electrode connection to CM_IN */
enum enum_CONNECT_TO_CM_IN
{
    DISCONNECTED = 0,
    CONNECTED = 1
};

/*! \enum Defines AC lead select */
enum enum_SEL_AC_LEAD_BIAS_CONN
{
    NOT_CONNECTTED = 0,
    POSITIVE_PHASE = 1,
    NEGATIVE_PHASE = 2,
    RLD_IN_AC_LEAD = 3
};

/*! \enum Defines DC lead select based on RBIAS */
enum enum_SEL_RBIAS_LEAD_CONN
{
    NO_CONNECT = 0,
    LVL_LO = 1,
    LVL_HI = 2,
    RLD_IN = 3
};

/*! \enum Defines DC lead select based on IBIAS */
enum enum_SEL_IBIAS_LEAD_CONN
{
    I_SOURCE_DISCONNECTED = 0,
    I_SOURCE_CONNECTED = 1
};

/*! \enum Defines RESP_OUT_P connection for respiration transmitter */
enum enum_CONNECT_OUT_P_RESP
{
    RESP_OUT_P_1 = 1,
    RESP_OUT_P_2 = 2,
    RESP_OUT_P_3 = 3,
    RESP_OUT_P_4 = 4
};

/*! \enum Defines RESP_OUT_N connection for respiration transmitter */
enum enum_CONNECT_OUT_N_RESP
{
    RESP_OUT_N_1 = 1,
    RESP_OUT_N_2 = 2,
    RESP_OUT_N_3 = 3,
    RESP_OUT_N_4 = 4
};

/*! \enum Defines excitation frequency select for respiration transmitter */
enum enum_SEL_RESP_FREQ
{
    FREQ_64kHz = 0,
    FREQ_56pt9kHz = 1,
    FREQ_51pt2kHz = 2,
    FREQ_46pt5kHz = 3
};

/*! \enum Defines wave type for respiration transmitter */
enum enum_SEL_SINE_SQUARE
{
    SQUARE = 0,
    SINE = 1
};

/*! \enum Defines RESP_IN_N connection for respiration receiver */
enum enum_CONNECT_INA_N_RESP
{
    RESP_IN_N_1 = 1,
    RESP_IN_N_2 = 2,
    RESP_IN_N_3 = 3,
    RESP_IN_N_4 = 4
};

/*! \enum Defines RESP_IN_P connection for respiration receiver */
enum enum_CONNECT_INA_P_RESP
{
    RESP_IN_P_1 = 1,
    RESP_IN_P_2 = 2,
    RESP_IN_P_3 = 3,
    RESP_IN_P_4 = 4
};

/*! \enum Defines HPF capacitor select for respiration receiver HPF */
enum enum_PROG_HPF_CAP_RESP
{
    CAP_20pF = 0,
    CAP_10pF = 1,
    BYPASS = 2,
};

/*! \enum Defines HPF resistor select for respiration receiver HPF */
enum enum_PROG_HPF_RES_RESP
{
    RES_20M = 0,
    RES_5M = 1,
    RES_1pt25M = 2,
    RES_0pt625M = 3,
	// set INC_RESP_HPF_CORNER to INCREASED when using the below options
    RES_156k = 0,
    RES_78k = 1,
    RES_38k = 2,
    RES_DISCONNECT = 3
};

/*! \enum Defines if the Respiraiton reciever HPF corner should be increased */
enum enum_INC_RESP_HPF_CORNER
{
    DEFAULT,
    INCREASED
};

/*! \enum Defines INA gain select for respiration receiver */
enum enum_PROG_GAIN_INA_RESP
{
    RESP_GAIN_4 = 0,
    RESP_GAIN_3 = 1,
    RESP_GAIN_6 = 2,
    RESP_GAIN_5 = 3,
    RESP_GAIN_8 = 5
};

/*! \enum Defines PGA gain select for respiration receiver */
enum enum_PROG_GAIN_PGA_RESP
{
    PGARESP_GAIN_1 = 0,
    PGARESP_GAIN_1pt5 = 1,
    PGARESP_GAIN_2 = 2,
    PGARESP_GAIN_3 = 3,
    PGARESP_GAIN_4pt5 = 4,
    PGARESP_GAIN_6 = 5
};

/*! \enum Defines ECG channel select for digital Pace detection */
enum enum_INPUT_SEL_PACE_CH
{
    ECG_CHANNEL_1 = 0,
    ECG_CHANNEL_2 = 1,
    ECG_CHANNEL_3 = 2,
    ECG_CHANNEL_4 = 3
};

/*! \enum Defines scaling factor for ringing windows */
enum enum_HYST_RW
{
    SCALE_1pt0 = 0,
    SCALE_0pt875 = 1,
    SCALE_0pt75 = 2,
    SCALE_0pt625 = 3,
    SCALE_0pt5 = 4,
    SCALE_0pt375 = 5,
    SCALE_0pt25 = 6,
    SCALE_0pt125 = 7
};

/*! \enum Defines GPIO mode */
enum enum_GPIO_MODE
{
    TRISTATE = 0,
    CMOS_OUTPUT = 1,
    CMOS_INPUT = 2,
    OPEN_DRAIN_OUTPUT = 3
};

/*! \enum Selects the interrupt on the GPIO pin */
enum enum_SEL_INT_GPIO
{
    NO_INTERRUPT = 0,
    DRDY_INTERRUPT = 1,
    SINGLE_PIN_INTERRUPT = 2,
    AC_LEAD_CLOCK = 8,
    DC_LEADS_ON = 9,
    AC_LEADS_ON = 10
};

/*! \enum Selects the alarm for the single pin interrupt on the GPIO pin */
enum enum_SEL_INT_FOR_ALARM
{
    MAIN_FIFO_FULL = 1,
    PACE_FIFO_FULL = 2,
    AC_LEAD_STATUS_CHANGE = 4,
    DC_LEAD_STATUS_CHANGE = 8,
    RLD_STATUS_CHANGE = 16,
    CM_STATUS_CHANGE = 32,
    LOD_STATUS_CHANGE = 64,
    ECG_SAT_DET_CHANGE = 128,
    RESP_SAT_DET_CHANGE = 256,
    RESP_CLK_PHASE_ERROR_FLAG_CHANGE = 512,
    PACE_VALID_SYNC_INT = 2048,
    ECG_SAT2_DET_CHANGE = 4096        
};

/*! \enum Defines GPIO number */
enum GPIO_PIN
{
    AFE_GPIO1 = 0,
    AFE_GPIO2 = 1,
    AFE_GPIO3 = 2,
    AFE_GPIO4 = 3,
    AFE_GPIO5 = 4
};

/*! \enum Defines RBIAS resistor value */
enum enum_PROG_RBIAS
{
    RBIAS_30M = 0,
    RBIAS_22pt5M = 1,
    RBIAS_15M = 2,
    RBIAS_7pt5M = 3
};

/*! \enum Defines LVL_HI_RBIAS_LOD  */
enum enum_PROG_LVL_HI_RBIAS_LOD
{
    AVDDx0pt95 = 0,
    AVDDx0pt925 = 1,
    AVDD = 2,
    AVDDx0pt975 = 3
};

/*! \enum Defines LVL_LO_RBIAS_LOD */
enum enum_PROG_LVL_LO_RBIAS_LOD
{
    AVDDxpt05 = 0,
    AVDDxpt075 = 1,
    AVSS = 2,
    AVDDxpt025 = 3
};

/*! \enum Defines high comparator threshold in RBIAS LOD mode */
enum enum_PROG_THR_HIGH_COMP_RBIAS_LOD
{
    AVDDxpt9 = 0,
    AVDDxpt85 = 1,
    AVDDxpt8 = 2,
    AVDDxpt75 = 3
};

/*! \enum Defines low comparator threshold in RBIAS LOD mode */
enum enum_PROG_THR_LOW_COMP_RBIAS_LOD
{
    AVDDxpt1 = 0,
    AVDDxpt15 = 1,
    AVDDxpt2 = 2,
    AVDDxpt25 = 3
};

/*! \enum Defines AVDD */
enum AVDD
{
    AVDD_3pt3V = 0,
    AVDD_5V = 1
};

/*! \enum Defines the state of a channel */
enum CH_STATE
{
    AFE_DISABLE = 0,
    AFE_ENABLE = 1
};

/*! \enum Defines the peak to peak voltage of the AC LEAD wave generated */
enum enum_PROG_AC_LEAD_EXC_AMPL
{
    Vpp_4 = 0,
    Vpp_2 = 1,
    Vpp_1pt33 = 2,
    Vpp_1 = 3,
    Vpp_pt8 = 4,
    Vpp_pt67 = 5,
    Vpp_pt57 = 6,
    Vpp_pt5 = 7
};

/*! \enum Defines the decimation factor for the AC LEAD digital signal chain */
enum enum_AC_LEAD_DEC_FACTOR
{
    DEC_1 = 0,
    DEC_4 = 1,
    DEC_16 = 2,
    DEC_64 = 3,
    DEC_256 = 4,
    DEC_1024 = 5
};

/*! \enum Defines the external pace data rate
(NOTE:**Given values are by default for 2MSPS ADC mode, they are halved for 1MSPS ADC mode**) */
enum enum_PACE_EXT_DR_SEL
{
    DATART_PACE_128kSPS = 0,
    DATART_PACE_64kSPS = 1,
    DATART_PACE_32kSPS = 2,
    DATART_PACE_16kSPS = 3,
    DATART_PACE_8kSPS  = 4,
};

/*! \enum Defines Respiration feature enable/disable */
enum RESP_EN
{
    RESP_DIS = 0,
    RESP_EN = 1
}; 

/*! \enum Defines AC_LOD feature enable/disable */
enum AC_LOD_EN
{
    AC_LEAD_DIS = 0,
    AC_LEAD_EN = 1
};

/*! \enum Defines ECG data rate speed */
enum ECG_DATA_RATE_VAL 
{
    ECG_8KSPS = 8000,
    ECG_4KSPS = 4000,
    ECG_2KSPS = 2000,
    ECG_1KSPS = 1000,
    ECG_500SPS = 500,
    ECG_250SPS = 250,
    ECG_128KSPS = 128000,
    ECG_64KSPS = 64000,
    ECG_32KSPS = 32000,
    ECG_16KSPS = 16000
};

/*! \enum Defines respiration data rate speed */
enum RESP_DATA_RATE_VAL 
{
    RESP_8KSPS = 8000,
    RESP_4KSPS = 4000,
    RESP_2KSPS = 2000,
    RESP_1KSPS = 1000,
    RESP_500SPS = 500,
    RESP_250SPS = 250
};

/*! \enum Defines respiration excitation frequency */
enum RESP_FREQUENCY_VAL 
{
    RESP_64KHZ = 64000,
    RESP_56pt9KHZ = 56900,
    RESP_51pt2KHZ = 51200,
    RESP_46pt5KHZ = 46500
};

/**
 * @brief Initialises the AFE's - BG, ADC and clock mode
 * @param ADCmode: MODE_x2, MODE_x1
 * @param clockmode: INT_OSCILLATOR, PLL, CLK_FOLLOWER, HS_INPUT_CLK
 * @return none
 */
void afe_initialisation(enum enum_SEL_ADC_FREQ ADCmode, enum CLOCKMODE clockmode);

/**
 * @brief Selects the AFE chip for register configuration
 * @param num: 1, 2
 * @return none
 */
void sel_afe(uint8_t num);

/**
 * @brief Sets bandgap resistor to a recommended value of 2
 * @param None
 * @return none
 */
void config_BG();

/**
 * @brief Selects the clocking mode of the AFE
 * @param clockmode: INTERNAL_OSCILLATOR_MODE, PLL_MODE, CLK_FOLLOWER_MODE, HS_INPUT_CLK_MODE
 * @return none
 */
void afe_config_clkmode(enum CLOCKMODE clockmode);

/**
 * @brief Selects power down mode for the AFE
 * @param powerdown: SOFT_PDN, FAST_PDN
 * @return none
 */
void power_down(enum enum_POWERDOWN powerdown);

/**
 * @brief Selects the ADC mode for the AFE
 * @param ADCmode: MODE_x1, MODE_x2
 * @return none
 */
void ADC_mode(enum enum_SEL_ADC_FREQ ADCmode);

/**
 * @brief Configures the ECG channel 
 * @param ch_no: CH1, CH2, CH3, CH4
 * @param state: DISABLE, ENABLE
 * @param ina_gain: GAIN_2, GAIN_3, GAIN_1pt25, GAIN_1pt6, GAIN_6pt5, GAIN_9, GAIN_4, GAIN_5
 * @param ina_p: RLD_REF_P, EL_P_IN1, EN_P_IN2, EL_P_IN3, EL_P_IN4, EL_P_IN5, EL_P_IN6, EL_P_IN7, EL_P_IN8, EL_P_IN9, EL_P_IN10, GBT2, WCT, TEST_PAT_P, RLD_IN_P, SUP_SENSE1
 * @param ina_n: RLD_REF_N, EL_N_IN1, EN_N_IN2, EL_N_IN3, EL_N_IN4, EL_N_IN5, EL_N_IN6, EL_N_IN7, EL_N_IN8, EL_N_IN9, EL_N_IN10, GBT0, GBT1, TEST_PAT_N, SUP_SENSE0
 * @return none
 */
void config_ECG_channel(enum enum_CHno ch_no, enum CH_STATE state, enum enum_PROG_GAIN_INA_ECG ina_gain, enum enum_CONNECT_INA_P_ECG ina_p, enum enum_CONNECT_INA_N_ECG ina_n);

/**
 * @brief Configures WCT 
 * @param electrode_sel_wct1: RLD_REF, EL1, EL2, EL3, EL4, EL5, EL6
 * @param electrode_sel_wct2: RLD_REF, EL1, EL2, EL3, EL4, EL5, EL6
 * @param electrode_sel_wct3: RLD_REF, EL1, EL2, EL3, EL4, EL5, EL6
 * @param disconnect_wct: DISCONN_WCT_NO, DISCONN_WCT_YES
 * @return none
 */
void config_wct(enum ELECTRODES electrode_sel_wct1, enum ELECTRODES electrode_sel_wct2, enum ELECTRODES electrode_sel_wct3, enum enum_DISCONNECT_WCT_FROM_PIN disconnect_wct);

/**
 * @brief Configures RLD 
 * @param sel_rld_e_no: EL1, EL2, EL3, EL4, EL5, EL6
 * @param E1_CONN: DISCONNECTED, CONNECTED
 * @param E2_CONN: DISCONNECTED, CONNECTED
 * @param E3_CONN: DISCONNECTED, CONNECTED
 * @param E4_CONN: DISCONNECTED, CONNECTED
 * @param E5_CONN: DISCONNECTED, CONNECTED
 * @param E6_CONN: DISCONNECTED, CONNECTED
 * @param rld_res: NO_CONNECT, RES_50K, RES_100K, RES_33pt3K, RES_200K, RES_40K, RES_66pt7K, RES_28pt6K, RES_400K, RES_44pt4K, RES_80K RES_30pt8K, RES_133K, RES_36pt4K, RES_57pt2K, RES_26pt7K
 * @return none
 */
void config_rld(enum ELECTRODES sel_rld_e_no, enum enum_CONNECT_TO_CM_IN E1_CONN, enum enum_CONNECT_TO_CM_IN E2_CONN, enum enum_CONNECT_TO_CM_IN E3_CONN, enum enum_CONNECT_TO_CM_IN E4_CONN, enum enum_CONNECT_TO_CM_IN E5_CONN, enum enum_CONNECT_TO_CM_IN E6_CONN, enum enum_PROG_RIN_RLD_AMP rld_res);

/**
 * @brief Configures ECG digital signal chain 
 * @param ECG_lpf_sel: LPF_5kHz, LPF_10kHz, LPF_20kHz
 * @param ECG_datarate_sel: DATART_ECG_8kSPS, DATART_ECG_4kSPS, DATART_ECG_2kSPS, DATART_ECG_1kSPS, DATART_ECG_0pt5kSPS, DATART_ECG_0pt25kSPS, DATART_ECG_128kSPS, DATART_ECG_64kSPS, DATART_ECG_32kSPS, DATART_ECG_16kSPS
 * @param sat_threshold: 8 bit integer value - 0 to 255
 * @param obs_time: obs_time in ms - max value of 16383 in codes. Calculates observation time as time*datarate(selected).
 * @param ECG_DATA_RATE: ECG_8KSPS, ECG_4KSPS, ECG_2KSPS, ECG_1KSPS, ECG_500SPS, ECG_250SPS, ECG_128KSPS, ECG_64KSPS, ECG_32KSPS, ECG_16KSPS 
 * @return none
 */
void config_ECG_digital(enum enum_ECG_DIG_LPF_SEL ECG_lpf_sel, enum enum_ECG_DR_SEL ECG_datarate_sel, uint8_t sat_threshold, float obs_time, enum ECG_DATA_RATE_VAL ECG_DATA_RATE);

/**
 * @brief Configures digital clamping with default recommended values 
 * @param None
 * @return none
 */
void config_digital_clamp();

/**
 * @brief Configures ECG high speed saturation detection  with default recommended values 
 * @param None
 * @return none
 */
void config_high_speed_sat();

/**
 * @brief Configures ECG output saturation detection with default recommended values 
 * @param ch1: DISABLE, ENABLE
 * @param ch2: DISABLE, ENABLE
 * @param ch3: DISABLE, ENABLE
 * @param ch4: DISABLE, ENABLE
 * @param sat_threshold: 8 bit integer value - 0 to 255
 * @param obs_time: obs_time in ms - max value of 16383 codes. Calculates observation time as time*datarate(selected)
 * @param ECG_DATA_RATE: ECG_8KSPS, ECG_4KSPS, ECG_2KSPS, ECG_1KSPS, ECG_500SPS, ECG_250SPS, ECG_128KSPS, ECG_64KSPS, ECG_32KSPS, ECG_16KSPS 
 * @return none
 */
void config_output_saturation(enum CH_STATE ch1, enum CH_STATE ch2, enum CH_STATE ch3, enum CH_STATE ch4, uint8_t sat_threshold, float obs_time, enum ECG_DATA_RATE_VAL ECG_DATA_RATE);

/**
 * @brief Disable chop when electrode is disconnected 
 * @param None
 * @return none
 */
void dis_chop_on_lod();

/**
 * @brief Disable chop when ECG channel is saturated
 * @param None
 * @return none
 */
void dis_chop_on_sat();

/**
 * @brief Selects the DC lead current value, sink current on RLD_IN and lead detection for each electrode
 * @param sel_current_val: I_250nA, I_125nA, I_62pt5nA, I_32pt25nA, I_15pt63nA, I_7pt81nA
 * @param sink_current: NO_CURRENT, I_0pt25uA, I_0pt5uA, I_0pt75uA, I_1uA, I_1pt25uA, I_1pt5uA, I_1pt75uA, I_2uA, I_2pt25uA, I_2pt5uA, I_2pt75uA, I_3uA, I_3pt25uA, I_3pt5uA, I_3pt75uA
 * @param e1_dclod: I_SOURCE_DISCONNECTED, I_SOURCE_CONNECTED
 * @param e2_dclod: I_SOURCE_DISCONNECTED, I_SOURCE_CONNECTED
 * @param e3_dclod: I_SOURCE_DISCONNECTED, I_SOURCE_CONNECTED
 * @param e4_dclod: I_SOURCE_DISCONNECTED, I_SOURCE_CONNECTED
 * @param e5_dclod: I_SOURCE_DISCONNECTED, I_SOURCE_CONNECTED
 * @param e6_dclod: I_SOURCE_DISCONNECTED, I_SOURCE_CONNECTED
 * @return none
 */
void config_dc_lead_current(enum enum_PROG_IBIAS_LOD sel_current_val, enum enum_PROG_DOWN_CURR_ON_RLD sink_current, enum enum_SEL_IBIAS_LEAD_CONN e1_dclod, enum enum_SEL_IBIAS_LEAD_CONN e2_dclod, enum enum_SEL_IBIAS_LEAD_CONN e3_dclod, enum enum_SEL_IBIAS_LEAD_CONN e4_dclod, enum enum_SEL_IBIAS_LEAD_CONN e5_dclod, enum enum_SEL_IBIAS_LEAD_CONN e6_dclod);

/**
 * @brief Configures DC lead Comparator for all the electrodes
 * @param dc_comp_sel_e1: BOTH_COMP, HIGH_COMP, LOW_COMP, NO_COMP
 * @param dc_comp_sel_e2: BOTH_COMP, HIGH_COMP, LOW_COMP, NO_COMP
 * @param dc_comp_sel_e3: BOTH_COMP, HIGH_COMP, LOW_COMP, NO_COMP
 * @param dc_comp_sel_e4: BOTH_COMP, HIGH_COMP, LOW_COMP, NO_COMP
 * @param dc_comp_sel_e5: BOTH_COMP, HIGH_COMP, LOW_COMP, NO_COMP
 * @param dc_comp_sel_e6: BOTH_COMP, HIGH_COMP, LOW_COMP, NO_COMP
 * @param dc_comp_sel_e_cm: BOTH_COMP, HIGH_COMP, LOW_COMP, NO_COMP
 * @param dc_comp_sel_e_rld: BOTH_COMP, HIGH_COMP, LOW_COMP, NO_COMP
 * @return none
 */
void config_dc_lod_comp(enum enum_COMP_SEL_DCLOD dc_comp_sel_e1, enum enum_COMP_SEL_DCLOD dc_comp_sel_e2, enum enum_COMP_SEL_DCLOD dc_comp_sel_e3, enum enum_COMP_SEL_DCLOD dc_comp_sel_e4, enum enum_COMP_SEL_DCLOD dc_comp_sel_e5, enum enum_COMP_SEL_DCLOD dc_comp_sel_e6, enum enum_COMP_SEL_DCLOD dc_comp_sel_e_cm, enum enum_COMP_SEL_DCLOD dc_comp_sel_e_rld);

/**
 * @brief Programs the threshold voltages for the DC current based LOD
 * @param high_comp_ibias_lod: MAX, MAX_MINUS_0pt2V, MAX_MINUS_0pt1V, MAX_PLUS_0pt1V
 * @param low_comp_ibias_lod : MIN, MIN_PLUS_0pt2V, MIN_PLUS_0pt1V, MIN_MINUS_0pt1V, MIN_PLUS_0pt3V, MIN_PLUS_0pt7V, MIN_PLUS_0pt6V, MIN_PLUS_0pt4V
 * @param low_comp_cm_lod: SUP_3V_1pt55, SUP_3V_1pt65, SUP_3V_1pt75, SUP_3V_1pt85, SUP_5V_2pt75, SUP_5V_2pt95, SUP_5V_3pt15, SUP_5V_3pt35
 * @param high_comp_cm_lod: SUP_3V_pt85, SUP_3V_pt75, SUP_3V_pt65, SUP_3V_pt55, SUP_5V_1pt25, SUP_5V_1pt05, SUP_5V_pt85, SUP_5V_pt65
 * @param low_comp_rld_lod: pt3V, pt4V
 * @param high_comp_rld_lod: AVDD_MINUS_pt3V, AVDD_MINUS_pt4V
 * @param width values from 0.5 - 512 ms
 * @return none
 */
void config_dc_lod_comp_thr(enum enum_PROG_THR_HIGH_COMP_IBIAS_LOD high_comp_ibias_lod, enum enum_PROG_THR_LOW_COMP_IBIAS_LOD low_comp_ibias_lod, enum enum_PROG_THR_HIGH_COMP_CM_LOD high_comp_cm_lod, enum enum_PROG_THR_LOW_COMP_CM_LOD low_comp_cm_lod, enum enum_PROG_THR_HIGH_COMP_RLD_LOD high_comp_rld_lod, enum enum_PROG_THR_LOW_COMP_RLD_LOD low_comp_rld_lod, float width);

/**
 * @brief Configures blocking and ringing windows
 * @param enum_SEL_ADC_FREQ: MODE_x1, MODE_x2
 * @param block_wind: Clock time for blocking window in ms
 * @param ring_wind: Clock time for ringing window in ms
 * @param rw_scaling1: SCALE_1pt0, SCALE_0pt875, SCALE_0pt75, SCALE_0pt625, SCALE_0pt5, SCALE_0pt375, SCALE_0pt25, SCALE_0pt125
 * @param rw_scaling2: SCALE_1pt0, SCALE_0pt875, SCALE_0pt75, SCALE_0pt625, SCALE_0pt5, SCALE_0pt375, SCALE_0pt25, SCALE_0pt125
 * @param rw_scaling3: SCALE_1pt0, SCALE_0pt875, SCALE_0pt75, SCALE_0pt625, SCALE_0pt5, SCALE_0pt375, SCALE_0pt25, SCALE_0pt125
 * @return none
 */
// void config_block_ring(enum enum_SEL_ADC_FREQ enum_SEL_ADC_FREQ, uint16_t block_wind, uint16_t ring_wind, enum enum_HYST_RW rw_scaling1, enum enum_HYST_RW rw_scaling2, enum enum_HYST_RW rw_scaling3);

/**
 * @brief Selects resistor for biasing and connection for each electrode
 * @param rbias: RBIAS_30M, RBIAS_22pt5M, RBIAS_15M, RBIAS_7pt5M
 * @param sel_e1_rbias: NO_CONNECT, LVL_HI, LVL_LO, RLD_IN
 * @param sel_e2_rbias: NO_CONNECT, LVL_HI, LVL_LO, RLD_IN
 * @param sel_e3_rbias: NO_CONNECT, LVL_HI, LVL_LO, RLD_IN
 * @param sel_e4_rbias: NO_CONNECT, LVL_HI, LVL_LO, RLD_IN
 * @param sel_e5_rbias: NO_CONNECT, LVL_HI, LVL_LO, RLD_IN
 * @param sel_e6_rbias: NO_CONNECT, LVL_HI, LVL_LO, RLD_IN
 * @return none
 */
void config_dc_rbias(enum enum_PROG_RBIAS rbias, enum enum_SEL_RBIAS_LEAD_CONN sel_e1_rbias, enum enum_SEL_RBIAS_LEAD_CONN sel_e2_rbias, enum enum_SEL_RBIAS_LEAD_CONN sel_e3_rbias, enum enum_SEL_RBIAS_LEAD_CONN sel_e4_rbias, enum enum_SEL_RBIAS_LEAD_CONN sel_e5_rbias, enum enum_SEL_RBIAS_LEAD_CONN sel_e6_rbias);

/**
 * @brief Selects high and low lvl voltage values for RBIAS resistor
 * @param hi_rbias: AVDDx0pt95, AVDDx0pt925, AVDD, AVDDx0pt975
 * @param lo_rbias: AVDDxpt05, AVDDxpt075, AVSS, AVDDxpt025
 * @return none
 */
void config_rbias_lvl(enum enum_PROG_LVL_HI_RBIAS_LOD hi_rbias, enum enum_PROG_LVL_LO_RBIAS_LOD lo_rbias);

/**
 * @brief Programs the comparator threshold for RBIAS based LOD
 * @param hicmp_thr: AVDDxpt9, AVDDxpt85, AVDDxpt8, AVDDxpt75
 * @param locmp_thr: AVDDxpt1, AVDDxpt15, AVDDxpt2, AVDDxpt25
 * @return none
 */
void config_dc_rbias_thr(enum enum_PROG_THR_HIGH_COMP_RBIAS_LOD hicmp_thr, enum enum_PROG_THR_LOW_COMP_RBIAS_LOD locmp_thr);

/**
 * @brief Configures wave generator block
 * @param test_patter_div_factor: Takes integer values from 0-8
 * @param phase_step_sine_square: Takes integer values from 0-(2^20)
 * @return none
 */
void config_wavegen(uint8_t test_patter_div_factor, uint32_t phase_step_sine_square);

/**
 * @brief Configures AC lead biasing
 * @param amplitude: Vpp_4, Vpp_2, Vpp_1pt33, Vpp_1, Vpp_pt8, Vpp_pt67, Vpp_pt57, Vpp_pt5
 * @param ac_conn_ex: NC, POSITIVE_PHASE, NEGATIVE_PHASE, RLD_IN_AC_LEAD
 * @return none
 */
void config_ac_lod_bias(enum enum_PROG_AC_LEAD_EXC_AMPL amplitude, enum enum_SEL_AC_LEAD_BIAS_CONN ac_conn_e1, enum enum_SEL_AC_LEAD_BIAS_CONN ac_conn_e2, enum enum_SEL_AC_LEAD_BIAS_CONN ac_conn_e3, enum enum_SEL_AC_LEAD_BIAS_CONN ac_conn_e4, enum enum_SEL_AC_LEAD_BIAS_CONN ac_conn_e5, enum enum_SEL_AC_LEAD_BIAS_CONN ac_conn_e6);

/**
 * @brief Configures AC lead off detection digital parameters
 * @param AVDD: AVDD_3pt3V, AVDD_5V
 * @param dec_fact: DEC_1, DEC_4, DEC_16, DEC_64, DEC_256, DEC_1024
 * @param obs_time: Observation time in ms - 10 bit integer value with max value = 512 ms.
 * @param ac_gain: Set AC gain, takes integer value from 0 - 12
 * @param ac_lead_threshold_high: Input referred high threshold for AC LEAD comparator in V
 * @param ac_lead_threshold_low: Input referred low threshold for AC LEAD comparator in V
 * @param INA_GAIN: 1.25, 1.6, 2.0, 3.0, 4.0, 5.0, 6.5, 9.0
 * @return none
 */
void config_ac_lod_digital(enum AVDD AVDD, enum enum_AC_LEAD_DEC_FACTOR dec_fact, float obs_time, uint8_t ac_gain, float ac_lead_threshold_high, float ac_lead_threshold_low, float INA_GAIN);

/**
 * @brief Enabled AC lead off detection for ECG channels
 * @param ecg_chx: DISABLE, ENABLE
 * @return none
 */
void config_ac_lod_ecg_ch(enum CH_STATE ecg_ch1, enum CH_STATE ecg_ch2, enum CH_STATE ecg_ch3, enum CH_STATE ecg_ch4);

/**
 * @brief Configures main FIFO
 * @param watermrk_lvl Sets watermark level
 * @return none
 */
void config_main_fifo(uint16_t watermrk_lvl);

/**
 * @brief Configures main FIFO for ECG capture
 * @param ecg_chx: DISABLE, ENABLE
 * @return none
 */
void config_main_fifo_for_ecg(enum CH_STATE ecg_ch1, enum CH_STATE ecg_ch2, enum CH_STATE ecg_ch3, enum CH_STATE ecg_ch4);

/**
 * @brief Enables MAIN FIFO(s) without generating sync.
 * @return None
 */
void enable_main_fifo_only(void);

/**
 * @brief Triggers GEN_SYNC to start deterministic FIFO streaming.
 * @return None
 */
void trigger_gen_sync(void);

/**
 * @brief Enables both the TAG WORD to come into main fifo
 * @param None
 * @return None
 */
void enable_tag_words();

/**
 * @brief Reinitializes the main FIFO for AFE1594 according to the datasheet
 * @return None
 */
void fifo_reinitialization(void);

/**
 * @brief Configures gpio and interrupts
 * @param sel_gpio: GPIO1, GPIO2, GPIO3, GPIO4, GPIO5
 * @param gpio_mode: TRISTATE, CMOS_OUTPUT, CMOS_INPUT, OPEN_DRAIN_OUTPUT
 * @param sel_gpio_intr: NO_INTERRUPT, DRDY_INTERRUPT, AC_LEAD_CLOCK, DC_LEADS_ON, AC_LEADS_ON, SINGLE_PIN_INTERRUPT
 * @param alrm_intr: Interrupt alarms (stand alone and combinations) that can be bought on the GPIO pin - MAIN_FIFO_FULL, PACE_FIFO_FULL, AC_LEAD_STATUS_CHANGE, DC_LEAD_STATUS_CHANGE, RLD_STATUS_CHANGE, CM_STATUS_CHANGE, LOD_STATUS_CHANGE, ECG_SAT_DET_CHANGE, RESP_SAT_DET_CHANGE, RESP_CLK_PHASE_ERROR_FLAG_CHANGE, PACE_VALID_SYNC_INT, ECG_SAT2_DET_CHANGE 
 * @return None
 */
void config_gpio(enum GPIO_PIN sel_gpio, enum enum_GPIO_MODE gpio_mode, enum enum_SEL_INT_GPIO sel_gpio_intr, int16_t alrm_intr);

/**
 * @brief AC LOD configuration: Convert threshold in mV (amplitude) to codes
 * @param AVDD: AVDD_3pt3V, AVDD_5V
 * @param thr: in mV
 * @param INA_GAIN:  1.25, 1.6, 2.0, 3.0, 4.0, 5.0, 6.5, 9.0
 * @return AC lead Threshold
 */
uint32_t ac_threshold_calc(enum AVDD avdd, float thr,  float INA_GAIN);

/**
 * @brief Configure delay
 * @param delay: in ms
 * @return None
 */
void delay(float delay);

/**
 * @brief Verifies local-buffer register packing and per-AFE isolation.
 * @return true on pass, false on fail.
 */
bool afe_local_buffer_self_test(void);

#endif /* AFE_FUNCTIONS_H_ */
