obj-m += lockdep_assert_held.o

# Absolute path to your compiled kernel source directory
KDIR := /home/karacademy/workspace/LinuxKernel/linux

all:
	make -C $(KDIR) M=$(PWD) modules

clean:
	make -C $(KDIR) M=$(PWD) clean
