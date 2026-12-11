################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../HTTP_Server/Src/http_server.c \
../HTTP_Server/Src/parsers.c 

OBJS += \
./HTTP_Server/Src/http_server.o \
./HTTP_Server/Src/parsers.o 

C_DEPS += \
./HTTP_Server/Src/http_server.d \
./HTTP_Server/Src/parsers.d 


# Each subdirectory must supply rules for building sources it contributes
HTTP_Server/Src/%.o HTTP_Server/Src/%.su HTTP_Server/Src/%.cyclo: ../HTTP_Server/Src/%.c HTTP_Server/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/SCPI_lib/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/HTTP_Server/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/TCP_Server/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/LED_WS2812/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/MUX_HC40__/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/Drivers/Ethernet" -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-HTTP_Server-2f-Src

clean-HTTP_Server-2f-Src:
	-$(RM) ./HTTP_Server/Src/http_server.cyclo ./HTTP_Server/Src/http_server.d ./HTTP_Server/Src/http_server.o ./HTTP_Server/Src/http_server.su ./HTTP_Server/Src/parsers.cyclo ./HTTP_Server/Src/parsers.d ./HTTP_Server/Src/parsers.o ./HTTP_Server/Src/parsers.su

.PHONY: clean-HTTP_Server-2f-Src

