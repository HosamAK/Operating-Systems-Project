#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"

uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  exit(n);
  return 0;  // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return fork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return wait(p);
}

uint64
sys_sbrk(void)
{
  uint64 addr;
  int n;

  argint(0, &n);
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

uint64
sys_sleep(void)
{
  int n;
  uint ticks0;

  argint(0, &n);
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(killed(myproc())){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

//  TASK 1
//test
int sys_memsize(void) { return myproc()->sz;  }

uint64 sys_map_shared_pages(void){
  int src_proc_id, dst_proc_id;
  uint64 src_virt, size;

  //GET ARGS
  argint(0, &src_proc_id);
  argint(1, &dst_proc_id);
  argaddr(3, &size);
  argaddr(2, &src_virt);

  struct proc *proc_src, *proc_dst;
  
  proc_src = find_proc(src_proc_id);
  proc_dst = find_proc(dst_proc_id);

  return map_shared_pages(proc_src, proc_dst, src_virt, size);
}

uint64 sys_unmap_shared_pages(void){
  int proc_id;
  uint64 num_p, va;

  //get args
  argint(0, &proc_id);
  argaddr(1, &va);
  argaddr(2, &num_p);

  struct proc *proc;
  proc = find_proc(proc_id);
  
  return unmap_shared_pages(proc, va, num_p);
}