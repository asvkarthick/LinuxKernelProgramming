obj-m += kmem-cache-procfs.o

# Absolute path to your compiled kernel source directory
KDIR := /home/karacademy/workspace/LinuxKernel/linux

all:
	make -C $(KDIR) M=$(PWD) modules
	gcc -static kmem-cache-user.c -o kmem-cache-user

clean:
	make -C $(KDIR) M=$(PWD) clean
