################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../src/Main_Prof.cpp \
../src/SolutionEtudiant.cpp 

CPP_DEPS += \
./src/Main_Prof.d \
./src/SolutionEtudiant.d 

OBJS += \
./src/Main_Prof.o \
./src/SolutionEtudiant.o 


# Each subdirectory must supply rules for building sources it contributes
src/%.o: ../src/%.cpp src/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -Ipthread -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-src

clean-src:
	-$(RM) ./src/Main_Prof.d ./src/Main_Prof.o ./src/SolutionEtudiant.d ./src/SolutionEtudiant.o

.PHONY: clean-src

