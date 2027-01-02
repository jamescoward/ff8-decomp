# SPDX-License-Identifier: GPL-3.0-or-later
#
# The native port's build (docs/port-plan.md phase C). Run from the repository root:
#
#   make port-host    32-bit Linux (gcc -m32): the fast loop
#   make port-3ds     devkitARM (DEVKITPRO, default /opt/devkitpro, with libctru and citro3d)
#   make -f port/Makefile port-cia   the 3DS program as a title for the HOME Menu (needs makerom and Pillow)
#   make port         the first two
#
# (make -f port/Makefile <target> does the same without the PS1 build's setup.)
#
# Each decompilation file is copied into build/port/ by port/tools/portify.py (src/ and include/
# are never modified) and compiled with port/include/port_prelude.h force-included and
# NON_MATCHING defined. Each binary's objects are then linked into one relocatable object, and
# port/tools/link_report.py lists the functions that still have no C:
# build/port/<target>/missing.txt. The main RAM addresses portify.py had to wrap are listed in
# build/port/addresses.txt. Nothing here reads the disc or asm/.

PYTHON   ?= python3
PORT_OUT := build/port
DEVKITPRO ?= /opt/devkitpro
DEVKITARM ?= $(DEVKITPRO)/devkitARM

BUILD_MK := $(PORT_OUT)/build.mk
-include $(BUILD_MK)
$(BUILD_MK): config/ff8.yaml port/tools/gen_build.py FORCE
	@$(PYTHON) port/tools/gen_build.py $@

.PHONY: port port-host port-3ds FORCE
FORCE:

# The runtime (port/runtime/, task C4) and the SDK's glue to PSY-Z (port/sdk/, task C5): plain C
# for the target, not the decompilation's flags.
RT_CFLAGS := -std=gnu99 -O2 -g -fno-builtin -fno-tree-loop-distribute-patterns -Wall -Wextra -Wno-unused-parameter -Iport/include -Iport/runtime -I$(PORT_OUT)/version

# PSY-Z (port/psyz, docs/sdk-replacement.md) supplies the Psy-Q SDK. It is built with its own CMake
# project, with the 24-bit primitive tag relative to psx_ram (PSYZ_ARENA_TAG, docs/port-design.md
# section 8). Its platform layer is SDL3's, built static and headless for the host: no X11 or
# Wayland, so SDL's offscreen and dummy drivers are what it has (port/README.md).
PSYZ_SRC    := port/psyz
PSYZ_DEFS   := -D__psyz -DPSYZ_ARENA_TAG -DPSYZ_ARENA_SIZE=0x200000
PSYZ_CFLAGS := $(PSYZ_DEFS) -I$(PSYZ_SRC)/psyz/include
PSYZ_CMAKE  := -DCMAKE_BUILD_TYPE=Release -DPSYZ_ARENA_TAG=ON -DPSYZ_ARENA_SIZE=0x200000 \
               -DPSYZ_SDK_REVERB_PRESETS=OFF \
               -DSDL_X11=OFF -DSDL_WAYLAND=OFF -DSDL_UNIX_CONSOLE_BUILD=ON

# The SDK's C library names, renamed to psyq_<name> in every binary's object (port/sdk/libc.c).
SDK_LIBC := $(PORT_OUT)/sdk_libc.txt
$(SDK_LIBC): port/config/sdk_libc.txt
	@mkdir -p $(dir $@)
	@grep -v '^#' $< | awk 'NF { print $$1, "psyq_" $$1 }' > $@

# PS1 semantics: signed char, wrapping arithmetic, no strict aliasing, no assumptions about
# memcpy and friends (the game defines its own), and no loop bounds taken from array sizes: the
# decompilation declares arrays it indexes past as [1] (CmdQueue's entries, which made the
# field's model loader read one model only). Static functions are always kept, and keep the
# ordinary calling convention: some are only reached through a table in the disc's data, and gcc
# drops those as unused. Enums are 4 bytes, which devkitARM's gcc would otherwise make as small as
# their values allow. The libraries and the runtime keep its default, so no enum may cross between
# them and the game. 1998-era C: gnu89, and -fpermissive for what newer compilers reject by
# default. Warnings are left to the PS1 build.
DECOMP_CFLAGS := -std=gnu89 -fpermissive -O2 -fsigned-char -fno-short-enums -fwrapv -fno-strict-aliasing \
                 -fno-aggressive-loop-optimizations \
                 -fno-delete-null-pointer-checks -fno-builtin -fcommon -ffunction-sections \
                 -fdata-sections -fkeep-static-functions -w -DNON_MATCHING -DPORT \
                 -Iport/include -I$(PORT_OUT)/include -include port_prelude.h
# UNSET=zero or UNSET=pattern fills the game's locals before they are set, to find what depends on one that never is
# (port/tools/unset_check.py). Objects don't know which one they were built with, so give each its own PORT_OUT.
DECOMP_CFLAGS += $(if $(UNSET),-ftrivial-auto-var-init=$(UNSET))

host_CC      := gcc
host_ARCH    := -m32 -fno-pie -fno-stack-protector
host_LDR     := ld -m elf_i386 -r
host_NM      := nm
host_OBJCOPY := objcopy
host_TRAMP   := x86
host_LINK     = -m32 -no-pie -Wl,-z,noexecstack -Wl,--defsym=psx_ram=0x02000000 $(addprefix -Wl$(comma)--wrap=,$(host_CLOCK) $(POINTS))
# What a fixture's clock takes over from PSY-Z (runtime/host/main.c).
host_CLOCK   := Psyz_VideoVSync Psyz_OsNowUs Psyz_OsThreadStart Psyz_KernelPostIn Psyz_KernelVBlank
# What says where the points of a battle are (port/sdk/gte.c).
POINTS       := RotTransPers
# The host maps the scratchpad's page right below psx_ram; the 3DS runtime defines it as an array.
host_SCRATCH := -Wl,--defsym=psx_scratchpad=psx_ram-0x1000

3ds_CC       := $(DEVKITARM)/bin/arm-none-eabi-gcc
3ds_ARCH     := -D__3DS__ -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft -marm -mword-relocations
3ds_LDR      := $(DEVKITARM)/bin/arm-none-eabi-ld -r
3ds_NM       := $(DEVKITARM)/bin/arm-none-eabi-nm
3ds_OBJCOPY  := $(DEVKITARM)/bin/arm-none-eabi-objcopy
3ds_TRAMP    := arm
# The game's enums are wider than the libraries' (DECOMP_CFLAGS), which ld warns of for every object.
3ds_LINK     := -Wl,--defsym=psx_ram=0x08000000 -Wl,--no-enum-size-warning
3ds_SCRATCH  :=

PORT_CONFIG := port/tools/portify.py port/config/patches.txt port/config/addr_plain.txt $(wildcard port/config/*.c)

# Portified copies of every header, then of each C file.
PORT_HDRS := $(addprefix $(PORT_OUT)/,$(shell git ls-files 'include/*.h' 'src/*.h'))
$(PORT_OUT)/include/%.h: include/%.h $(PORT_CONFIG)
	@$(PYTHON) port/tools/portify.py $< $@ --report $@.addr
$(PORT_OUT)/src/%.h: src/%.h $(PORT_CONFIG)
	@$(PYTHON) port/tools/portify.py $< $@ --report $@.addr
$(PORT_OUT)/src/%.c: src/%.c $(PORT_CONFIG)
	@$(PYTHON) port/tools/portify.py $< $@ --report $@.addr
# What every object depends on, as one file: there are hundreds of headers and hundreds of binaries,
# and make takes minutes to read a rule for each binary that lists every header.
$(PORT_OUT)/headers.stamp: $(PORT_HDRS) $(wildcard port/include/*.h)
	@touch $@

# $(1) target, $(2) binary
define bin_rules
$(1)_OBJS_$(2) := $$(addprefix $(PORT_OUT)/$(1)/obj/$(2)/,$$(addsuffix .o,$$(PORT_SRCS_$(2))))
$(PORT_OUT)/$(1)/obj/$(2)/%.o: $(PORT_OUT)/%.c $(PORT_OUT)/headers.stamp port/Makefile port/config/overrides.txt
	@mkdir -p $$(dir $$@)
	@$$($(1)_CC) $$($(1)_ARCH) $(DECOMP_CFLAGS) $$(addprefix -I$(PORT_OUT)/,$$(PORT_INCS_$(2))) \
		-c $$< -o $$@.tmp && { $$($(1)_NM) --defined-only -P $$@.tmp | cut -d' ' -f1 | grep -Fx -f port/config/overrides.txt > $$@.weak || true; } \
		&& { if [ -s $$@.weak ]; then $$($(1)_OBJCOPY) --weaken-symbols=$$@.weak $$@.tmp $$@; else mv $$@.tmp $$@; fi; } \
		&& rm -f $$@.tmp $$@.weak
$(PORT_OUT)/$(1)/bin/$(2).o: $$($(1)_OBJS_$(2))
	@mkdir -p $$(dir $$@)
	@$$($(1)_LDR) -o $$@ $$^
endef

# $(1) target
define target_rules
$$(foreach b,$$(PORT_BINS),$$(eval $$(call bin_rules,$(1),$$(b))))
$(PORT_OUT)/$(1)/missing.txt: $$(foreach b,$$(PORT_BINS),$(PORT_OUT)/$(1)/bin/$$(b).o) port/tools/link_report.py
	@$(PYTHON) port/tools/link_report.py --nm $$($(1)_NM) --dir $(PORT_OUT)/$(1)/bin --out $$@

# The link data (port/tools/gen_link.py), each binary's object with its names prefixed, and a
# link of the whole program with the target's runtime and no C library, which lists what is still
# unresolved: program.txt. What only the runtime uses is left out of it, since the C library gives
# it that in the real link (the host's ff8, below).
$(1)_BINOBJS := $$(foreach b,$$(PORT_BINS),$(PORT_OUT)/$(1)/bin/$$(b).o)
$(PORT_OUT)/$(1)/gen/stamp: $$($(1)_BINOBJS) port/tools/gen_link.py port/tools/ff8bins.py port/tools/ff8link.py \
		port/config/trampolines.txt port/config/psx_data.txt config/ff8.yaml $(wildcard config/symbols.*.txt)
	@$(PYTHON) port/tools/gen_link.py --nm $$($(1)_NM) --bin-dir $(PORT_OUT)/$(1)/bin --out $(PORT_OUT)/$(1)/gen
	@touch $$@
$(PORT_OUT)/$(1)/gl/%.o: $(PORT_OUT)/$(1)/bin/%.o $(PORT_OUT)/$(1)/gen/stamp
	@mkdir -p $$(dir $$@)
	@$$($(1)_OBJCOPY) --globalize-symbols=$(PORT_OUT)/$(1)/gen/globalize_$$*.txt $$< $$@
$(PORT_OUT)/$(1)/ns/%.o: $(PORT_OUT)/$(1)/gl/%.o $(SDK_LIBC)
	@mkdir -p $$(dir $$@)
	@$$($(1)_OBJCOPY) --redefine-syms=$(PORT_OUT)/$(1)/gen/redefine_$$*.txt --redefine-syms=$(SDK_LIBC) $$< $$@
$(PORT_OUT)/$(1)/gen/tramp.o: $(PORT_OUT)/$(1)/gen/stamp $(SDK_LIBC)
	@$$($(1)_CC) $$($(1)_ARCH) -c $(PORT_OUT)/$(1)/gen/tramp_$$($(1)_TRAMP).s -o $$@.tmp
	@$$($(1)_OBJCOPY) --redefine-syms=$(SDK_LIBC) $$@.tmp $$@ && rm $$@.tmp
$(1)_NSOBJS := $$(patsubst $(PORT_OUT)/$(1)/bin/%,$(PORT_OUT)/$(1)/ns/%,$$($(1)_BINOBJS))
# Naming the gl/ objects here keeps make from treating them as intermediate files, whose own
# prerequisites it goes through again for every ns/ object.
$(1)_GLOBJS := $$(patsubst $(PORT_OUT)/$(1)/bin/%,$(PORT_OUT)/$(1)/gl/%,$$($(1)_BINOBJS))
$(PORT_OUT)/$(1)/program.txt: $$($(1)_NSOBJS) $$($(1)_GLOBJS) $(PORT_OUT)/$(1)/gen/tramp.o $$($(1)_RT_OBJS) $$($(1)_SDK_LIBS) \
		port/tools/program_report.py
	@$$($(1)_CC) $$($(1)_ARCH) -nostdlib -o $(PORT_OUT)/$(1)/program.elf $$($(1)_NSOBJS) $(PORT_OUT)/$(1)/gen/tramp.o \
		$$($(1)_RT_OBJS) $$($(1)_SDK_LIBS) \
		$(PORT_OUT)/$(1)/gen/psx_syms.ld $$($(1)_LINK) -Wl,-e,0 $$($(1)_SCRATCH) \
		-Wl,--warn-unresolved-symbols -Wl,-Map,$(PORT_OUT)/$(1)/program.map 2> $(PORT_OUT)/$(1)/program.log || \
		{ grep -v 'undefined reference\|in function' $(PORT_OUT)/$(1)/program.log; exit 1; }
	@$(PYTHON) port/tools/program_report.py --log $(PORT_OUT)/$(1)/program.log --gen $(PORT_OUT)/$(1)/gen \
		--runtime $(PORT_OUT)/$(1)/rt $$($(1)_SDK_LIBS) --out $$@

port-$(1): $(PORT_OUT)/$(1)/missing.txt $(PORT_OUT)/addresses.txt $(PORT_OUT)/$(1)/program.txt $$($(1)_PROGRAM)
endef

# port/runtime/version.c's commit. The file is only written when it changes.
VERSION_H := $(PORT_OUT)/version/version.h
$(VERSION_H): FORCE
	@mkdir -p $(dir $@)
	@v=$$(git rev-parse --short=7 HEAD 2>/dev/null || echo unknown); git diff --quiet HEAD -- src include port config 2>/dev/null || v=$$v+; \
		echo "#define PORT_VERSION \"$$v\"" > $@.tmp; cmp -s $@.tmp $@ && rm $@.tmp || mv $@.tmp $@
$(PORT_OUT)/host/rt/version.o $(PORT_OUT)/3ds/rt/version.o: $(VERSION_H)

# The host's runtime and program: build/port/host/ff8 (port/README.md). A function the program
# still has no C for is a stub that stops it with the function's name (port/tools/gen_stubs.py).
SPU_SRCS := $(wildcard port/spu/*.c)
host_RT_SRCS := $(wildcard port/runtime/*.c port/runtime/host/*.c)
host_SDK_SRCS := $(filter-out port/sdk/layout_game.c,$(wildcard port/sdk/*.c))
host_RT_OBJS := $(patsubst port/runtime/%.c,$(PORT_OUT)/host/rt/%.o,$(host_RT_SRCS)) \
                $(patsubst port/sdk/%.c,$(PORT_OUT)/host/rt/sdk/%.o,$(host_SDK_SRCS)) \
                $(patsubst port/spu/%.c,$(PORT_OUT)/host/rt/spu/%.o,$(SPU_SRCS)) \
                $(PORT_OUT)/host/rt/sdk/layout_game.o
host_PROGRAM := $(PORT_OUT)/host/ff8
host_PSYZ := $(PORT_OUT)/host/psyz
# What the program's link without a C library (program.txt) can't resolve: the stack protector.
host_ARCH_LIB := -fno-pie -fno-stack-protector
host_SDK_LIBS := $(host_PSYZ)/libpsyz.a $(host_PSYZ)/sdl/libSDL3.a

# PSY-Z and SDL3 for 32-bit Linux. CMake tracks PSY-Z's own sources, so its build always runs and
# is quick when nothing changed; the stamp only moves when a library did.
$(host_PSYZ)/stamp: FORCE
	@mkdir -p $(dir $@)
	@test -f $(PSYZ_SRC)/psyz/CMakeLists.txt || { echo "port/psyz is empty: git submodule update --init --checkout port/psyz, then git -C port/psyz submodule update --init external/SDL" >&2; exit 1; }
	@test -f $(host_PSYZ)/CMakeCache.txt || cmake -S $(PSYZ_SRC)/psyz -B $(host_PSYZ) --log-level=WARNING \
		-DCMAKE_C_FLAGS='-m32 $(host_ARCH_LIB)' -DCMAKE_CXX_FLAGS='-m32 $(host_ARCH_LIB)' $(PSYZ_CMAKE) > $(host_PSYZ).log 2>&1 || { cat $(host_PSYZ).log; exit 1; }
	@cmake --build $(host_PSYZ) --target psyz SDL3-static -j8 >> $(host_PSYZ).log 2>&1 || { cat $(host_PSYZ).log; exit 1; }
	@for l in $(host_SDK_LIBS); do test $$l -ot $@ || { touch $@; break; }; done
$(host_SDK_LIBS): $(host_PSYZ)/stamp
	@:

$(PORT_OUT)/addresses.txt: $(PORT_HDRS) $(foreach b,$(PORT_BINS),$(addprefix $(PORT_OUT)/,$(addsuffix .c,$(PORT_SRCS_$(b)))))
	@cat $(addsuffix .addr,$(sort $^)) > $@
	@echo "$@: $$(wc -l < $@) main RAM addresses wrapped by portify.py"

# The 3DS program: build/port/3ds/ff8.3dsx (port/README.md). Its runtime is port/runtime/ with
# port/runtime/3ds/ in place of host/, and PSY-Z is built for the 3DS by PSY-Z's own toolchain file,
# whose platform layer (psyz/src/3ds/) drives libctru and citro3d. The stubs are generated as on the
# host. The program has no romfs: it holds none of the game's data.
3ds_RT_SRCS := $(wildcard port/runtime/*.c port/runtime/3ds/*.c)
3ds_RT_OBJS := $(patsubst port/runtime/%.c,$(PORT_OUT)/3ds/rt/%.o,$(3ds_RT_SRCS)) \
               $(patsubst port/sdk/%.c,$(PORT_OUT)/3ds/rt/sdk/%.o,$(host_SDK_SRCS)) \
               $(patsubst port/spu/%.c,$(PORT_OUT)/3ds/rt/spu/%.o,$(SPU_SRCS)) \
               $(PORT_OUT)/3ds/rt/sdk/layout_game.o $(PORT_OUT)/3ds/rt/notices_text.o
3ds_PROGRAM := $(PORT_OUT)/3ds/ff8.3dsx
3ds_PSYZ := $(PORT_OUT)/3ds/psyz
# A battle's picture takes 9% less of the CPU than with -O2.
3ds_PSYZ_FLAGS := -DCMAKE_C_FLAGS_RELEASE="-O3 -DNDEBUG"
3ds_SDK_LIBS := $(3ds_PSYZ)/libpsyz.a
3ds_CTRU := -L$(DEVKITPRO)/libctru/lib -lcitro3d -lctru -lm
3ds_RT_CFLAGS := -Iport/runtime/3ds/include -I$(DEVKITPRO)/libctru/include
# PSY-Z's start-up keeps the heap's first 2 MiB for its arena, which is psx_ram (psyz/src/3ds/3ds_os.c).
comma := ,
3ds_WRAP = -Wl,--wrap=__system_allocateHeaps -Wl,--undefined=__wrap___system_allocateHeaps \
            -Wl,--wrap=__aeabi_idivmod -Wl,--wrap=__aeabi_uidivmod $(addprefix -Wl$(comma)--wrap=,$(3ds_TIMED) $(POINTS))
# The calls that port/runtime/3ds/perf.c times.
3ds_TIMED := svcSendSyncRequest DrawOTag DrawOTagEnv DrawPrim DrawSync LoadImage StoreImage MoveImage ClearImage PutDrawEnv PutDispEnv \
             Psyz_VideoVSync Psyz_3dsPresentNow Psyz_3dsPresentLater gspWaitForEvent C3D_FrameBegin C3D_FrameEnd C3D_SyncTextureCopy
# What the libraries define, so that no stub stands in for it (gen_stubs.py --libs).
3ds_LIBFILES = $(3ds_SDK_LIBS) $(DEVKITPRO)/libctru/lib/libctru.a $(DEVKITPRO)/libctru/lib/libcitro3d.a \
               $(shell $(3ds_CC) $(3ds_ARCH) -print-file-name=libc.a) $(shell $(3ds_CC) $(3ds_ARCH) -print-file-name=libm.a) \
               $(shell $(3ds_CC) $(3ds_ARCH) -print-file-name=libsysbase.a) $(shell $(3ds_CC) $(3ds_ARCH) -print-libgcc-file-name)

$(eval $(call target_rules,host))
$(eval $(call target_rules,3ds))

$(PORT_OUT)/host/rt/%.o: port/runtime/%.c $(wildcard port/runtime/*.h) $(wildcard port/include/*.h) port/Makefile $(host_PSYZ)/stamp
	@mkdir -p $(dir $@)
	@$(host_CC) $(host_ARCH) $(RT_CFLAGS) $(PSYZ_CFLAGS) -c $< -o $@
$(PORT_OUT)/host/rt/sdk/%.o: port/sdk/%.c $(wildcard port/sdk/*.h port/runtime/*.h) port/Makefile $(host_PSYZ)/stamp
	@mkdir -p $(dir $@)
	@$(host_CC) $(host_ARCH) $(RT_CFLAGS) $(PSYZ_CFLAGS) -c $< -o $@
# The emulated SPU (task D3).
$(PORT_OUT)/host/rt/spu/%.o: port/spu/%.c $(wildcard port/spu/*.h) port/Makefile
	@mkdir -p $(dir $@)
	@$(host_CC) $(host_ARCH) $(RT_CFLAGS) -c $< -o $@
# The game's side of the layout check (port/sdk/layout.h), compiled as the decompilation is.
$(PORT_OUT)/host/rt/sdk/layout_game.o: port/sdk/layout_game.c port/sdk/layout.h $(PORT_HDRS) $(wildcard port/include/*.h) port/Makefile
	@mkdir -p $(dir $@)
	@$(host_CC) $(host_ARCH) $(DECOMP_CFLAGS) -c $< -o $@
$(PORT_OUT)/host/gen/stubs.o: $(PORT_OUT)/host/program.txt $(host_RT_OBJS) $(host_SDK_LIBS) port/tools/gen_stubs.py port/tools/ff8link.py
	@$(PYTHON) port/tools/gen_stubs.py --program-txt $< --linkinfo $(PORT_OUT)/host/gen/linkinfo.json --libs $(host_SDK_LIBS) $(shell $(host_CC) $(host_ARCH) -print-file-name=libc.so.6) $(shell $(host_CC) $(host_ARCH) -print-file-name=libm.so.6) --out $(PORT_OUT)/host/gen/stubs_x86.s --runtime $(host_RT_OBJS)
	@$(host_CC) $(host_ARCH) -c $(PORT_OUT)/host/gen/stubs_x86.s -o $@
$(host_PROGRAM): $(host_NSOBJS) $(PORT_OUT)/host/gen/tramp.o $(host_RT_OBJS) $(PORT_OUT)/host/gen/stubs.o $(host_SDK_LIBS)
	@$(host_CC) $(host_ARCH) -o $@ $(host_NSOBJS) $(PORT_OUT)/host/gen/tramp.o $(host_RT_OBJS) \
		$(PORT_OUT)/host/gen/stubs.o $(host_SDK_LIBS) -lm -ldl -lpthread $(PORT_OUT)/host/gen/psx_syms.ld $(host_LINK) \
		$(host_SCRATCH) -Wl,-Map,$(PORT_OUT)/host/ff8.map
	@echo "$@: the host program (run it with --disc, port/README.md)"

$(3ds_PSYZ)/stamp: FORCE
	@mkdir -p $(dir $@)
	@test -f $(PSYZ_SRC)/psyz/CMakeLists.txt || { echo "port/psyz is empty: git submodule update --init --checkout port/psyz" >&2; exit 1; }
	@test -f $(3ds_PSYZ)/CMakeCache.txt || DEVKITPRO=$(DEVKITPRO) cmake -S $(PSYZ_SRC)/psyz -B $(3ds_PSYZ) --log-level=WARNING \
		-DCMAKE_TOOLCHAIN_FILE=$(abspath $(PSYZ_SRC))/psyz/src/3ds/3ds.cmake $(PSYZ_CMAKE) $(3ds_PSYZ_FLAGS) > $(3ds_PSYZ).log 2>&1 || { cat $(3ds_PSYZ).log; exit 1; }
	@cmake --build $(3ds_PSYZ) --target psyz psyz_3ds_shader_bin -j8 >> $(3ds_PSYZ).log 2>&1 || { cat $(3ds_PSYZ).log; exit 1; }
	@for l in $(3ds_SDK_LIBS); do test $$l -ot $@ || { touch $@; break; }; done
$(3ds_SDK_LIBS): $(3ds_PSYZ)/stamp
	@:

$(PORT_OUT)/3ds/rt/%.o: port/runtime/%.c $(wildcard port/runtime/*.h port/runtime/3ds/*.h port/runtime/3ds/include/*.h) $(wildcard port/include/*.h) port/Makefile $(3ds_PSYZ)/stamp
	@mkdir -p $(dir $@)
	@$(3ds_CC) $(3ds_ARCH) $(3ds_RT_CFLAGS) $(RT_CFLAGS) $(PSYZ_CFLAGS) -c $< -o $@
$(PORT_OUT)/3ds/rt/sdk/%.o: port/sdk/%.c $(wildcard port/sdk/*.h port/runtime/*.h port/runtime/3ds/include/*.h) port/Makefile $(3ds_PSYZ)/stamp
	@mkdir -p $(dir $@)
	@$(3ds_CC) $(3ds_ARCH) $(3ds_RT_CFLAGS) $(RT_CFLAGS) $(PSYZ_CFLAGS) -c $< -o $@
$(PORT_OUT)/3ds/rt/spu/%.o: port/spu/%.c $(wildcard port/spu/*.h) port/Makefile
	@mkdir -p $(dir $@)
	@$(3ds_CC) $(3ds_ARCH) $(RT_CFLAGS) -DPORT_SPU_WORKER -c $< -o $@
$(PORT_OUT)/3ds/rt/sdk/layout_game.o: port/sdk/layout_game.c port/sdk/layout.h $(PORT_HDRS) $(wildcard port/include/*.h) port/Makefile
	@mkdir -p $(dir $@)
	@$(3ds_CC) $(3ds_ARCH) $(DECOMP_CFLAGS) -c $< -o $@
# The credits and licences: for the install page and the card, and in the program's own lines. The files are only written when they change.
$(PORT_OUT)/3ds/notices.txt: FORCE
	@$(PYTHON) port/tools/notices.py $@ --narrow $(PORT_OUT)/3ds/gen/notices.txt
$(PORT_OUT)/3ds/gen/notices.txt: $(PORT_OUT)/3ds/notices.txt
	@:
$(PORT_OUT)/3ds/rt/notices_text.o: $(PORT_OUT)/3ds/gen/notices.txt port/Makefile
	@mkdir -p $(dir $@)
	@printf '.section .rodata\n.global ctr_notices_text\nctr_notices_text: .incbin "$<"\n.byte 0\n' | $(3ds_CC) $(3ds_ARCH) -x assembler -c - -o $@
$(PORT_OUT)/3ds/gen/stubs.o: $(PORT_OUT)/3ds/program.txt $(3ds_RT_OBJS) $(3ds_SDK_LIBS) port/tools/gen_stubs.py port/tools/ff8link.py
	@$(PYTHON) port/tools/gen_stubs.py --arch arm --nm $(3ds_NM) --program-txt $< --linkinfo $(PORT_OUT)/3ds/gen/linkinfo.json \
		--libs $(3ds_LIBFILES) --out $(PORT_OUT)/3ds/gen/stubs_arm.s --runtime $(3ds_RT_OBJS)
	@$(3ds_CC) $(3ds_ARCH) -c $(PORT_OUT)/3ds/gen/stubs_arm.s -o $@
$(PORT_OUT)/3ds/ff8.elf: $(3ds_NSOBJS) $(PORT_OUT)/3ds/gen/tramp.o $(3ds_RT_OBJS) $(PORT_OUT)/3ds/gen/stubs.o $(3ds_SDK_LIBS)
	@$(3ds_CC) $(3ds_ARCH) -specs=3dsx.specs -o $@ $(3ds_NSOBJS) $(PORT_OUT)/3ds/gen/tramp.o $(3ds_RT_OBJS) \
		$(PORT_OUT)/3ds/gen/stubs.o $(3ds_SDK_LIBS) $(3ds_CTRU) $(PORT_OUT)/3ds/gen/psx_syms.ld $(3ds_LINK) $(3ds_WRAP) \
		-Wl,-Map,$(PORT_OUT)/3ds/ff8.map
$(PORT_OUT)/3ds/ff8.smdh: port/title/icon.png
	@mkdir -p $(dir $@)
	@$(DEVKITPRO)/tools/bin/smdhtool --create "ff8-3ds" "ff8-3ds" "the ff8-3ds project" $< $@
$(3ds_PROGRAM): $(PORT_OUT)/3ds/ff8.elf $(PORT_OUT)/3ds/ff8.smdh port/tools/check_3dsx.py port/tools/check_title.py port/title/title.rsf
	@$(DEVKITPRO)/tools/bin/3dsxtool $< $@.tmp --smdh=$(PORT_OUT)/3ds/ff8.smdh
	@$(PYTHON) port/tools/check_title.py $< port/title/title.rsf --objdump $(DEVKITARM)/bin/arm-none-eabi-objdump
	@$(PYTHON) port/tools/check_3dsx.py $@.tmp && mv $@.tmp $@
	@echo "$@: the 3DS program (copy it to the SD card with the disc and psxrel.bin, port/README.md)"

# port/boot/: the program for /boot.3dsx that takes a run up again after a restart (port/README.md).
3ds_BOOT := $(PORT_OUT)/3ds/boot.3dsx
$(3ds_BOOT): port/boot/boot.c port/runtime/3ds/loader.c port/runtime/3ds/ctr.h port/Makefile
	@mkdir -p $(dir $@)
	@$(3ds_CC) $(3ds_ARCH) $(3ds_RT_CFLAGS) -O2 -Wall -specs=3dsx.specs -o $(@:.3dsx=.elf) $(filter %.c,$^) -L$(DEVKITPRO)/libctru/lib -lctru -lm
	@$(DEVKITPRO)/tools/bin/3dsxtool $(@:.3dsx=.elf) $@
port-3ds: $(3ds_BOOT)

# The title for the HOME Menu: build/port/3ds/ff8.cia (port/README.md). It needs makerom (port/tools/setup_makerom.sh) and Pillow, so it isn't
# part of port-3ds.
MAKEROM ?= $(firstword $(shell command -v makerom) build/makerom/makerom)
3ds_CIA := $(PORT_OUT)/3ds/ff8.cia
$(PORT_OUT)/3ds/ff8.bnr: port/title/banner.png port/tools/make_banner.py port/tools/banner_model.py
	@mkdir -p $(dir $@)
	@$(PYTHON) port/tools/make_banner.py $@
$(3ds_CIA): $(PORT_OUT)/3ds/ff8.elf $(PORT_OUT)/3ds/ff8.smdh $(PORT_OUT)/3ds/ff8.bnr port/title/title.rsf
	@$(MAKEROM) -f cia -target t -o $@.tmp -elf $< -rsf port/title/title.rsf -icon $(PORT_OUT)/3ds/ff8.smdh -banner $(PORT_OUT)/3ds/ff8.bnr
	@mv $@.tmp $@
	@echo "$@: the title for the HOME Menu (install it with FBI)"
.PHONY: port-cia
port-cia: $(3ds_CIA)

port: port-host port-3ds
