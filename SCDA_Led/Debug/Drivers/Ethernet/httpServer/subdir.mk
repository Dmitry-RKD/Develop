################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/Ethernet/httpServer/httpParser.c \
../Drivers/Ethernet/httpServer/httpServer.c \
../Drivers/Ethernet/httpServer/httpUtil.c 

OBJS += \
./Drivers/Ethernet/httpServer/httpParser.o \
./Drivers/Ethernet/httpServer/httpServer.o \
./Drivers/Ethernet/httpServer/httpUtil.o 

C_DEPS += \
./Drivers/Ethernet/httpServer/httpParser.d \
./Drivers/Ethernet/httpServer/httpServer.d \
./Drivers/Ethernet/httpServer/httpUtil.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/Ethernet/httpServer/%.o Drivers/Ethernet/httpServer/%.su Drivers/Ethernet/httpServer/%.cyclo: ../Drivers/Ethernet/httpServer/%.c Drivers/Ethernet/httpServer/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/SCPI_lib/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/HTTP_Server/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/TCP_Server/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/LED_WS2812/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/MUX_HC40__/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/Drivers/Ethernet" -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-Ethernet-2f-httpServer

clean-Drivers-2f-Ethernet-2f-httpServer:
	-$(RM) ./Drivers/Ethernet/httpServer/httpParser.cyclo ./Drivers/Ethernet/httpServer/httpParser.d ./Drivers/Ethernet/httpServer/httpParser.o ./Drivers/Ethernet/httpServer/httpParser.su ./Drivers/Ethernet/httpServer/httpServer.cyclo ./Drivers/Ethernet/httpServer/httpServer.d ./Drivers/Ethernet/httpServer/httpServer.o ./Drivers/Ethernet/httpServer/httpServer.su ./Drivers/Ethernet/httpServer/httpUtil.cyclo ./Drivers/Ethernet/httpServer/httpUtil.d ./Drivers/Ethernet/httpServer/httpUtil.o ./Drivers/Ethernet/httpServer/httpUtil.su

.PHONY: clean-Drivers-2f-Ethernet-2f-httpServer

