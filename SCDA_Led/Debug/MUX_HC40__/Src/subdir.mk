################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../MUX_HC40__/Src/MUX_74HC4051.c 

OBJS += \
./MUX_HC40__/Src/MUX_74HC4051.o 

C_DEPS += \
./MUX_HC40__/Src/MUX_74HC4051.d 


# Each subdirectory must supply rules for building sources it contributes
MUX_HC40__/Src/%.o MUX_HC40__/Src/%.su MUX_HC40__/Src/%.cyclo: ../MUX_HC40__/Src/%.c MUX_HC40__/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/SCPI_lib/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/HTTP_Server/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/TCP_Server/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/LED_WS2812/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/MUX_HC40__/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/Drivers/Ethernet" -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-MUX_HC40__-2f-Src

clean-MUX_HC40__-2f-Src:
	-$(RM) ./MUX_HC40__/Src/MUX_74HC4051.cyclo ./MUX_HC40__/Src/MUX_74HC4051.d ./MUX_HC40__/Src/MUX_74HC4051.o ./MUX_HC40__/Src/MUX_74HC4051.su

.PHONY: clean-MUX_HC40__-2f-Src

