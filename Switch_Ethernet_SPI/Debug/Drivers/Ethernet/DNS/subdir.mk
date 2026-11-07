################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/Ethernet/DNS/dns.c 

OBJS += \
./Drivers/Ethernet/DNS/dns.o 

C_DEPS += \
./Drivers/Ethernet/DNS/dns.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/Ethernet/DNS/%.o Drivers/Ethernet/DNS/%.su Drivers/Ethernet/DNS/%.cyclo: ../Drivers/Ethernet/DNS/%.c Drivers/Ethernet/DNS/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"C:/Users/VirtWin10/Desktop/Home_mode/Switch_Ethernet_SPI/Drivers/Ethernet" -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Drivers-2f-Ethernet-2f-DNS

clean-Drivers-2f-Ethernet-2f-DNS:
	-$(RM) ./Drivers/Ethernet/DNS/dns.cyclo ./Drivers/Ethernet/DNS/dns.d ./Drivers/Ethernet/DNS/dns.o ./Drivers/Ethernet/DNS/dns.su

.PHONY: clean-Drivers-2f-Ethernet-2f-DNS

