**These are my notes on virtual memory / address space, the in memory layout of a process and the memory API we use to allocate memory all in one.**
```table-of-contents
```

**Sources:**
- https://pages.cs.wisc.edu/~remzi/OSTEP/dialogue-vm.pdf
- https://research.cs.wisc.edu/wind/OSTEP/vm-intro.pdf
- https://wiki.osdev.org/Stack (for the stack diagram)
- https://beej.us/guide/bgc/html/

# todo hw
- [x] read https://pages.cs.wisc.edu/~remzi/OSTEP/vm-api.pdf
- [ ] finish the notes and clean up; send to Discord chat (major milestone)
	- [ ] merge this note with the in memory layout of a process note by adding it to Chapter 2
	- [ ] finish the chapters after heap explained and get it to a comprehensible state.
- [ ] Resume with Beej  and implementation
- [ ] read chapter 15 16 17 18 OSTEP 
- [ ] do hw for ch 13 and 14 
- [ ] Beej reading 
	- skim: 13-16; 19
	- read: chapter 9 10 11 12, 17 18, 20, 21, 22, 23, 25  
	

## end game shit / post article
- [ ] read chapter 19 and 20 later to understand TLB if needed
- [ ] read chapter 23 and 24 for the final context and maybe handwave 21 22 

# Address space & Virtual Memory

users ruined OS dev's lives because they wanted **reliable** **easy to use** and **easy to write programs on** operating systems.

at first, a program really just took all of memory, alongside the kernel code. The OS code was just a lib with a bunch of functions in OS memory.

- first came multiprogramming, which switched from one process to another when the user needed to do some **I/O**
- then came the era of time sharing, where multiple programs lived in memory at once, each with their own stack, code data, and etc. (diagram below)

![[Pasted image 20261124180427.png|339]]

- the **address space** is the name of the abstraction that the OS provides to abstract away physical memory from processes.
![[Pasted image 20261124180437.png|346]]

The diagram above shows a simplified example of a processes address space, which we'll get into later.

> THE CRUX: HOW TO VIRTUALIZE MEMORY
> How can the OS build this abstraction of a private, potentially large 
> address space for multiple running processes (all sharing memory) on
> top of a single, physical memory?

The answer to this is virtualization, where each process gets its own memory address space which it believes is the physical memory addresses! but it's actually not. The hardware and OS provide the necessary abstraction and mapping from virtual to physical memory addresses to facilitate this illusion.

**three goals of virtualization:**

- protection (to protect the memory addresses of the processes running on the OS and the OS itself from being overwritten)
- transparency (for the programs to believe that they are really working with physical memory and not something virtualized)
- efficiency: to make sure that the memory footprint of virtualization is low and the time sharing does not block processes for too long.

# In Memory layout of a Process & the Memory API

![[Pasted image 20261129012541.png|341]]
This diagram is a good example of the in memory layout of a program.


## Stack explained
![[Pasted image 20261124184319.png|409]] (simple diagram)

Anytime you call a function, it gets added to the stack as a "frame", anytime the function finishes, it gets popped off the stack along with it's local variables. The return value is kept in the stack so that it's result may be used by it's caller.

## Heap explained (memory api OSTEP)
https://pages.cs.wisc.edu/~remzi/OSTEP/vm-api.pdf
- The heap is used for dynamic memory allocation (stuff which's size cannot be predicted at compile time). Think creating a dynamic array or list in an object oriented language.
- memory allocated with `malloc`  stays in memory even if the function executes and finishes, it only goes away once we call `free`
- `sizeof()` is an `operator`. Not a function call. Because it does not run at runtime.
- its larger in size than the stack
- a **memory leak**  is when memory is allocated but not free'd. a **dangling pointer** on the other hand is a pointer to a chunk of memory which has been free'd!
- each thread has its own stack but the heap is shared between threads 
![[Pasted image 20261124190331.png]]
source: https://towardsdev.com/understanding-stack-and-heap-memory-a96e90f9c982 (this guy )

> TIP: IT COMPILED OR IT RAN != IT IS CORRECT
> Just because a program compiled(!) or even ran once or many times correctly does not mean the program is correct. Many events may have conspired to get you to a point where you believe it works, but then something changes and it stops. A common student reaction is to say (or yell) “But it worked before!” and then blame the compiler, operating system, hardware, or even (dare we say it) the professor. But the problem is usually right where you think it would be, in your code. Get to work and debug it before you blame those other components.

## implementation / application: /proc, brk / sbrk, mmap. 
https://pages.cs.wisc.edu/~remzi/OSTEP/vm-api.pdf and independent research
- `/proc/<pid>/maps` exposes the memory mappings of a running process, including the address ranges and permissions. it shows memory with the tags [heap] and [stack] etc.


###  The C spec is abstracted away from the compiler / OS specific implementation
**In C:**
	- Automatic storage duration: the lifetime is tied to its scope (if statement function etc. )
	- Allocated storage duration: the lifetime continues until you call free() or [smth else that frees the memory](https://en.cppreference.com/c/memory)
	
This says nothing about which OS specific process memory region the variables should be stored (heap stack etc.), just kind of which scope it belongs to in the program. The language's spec is deliberately decoupled from the underlying operating system! The specifics are left for the compiler.

### On brk() and sbrk() for resizing the heap
`brk` is where the heap ends. if you move the ptr up then that means you get more heap memory, if you move it down that mean you shrink the heap.

Interestingly on old unix systems there was no heap. There was only the "data segment" which was the combined .bss and .data segments. That is why the man pages for [sbrk and brk state that it sets the pointer for the end of the data segment.](https://man7.org/linux/man-pages/man2/brk.2.html#:~:text=brk()%20and%20sbrk,break%20deallocates%0A%20%20%20%20%20%20%20memory.)

`mmap` is more interesting. it might map the memory into a physical file or into an anomymous memory mapping, which might not be in the heap. These have no names when calling `/proc/<pid>/maps`. And are also why some objects allocated by `malloc` might not appear in the heap!
![[Pasted image 20261124201657.png|525]]

 [sbrk() and brk() are deprecated btw](https://en.wikipedia.org/wiki/Sbrk#:~:text=POSIX%20library.-,Description,%5D%20They%20were%20removed%20in%20POSIX.1%2D2001.%5B6%5D,-Function%20signatures%20and). mmap() is more commonly used for large memory allocations.

**Your allocator allocates to memory in 2 ways:**
- `brk()` / `sbrk()`  expands the process's traditional heap.
- `mmap()`  creates a memory mapping, often anonymous, outside the traditional `[heap]` region.
##  Putting it all together / Demo

Every memory address you see while executing a user space program is virtual memory. None of those addresses refer raw-ly to physical memory.

Run this code to see some of the memory addresses your functions / variables in stack / heap are located in in virtual memory. ([example](https://github.com/remzi-arpacidusseau/ostep-code/tree/master/vm-intro) taken straight from OSTEP ch13. pg. 9)
```c
#include <stdio.h>
#include <stdlib.h>
int main(int argc, char *argv[]) {
    printf("location of code : %p\n", main);
    printf("location of heap : %p\n", malloc(100e6));
    int x = 3;
    printf("location of stack: %p\n", &x);
    return x;
}

```

output on my machine:
```output
location of code : 0x57e2ff3a8159
location of heap : 0x7980ee2a1010
location of stack: 0x7fff7265c464
```


