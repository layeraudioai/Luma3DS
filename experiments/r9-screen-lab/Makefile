# R9 standalone experiment only; never builds or replaces boot.firm.
TARGET := r9-screen-lab
HOSTCXX ?= c++
.PHONY: all host-test clean
all: $(TARGET).3dsx

$(TARGET).elf: main.cpp screen_lab.hpp
	@test -n "$(DEVKITPRO)" -a -n "$(DEVKITARM)" || (echo "Set DEVKITPRO and DEVKITARM"; exit 1)
	"$(DEVKITARM)/bin/arm-none-eabi-g++" -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft -mword-relocations -O2 -std=gnu++17 -Wall -Wextra -ffunction-sections -fdata-sections -I"$(DEVKITPRO)/libctru/include" -specs=3dsx.specs -Wl,--gc-sections main.cpp -L"$(DEVKITPRO)/libctru/lib" -lctru -lm -o "$@"

$(TARGET).3dsx: $(TARGET).elf
	"$(DEVKITPRO)/tools/bin/3dsxtool" "$<" "$@"

host-test:
	$(HOSTCXX) -std=c++17 -Wall -Wextra -Werror -O2 test.cpp -o screen-lab-test
	./screen-lab-test

clean:
	rm -f $(TARGET).elf $(TARGET).3dsx screen-lab-test
