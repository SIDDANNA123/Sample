/*
 * AFE_toplevel_functions.h
 *
 *  Created on: Aug 29, 2024
 */

#ifndef AFE_TOP_FUNCTIONS_H_
#define AFE_TOP_FUNCTIONS_H_
#include <stdbool.h>

/** @file  AFE_toplevel_functions.h
 *  @brief Top level function declarations for AFE1594's signal chain.
 *
 *         This file contains the function declarations for the different signal chains in AFE1594 device
 */

/**
 * @brief Configures the device for a 12 Lead configuration with ECG and DC LOD
 * @param None
 * @return None
 */
void configure_12Lead_system();
void configure_3Lead_EMG_system(void);

/**
 * @brief Configures the device for a 12 lead ECG measurement
 * @param None
 * @return None
 */
void configure_12_Lead_ECG();

/**
 * @brief Configures DC lead detection for a 12 lead ECG system 
 * @param None
 * @return None
 */
void configure_DC_LOD();

/**
 * @brief Configures AC lead detection for a 12 lead ECG system 
 * @param None
 * @return None
 */
void configure_AC_LOD();

/**
 * @brief Board hook for hardware RESETZ pulse.
 *        Override this in board code; return true when actual GPIO pulse is performed.
 * @return true if hardware RESETZ pulse was executed, else false.
 */
bool afe_hw_reset_pulse(void);

#endif /* AFE_TOP_FUNCTIONS_H_ */
