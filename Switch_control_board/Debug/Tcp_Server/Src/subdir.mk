################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Tcp_Server/Src/scpi_cmd.c \
../Tcp_Server/Src/tcp_scpi_server.c 

OBJS += \
./Tcp_Server/Src/scpi_cmd.o \
./Tcp_Server/Src/tcp_scpi_server.o 

C_DEPS += \
./Tcp_Server/Src/scpi_cmd.d \
./Tcp_Server/Src/tcp_scpi_server.d 


# Each subdirectory must supply rules for building sources it contributes
Tcp_Server/Src/%.o Tcp_Server/Src/%.su Tcp_Server/Src/%.cyclo: ../Tcp_Server/Src/%.c Tcp_Server/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"C:/Users/VirtWin10/Desktop/Test_version_develop/Switch_control_board/Protocol_RS485/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/Switch_control_board/Tcp_Server/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/Switch_control_board/SCPI_lib/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/Switch_control_board/Drivers/Ethernet" -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/VirtWin10/Desktop/Test_version_develop/Switch_control_board/MCP3422/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Tcp_Server-2f-Src

clean-Tcp_Server-2f-Src:
	-$(RM) ./Tcp_Server/Src/scpi_cmd.cyclo ./Tcp_Server/Src/scpi_cmd.d ./Tcp_Server/Src/scpi_cmd.o ./Tcp_Server/Src/scpi_cmd.su ./Tcp_Server/Src/tcp_scpi_server.cyclo ./Tcp_Server/Src/tcp_scpi_server.d ./Tcp_Server/Src/tcp_scpi_server.o ./Tcp_Server/Src/tcp_scpi_server.su

.PHONY: clean-Tcp_Server-2f-Src

