#include <linux/init.h>
#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/string.h>
#include <linux/list.h>
#include <linux/kthread.h>
#include <linux/sched.h>
#include <linux/delay.h>
#include <linux/mutex.h>

MODULE_LICENSE("GPL");
// MODULE_AUTHOR("cop4610t");
MODULE_DESCRIPTION("Example of kernel module proc file for elevator");

#define ENTRY_NAME "elevator" // for creating procfile, the name
#define PERMS 0644 // its perms
#define PARENT NULL // its parents

#define MAX_PETS 5
#define MAX_WEIGHT 50
#define MAX_FLOORS 5
static int pets_serviced = 0; 

//int runElevator(void); // testing compilation
int runElevator(void *data);
int handleFloor(int);
void reCalcWeight(void);
int isBuildingEmpty(void);
int findNextFloor(void);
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

enum elevatorState {
    OFFLINE,
    IDLE,
    LOADING,
    UP,
    DOWN,
};

// INIT_LIST_HEAD(&head)
// list_add_tail(&node, &list) to add pet to list
struct elevator{
    // OFFLINE: when the module is installed but the elevator isn't running (initial state)
    // IDLE: elevator is stopped on a floor because there are no more pets to service
    // LOADING: elevator is stopped on a floor to load and unload pets
    // UP: elevator is moving from a lower floor to a higher floor
    // DOWN: elevator is moving from a higher floor to a lower floor
    enum elevatorState state;     // not sure if fields can be initialized in a struct definition in C - AN
    // enum elevatorState prevMoveState; // holds the last movement state to preform scan
    int currFloor; // 1 - 5
    int currLoad; // max pets is 5
    int currWeight; // max weight is 50lbs
    struct list_head petsInElevator; // linked list of pets
};

// one elevator global
static struct elevator *elevator;       // needs mutex?

struct pet{
    // 0. Chihuahua: 3 lbs
    // 1. Pug: 14 lbs
    // 2. Pughuahua: 10 lbs
    // 3. Dachshund: 16 lbs
    int type;
    int weight;
    int start;
    int dest;
    struct list_head node;
};

struct floor{
    struct list_head petsOnFloor; // list of pets on floor
};

static struct floor floors[MAX_FLOORS]; // simulates our building; requests add to here

// Each kernel thread is expected to handle a distinct responsibility within the elevator system
// e.g. processing requests (issue_request), controlling the elevator movement (runElevator), or handling stop operations (stop_elevator).
//static struct task_struct *elevator_thread; // thread for controlling elevator
struct elevator_thread {
    struct task_struct *kthread;
    struct mutex lock;
};
static struct elevator_thread elevatorThread;


// syscall function for start elevator
int start_elevator(void) {
    if (elevator) 
        return 1; // elevator exists
    
    elevator = kmalloc(sizeof(*elevator), GFP_KERNEL);
    if (!elevator)
        return -ENOMEM;

    elevator->currFloor = 1;
    elevator->currLoad = 0;
    elevator->currWeight = 0;
    elevator->state = IDLE;
    INIT_LIST_HEAD(&elevator->petsInElevator);

    int i;
    for (i = 0; i < MAX_FLOORS; i++) {
        INIT_LIST_HEAD(&floors[i].petsOnFloor);
    }

    //runElevator();
    // run elevator as a kthread
    mutex_init(&elevatorThread.lock);
    elevatorThread.kthread = kthread_run(runElevator, NULL, "elevator_thread");

    if (IS_ERR(elevatorThread.kthread)) {
        kfree(elevator);
        elevator = NULL;
        return -ENOMEM;
    }

	//printk(KERN_NOTICE "elevator started");
    return 0;
}

// syscall function for issue request
// should call a worker that handles the request in a thread
int issue_request(int start_floor, int destination_floor, int type) {
    printk(KERN_INFO "elevator: got syscall params: %d %d %d\n", start_floor, destination_floor, type);
    if (!elevator) {
        printk(KERN_INFO "elevator: elevator NULL!\n");
        return -1;
    }
    struct pet *p;

    // return 1 if request is invalid (out of range or invalid type)
    if (start_floor < 1 || start_floor > MAX_FLOORS ||
        destination_floor > MAX_FLOORS || destination_floor < 1) {
            return 1;
        }

    p = kmalloc(sizeof(*p), GFP_KERNEL);

    if (!elevator || elevator->state == OFFLINE) {
        kfree(p);
        return 1;
    }

    p->start = start_floor;
    p->dest = destination_floor;
    p->type = type;
    INIT_LIST_HEAD(&p->node);

    switch (type){
        case 0: // Chihuahua
            p->weight = 3;
            break;
        case 1: // Pug
            p->weight = 14;
            break;
        case 2: // Pughuahua
            p->weight = 10;
            break;
        case 3: // Dachshund
            p->weight = 16;
            break;
        default:
            kfree(p);
            return 1;
            break;
    }

    mutex_lock(&elevatorThread.lock); // acquire lock

    // add request to pets on floor queue
    list_add_tail(&p->node, &floors[start_floor-1].petsOnFloor);
    
    mutex_unlock(&elevatorThread.lock); // release lock

    return 0;
}

// syscall function for stop elevator
int stop_elevator(void) {
    // we need to check to see if there are pets on the elevator and let them off

    // set state to OFFLINE
    mutex_lock(&elevatorThread.lock);
    elevator->state = OFFLINE;
    mutex_unlock(&elevatorThread.lock);
    
    if (elevatorThread.kthread) {
        kthread_stop(elevatorThread.kthread);
        elevatorThread.kthread = NULL;
    }

    // free pets on floors and elevator
    mutex_lock(&elevatorThread.lock); // acquire lock

    // free pets on floors
    struct pet *p, *tmp;
    int i = 0;
    for (i = 0; i < MAX_FLOORS; i++) {
        list_for_each_entry_safe(p, tmp, &floors[i].petsOnFloor, node) {
            list_del(&p->node);  // remove from the list
            kfree(p);            // free the memory
        }
    }

    list_for_each_entry_safe(p, tmp, &elevator->petsInElevator, node) {
        list_del(&p->node);
        kfree(p);
    }

    mutex_unlock(&elevatorThread.lock); // release lock

    // free elevator
    kfree(elevator);
    elevator = NULL;

    return 0;
}

// runs elevator; here we will implement the logic of the elevator
// care for locking while sleeping
//int runElevator(void){ // testing complilation
int runElevator(void * data){
    while(!kthread_should_stop()){
        int targetFloor;
        bool unlocked = false; // keep track of lock state to avoid unlocking twice
        // this assumes the floor array is being edited outside of this run function
        // ie another thread entirely, so likely we are just gonna read it here

        // acquire lock before changing global states
        if (mutex_lock_interruptible(&elevatorThread.lock)) {
            continue;
        }
        if (!elevator) {
            mutex_unlock(&elevatorThread.lock);
            unlocked = true;

            ssleep(1);
            continue;
        }

        // we go next
        if (elevator->state == OFFLINE){
            mutex_unlock(&elevatorThread.lock);
            unlocked = true;

            ssleep(1); // dont burn my cpu plz
            continue;
        }

        // if elevator empty and all floors empty
        if (isBuildingEmpty()) {
            elevator->state = IDLE;
            mutex_unlock(&elevatorThread.lock);
            ssleep(1); // dont burn my cpu plz
            continue; // go next
        }

        switch (elevator->state){
            case IDLE:
                targetFloor = findNextFloor();
                if (targetFloor > elevator->currFloor){
                    elevator->state = UP; 
                }else if(targetFloor < elevator->currFloor){
                    elevator->state = DOWN;
                }else{
                    elevator->state = LOADING;
                }

                break;
            case LOADING:
                if (handleFloor(elevator->currFloor)) { // if we did a load on/off
                    mutex_unlock(&elevatorThread.lock);
                    unlocked = true;
                    ssleep(1); // fake 1 sec load // then sleep
                }
                if (!unlocked) {
                    // simply determine elevator state if still locked
                }
                else {
                    // otherwise, reacquire lock before proceeding
                    if (mutex_lock_interruptible(&elevatorThread.lock))
                        continue;
                }
                targetFloor = findNextFloor();
                if (targetFloor > elevator->currFloor){
                    elevator->state = UP; 
                }else if(targetFloor < elevator->currFloor){
                    elevator->state = DOWN;
                }else{
                    elevator->state = LOADING;
                }
                break;
            case UP:
                mutex_unlock(&elevatorThread.lock);
                unlocked = true;
                ssleep(2); // fake 2 sec move
                if (mutex_lock_interruptible(&elevatorThread.lock))
                    continue;
                elevator->currFloor++;
                elevator->state = LOADING;
                break;
            case DOWN:
                mutex_unlock(&elevatorThread.lock);
                unlocked = true;
                ssleep(2); // fake 2 sec move
                if (mutex_lock_interruptible(&elevatorThread.lock))
                    continue;
                elevator->currFloor--;
                elevator->state = LOADING;
                break;
            case OFFLINE:
                // nothing for now
                break;
        } // end of switch
        if (!unlocked){
            mutex_unlock(&elevatorThread.lock);
        }
    } // end of while loop
    return 0;
}

// handles movement of pets between elevator and floor
// should lock before running function
// and another before handling the array of floors
// returns false if nothing was loaded, true if something was
int handleFloor(int floor) {
    int ifLoad = 0;
    struct pet *p, *tmp;

    // unload pets whose dest == floor
    // they just disappear
    list_for_each_entry_safe(p, tmp, &elevator->petsInElevator, node) {
        if (p->dest == floor) {
            list_del(&p->node);
            kfree(p);
            elevator->currLoad--;
            ifLoad++;
            pets_serviced++;
        }
    }
    
    reCalcWeight();

    // load pets waiting on this floor
    list_for_each_entry_safe(p, tmp, &floors[floor-1].petsOnFloor, node) {
        // check if the currWeight + pet is not > Max and if currLoad + 1 is less than or eq to Max
        if (!(elevator->currWeight + p->weight > MAX_WEIGHT) && (elevator->currLoad+1 <= MAX_PETS)){
            list_del(&p->node);
            list_add_tail(&p->node, &elevator->petsInElevator);
            // update weight in loop
            elevator->currWeight += p->weight;
            // update load
            elevator->currLoad++;
            ifLoad++;
        }
    }
    return ifLoad;
}

void reCalcWeight(void){
    struct pet *p;
    elevator->currWeight = 0;
    // update weight of the elevator, do not add any pet that will exceed max weight
    list_for_each_entry(p, &elevator->petsInElevator, node){
        elevator->currWeight += p->weight;
    }
}

// checks to see if the whole building is empty
// this way we can go idle
int isBuildingEmpty(void){
    int i;
    // struct pet *p;

    if(!list_empty(&elevator->petsInElevator)) // check the elevator
        return 0;
    
    for (i = 0; i< MAX_FLOORS; i++){
        if (!list_empty(&floors[i].petsOnFloor)) // check each floor
            return 0;
    }
     
    return 1;
}

// elevator will service what is has first
// ie it will return the dest floor of the first
// pet in the list
// if there are no pets go to the first floor that has pets
int findNextFloor(void){
    // struct pet *p;
    if (!list_empty(&elevator->petsInElevator)){
        // get dest of first
        return list_first_entry(&elevator->petsInElevator, struct pet, node)->dest;
    }else{
        int i;
        for (i = 0; i < MAX_FLOORS; i++){
            if (!list_empty(&floors[i].petsOnFloor)){
                return i+1;
            }
        }
    }
    return elevator->currFloor; // default
}

static struct proc_dir_entry* elevator_entry;

static ssize_t elevator_read(struct file *file, char __user *ubuf, size_t count, loff_t *ppos)
{
    char buf[1000];
    int len = 0;

    mutex_lock(&elevatorThread.lock); // acquire lock to prevent values from changing

    // check if elevator is offline
    if (!elevator) {
        len = sprintf(buf, "Elevator state: OFFLINE\n");
        mutex_unlock(&elevatorThread.lock);
        return simple_read_from_buffer(ubuf, count, ppos, buf, len);
    }

    len += sprintf(buf, "Elevator state: %d\n", elevator->state);
    len += sprintf(buf + len, "Current floor: %d\n", elevator->currFloor);
    len += sprintf(buf + len, "Current load: %d\n", elevator->currLoad);

    len += sprintf(buf + len, "Elevator status: ");
    if(list_empty(&elevator->petsInElevator)){
        len += sprintf(buf + len, "No pets in elevator\n");
    }
    else{
        struct pet *p;
        char typeChar;

        list_for_each_entry(p, &elevator->petsInElevator, node){
            switch (p->type){
                case 0: typeChar = 'C'; break;
                case 1: typeChar = 'P'; break;
                case 2: typeChar = 'H'; break;
                case 3: typeChar = 'D'; break;
                default: typeChar = '?'; break;
            }
            len += sprintf(buf + len, "%c%d ", typeChar, p->dest);
        }
        len += sprintf(buf + len, "\n");
    }
    
    int total_pets = 0;
    int total_waiting = 0;
    struct pet *p;
    int i;

    for(i = MAX_FLOORS - 1; i >= 0; i--){
        int pets_on_floor = 0;
        // Current floor marked with '*'
        if(elevator->currFloor == i + 1){
            len += sprintf(buf + len, "[*] Floor %d: ", i + 1);
        }
        else{
            len += sprintf(buf + len, "[ ] Floor %d: ", i + 1);
        }

        if(list_empty(&floors[i].petsOnFloor)){
            len += sprintf(buf + len, "0\n");
            continue;
        }
        //Count pets on each floor
        list_for_each_entry(p, &floors[i].petsOnFloor, node){
            pets_on_floor++;
        }
        total_waiting += pets_on_floor;
        len += sprintf(buf + len, "%d ", pets_on_floor);

        list_for_each_entry(p, &floors[i].petsOnFloor, node){
            char typeChar;
            switch (p->type){
                case 0: typeChar = 'C'; break;
                case 1: typeChar = 'P'; break;
                case 2: typeChar = 'H'; break;
                case 3: typeChar = 'D'; break;
                default: typeChar = '?'; break;
            }
            len += sprintf(buf + len, "%c%d ", typeChar, p->dest);
            total_pets++;
        }
        len += sprintf(buf + len, "\n");
    }

    len += sprintf(buf + len, "Number of pets: %d\n", total_pets);
    len += sprintf(buf + len, "Number of pets waiting: %d\n", total_waiting);
    len += sprintf(buf + len, "Number of pets serviced: %d\n", pets_serviced);

    mutex_unlock(&elevatorThread.lock); // release lock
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

    printk(KERN_ALERT "STUB_start_elevator = %p\n", STUB_start_elevator);
    printk(KERN_ALERT "STUB_issue_request = %p\n", STUB_issue_request);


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
