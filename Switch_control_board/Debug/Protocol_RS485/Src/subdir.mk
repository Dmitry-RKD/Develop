################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Protocol_RS485/Src/OM_402UNI.c \
../Protocol_RS485/Src/RS485_protocol.c \
../Protocol_RS485/Src/protocol.c 

OBJS += \
./Protocol_RS485/Src/OM_402UNI.o \
./Protocol_RS485/Src/RS485_protocol.o \
./Protocol_RS485/Src/protocol.o 

C_DEPS += \
./Protocol_RS485/Src/OM_402UNI.d \
./Protocol_RS485/Src/RS485_protocol.d \
./Protocol_RS485/Src/protocol.d 


# Each subdirectory must supply rules for building sources it contributes
Protocol_RS485/Src/%.o Protocol_RS485/Src/%.su Protocol_RS485/Src/%.cyclo: ../Protocol_RS485/Src/%.c Protocol_RS485/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"C:/Users/VirtWin10/Desktop/Test_version_develop/Switch_control_board/Protocol_RS485/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/Switch_control_board/Tcp_Server/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/Switch_control_board/SCPI_lib/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/Switch_control_board/Drivers/Ethernet" -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/VirtWin10/Desktop/Test_version_develop/Switch_control_board/MCP3422/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Protocol_RS485-2f-Src

clean-Protocol_RS485-2f-Src:
	-$(RM) ./Protocol_RS485/Src/OM_402UNI.cyclo ./Protocol_RS485/Src/OM_402UNI.d ./Protocol_RS485/Src/OM_402UNI.o ./Protocol_RS485/Src/OM_402UNI.su ./Protocol_RS485/Src/RS485_protocol.cyclo ./Protocol_RS485/Src/RS485_protocol.d ./Protocol_RS485/Src/RS485_protocol.o ./Protocol_RS485/Src/RS485_protocol.su ./Protocol_RS485/Src/protocol.cyclo ./Protocol_RS485/Src/protocol.d ./Protocol_RS485/Src/protocol.o ./Protocol_RS485/Src/protocol.su

.PHONY: clean-Protocol_RS485-2f-Src

