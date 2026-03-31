#ifndef PIN_CONFIG_H
#define PIN_CONFIG_H

// $[USART0]
// [USART0]$

// $[UART1]
// UART1 TX on GPIO_7
#ifndef UART1_TX_PORT                           
#define UART1_TX_PORT                            HP
#endif
#ifndef UART1_TX_PIN                            
#define UART1_TX_PIN                             7
#endif
#ifndef UART1_TX_LOC                            
#define UART1_TX_LOC                             0
#endif

// UART1 RX on GPIO_6
#ifndef UART1_RX_PORT                           
#define UART1_RX_PORT                            HP
#endif
#ifndef UART1_RX_PIN                            
#define UART1_RX_PIN                             6
#endif
#ifndef UART1_RX_LOC                            
#define UART1_RX_LOC                             5
#endif

// [UART1]$

// $[ULP_UART]
// [ULP_UART]$

// $[I2C0]
// [I2C0]$

// $[I2C1]
// I2C1 SCL on GPIO_54
#ifndef I2C1_SCL_PORT                           
#define I2C1_SCL_PORT                            HP
#endif
#ifndef I2C1_SCL_PIN                            
#define I2C1_SCL_PIN                             54
#endif
#ifndef I2C1_SCL_LOC                            
#define I2C1_SCL_LOC                             3
#endif

// I2C1 SDA on GPIO_55
#ifndef I2C1_SDA_PORT                           
#define I2C1_SDA_PORT                            HP
#endif
#ifndef I2C1_SDA_PIN                            
#define I2C1_SDA_PIN                             55
#endif
#ifndef I2C1_SDA_LOC                            
#define I2C1_SDA_LOC                             9
#endif

// [I2C1]$

// $[ULP_I2C]
// ULP_I2C SCL on ULP_GPIO_1/GPIO_65
#ifndef ULP_I2C_SCL_PORT                        
#define ULP_I2C_SCL_PORT                         ULP
#endif
#ifndef ULP_I2C_SCL_PIN                         
#define ULP_I2C_SCL_PIN                          1
#endif
#ifndef ULP_I2C_SCL_LOC                         
#define ULP_I2C_SCL_LOC                          0
#endif

// ULP_I2C SDA on ULP_GPIO_0/GPIO_64
#ifndef ULP_I2C_SDA_PORT                        
#define ULP_I2C_SDA_PORT                         ULP
#endif
#ifndef ULP_I2C_SDA_PIN                         
#define ULP_I2C_SDA_PIN                          0
#endif
#ifndef ULP_I2C_SDA_LOC                         
#define ULP_I2C_SDA_LOC                          4
#endif

// [ULP_I2C]$

// $[SSI_MASTER]
// SSI_MASTER MOSI_DATA0 on GPIO_26
#ifndef SSI_MASTER_MOSI_DATA0_PORT              
#define SSI_MASTER_MOSI_DATA0_PORT               HP
#endif
#ifndef SSI_MASTER_MOSI_DATA0_PIN               
#define SSI_MASTER_MOSI_DATA0_PIN                26
#endif
#ifndef SSI_MASTER_DATA0_LOC                    
#define SSI_MASTER_DATA0_LOC                     1
#endif

// SSI_MASTER MISO_DATA1 on GPIO_27
#ifndef SSI_MASTER_MISO_DATA1_PORT              
#define SSI_MASTER_MISO_DATA1_PORT               HP
#endif
#ifndef SSI_MASTER_MISO_DATA1_PIN               
#define SSI_MASTER_MISO_DATA1_PIN                27
#endif
#ifndef SSI_MASTER_DATA1_LOC                    
#define SSI_MASTER_DATA1_LOC                     4
#endif

// SSI_MASTER SCK_ on GPIO_25
#ifndef SSI_MASTER_SCK__PORT                    
#define SSI_MASTER_SCK__PORT                     HP
#endif
#ifndef SSI_MASTER_SCK__PIN                     
#define SSI_MASTER_SCK__PIN                      25
#endif
#ifndef SSI_MASTER_SCK_LOC                      
#define SSI_MASTER_SCK_LOC                       7
#endif

// SSI_MASTER CS0_ on GPIO_28
#ifndef SSI_MASTER_CS0__PORT                    
#define SSI_MASTER_CS0__PORT                     HP
#endif
#ifndef SSI_MASTER_CS0__PIN                     
#define SSI_MASTER_CS0__PIN                      28
#endif
#ifndef SSI_MASTER_CS0_LOC                      
#define SSI_MASTER_CS0_LOC                       10
#endif

// [SSI_MASTER]$

// $[SSI_SLAVE]
// [SSI_SLAVE]$

// $[ULP_SSI]
// [ULP_SSI]$

// $[GSPI_MASTER]
// GSPI_MASTER SCK_ on GPIO_8
#ifndef GSPI_MASTER_SCK__PORT                   
#define GSPI_MASTER_SCK__PORT                    HP
#endif
#ifndef GSPI_MASTER_SCK__PIN                    
#define GSPI_MASTER_SCK__PIN                     8
#endif
#ifndef GSPI_MASTER_SCK_LOC                     
#define GSPI_MASTER_SCK_LOC                      0
#endif

// GSPI_MASTER CS0_ on GPIO_9
#ifndef GSPI_MASTER_CS0__PORT                   
#define GSPI_MASTER_CS0__PORT                    HP
#endif
#ifndef GSPI_MASTER_CS0__PIN                    
#define GSPI_MASTER_CS0__PIN                     9
#endif
#ifndef GSPI_MASTER_CS0_LOC                     
#define GSPI_MASTER_CS0_LOC                      4
#endif

// GSPI_MASTER MOSI_ on GPIO_12
#ifndef GSPI_MASTER_MOSI__PORT                  
#define GSPI_MASTER_MOSI__PORT                   HP
#endif
#ifndef GSPI_MASTER_MOSI__PIN                   
#define GSPI_MASTER_MOSI__PIN                    12
#endif
#ifndef GSPI_MASTER_MOSI_LOC                    
#define GSPI_MASTER_MOSI_LOC                     16
#endif

// GSPI_MASTER MISO_ on GPIO_11
#ifndef GSPI_MASTER_MISO__PORT                  
#define GSPI_MASTER_MISO__PORT                   HP
#endif
#ifndef GSPI_MASTER_MISO__PIN                   
#define GSPI_MASTER_MISO__PIN                    11
#endif
#ifndef GSPI_MASTER_MISO_LOC                    
#define GSPI_MASTER_MISO_LOC                     21
#endif

// [GSPI_MASTER]$

// $[I2S0]
// [I2S0]$

// $[ULP_I2S]
// [ULP_I2S]$

// $[SCT]
// [SCT]$

// $[SIO]
// [SIO]$

// $[PWM]
// PWM TMR_EXT_TRIG_1 on ULP_GPIO_6/GPIO_70
#ifndef PWM_TMR_EXT_TRIG_1_PORT                 
#define PWM_TMR_EXT_TRIG_1_PORT                  ULP
#endif
#ifndef PWM_TMR_EXT_TRIG_1_PIN                  
#define PWM_TMR_EXT_TRIG_1_PIN                   6
#endif
#ifndef PWM_EXTTRIG1_LOC                        
#define PWM_EXTTRIG1_LOC                         24
#endif

// [PWM]$

// $[PWM_CH0]
// PWM_CH0 0H on ULP_GPIO_1/GPIO_65
#ifndef PWM_CH0_0H_PORT                         
#define PWM_CH0_0H_PORT                          ULP
#endif
#ifndef PWM_CH0_0H_PIN                          
#define PWM_CH0_0H_PIN                           1
#endif
#ifndef PWM_CH0_0H_LOC                          
#define PWM_CH0_0H_LOC                           1
#endif

// PWM_CH0 0L on ULP_GPIO_0/GPIO_64
#ifndef PWM_CH0_0L_PORT                         
#define PWM_CH0_0L_PORT                          ULP
#endif
#ifndef PWM_CH0_0L_PIN                          
#define PWM_CH0_0L_PIN                           0
#endif
#ifndef PWM_CH0_0L_LOC                          
#define PWM_CH0_0L_LOC                           3
#endif

// [PWM_CH0]$

// $[PWM_CH1]
// PWM_CH1 1H on ULP_GPIO_5/GPIO_69
#ifndef PWM_CH1_1H_PORT                         
#define PWM_CH1_1H_PORT                          ULP
#endif
#ifndef PWM_CH1_1H_PIN                          
#define PWM_CH1_1H_PIN                           5
#endif
#ifndef PWM_CH1_1H_LOC                          
#define PWM_CH1_1H_LOC                           5
#endif

// PWM_CH1 1L on ULP_GPIO_4/GPIO_68
#ifndef PWM_CH1_1L_PORT                         
#define PWM_CH1_1L_PORT                          ULP
#endif
#ifndef PWM_CH1_1L_PIN                          
#define PWM_CH1_1L_PIN                           4
#endif
#ifndef PWM_CH1_1L_LOC                          
#define PWM_CH1_1L_LOC                           8
#endif

// [PWM_CH1]$

// $[PWM_CH2]
// [PWM_CH2]$

// $[PWM_CH3]
// [PWM_CH3]$

// $[ADC_CH1]
// ADC_CH1 P on ULP_GPIO_7/GPIO_71
#ifndef ADC_CH1_P_PORT                          
#define ADC_CH1_P_PORT                           ULP
#endif
#ifndef ADC_CH1_P_PIN                           
#define ADC_CH1_P_PIN                            7
#endif
#ifndef ADC_CH1_P_LOC                           
#define ADC_CH1_P_LOC                            15
#endif

// [ADC_CH1]$

// $[ADC_CH2]
// [ADC_CH2]$

// $[ADC_CH3]
// [ADC_CH3]$

// $[ADC_CH4]
// [ADC_CH4]$

// $[ADC_CH5]
// [ADC_CH5]$

// $[ADC_CH6]
// [ADC_CH6]$

// $[ADC_CH7]
// [ADC_CH7]$

// $[ADC_CH8]
// [ADC_CH8]$

// $[ADC_CH9]
// [ADC_CH9]$

// $[ADC_CH10]
// [ADC_CH10]$

// $[ADC_CH11]
// [ADC_CH11]$

// $[ADC_CH12]
// [ADC_CH12]$

// $[ADC_CH13]
// [ADC_CH13]$

// $[ADC_CH14]
// [ADC_CH14]$

// $[ADC_CH15]
// [ADC_CH15]$

// $[ADC_CH16]
// [ADC_CH16]$

// $[ADC_CH17]
// [ADC_CH17]$

// $[ADC_CH18]
// [ADC_CH18]$

// $[ADC_CH19]
// [ADC_CH19]$

// $[COMP1]
// [COMP1]$

// $[COMP2]
// [COMP2]$

// $[DAC1]
// DAC1 OUT on GPIO_30
#ifndef DAC1_OUT_PORT                           
#define DAC1_OUT_PORT                            HP
#endif
#ifndef DAC1_OUT_PIN                            
#define DAC1_OUT_PIN                             30
#endif
#ifndef DAC1_OUT_LOC                            
#define DAC1_OUT_LOC                             0
#endif

// [DAC1]$

// $[SYSRTC]
// [SYSRTC]$

// $[UULP_VBAT_GPIO]
// [UULP_VBAT_GPIO]$

// $[GPIO]
// GPIO JTAG_TCK_SWCLK on GPIO_31
#ifndef GPIO_JTAG_TCK_SWCLK_PORT                
#define GPIO_JTAG_TCK_SWCLK_PORT                 HP
#endif
#ifndef GPIO_JTAG_TCK_SWCLK_PIN                 
#define GPIO_JTAG_TCK_SWCLK_PIN                  31
#endif
#ifndef GPIO_SWCLK_LOC                          
#define GPIO_SWCLK_LOC                           0
#endif

// GPIO JTAG_TDI on GPIO_32
#ifndef GPIO_JTAG_TDI_PORT                      
#define GPIO_JTAG_TDI_PORT                       HP
#endif
#ifndef GPIO_JTAG_TDI_PIN                       
#define GPIO_JTAG_TDI_PIN                        32
#endif
#ifndef GPIO_TDI_LOC                            
#define GPIO_TDI_LOC                             0
#endif

// GPIO JTAG_TMS_SWDIO on GPIO_33
#ifndef GPIO_JTAG_TMS_SWDIO_PORT                
#define GPIO_JTAG_TMS_SWDIO_PORT                 HP
#endif
#ifndef GPIO_JTAG_TMS_SWDIO_PIN                 
#define GPIO_JTAG_TMS_SWDIO_PIN                  33
#endif
#ifndef GPIO_SWDIO_LOC                          
#define GPIO_SWDIO_LOC                           0
#endif

// GPIO JTAG_TDO_SWO on GPIO_34
#ifndef GPIO_JTAG_TDO_SWO_PORT                  
#define GPIO_JTAG_TDO_SWO_PORT                   HP
#endif
#ifndef GPIO_JTAG_TDO_SWO_PIN                   
#define GPIO_JTAG_TDO_SWO_PIN                    34
#endif
#ifndef GPIO_SWO_LOC                            
#define GPIO_SWO_LOC                             0
#endif

// [GPIO]$

// $[QEI]
// [QEI]$

// $[HSPI_SECONDARY]
// [HSPI_SECONDARY]$

// $[OPAMP1]
// [OPAMP1]$

// $[OPAMP2]
// [OPAMP2]$

// $[OPAMP3]
// [OPAMP3]$

// $[CUSTOM_PIN_NAME]
#ifndef _PORT                                   
#define _PORT                                    HP
#endif
#ifndef _PIN                                    
#define _PIN                                     6
#endif


#ifndef SD_CLK_PORT                             
#define SD_CLK_PORT                              HP
#endif
#ifndef SD_CLK_PIN                              
#define SD_CLK_PIN                               8
#endif

#ifndef SD_CS_PORT                              
#define SD_CS_PORT                               HP
#endif
#ifndef SD_CS_PIN                               
#define SD_CS_PIN                                9
#endif

#ifndef AFE_RESET_PORT                          
#define AFE_RESET_PORT                           HP
#endif
#ifndef AFE_RESET_PIN                           
#define AFE_RESET_PIN                            10
#endif

#ifndef SD_MISO_PORT                            
#define SD_MISO_PORT                             HP
#endif
#ifndef SD_MISO_PIN                             
#define SD_MISO_PIN                              11
#endif

#ifndef SD_MOSI_PORT                            
#define SD_MOSI_PORT                             HP
#endif
#ifndef SD_MOSI_PIN                             
#define SD_MOSI_PIN                              12
#endif

#ifndef DIR_PORT                                
#define DIR_PORT                                 HP
#endif
#ifndef DIR_PIN                                 
#define DIR_PIN                                  15
#endif

#ifndef AFE_SCK_PORT                            
#define AFE_SCK_PORT                             HP
#endif
#ifndef AFE_SCK_PIN                             
#define AFE_SCK_PIN                              25
#endif

#ifndef AFE_MOSI_PORT                           
#define AFE_MOSI_PORT                            HP
#endif
#ifndef AFE_MOSI_PIN                            
#define AFE_MOSI_PIN                             26
#endif

#ifndef AFE_MISO_PORT                           
#define AFE_MISO_PORT                            HP
#endif
#ifndef AFE_MISO_PIN                            
#define AFE_MISO_PIN                             27
#endif

#ifndef AFE_CS_PORT                             
#define AFE_CS_PORT                              HP
#endif
#ifndef AFE_CS_PIN                              
#define AFE_CS_PIN                               28
#endif

#ifndef HSS_DIA_PORT                            
#define HSS_DIA_PORT                             HP
#endif
#ifndef HSS_DIA_PIN                             
#define HSS_DIA_PIN                              29
#endif


#ifndef JTAG_TCK_SWCLK_PORT                     
#define JTAG_TCK_SWCLK_PORT                      HP
#endif
#ifndef JTAG_TCK_SWCLK_PIN                      
#define JTAG_TCK_SWCLK_PIN                       31
#endif

#ifndef JTAG_TDI_PORT                           
#define JTAG_TDI_PORT                            HP
#endif
#ifndef JTAG_TDI_PIN                            
#define JTAG_TDI_PIN                             32
#endif

#ifndef JTAG_TMS_SWDIO_PORT                     
#define JTAG_TMS_SWDIO_PORT                      HP
#endif
#ifndef JTAG_TMS_SWDIO_PIN                      
#define JTAG_TMS_SWDIO_PIN                       33
#endif

#ifndef JTAG_TDO_SWDIO_PORT                     
#define JTAG_TDO_SWDIO_PORT                      HP
#endif
#ifndef JTAG_TDO_SWDIO_PIN                      
#define JTAG_TDO_SWDIO_PIN                       34
#endif

#ifndef PSRAM_FLASH_PORT                        
#define PSRAM_FLASH_PORT                         HP
#endif
#ifndef PSRAM_FLASH_PIN                         
#define PSRAM_FLASH_PIN                          46
#endif






#ifndef SE_RST_PORT                             
#define SE_RST_PORT                              HP
#endif
#ifndef SE_RST_PIN                              
#define SE_RST_PIN                               52
#endif

#ifndef STATUS_LED_PORT                         
#define STATUS_LED_PORT                          HP
#endif
#ifndef STATUS_LED_PIN                          
#define STATUS_LED_PIN                           53
#endif

#ifndef SE_I2C_SCL_PORT                         
#define SE_I2C_SCL_PORT                          HP
#endif
#ifndef SE_I2C_SCL_PIN                          
#define SE_I2C_SCL_PIN                           54
#endif

#ifndef SE_I2C_SDA_PORT                         
#define SE_I2C_SDA_PORT                          HP
#endif
#ifndef SE_I2C_SDA_PIN                          
#define SE_I2C_SDA_PIN                           55
#endif

#ifndef LT_HW_BOT_PORT                          
#define LT_HW_BOT_PORT                           HP
#endif
#ifndef LT_HW_BOT_PIN                           
#define LT_HW_BOT_PIN                            56
#endif

#ifndef LT_HW_TOP_PORT                          
#define LT_HW_TOP_PORT                           HP
#endif
#ifndef LT_HW_TOP_PIN                           
#define LT_HW_TOP_PIN                            57
#endif

#ifndef I2C_EXPANDER_SDA_PORT                   
#define I2C_EXPANDER_SDA_PORT                    ULP
#endif
#ifndef I2C_EXPANDER_SDA_PIN                    
#define I2C_EXPANDER_SDA_PIN                     0
#endif

#ifndef I2C_EXPANDER_SCL_PORT                   
#define I2C_EXPANDER_SCL_PORT                    ULP
#endif
#ifndef I2C_EXPANDER_SCL_PIN                    
#define I2C_EXPANDER_SCL_PIN                     1
#endif

#ifndef I2C_EXPANDER_INTERRUPT_PORT             
#define I2C_EXPANDER_INTERRUPT_PORT              ULP
#endif
#ifndef I2C_EXPANDER_INTERRUPT_PIN              
#define I2C_EXPANDER_INTERRUPT_PIN               2
#endif


#ifndef PWM_L_PORT                              
#define PWM_L_PORT                               ULP
#endif
#ifndef PWM_L_PIN                               
#define PWM_L_PIN                                4
#endif

#ifndef PWM_H_PORT                              
#define PWM_H_PORT                               ULP
#endif
#ifndef PWM_H_PIN                               
#define PWM_H_PIN                                5
#endif

#ifndef SPEED_IN_PORT                           
#define SPEED_IN_PORT                            ULP
#endif
#ifndef SPEED_IN_PIN                            
#define SPEED_IN_PIN                             6
#endif

#ifndef BIO_PILL_PORT                           
#define BIO_PILL_PORT                            ULP
#endif
#ifndef BIO_PILL_PIN                            
#define BIO_PILL_PIN                             7
#endif

#ifndef LT_SW_TOP_PORT                          
#define LT_SW_TOP_PORT                           ULP
#endif
#ifndef LT_SW_TOP_PIN                           
#define LT_SW_TOP_PIN                            8
#endif

#ifndef LT_SW_BOT_PORT                          
#define LT_SW_BOT_PORT                           ULP
#endif
#ifndef LT_SW_BOT_PIN                           
#define LT_SW_BOT_PIN                            9
#endif

#ifndef I2C_EXPANDER_RESET_PORT                 
#define I2C_EXPANDER_RESET_PORT                  ULP
#endif
#ifndef I2C_EXPANDER_RESET_PIN                  
#define I2C_EXPANDER_RESET_PIN                   11
#endif

#ifndef GPIO_X_PORT                             
#define GPIO_X_PORT                              UULP_VBAT
#endif
#ifndef GPIO_X_PIN                              
#define GPIO_X_PIN                               0
#endif



// [CUSTOM_PIN_NAME]$

// $[SDC_CH1]
// [SDC_CH1]$

// $[SDC_CH2]
// [SDC_CH2]$

// $[SDC_CH3]
// [SDC_CH3]$

// $[SDC_CH4]
// [SDC_CH4]$

// $[DAC0]
// [DAC0]$
#endif
