obj-m += sysfs-notify.o

# Absolute path to your compiled kernel source directory
KDIR := /home/karacademy/workspace/LinuxKernel/linux

all:
	make -C $(KDIR) M=$(PWD) modules
	gcc -static sysfs-client.c -o sysfs-client

clean:
	make -C $(KDIR) M=$(PWD) clean
