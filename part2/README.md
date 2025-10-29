make

sudo insmod ./my_timer.ko

sudo dmesg | tail -n 20
or
lsmod | grep my_timer

cat /proc/timer

sudo rmmod ./my_timer.ko

sudo dmesg | tail -n 20
