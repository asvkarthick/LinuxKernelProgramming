obj-m += simple_driver.o

# Absolute path to your compiled kernel source directory
KDIR := /home/karacademy/workspace/LinuxKernel/linux

all:
	make -C $(KDIR) M=$(PWD) modules

clean:
	make -C $(KDIR) M=$(PWD) clean
