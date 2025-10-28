#include <linux/linkage.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/syscalls.h>

// sys calls
int (*STUB_start_elevator)(void) = NULL;
int (*STUB_issue_request)(int, int, int) = NULL;
int (*STUB_stop_elevator)(void) = NULL;
EXPORT_SYMBOL(sys_start_elevator);
EXPORT_SYMBOL(sys_issue_request);
EXPORT_SYMBOL(sys_stop_elevator);

//sys call wrappers

SYSCALL_DEFINE0(start_elevator){
	printk(KERN_NOTICE "Inside SYSCALL_DEFINE0 block. %s", sys_start_elevator);
	if(STUB_start_elevator != NULL){
		return STUB_start_elevator();
	}
	else{
		return -ENOSYS;
	}
}

SYSCALL_DEFINE3(issue_request, int, start, int, dest, int, type){
	printk(KERN_NOTICE "Inside SYSCALL_DEFINE2 block. %s", sys_issue_request);
	if(STUB_issue_request != NULL){
		return STUB_issue_request(start, dest, type);
	}
	else{
		return -ENOSYS;
	}
}

SYSCALL_DEFINE3(issue_request, int, start, int, dest, int, type){
	printk(KERN_NOTICE "Inside SYSCALL_DEFINE2 block. %s", sys_issue_request);
	if(STUB_issue_request != NULL){
		return STUB_issue_request(start, dest, type);
	}
	else{
		return -ENOSYS;
	}

}

SYSCALL_DEFINE0(stop_elevator){
	printk(KERN_NOTICE "Inside SYSCALL_DEFINE0 block. %s", sys_stop_elevator);
        if(STUB_stop_elevator != NULL){
                return STUB_stop_elevator();
        }
        else{
                return -ENOSYS;
        }

}
