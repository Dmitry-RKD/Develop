################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../SCPI/Srs/scpi_app.c \
../SCPI/Srs/scpi_cmd.c 

OBJS += \
./SCPI/Srs/scpi_app.o \
./SCPI/Srs/scpi_cmd.o 

C_DEPS += \
./SCPI/Srs/scpi_app.d \
./SCPI/Srs/scpi_cmd.d 


# Each subdirectory must supply rules for building sources it contributes
SCPI/Srs/%.o SCPI/Srs/%.su SCPI/Srs/%.cyclo: ../SCPI/Srs/%.c SCPI/Srs/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"C:/Users/VirtWin10/Documents/STM32_Project/Switch_Ethernet_SPI/SCPI/Inc" -I"C:/Users/VirtWin10/Documents/STM32_Project/Switch_Ethernet_SPI/Drivers/libscpi/inc" -I"C:/Users/VirtWin10/Documents/STM32_Project/Switch_Ethernet_SPI/Drivers/Ethernet" -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-SCPI-2f-Srs

clean-SCPI-2f-Srs:
	-$(RM) ./SCPI/Srs/scpi_app.cyclo ./SCPI/Srs/scpi_app.d ./SCPI/Srs/scpi_app.o ./SCPI/Srs/scpi_app.su ./SCPI/Srs/scpi_cmd.cyclo ./SCPI/Srs/scpi_cmd.d ./SCPI/Srs/scpi_cmd.o ./SCPI/Srs/scpi_cmd.su

.PHONY: clean-SCPI-2f-Srs

