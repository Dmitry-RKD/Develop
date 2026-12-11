################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../TCP_Server/Src/scpi_cmd.c \
../TCP_Server/Src/tcp_scpi_server.c 

OBJS += \
./TCP_Server/Src/scpi_cmd.o \
./TCP_Server/Src/tcp_scpi_server.o 

C_DEPS += \
./TCP_Server/Src/scpi_cmd.d \
./TCP_Server/Src/tcp_scpi_server.d 


# Each subdirectory must supply rules for building sources it contributes
TCP_Server/Src/%.o TCP_Server/Src/%.su TCP_Server/Src/%.cyclo: ../TCP_Server/Src/%.c TCP_Server/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/SCPI_lib/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/HTTP_Server/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/TCP_Server/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/LED_WS2812/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/MUX_HC40__/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/Drivers/Ethernet" -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-TCP_Server-2f-Src

clean-TCP_Server-2f-Src:
	-$(RM) ./TCP_Server/Src/scpi_cmd.cyclo ./TCP_Server/Src/scpi_cmd.d ./TCP_Server/Src/scpi_cmd.o ./TCP_Server/Src/scpi_cmd.su ./TCP_Server/Src/tcp_scpi_server.cyclo ./TCP_Server/Src/tcp_scpi_server.d ./TCP_Server/Src/tcp_scpi_server.o ./TCP_Server/Src/tcp_scpi_server.su

.PHONY: clean-TCP_Server-2f-Src

