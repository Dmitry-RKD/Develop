################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/Ethernet/DHCP/dhcp.c 

OBJS += \
./Drivers/Ethernet/DHCP/dhcp.o 

C_DEPS += \
./Drivers/Ethernet/DHCP/dhcp.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/Ethernet/DHCP/%.o Drivers/Ethernet/DHCP/%.su Drivers/Ethernet/DHCP/%.cyclo: ../Drivers/Ethernet/DHCP/%.c Drivers/Ethernet/DHCP/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"C:/Users/VirtWin10/Desktop/Test_version_develop/Switch_control_board/Protocol_RS485/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/Switch_control_board/Tcp_Server/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/Switch_control_board/SCPI_lib/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/Switch_control_board/Drivers/Ethernet" -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/VirtWin10/Desktop/Test_version_develop/Switch_control_board/MCP3422/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Drivers-2f-Ethernet-2f-DHCP

clean-Drivers-2f-Ethernet-2f-DHCP:
	-$(RM) ./Drivers/Ethernet/DHCP/dhcp.cyclo ./Drivers/Ethernet/DHCP/dhcp.d ./Drivers/Ethernet/DHCP/dhcp.o ./Drivers/Ethernet/DHCP/dhcp.su

.PHONY: clean-Drivers-2f-Ethernet-2f-DHCP

