################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/Ethernet/W5500/w5500.c 

OBJS += \
./Drivers/Ethernet/W5500/w5500.o 

C_DEPS += \
./Drivers/Ethernet/W5500/w5500.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/Ethernet/W5500/%.o Drivers/Ethernet/W5500/%.su Drivers/Ethernet/W5500/%.cyclo: ../Drivers/Ethernet/W5500/%.c Drivers/Ethernet/W5500/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"C:/Users/VirtWin10/Desktop/Test_version_develop/Switch_control_board/Protocol_RS485/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/Switch_control_board/Tcp_Server/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/Switch_control_board/SCPI_lib/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/Switch_control_board/Drivers/Ethernet" -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/VirtWin10/Desktop/Test_version_develop/Switch_control_board/MCP3422/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Drivers-2f-Ethernet-2f-W5500

clean-Drivers-2f-Ethernet-2f-W5500:
	-$(RM) ./Drivers/Ethernet/W5500/w5500.cyclo ./Drivers/Ethernet/W5500/w5500.d ./Drivers/Ethernet/W5500/w5500.o ./Drivers/Ethernet/W5500/w5500.su

.PHONY: clean-Drivers-2f-Ethernet-2f-W5500

