# Crazy Penguin Catapult for the Nintendo DSi (devkitARM + libnds 2.0 / calico).   make   ->  crazy_penguin.nds
# Pipeline: the jar's classes -> tools/j2cpp.py -> gen/*.cpp -> patches/apply.py (fixes for the
# one-thread runtime), linked with the MIDP runtime (runtime/). The game lays itself out for the
# screen size it is given, so it runs natively at 256x384 over both screens, DSi mode only.
# To regenerate gen/ after changing tools/j2cpp.py:
#   python3 ../../tools/j2cpp.py gen $(find classes -name "*.class") && python3 patches/apply.py
ifeq ($(strip $(DEVKITARM)),)
$(error "set DEVKITARM")
endif
include $(DEVKITARM)/ds_rules

GAME      := crazy_penguin
TITLE     := Crazy Penguin Catapult;J2ME port for DSi;Digital Chocolate
RT        := ../../runtime
TOOLS     := ../../tools
PYTHON    ?= python3
# Two screens (one 256x384 picture) by default. One screen: make EXTRA= BUILD=build1  (flags changed = other BUILD folder)
# Sideways (one 384x256 picture, console held like a book): make BUILD=builds EXTRA="-DGAME_DUAL_SCREEN -DGAME_SIDEWAYS -DGAME_CANVAS_W=384 -DGAME_CANVAS_H=256"
EXTRA     ?= -DGAME_DUAL_SCREEN -DGAME_CANVAS_W=256 -DGAME_CANVAS_H=384
BUILD     := build
NITRO     := $(BUILD)/nitrofiles
ICON      := $(BUILD)/icon.bmp

GENCPP    := $(wildcard gen/*.cpp)
# The biggest game classes goes into the DSi-only ARM9i binary (objects named *.twl.o land in
# calico's .twl section, loaded only in DSi mode), so the DS-mode ARM9 binary stays small.
TWLCPP    := $(filter gen/G_a.cpp gen/G_l.cpp gen/G_m.cpp,$(GENCPP))
GAMECPP   := touch.cpp
RTCPP     := $(RT)/jrt.cpp $(RT)/midp.cpp $(RT)/midp2.cpp $(RT)/hw_audio.cpp $(RT)/gpu.cpp $(RT)/plat_nds.cpp
OBJS      := $(patsubst %.cpp,$(BUILD)/%.o,$(notdir $(filter-out $(TWLCPP),$(GENCPP)) $(GAMECPP) $(RTCPP))) \
             $(patsubst %.cpp,$(BUILD)/%.twl.o,$(notdir $(TWLCPP)))

ARCH      := -march=armv5te -mtune=arm946e-s -marm
CXXFLAGS  := -DGAME_GPU -MMD -MP -O2 -ffunction-sections -fdata-sections $(ARCH) -DARM9 -D__NDS__ -std=gnu++20 -fwrapv \
             -fno-strict-aliasing -w $(EXTRA) -I. -Igen -I$(RT) -I$(LIBNDS)/include -I$(CALICO)/include -I$(DEVKITPRO)/portlibs/nds/include
LDFLAGS   := -specs=$(CALICO)/share/ds9.specs $(ARCH) -Wl,--gc-sections -Wl,--wrap=fopen,--wrap=fclose,--wrap=remove -Wl,-Map,$(GAME).map
LIBS      := -L$(DEVKITPRO)/portlibs/nds/lib -L$(LIBNDS)/lib -L$(CALICO)/lib -lfilesystem -lfat -lnds9 -lcalico_ds9

vpath %.cpp . gen $(RT)

.PHONY: all
all: $(GAME).nds
$(BUILD)/%.twl.o: %.cpp
	@mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@
$(BUILD)/%.o: %.cpp
	@mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@
$(GAME).elf: $(OBJS)
	$(CXX) $(LDFLAGS) $(OBJS) $(LIBS) -o $@
$(ICON): res/icon.png
	@mkdir -p $(BUILD)
	$(PYTHON) $(TOOLS)/make_icon.py $< $@
# The SoundFont is converted here, on the PC: converting it on the DSi takes about 10 seconds of black screen.
$(BUILD)/make_bank: $(TOOLS)/make_bank.cpp $(RT)/hw_audio.cpp $(RT)/hw_audio.hpp
	@mkdir -p $(BUILD)
	g++ -std=gnu++20 -O2 -w -I$(RT) $(TOOLS)/make_bank.cpp $(RT)/hw_audio.cpp -lpthread -o $@
$(BUILD)/nitro.stamp: $(shell find res -type f) $(RT)/soundfont/sonivox.sf2 $(BUILD)/make_bank
	mkdir -p $(NITRO)/res
	cp -r res/. $(NITRO)/res/
	$(BUILD)/make_bank $(RT)/soundfont/sonivox.sf2 $(NITRO)/soundfont.bnk
	touch $@
$(GAME).nds: $(GAME).elf $(ICON) $(BUILD)/nitro.stamp
	ndstool -c $@ -9 $< -7 $(CALICO)/bin/ds7_maine.elf -b $(ICON) "$(TITLE)" -d $(NITRO)
-include $(wildcard $(BUILD)/*.d)
