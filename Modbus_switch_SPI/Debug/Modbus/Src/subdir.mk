################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Modbus/Src/Modbus.c 

OBJS += \
./Modbus/Src/Modbus.o 

C_DEPS += \
./Modbus/Src/Modbus.d 


# Each subdirectory must supply rules for building sources it contributes
Modbus/Src/%.o Modbus/Src/%.su Modbus/Src/%.cyclo: ../Modbus/Src/%.c Modbus/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"C:/Users/VirtWin10/Desktop/Home_mode/Modbus_switch_SPI/Protocol/Inc" -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/VirtWin10/Desktop/Home_mode/Modbus_switch_SPI/Modbus/Inc" -I"C:/Users/VirtWin10/Desktop/Home_mode/Modbus_switch_SPI/AT24Cxx/Inc" -I"C:/Users/VirtWin10/Desktop/Home_mode/Modbus_switch_SPI/Relay/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Modbus-2f-Src

clean-Modbus-2f-Src:
	-$(RM) ./Modbus/Src/Modbus.cyclo ./Modbus/Src/Modbus.d ./Modbus/Src/Modbus.o ./Modbus/Src/Modbus.su

.PHONY: clean-Modbus-2f-Src

