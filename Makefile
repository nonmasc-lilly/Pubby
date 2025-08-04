
build/os.img: build/reserved.o.bin | build
	dd if=/dev/zero of=$@ bs=512 count=1024
	losetup -o512 /dev/loop0 $@
	mkfs.ext2 -b 1024 /dev/loop0 256
	dd if=$< of=$@ conv=notrunc bs=512 count=1024
	mount -text2 /dev/loop0 build/mnt
	ls -la build/mnt
	umount /dev/loop0
	losetup -d /dev/loop0

build/reserved.o.bin: build/mbr.o.bin build/boot.o.bin | build
	cat $^ > $@

build/mbr.o.bin: src/boot/mbr.asm | build
	fasm $< $@

build/boot.o.bin: src/boot/boot.asm | build
	fasm $< $@

build:
	mkdir -p $@
	mkdir -p $@/mnt

test: build/os.img FORCE
	qemu-system-i386 -drive file=$<,format=raw

clean: | build
	rm build/*.o.bin

FORCE:
