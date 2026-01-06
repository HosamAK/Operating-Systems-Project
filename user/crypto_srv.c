#include "kernel/types.h"
#include "user/user.h"
#include "kernel/spinlock.h"
#include "kernel/sleeplock.h"
#include "kernel/fs.h"
#include "kernel/file.h"
#include "kernel/fcntl.h"

#include "kernel/crypto.h"

int mod(int i, uint64 size){
  int res = i % size;
  return res;
}

void fail(){
  printf("Failed to allocate memory\n");
}

void freeme(uchar* key, uchar* data){
  free(key);
  free(data);
}

int main(void) {
  if(open("console", O_RDWR) < 0){
    mknod("console", CONSOLE, 0);
    open("console", O_RDWR);
  }
  dup(0);  // stdout
  dup(0);  // stderr

  int pid = getpid();
  if(pid != 2)
    exit(1);

  printf("crypto_srv: starting\n");

  // TODO: implement the cryptographic server here
  // task 2
  void* ptr = 0;
  struct crypto_op* op;
  uint64 size = 0;
  uchar* data = 0;
  uchar* key = 0; 

  for(;1;) {
    if(0 <= take_shared_memory_request(&ptr, &size)) {

      op = (struct crypto_op *)ptr;

      if(op->state != CRYPTO_OP_STATE_INIT) {// error in crypto state
        memcpy(ptr, op, sizeof(struct crypto_op));
        remove_shared_memory_request(ptr, size);
        op->state = CRYPTO_OP_STATE_ERROR;
        freeme(key, data);
      }

      uint64 op_key_size = op->key_size;
      uint64 op_data_size = op->data_size;

      key = malloc(op_key_size);
      data = malloc(op_data_size);
      if (data == 0) {
        fail();
        exit(1);
      }
      if (key == 0) {
        fail();
        exit(1);
      }

      memcpy(key, op->payload, op_key_size);
      memcpy(data, op->payload + op_key_size, op_data_size);

      for(int i = 0; i < op_data_size; i++) {
        int mod_res = mod(i, op_key_size);
        data[i] ^= key[mod_res];
      }

      memcpy(op->payload + op_key_size, data, op_data_size);

      asm volatile("fence rw,rw" : : : "memory");

      op->state = CRYPTO_OP_STATE_DONE;
    }
    else {
      continue;
    }
  }
  exit(0);
}
