#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/ktime.h>
#include <linux/timekeeping.h>
#include <linux/seq_file.h> // allows us to print from kernel space

#define PROC_NAME "timer" 

static int counter = 0;
static long long int currentTimeS;
static long long int currentTimeNS;
static long long int previousTimeS;
static long long int previousTimeNS;

static int timerOpen(struct inode*, struct file*);

static const struct proc_ops my_timer_fops = {
    .proc_open = timerOpen, // runs the function when you cat /proc/filename
    .proc_read = seq_read,
    .proc_lseek = seq_lseek,
    .proc_release = single_release // what runs on exit
};

// must explicitly declare no peram with void
static int __init timerInit(void){
    // create proc file in root -> proc
    // uses our file operations table
    proc_create(PROC_NAME,0,NULL,&my_timer_fops);
    // printk(KERN_INFO "hello_mod: loaded\n");
    return 0;
}

static void __exit timerExit(void){
    remove_proc_entry(PROC_NAME, NULL);
    // printk(KERN_INFO "hello_mod: unloaded\n");
}

static int showTimer(struct seq_file *m, void *v){
    struct timespec64 ts;
    ktime_get_real_ts64(&ts);
    currentTimeS = ts.tv_sec; // in sec
    currentTimeNS = ts.tv_nsec; // in nano sec
    long long int totalNS = currentTimeS * 1000000000LL + currentTimeNS; // total NS for subtraction
    long long int elapsedNS;
    if (counter > 0){
        elapsedNS = totalNS - (previousTimeS * 1000000000LL + previousTimeNS);
    }
    seq_printf(m, "current time: %lld.%09lld\n", (long long int)currentTimeS, (long long int)currentTimeNS);
    if (counter > 0){
        seq_printf(m, "elapsed time: %lld.%09lld\n", elapsedNS / 1000000000LL, elapsedNS % 1000000000LL);
    }
    previousTimeS = currentTimeS;
    previousTimeNS = currentTimeNS; // set previous time
    counter++;
    return 0;
}

// file is the FD and inode is the FD's metadata
static int timerOpen(struct inode *inode, struct file *file){
    return single_open(file, showTimer, NULL);
}

module_init(timerInit);
module_exit(timerExit);
MODULE_LICENSE("GPL");