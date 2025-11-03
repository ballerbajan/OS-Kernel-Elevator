obj-m += src/elevator.o

all:
	# we are running kernel build enviroment
	# shell cmd is how we run shell cmds in make
	# -C change dir
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules

clean:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean
	