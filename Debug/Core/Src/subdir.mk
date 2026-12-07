################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/adc.c \
../Core/Src/alarm_light.c \
../Core/Src/authentication.c \
../Core/Src/command_parser.c \
../Core/Src/fan.c \
../Core/Src/it.c \
../Core/Src/light_relay.c \
../Core/Src/logger.c \
../Core/Src/main_app.c \
../Core/Src/msp.c \
../Core/Src/netweork_interface.c \
../Core/Src/syscalls.c \
../Core/Src/system_config.c \
../Core/Src/system_mode.c \
../Core/Src/system_stm32f4xx.c \
../Core/Src/time_management.c \
../Core/Src/uart_receiver.c 

OBJS += \
./Core/Src/adc.o \
./Core/Src/alarm_light.o \
./Core/Src/authentication.o \
./Core/Src/command_parser.o \
./Core/Src/fan.o \
./Core/Src/it.o \
./Core/Src/light_relay.o \
./Core/Src/logger.o \
./Core/Src/main_app.o \
./Core/Src/msp.o \
./Core/Src/netweork_interface.o \
./Core/Src/syscalls.o \
./Core/Src/system_config.o \
./Core/Src/system_mode.o \
./Core/Src/system_stm32f4xx.o \
./Core/Src/time_management.o \
./Core/Src/uart_receiver.o 

C_DEPS += \
./Core/Src/adc.d \
./Core/Src/alarm_light.d \
./Core/Src/authentication.d \
./Core/Src/command_parser.d \
./Core/Src/fan.d \
./Core/Src/it.d \
./Core/Src/light_relay.d \
./Core/Src/logger.d \
./Core/Src/main_app.d \
./Core/Src/msp.d \
./Core/Src/netweork_interface.d \
./Core/Src/syscalls.d \
./Core/Src/system_config.d \
./Core/Src/system_mode.d \
./Core/Src/system_stm32f4xx.d \
./Core/Src/time_management.d \
./Core/Src/uart_receiver.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/%.o Core/Src/%.su Core/Src/%.cyclo: ../Core/Src/%.c Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F446xx -c -I../Core/Inc -I"C:/Users/Vahid/Documents/Embedded_Projects/Smart_Home_Control_Unit/Core/ThirdParty/lwIP/src/include" -I"C:/Users/Vahid/Documents/Embedded_Projects/Smart_Home_Control_Unit/Core/ThirdParty/lwIP/port" -I"C:/Users/Vahid/Documents/Embedded_Projects/Smart_Home_Control_Unit/Core/ThirdParty/lwIP/port/include" -I"C:/Users/Vahid/Documents/Embedded_Projects/Smart_Home_Control_Unit/Core/ThirdParty/FreeRTOS" -I"C:/Users/Vahid/Documents/Embedded_Projects/Smart_Home_Control_Unit/Core/ThirdParty/FreeRTOS/include" -I"C:/Users/Vahid/Documents/Embedded_Projects/Smart_Home_Control_Unit/Core/ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F" -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src

clean-Core-2f-Src:
	-$(RM) ./Core/Src/adc.cyclo ./Core/Src/adc.d ./Core/Src/adc.o ./Core/Src/adc.su ./Core/Src/alarm_light.cyclo ./Core/Src/alarm_light.d ./Core/Src/alarm_light.o ./Core/Src/alarm_light.su ./Core/Src/authentication.cyclo ./Core/Src/authentication.d ./Core/Src/authentication.o ./Core/Src/authentication.su ./Core/Src/command_parser.cyclo ./Core/Src/command_parser.d ./Core/Src/command_parser.o ./Core/Src/command_parser.su ./Core/Src/fan.cyclo ./Core/Src/fan.d ./Core/Src/fan.o ./Core/Src/fan.su ./Core/Src/it.cyclo ./Core/Src/it.d ./Core/Src/it.o ./Core/Src/it.su ./Core/Src/light_relay.cyclo ./Core/Src/light_relay.d ./Core/Src/light_relay.o ./Core/Src/light_relay.su ./Core/Src/logger.cyclo ./Core/Src/logger.d ./Core/Src/logger.o ./Core/Src/logger.su ./Core/Src/main_app.cyclo ./Core/Src/main_app.d ./Core/Src/main_app.o ./Core/Src/main_app.su ./Core/Src/msp.cyclo ./Core/Src/msp.d ./Core/Src/msp.o ./Core/Src/msp.su ./Core/Src/netweork_interface.cyclo ./Core/Src/netweork_interface.d ./Core/Src/netweork_interface.o ./Core/Src/netweork_interface.su ./Core/Src/syscalls.cyclo ./Core/Src/syscalls.d ./Core/Src/syscalls.o ./Core/Src/syscalls.su ./Core/Src/system_config.cyclo ./Core/Src/system_config.d ./Core/Src/system_config.o ./Core/Src/system_config.su ./Core/Src/system_mode.cyclo ./Core/Src/system_mode.d ./Core/Src/system_mode.o ./Core/Src/system_mode.su ./Core/Src/system_stm32f4xx.cyclo ./Core/Src/system_stm32f4xx.d ./Core/Src/system_stm32f4xx.o ./Core/Src/system_stm32f4xx.su ./Core/Src/time_management.cyclo ./Core/Src/time_management.d ./Core/Src/time_management.o ./Core/Src/time_management.su ./Core/Src/uart_receiver.cyclo ./Core/Src/uart_receiver.d ./Core/Src/uart_receiver.o ./Core/Src/uart_receiver.su

.PHONY: clean-Core-2f-Src

