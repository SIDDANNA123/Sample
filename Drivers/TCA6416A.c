
#include "sl_si91x_i2c.h"
#include "sl_i2c_instances.h"
#include "TCA6416A.h"


//unsigned char convertArray[2];

extern sl_i2c_instance_t i2c_instance;


// extern unsigned char NACK;

static sl_i2c_status_t tca6416_i2c_write(uint8_t reg, uint8_t *data, uint16_t len)
{
  printf("tca6416_i2c_write called\n");
  uint8_t buf[3]; // reg + max 2 bytes
  buf[0] = reg;
  buf[1] = data[0];
  buf[2] = data[1];

 printf("Data written: %02X %02X\n", data[1], data[2]);
 printf("Writing to reg: %02X\n", reg);
 printf("Data to write: %02X %02X\n", buf[1], buf[2]);
   sl_i2c_driver_send_data_blocking(
           i2c_instance,
           TCA6416A_ADDRESS,
           buf,
           len + 1);
  printf("tca6416_i2c_write completed\n");
  printf("Data written: %02X %02X\n", buf[1], buf[2]);
  return SL_I2C_SUCCESS;

}

static sl_i2c_status_t tca6416_i2c_read(uint8_t reg, uint8_t *data, uint16_t len)
{
  sl_i2c_driver_send_data_blocking(
    i2c_instance,
    TCA6416A_ADDRESS,
    &reg,
    1);

  return sl_i2c_driver_receive_data_blocking(
    i2c_instance,
    TCA6416A_ADDRESS,
    data,
    len);
}


// ****************************************************************************
//! @fn          void TCA6416AInitDefault(TCA6416ARegs* Regs)
//! @brief
//!				 Initializes the confRegs structure which is
//!              a local mirror of the TPL7200 config registers
//!              additional TPL7200writeConfigRegisters(confRegs) function call
//! 			 is needed in order to get the TPL7200 registers updated
//!
//! TODO 		 Implement I2C return (success/failure)
// ****************************************************************************
void TCA6416AInitDefault(TCA6416ARegs* Regs){
	Regs->Output.all = 0xFFFF;
	Regs->PolarityInversion.all = 0x0000;
	// Regs->Config.all = 0x0000;
  Regs->Config.all = 0xFFFF; // all inputs
  printf("TCA6416AInitDefault called\n");
}


// ****************************************************************************
//! @fn          void TCA6416AInitI2CReg(TCA6416ARegs* Regs)
//! @brief
//!
//! TODO 		 Implement I2C return (success/failure)
// ****************************************************************************
// unsigned char TCA6416AInitI2CReg(TCA6416ARegs* Regs){
// 	unsigned char return_Value = I2C_OPERATION_SUCCESSFUL;
// 	I2C_Write(2, TCA6416A_ADDRESS, TCA6416A_CONFIG_REG0, (unsigned char*)&Regs->Config, 0);
// 	I2C_Write(2, TCA6416A_ADDRESS, TCA6416A_OUTPUT_REG0, (unsigned char*)&Regs->Output, 0);
// 	I2C_Write(2, TCA6416A_ADDRESS, TCA6416A_POLARITY_REG0, (unsigned char*)&Regs->PolarityInversion, 0);
// 	if(NACK)
// 	{
// 		NACK = 0;

// 		return_Value = I2C_OPERATION_FAIL;
// 	}

// 	return return_Value;
// }

sl_i2c_status_t TCA6416AInitI2CReg(TCA6416ARegs* Regs)
{
  // UNUSED_VARIABLE(Regs);
  printf("TCA6416AInitI2CReg called\n");
  sl_i2c_status_t status;

  status = tca6416_i2c_write(TCA6416A_CONFIG_REG0,
                             (uint8_t *)&Regs->Config,
                             2);
  if (status != SL_I2C_SUCCESS)
    return status;

  // status = tca6416_i2c_write(TCA6416A_OUTPUT_REG0,
  //                            (uint8_t *)&Regs->Output,
  //                            2);
  // if (status != SL_I2C_SUCCESS)
  //   return status;

  // status = tca6416_i2c_write(TCA6416A_POLARITY_REG0,
  //                            (uint8_t *)&Regs->PolarityInversion,
  //                            2);
  // if (status != SL_I2C_SUCCESS)
  //   return status;

  return SL_I2C_SUCCESS;
}


// ****************************************************************************
//! @fn          void TCA6416ReadInputReg(TCA6416ARegs* Regs)
//! @brief
//!
//! TODO 		 Implement I2C return (success/failure)
// ****************************************************************************
void TCA6416AReadInputReg(TCA6416ARegs* Regs)
{
	// I2C_Read(2,TCA6416A_ADDRESS, TCA6416A_INPUT_REG0, (unsigned char*)&Regs->Input);
	 tca6416_i2c_read(TCA6416A_INPUT_REG0,
                   (uint8_t *)&Regs->Input,
                   2);
}


// ****************************************************************************
//! @fn          void TCA6416AInitI2CReg(TCA6416ARegs* Regs)
//! @brief
//!
//! TODO 		 Implement I2C return (success/failure)
// ****************************************************************************
void TCA6416AWriteReg(unsigned char address, unsigned char regaddress, unsigned short regVal)
{
	//I2C_Write(2, address, regaddress, (regVal), 0);
	// if(NACK)
	// {


	// }

	uint8_t buf[3];
  buf[0] = regaddress;
  buf[1] = (uint8_t)(regVal & 0xFF);
  buf[2] = (uint8_t)((regVal >> 8) & 0xFF);

  sl_i2c_driver_send_data_blocking(
      i2c_instance,
      address,
      buf,
      3);
	

}

unsigned char TCA6416AReadReg(unsigned char address, unsigned char regaddress)
{
	// return (unsigned char) I2C_Read_Byte(address,regaddress);
	uint8_t val = 0;

  sl_i2c_driver_send_data_blocking(
      i2c_instance,
      address,
      &regaddress,
      1);

  sl_i2c_driver_receive_data_blocking(
      i2c_instance,
      address,
      &val,
      1);

  return val;
}

void TCA6416AWriteConfig(TCA6416ARegs * Regs)
{
	// I2C_Write(2, TCA6416A_ADDRESS, TCA6416A_CONFIG_REG0, (unsigned char*)&Regs->Config, 0);
	tca6416_i2c_write(TCA6416A_CONFIG_REG0,
                    (uint8_t *)&Regs->Config,
                    2);
}

void TCA6416AWriteOutput(TCA6416ARegs * Regs)
{
	// I2C_Write(2, TCA6416A_ADDRESS, TCA6416A_OUTPUT_REG0, (unsigned char*)&Regs->Output, 0);
	 tca6416_i2c_write(TCA6416A_OUTPUT_REG0,
                    (uint8_t *)&Regs->Output,
                    2);
}

void TCA6416AWritePolarity(TCA6416ARegs * Regs)
{
	// I2C_Write(2, TCA6416A_ADDRESS, TCA6416A_POLARITY_REG0, (unsigned char*)&Regs->PolarityInversion, 0);
	 tca6416_i2c_write(TCA6416A_POLARITY_REG0,
					(uint8_t *)&Regs->PolarityInversion,
					2);
}


