#include "syscall.hpp"

#include <cstring>
#include <iostream>
#include <string>

namespace toto
{
std::size_t write( int fd, const std::string& str ) noexcept
{
  sys_call::Return<std::size_t> ret = sys_call::Invoker::invoke<sys_call::Return<std::size_t>>( 1, fd, str.c_str(), str.size() );
  return 0;
}

template<std::size_t N> std::size_t write( int fd, const char ( &str )[N] ) noexcept
{
  sys_call::Return<std::size_t> ret = sys_call::Invoker::invoke<sys_call::Return<std::size_t>>( 1, fd, str, N );
  if( ret.is_error() )
  {
    // Handle error, maybe throw or log
    return static_cast<std::size_t>( -1 );  // or handle it in a more appropriate way
  }
  return ret.value();
}

std::size_t write( int fd, const char* const str ) noexcept
{
  sys_call::Return<std::size_t> ret = sys_call::Invoker::invoke<sys_call::Return<std::size_t>>( 1, fd, str, std::strlen( str ) );
  if( ret.is_error() )
  {
    // Handle error, maybe throw or log
    return static_cast<std::size_t>( -1 );  // or handle it in a more appropriate way
  }
  return ret.value();
}

// Allocate memory using brk system call (directly via syscall)
template<typename T> T allocate_memory_using_brk( std::size_t size )
{
  sys_call::Return<T> current_end = sys_call::Invoker::invoke<sys_call::Return<T>>( 12, 0 );  // Get current brk value (end of heap)

  // Move brk to a new location
  sys_call::Return<T> new_end = sys_call::Invoker::invoke<sys_call::Return<T>>( 12, (char*)current_end.value() + size );

  if( new_end.value() == (void*)-1 )
  {
    std::cerr << "Failed to allocate memory using brk!" << std::endl;
    return nullptr;
  }

  // Return the original address (the start of the allocated memory)
  return current_end.value();
}

// Deallocate memory by moving the brk down (by negative size)
void deallocate_memory_using_brk( size_t size )
{
  sys_call::Return<void*> current_end = sys_call::Invoker::invoke<sys_call::Return<void*>>( 12, 0 );  // Get current brk value (end of heap)

  // Move brk to a new lower location (deallocate memory)
  if( sys_call::Invoker::invoke<sys_call::Return<void*>>( 12, (char*)current_end.value() - size ).value() == (void*)-1 )
  {
    std::cerr << "Failed to deallocate memory using brk!" << std::endl;
  }
}

}  // namespace toto
/*
void* mmap_syscall(void* addr, size_t length, int prot, int flags, int fd, off_t offset) {
    long ret;
    asm volatile (
        "mov %1, %%rax\n"       // syscall number (SYS_mmap = 9) → rax
        "mov %2, %%rdi\n"       // addr → rdi
        "mov %3, %%rsi\n"       // length → rsi
        "mov %4, %%rdx\n"       // prot → rdx
        "mov %5, %%r10\n"       // flags → r10
        "mov %6, %%r8\n"        // fd → r8
        "mov %7, %%r9\n"        // offset → r9
        "syscall\n"             // invoke syscall
        : "=a"(ret)             // Return value in rax (the result pointer)
        : "g"(9), "g"(addr), "g"(length), "g"(prot), "g"(flags), "g"(fd), "g"(offset)  // operands
        : "rcx", "r11", "memory" // Clobbered registers
    );
    return  reinterpret_cast<void*>(ret);; // ret is already a void* because we cast it directly from rax
}
*/
int main()
{
  //0
  /*syscall::Return ret0 = syscall::syscall(6);
  std::cout<<"LL"<<ret0.error()<<"LL"<<std::endl;
  syscall::Return<int> ret00 = syscall::syscall<syscall::Return<int>>(6);
  std::cout<<"LL"<<ret00.error()<<"LL"<<ret00.value()<<std::endl;*/
  //1
  /*syscall::Return ret1 = syscall::syscall(6,1);
  std::cout<<"LL"<<ret1.error()<<"LL"<<std::endl;*/
  //syscall::Return<std::string>ret11{syscall::syscall<syscall::Return<std::string>>(syscall::syscall_t(6),1)};
  //std::cout<<"LL"<<ret11.error()<<"LL"<<ret11.value()<<"FFF"<<std::endl;
  //2
  /*syscall::Return ret2 = syscall::syscall(6,1,2);
  std::cout<<"LL"<<ret2.error()<<"LL"<<std::endl;
  syscall::Return<int> ret22= syscall::syscall<syscall::Return<int>>(6,1,2);
  std::cout<<"LL"<<ret22.error()<<"LL"<<ret22.value()<<std::endl;
    //3
  syscall::Return ret3 = syscall::syscall(6,1,2,3);
  std::cout<<"LL"<<ret3.error()<<"LL"<<std::endl;
  syscall::Return<double> ret33 = syscall::syscall<syscall::Return<double>>(6,1,2,3);
  std::cout<<"LL"<<ret33.error()<<"LL"<<ret33.value()<<std::endl;
    //4
  syscall::Return ret4 = syscall::syscall(6,1,2,3,4);
  std::cout<<"LL"<<ret4.error()<<"LL"<<std::endl;
  syscall::Return<double> ret44 = syscall::syscall<syscall::Return<double>>(6,1,2,3,4);
  std::cout<<"LL"<<ret44.error()<<"LL"<<ret44.value()<<std::endl;
    //5
  syscall::Return ret5 = syscall::syscall(6,1,2,3,4,5);
  std::cout<<"LL"<<ret5.error()<<"LL"<<std::endl;
  syscall::Return<double> ret55 = syscall::syscall<syscall::Return<double>>(6,1,2,3,4,5);
  std::cout<<"LL"<<ret55.error()<<"LL"<<ret55.value()<<std::endl;
    //6
  syscall::Return ret6 = syscall::syscall(6,1,2,3,4,5,6);
  std::cout<<"LL"<<ret6.error()<<"LL"<<std::endl;
  syscall::Return<double> ret66 = syscall::syscall<syscall::Return<double>>(6,1,2,3,4,5,6);
  std::cout<<"LL"<<ret66.error()<<"LL"<<ret66.value()<<std::endl;
*/

  size_t size = 1024;  // Allocate 1 KB of memory

  // Allocate memory using brk
  char* mem = toto::allocate_memory_using_brk<char*>( size );

  if( mem )
  {
    std::cout << "Memory allocated at address: " << mem << std::endl;

    // Example: Write to the allocated memory
    std::strcpy( mem, "Hello, brk memory allocation!" );

    // Print the content of the allocated memory
    std::cout << "Allocated memory content: " << mem << std::endl;

    // Deallocate memory using brk
    toto::deallocate_memory_using_brk( size );
  }

  const char* message = "Hello,d!\n";
  //syscall::Return<std::size_t> toto = syscall::syscall<syscall::Return<std::size_t>>(1,1,message,std::strlen(message));
  //std::cout<<"LL"<<toto.error()<<"LL"<<toto.value()<<"HH"<<std::endl;

  /*
    size_t length = 11;           // Length of memory to map (1 page)
    int prot = PROT_READ | PROT_WRITE; // Read and write permissions
    int flags = MAP_PRIVATE | MAP_ANONYMOUS; // Private mapping, anonymous memory (not backed by a file)
    int fd = -1;                    // File descriptor (unused for anonymous mapping)
    off_t offset = 0; 


 sys_call::Return<void*> hh = sys_call::syscall<sys_call::Return<void*>>(9,(void*)0,length,prot,flags,fd,offset);
  std::cout<<"LL"<<hh.error()<<"LL"<<hh.value()<<"HH"<<std::endl;


      // Check the result of mmap syscall
    if (hh.error() != 0) {
        std::cerr << "Syscall failed with error code: " << hh.error() << std::endl;
        return 1;
    }

    void* addr = hh.value(); // The address of the mapped memory

    std::cout << std::dec<<"Mapped memory address via syscall: " <<std::dec<< addr << std::endl;

    // Check if the mapping was successful (not MAP_FAILED)
    if (addr == MAP_FAILED) {
        perror("mmap failed");
        return 1;
    }

    // Now, let's try to test the address and make sure it's usable.
    // For demonstration, let's write and read back some values to/from the mapped memory.
    int* test_value = static_cast<int*>(addr);
    test_value[0] = 123;  // Writing to the memory

    //std::cout << "Value written to mapped memory: " << test_value[0] << std::endl;

    // Cleanup the memory
    size_t page_size = sysconf(_SC_PAGESIZE);
    if (munmap(addr, length) == -1) {
        perror("munmap failed");
        return 1;
    }*/

  toto::write( 1, "SDDDDDD\n" );
  toto::write( 1, message );
  std::string tt{ "dd\n" };
  toto::write( 1, tt );
  return 0;
}