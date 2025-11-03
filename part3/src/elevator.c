#include <linux/init.h>
#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/string.h>


MODULE_LICENSE("GPL");
// MODULE_AUTHOR("cop4610t");
// MODULE_DESCRIPTION("Example of kernel module proc file for elevator");

#define ENTRY_NAME "elevator" // for creating procfile, the name
#define PERMS 0644 // its perms
#define PARENT NULL // its parents

struct elevator{
    char state[10000];
    int currFloor;
    int currLoad;
};

// one elevator global
static struct elevator *elevator;

// declaring the syscall functions
int start_elevator(void);                                                           // starts the elevator to pick up and drop off passengers
int issue_request(int start_floor, int destination_floor, int type);                // add passengers requests to specific floors
int stop_elevator(void); 

// bringing in the "actual" syscalls
// note that these stubs were defined within the
// syscalls.c file which is compiled within the kernel
extern int (*STUB_start_elevator)(void);
extern int (*STUB_issue_request)(int,int,int);
extern int (*STUB_stop_elevator)(void);

// syscall function for start elevator
int start_elevator(void) {
    if (elevator) 
        return 1; // elevator elxists
    elevator = kmalloc(sizeof(*elevator), GFP_KERNEL);
    elevator->currFloor = 1;
    elevator->currLoad = 0;
    strcpy(elevator->state, "IDLE");
    return 0;
}

// syscall function for issue request
int issue_request(int start_floor, int destination_floor, int type) {
    return 0;
}

// syscall function for stop elevator
int stop_elevator(void) {
    return 0;
}

static struct proc_dir_entry* elevator_entry;

static ssize_t elevator_read(struct file *file, char __user *ubuf, size_t count, loff_t *ppos)
{
    char buf[1000];
    int len = 0;

    len = sprintf(buf, "Elevator state: \n");
    len += sprintf(buf + len, "Current floor: \n");
    len += sprintf(buf + len, "Current load: \n");
    len += sprintf(buf + len, "Elevator status: \n");
    // you can finish the rest.

    return simple_read_from_buffer(ubuf, count, ppos, buf, len); // better than copy_from_user
}

static const struct proc_ops elevator_fops = {
    .proc_read = elevator_read,
};

static int __init elevator_init(void)
{
    // setting the syscalls to the functions
    // when we syscall() it will run these functions
    // we declare
    STUB_start_elevator = start_elevator;
	STUB_issue_request = issue_request;
	STUB_stop_elevator = stop_elevator;

    // create the procfile and assign it a name
    elevator_entry = proc_create(ENTRY_NAME, PERMS, PARENT, &elevator_fops);
    if (!elevator_entry) {
        return -ENOMEM;
    }
    return 0;
}

static void __exit elevator_exit(void)
{
    STUB_start_elevator = NULL;
	STUB_issue_request = NULL;
	STUB_stop_elevator = NULL;

    proc_remove(elevator_entry);
}

module_init(elevator_init);
module_exit(elevator_exit);