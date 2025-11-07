# Elevator

[Description]

## Group Members
- **Isiaq Allison**: ioa23@fsu.edu
- **George Cooper**: gcc21j@fsu.edu
- **Ann Nguyen**: an22a@fsu.edu
## Division of Labor

### Part 1: System Call Tracing
- **Assigned to**: Isiaq Allison

### Part 2: Timer Kernel Module
- **Assigned to**: Isiaq Allison

### Part 3a: Adding System Calls
- **Assigned to**: Isiaq Allison
- **Assigned to**: George Cooper

### Part 3b: Kernel Compilation
- **Assigned to**: Isiaq Allison
- **Assigned to**: George Cooper

### Part 3c: Threads
- **Assigned to**: George Cooper
- **Assigned to**: Ann Nguyen

### Part 3d: Linked List
- **Assigned to**: Isiaq Allison
- **Assigned to**: Ann Nguyen

### Part 3e: Mutexes
- **Assigned to**: Ann Nguyen

### Part 3f: Scheduling Algorithm
- **Assigned to**: Isiaq Allison

## File Listing
```
elevator/
├── Makefile
├── part1/
│   ├── bin/
│   ├── obj/
│   └── src/
│       ├── empty.c
│       └── part1.c
│   └── traces/
│       ├── empty.trace
│       └── part1.trace
│   └── Makefile
├── part2/
│   ├── src/
│       └── my_timer.c 
│   ├── Makefile
│   └── README.md
├── part3/
│   ├── src/
│       └── elevator.c
│   ├── tests/
│   ├── Makefile
│   └── sys_call.c
├── Makefile
└── README.md

```
# How to Compile & Execute

### Requirements
- **Compiler**:`gcc`

## Part 1

### Compilation
Navigate to part1
```bash
make
```
This will build the executable in part1/bin
### Execution
Done with just make, trace files in part1/traces

## Part 2

### Compilation
For a C/C++ example:
```bash
make
sudo insmod ./my_timer.ko
```
This will build the executable in part2
Then will install the module and make the proc file
### Execution
```bash
cat /proc/timer
```

## Part 3

### Compilation
For a C/C++ example:
```bash
make
```
This will build the executable in ...
### Execution
```bash
make run
```
This will run the program ...

## Development Log
Each member records their contributions here.

### [Member 1]

| Date       | Work Completed / Notes |
|------------|------------------------|
| YYYY-MM-DD | [Description of task]  |
| YYYY-MM-DD | [Description of task]  |
| YYYY-MM-DD | [Description of task]  |

### [Member 2]

| Date       | Work Completed / Notes |
|------------|------------------------|
| YYYY-MM-DD | [Description of task]  |
| YYYY-MM-DD | [Description of task]  |
| YYYY-MM-DD | [Description of task]  |


### [Member 3]

| Date       | Work Completed / Notes |
|------------|------------------------|
| YYYY-MM-DD | [Description of task]  |
| YYYY-MM-DD | [Description of task]  |
| YYYY-MM-DD | [Description of task]  |


## Meetings
Document in-person meetings, their purpose, and what was discussed.

| Date       | Attendees            | Topics Discussed | Outcomes / Decisions |
|------------|----------------------|------------------|-----------------------|
| YYYY-MM-DD | [Names]              | [Agenda items]   | [Actions/Next steps]  |
| YYYY-MM-DD | [Names]              | [Agenda items]   | [Actions/Next steps]  |
| YYYY-MM-DD | [Names]              | [Agenda items]   | [Actions/Next steps]  |



## Bugs
- **Bug 1**: This is bug 1.
- **Bug 2**: This is bug 2.
- **Bug 3**: This is bug 3.

## Considerations
