**ostep reading**

# address space

**sources:**

- https://pages.cs.wisc.edu/~remzi/OSTEP/dialogue-vm.pdf
- https://research.cs.wisc.edu/wind/OSTEP/vm-intro.pdf

users ruined OS dev's lives because they wanted **reliable** **easy to use** and **easy to write programs on** operating systems.

at first, a program really just took all of memory, alongside the kernel code. The OS code was just a lib with a bunch of functions in OS memory.

- first came multiprogramming, which switched from one process to another when the user needed to do some **I/O**
- then came the era of time sharing, where multiple programs lived in memory at once, each with their own stack, code data, and etc.

![imgs/screenshot-26953b894bf9f192fe4f657090584694.png](imgs/screenshot-26953b894bf9f192fe4f657090584694.png)

- the **address space** is the name of the abstraction that the OS provides to abstract away physical memory from processes.

![imgs/screenshot-6191bc6d40c837c95fd69c5f3dda6544.png](imgs/screenshot-6191bc6d40c837c95fd69c5f3dda6544.png)
The diagram above shows a simplified example of a processes address space.

> THE CRUX: HOW TO VIRTUALIZE MEMORY
> How can the OS build this abstraction of a private, potentially large
> address space for multiple running processes (all sharing memory) on
> top of a single, physical memory?

The answer to this is virtualization, where each process gets its own memory address space which it believes is the physical memory addresses! but it's actually not. The hardware and OS provide the necessary abstraction and mapping from virtual to physical memory addresses to facilitate this illusion.

three goals of virtualization:

- protection (to protect the memory addresses of the processes running on the OS and the OS itself from being overwritten)
- transparency (for the programs to believe that they are really working with physical memory and not something virtualized)
- efficiency: to make sure that the memory footprint of virtualization is low and the time sharing does not block processes for too long.

## homework / demo code

Every memory address you see while executing a user space program is virtual memory. None of those addresses refer raw-ly to physical memory.

run this code to see some of the memory addresses your functions / variables in stack / heap are located in in virtual memory. ([example](https://github.com/remzi-arpacidusseau/ostep-code/tree/master/vm-intro) taken straight from OSTEP ch13. pg. 9)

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
