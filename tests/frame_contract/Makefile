# Frame contract, savestate determinism, input-across-load, PCG-8100 sound,
# disk insertion, disk set, ROM lookup and tape loading test, run by hand:
#   make check
# Builds the core, then links the test against the core's own objects.
# Works on Linux and MSYS2 MINGW64.

CORE_DIR  := ../..
CC        ?= cc
CXX       ?= c++
CFLAGS    ?= -O2
CFLAGS    += -std=c89 -Wall -I$(CORE_DIR)/src/LIBRETRO/libretro-common/include
CORE_OBJS  = $(addprefix $(CORE_DIR)/,$(shell $(MAKE) -s --no-print-directory -C $(CORE_DIR) print-objects))

ifeq ($(OS),Windows_NT)
EXE := .exe
endif

TEST := frame_contract$(EXE)

all: $(TEST)

core: FORCE
	$(MAKE) -C $(CORE_DIR)

frame_contract.o: frame_contract.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(TEST): frame_contract.o core
	$(CXX) -o $@ frame_contract.o $(CORE_OBJS) -Wl,--wrap=sound_frame_update -Wl,--wrap=retro_disks_start -Wl,--wrap=retro_disks_cycle -Wl,--wrap=retro_disks_set -Wl,--wrap=get_drive_ready $(LDFLAGS) -lm

check: $(TEST)
	./$(TEST) boot
	./$(TEST) main
	./$(TEST) dual
	./$(TEST) input
	./$(TEST) pcg
	head -c 348848 /dev/zero > frame_contract_disk.d88
	./$(TEST) disk frame_contract_disk.d88
	cp frame_contract_disk.d88 frame_contract_disk
	./$(TEST) disk frame_contract_disk
	{ head -c 28 /dev/zero; printf '\260\122\005\000'; head -c 348816 /dev/zero; } > frame_contract_disk_set.d88
	rm -f frame_contract_disk.d88 frame_contract_disk
	cp frame_contract_disk_set.d88 "fc set (Disk A).d88"
	cp frame_contract_disk_set.d88 "fc set (Disk B).d88"
	cp frame_contract_disk_set.d88 "fc set (Disk C).d88"
	./$(TEST) diskset "./fc set (Disk A).d88" "fc set (Disk B).d88"
	cp frame_contract_disk_set.d88 "fc two (Disk 1 of 2).d88"
	cp frame_contract_disk_set.d88 "fc two (Disk 2 of 2).d88"
	./$(TEST) diskset "./fc two (Disk 1 of 2).d88" "fc two (Disk 2 of 2).d88"
	cp frame_contract_disk_set.d88 "fc one (Disk 1).d88"
	./$(TEST) diskset "./fc one (Disk 1).d88" -
	./$(TEST) diskset "./fc set (Disk B).d88" -
	cp frame_contract_disk_set.d88 "fc tag (Disk 1 of 2)(Program).d88"
	cp frame_contract_disk_set.d88 "fc tag (Disk 2 of 2)(Data)[a].d88"
	cp frame_contract_disk_set.d88 "fc tag (Disk 2 of 2)(Data).D88"
	cp frame_contract_disk_set.d88 "fc tag (Disk 2 of 2)(Data).txt"
	cp frame_contract_disk_set.d88 "fc tag (Disk 2 of 3)(Aaa).d88"
	./$(TEST) diskset "./fc tag (Disk 1 of 2)(Program).d88" "fc tag (Disk 2 of 2)(Data).D88"
	./$(TEST) diskset "$(CURDIR)/fc tag (Disk 1 of 2)(Program).d88" "fc tag (Disk 2 of 2)(Data).D88"
	cp frame_contract_disk_set.d88 "fc abc (Disk A)(Boot).d88"
	cp frame_contract_disk_set.d88 "fc abc (Disk B)(Scenario).d88"
	cp frame_contract_disk_set.d88 "fc abc (Disk BB).d88"
	./$(TEST) diskset "./fc abc (Disk A)(Boot).d88" "fc abc (Disk B)(Scenario).d88"
	cp frame_contract_disk_set.d88 "fc lone (Disk 1 of 2)(Program).d88"
	cp frame_contract_disk_set.d88 "fc lone (Disk 2 of 3)(Data).d88"
	./$(TEST) diskset "./fc lone (Disk 1 of 2)(Program).d88" -
	printf '# set\r\nfc set (Disk A).d88\r\n\r\nfc missing.d88\n%s/fc set (Disk B).d88\nfc set (Disk C).d88\n' "$(CURDIR)" > fc.m3u
	./$(TEST) diskset "./fc.m3u" "fc set (Disk B).d88"
	./$(TEST) diskset "./$$(printf 'p%.0s/' $$(seq 600))fc set (Disk A).d88" -
	rm -f frame_contract_disk_set.d88 "fc set (Disk "?").d88" "fc two (Disk "?" of 2).d88" "fc one (Disk 1).d88" fc.m3u fc*.srm "fc tag ("* "fc abc ("* "fc lone ("*
	rm -rf fc_rom && mkdir -p fc_rom/assets fc_rom/system/quasi88
	head -c 32768 /dev/zero | tr '\000' '\252' > fc_rom/assets/N88.ROM
	head -c 32768 /dev/zero | tr '\000' '\273' > fc_rom/system/quasi88/n88.rom
	head -c 32768 /dev/zero | tr '\000' '\314' > fc_rom/system/N88.ROM
	mkdir fc_rom/system/quasi88/N88.ROM
	FC_ASSETS_DIR=fc_rom/assets FC_SYSTEM_DIR=fc_rom/system ./$(TEST) rom aa
	rm fc_rom/assets/N88.ROM
	FC_ASSETS_DIR=fc_rom/assets FC_SYSTEM_DIR=fc_rom/system ./$(TEST) rom cc
	rm fc_rom/system/N88.ROM
	FC_ASSETS_DIR=fc_rom/assets FC_SYSTEM_DIR=fc_rom/system ./$(TEST) rom bb
	rm -rf fc_rom
	head -c 8192 /dev/zero > frame_contract_tape.cmt
	./$(TEST) tape frame_contract_tape.cmt
	rm -f frame_contract_tape.cmt

clean:
	rm -f frame_contract.o $(TEST)

FORCE:

.PHONY: all core check clean FORCE
