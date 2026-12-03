################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include Drivers/STM32F4xx_HAL_Driver/Src/subdir.mk
-include Core/ThirdParty/lwIP/src/netif/subdir.mk
-include Core/ThirdParty/lwIP/src/core/ipv6/subdir.mk
-include Core/ThirdParty/lwIP/src/core/ipv4/subdir.mk
-include Core/ThirdParty/lwIP/src/core/subdir.mk
-include Core/ThirdParty/lwIP/src/apps/tftp/subdir.mk
-include Core/ThirdParty/lwIP/src/apps/sntp/subdir.mk
-include Core/ThirdParty/lwIP/src/apps/snmp/subdir.mk
-include Core/ThirdParty/lwIP/src/apps/smtp/subdir.mk
-include Core/ThirdParty/lwIP/src/apps/netbiosns/subdir.mk
-include Core/ThirdParty/lwIP/src/apps/mqtt/subdir.mk
-include Core/ThirdParty/lwIP/src/apps/mdns/subdir.mk
-include Core/ThirdParty/lwIP/src/apps/lwiperf/subdir.mk
-include Core/ThirdParty/lwIP/src/apps/http/subdir.mk
-include Core/ThirdParty/lwIP/src/apps/altcp_tls/subdir.mk
-include Core/ThirdParty/lwIP/src/api/subdir.mk
-include Core/ThirdParty/lwIP/port/subdir.mk
-include Core/ThirdParty/FreeRTOS/portable/MemMang/subdir.mk
-include Core/ThirdParty/FreeRTOS/portable/GCC/ARM_CM4F/subdir.mk
-include Core/ThirdParty/FreeRTOS/subdir.mk
-include Core/Startup/subdir.mk
-include Core/Src/subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := Smart_Home_Control_Unit
BUILD_ARTIFACT_EXTENSION := elf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 
EXECUTABLES += \
Smart_Home_Control_Unit.elf \

MAP_FILES += \
Smart_Home_Control_Unit.map \

SIZE_OUTPUT += \
default.size.stdout \

OBJDUMP_LIST += \
Smart_Home_Control_Unit.list \


# All Target
all: main-build

# Main-build Target
main-build: Smart_Home_Control_Unit.elf secondary-outputs

# Tool invocations
Smart_Home_Control_Unit.elf Smart_Home_Control_Unit.map: $(OBJS) $(USER_OBJS) C:\Users\Vahid\Documents\Embedded_Projects\Smart_Home_Control_Unit\STM32F446RETX_FLASH.ld makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-gcc -o "Smart_Home_Control_Unit.elf" @"objects.list" $(USER_OBJS) $(LIBS) -mcpu=cortex-m4 -T"C:\Users\Vahid\Documents\Embedded_Projects\Smart_Home_Control_Unit\STM32F446RETX_FLASH.ld" --specs=nosys.specs -Wl,-Map="Smart_Home_Control_Unit.map" -Wl,--gc-sections -static -u _printf_float --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -Wl,--start-group -lc -lm -Wl,--end-group
	@echo 'Finished building target: $@'
	@echo ' '

default.size.stdout: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-size  $(EXECUTABLES)
	@echo 'Finished building: $@'
	@echo ' '

Smart_Home_Control_Unit.list: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objdump -h -S $(EXECUTABLES) > "Smart_Home_Control_Unit.list"
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) Smart_Home_Control_Unit.elf Smart_Home_Control_Unit.list Smart_Home_Control_Unit.map default.size.stdout
	-@echo ' '

secondary-outputs: $(SIZE_OUTPUT) $(OBJDUMP_LIST)

fail-specified-linker-script-missing:
	@echo 'Error: Cannot find the specified linker script. Check the linker settings in the build configuration.'
	@exit 2

warn-no-linker-script-specified:
	@echo 'Warning: No linker script specified. Check the linker settings in the build configuration.'

.PHONY: all clean dependents main-build fail-specified-linker-script-missing warn-no-linker-script-specified

-include ../makefile.targets
