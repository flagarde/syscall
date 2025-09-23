#ifndef SYSCALL_X86_64_IMPL_HPP
#define SYSCALL_X86_64_IMPL_HPP

// Overload for 0 argument
[[nodiscard]] Return<void> Invoker::invoke( const syscall_t syscall_number ) noexcept
{
  Return<void> ret;
  asm volatile( "mov %1, %%rax\n"  // syscall number → rax
                "syscall\n"        // Make the syscall
                : "=a"( ret )      // Return value in rax
                : "g"( syscall_number )
                : "rcx", "r11", "memory" );
  return ret;
}

template<typename return_t> [[nodiscard]] Invoker::activate<return_t> Invoker::invoke( const syscall_t syscall_number ) noexcept
{
  long ret{ 0 };
  asm volatile( "mov %1, %%rax\n"  // syscall number → rax
                "syscall\n"        // Make the syscall
                : "=a"( ret )      // Return value in rax
                : "g"( syscall_number )
                : "rcx", "r11", "memory" );
  return return_value<return_t>( ret );
}

// 1 argument
template<typename arg1_t> [[nodiscard]] Return<void> Invoker::invoke( const syscall_t syscall_number, const arg1_t arg1 ) noexcept
{
  Return<void> ret;
  asm volatile( "mov %1, %%rax\n"  // syscall number → rax
                "mov %2, %%rdi\n"  // arg1 → rdi
                "syscall\n"        // Make the syscall
                : "=a"( ret )      // Return value in rax
                : "g"( syscall_number ), "g"( arg1 )
                : "rcx", "r11", "memory" );
  return ret;
}

// Syscall implementation with SFINAE and type conversion
template<typename return_t, typename arg1_t>
[[nodiscard]] Invoker::activate<return_t> Invoker::invoke( const syscall_t syscall_number, const arg1_t arg1 ) noexcept
{
  long ret{ 0 };

  asm volatile( "mov %1, %%rax\n"  // syscall number → rax
                "mov %2, %%rdi\n"  // arg1 → rdi
                "syscall\n"        // Make the syscall
                : "=a"( ret )      // Return value in rax → ret
                : "g"( syscall_number ), "g"( arg1 )
                : "rcx", "r11", "memory" );
  return return_value<return_t>( ret );
}

// 2 arguments
template<typename arg1_t, typename arg2_t>
[[nodiscard]] Return<void> Invoker::invoke( const syscall_t syscall_number, const arg1_t arg1, const arg2_t arg2 ) noexcept
{
  Return<void> ret;
  asm volatile( "mov %1, %%rax\n"  // syscall number → rax
                "mov %2, %%rdi\n"  // arg1 → rdi
                "mov %3, %%rsi\n"  // arg2 → rsi
                "syscall\n"        // Make the syscall
                : "=a"( ret )
                : "g"( syscall_number ), "g"( arg1 ), "g"( arg2 )
                : "rcx", "r11", "memory" );
  return ret;
}

template<typename return_t, typename arg1_t, typename arg2_t>
[[nodiscard]] Invoker::activate<return_t> Invoker::invoke( const syscall_t syscall_number, const arg1_t arg1, const arg2_t arg2 ) noexcept
{
  long ret{ 0 };
  asm volatile( "mov %1, %%rax\n"  // syscall number → rax
                "mov %2, %%rdi\n"  // arg1 → rdi
                "mov %3, %%rsi\n"  // arg2 → rsi
                "syscall\n"        // Make the syscall
                : "=a"( ret )
                : "g"( syscall_number ), "g"( arg1 ), "g"( arg2 )
                : "rcx", "r11", "memory" );
  return return_value<return_t>( ret );
}

// 3 arguments
template<typename arg1_t, typename arg2_t, typename arg3_t>
[[nodiscard]] Return<void> Invoker::invoke( const syscall_t syscall_number, const arg1_t arg1, const arg2_t arg2, const arg3_t arg3 ) noexcept
{
  Return<void> ret;
  asm volatile( "mov %1, %%rax \n"  // syscall number → rax
                "mov %2, %%rdi \n"  // arg1 → rdi
                "mov %3, %%rsi \n"  // arg2 → rsi
                "mov %4, %%rdx \n"  // arg3 → rdx
                "syscall\n"         // Make the syscall
                : "=a"( ret )
                : "g"( syscall_number ), "g"( arg1 ), "g"( arg2 ), "g"( arg3 )
                : "rcx", "r11", "memory" );
  return ret;
}

template<typename return_t, typename arg1_t, typename arg2_t, typename arg3_t>
[[nodiscard]] Invoker::activate<return_t> Invoker::invoke( const syscall_t syscall_number, const arg1_t arg1, const arg2_t arg2,
                                                           const arg3_t arg3 ) noexcept
{
  long ret{ 0 };
  asm volatile( "mov %1, %%rax \n"  // syscall number → rax
                "mov %2, %%rdi \n"  // arg1 → rdi
                "mov %3, %%rsi \n"  // arg2 → rsi
                "mov %4, %%rdx \n"  // arg3 → rdx
                "syscall\n"         // Make the syscall
                : "=a"( ret )
                : "r"( syscall_number ), "g"( arg1 ), "g"( arg2 ), "g"( arg3 )
                : "rcx", "r11", "memory" );
  return return_value<return_t>( ret );
}

// 4 arguments
template<typename arg1_t, typename arg2_t, typename arg3_t, typename arg4_t>
[[nodiscard]] Return<void> Invoker::invoke( const syscall_t syscall_number, const arg1_t arg1, const arg2_t arg2, const arg3_t arg3,
                                            const arg4_t arg4 ) noexcept
{
  Return<void> ret;
  asm volatile( "mov %1, %%rax\n"  // syscall number → rax
                "mov %2, %%rdi\n"  // arg1 → rdi
                "mov %3, %%rsi\n"  // arg2 → rsi
                "mov %4, %%rdx\n"  // arg3 → rdx
                "mov %5, %%r10\n"  // arg4 → r10
                "syscall\n"        // Make the syscall
                : "=a"( ret )
                : "g"( syscall_number ), "g"( arg1 ), "g"( arg2 ), "g"( arg3 ), "g"( arg4 )
                : "rcx", "r11", "memory" );
  return ret;
}

template<typename return_t, typename arg1_t, typename arg2_t, typename arg3_t, typename arg4_t>
[[nodiscard]] Invoker::activate<return_t> Invoker::invoke( const syscall_t syscall_number, const arg1_t arg1, const arg2_t arg2, const arg3_t arg3,
                                                           const arg4_t arg4 ) noexcept
{
  long ret{ 0 };
  asm volatile( "mov %1, %%rax\n"  // syscall number → rax
                "mov %2, %%rdi\n"  // arg1 → rdi
                "mov %3, %%rsi\n"  // arg2 → rsi
                "mov %4, %%rdx\n"  // arg3 → rdx
                "mov %5, %%r10\n"  // arg4 → r10
                "syscall\n"        // Make the syscall
                : "=a"( ret )
                : "g"( syscall_number ), "g"( arg1 ), "g"( arg2 ), "g"( arg3 ), "g"( arg4 )
                : "rcx", "r11", "memory" );
  return return_value<return_t>( ret );
}

// 5 arguments
template<typename arg1_t, typename arg2_t, typename arg3_t, typename arg4_t, typename arg5_t>
[[nodiscard]] Return<void> Invoker::invoke( const syscall_t syscall_number, const arg1_t arg1, const arg2_t arg2, const arg3_t arg3,
                                            const arg4_t arg4, const arg5_t arg5 ) noexcept
{
  Return<void> ret;
  asm volatile( "mov %1, %%rax\n"  // syscall number → rax
                "mov %2, %%rdi\n"  // arg1 → rdi
                "mov %3, %%rsi\n"  // arg2 → rsi
                "mov %4, %%rdx\n"  // arg3 → rdx
                "mov %5, %%r10\n"  // arg4 → r10
                "mov %6, %%r8 \n"  // arg5 → r8
                "syscall\n"        // Make the syscall
                : "=a"( ret )
                : "g"( syscall_number ), "g"( arg1 ), "g"( arg2 ), "g"( arg3 ), "g"( arg4 ), "g"( arg5 )
                : "rcx", "r11", "memory" );
  return ret;
}

template<typename return_t, typename arg1_t, typename arg2_t, typename arg3_t, typename arg4_t, typename arg5_t>
[[nodiscard]] Invoker::activate<return_t> Invoker::invoke( const syscall_t syscall_number, const arg1_t arg1, const arg2_t arg2, const arg3_t arg3,
                                                           const arg4_t arg4, const arg5_t arg5 ) noexcept
{
  long ret{ 0 };
  asm volatile( "mov %1, %%rax\n"  // syscall number → rax
                "mov %2, %%rdi\n"  // arg1 → rdi
                "mov %3, %%rsi\n"  // arg2 → rsi
                "mov %4, %%rdx\n"  // arg3 → rdx
                "mov %5, %%r10\n"  // arg4 → r10
                "mov %6, %%r8\n"   // arg5 → r8
                "syscall\n"        // Make the syscall
                : "=a"( ret )
                : "g"( syscall_number ), "g"( arg1 ), "g"( arg2 ), "g"( arg3 ), "g"( arg4 ), "g"( arg5 )
                : "rcx", "r11", "memory" );
  return return_value<return_t>( ret );
}

// 6 arguments
template<typename arg1_t, typename arg2_t, typename arg3_t, typename arg4_t, typename arg5_t, typename arg6_t>
[[nodiscard]] Return<void> Invoker::invoke( const syscall_t syscall_number, const arg1_t arg1, const arg2_t arg2, const arg3_t arg3,
                                            const arg4_t arg4, const arg5_t arg5, const arg6_t arg6 ) noexcept
{
  Return<void> ret;
  asm volatile( "mov %1, %%rax\n"  // syscall number → rax
                "mov %2, %%rdi\n"  // arg1 → rdi
                "mov %3, %%rsi\n"  // arg2 → rsi
                "mov %4, %%rdx\n"  // arg3 → rdx
                "mov %5, %%r10\n"  // arg4 → r10
                "mov %6, %%r8\n"   // arg5 → r8
                "mov %7, %%r9\n"   // arg6 → r9
                "syscall\n"        // Make the syscall
                : "=a"( ret )
                : "g"( syscall_number ), "g"( arg1 ), "g"( arg2 ), "g"( arg3 ), "g"( arg4 ), "g"( arg5 ), "g"( arg6 )
                : "rcx", "r11", "memory" );
  return ret;
}

template<typename return_t, typename arg1_t, typename arg2_t, typename arg3_t, typename arg4_t, typename arg5_t, typename arg6_t>
[[nodiscard]] Invoker::activate<return_t> Invoker::invoke( const syscall_t syscall_number, const arg1_t arg1, const arg2_t arg2, const arg3_t arg3,
                                                           const arg4_t arg4, const arg5_t arg5, const arg6_t arg6 ) noexcept
{
  long ret{ 0 };
  asm volatile( "mov %1, %%rax\n"  // syscall number → rax
                "mov %2, %%rdi\n"  // arg1 → rdi
                "mov %3, %%rsi\n"  // arg2 → rsi
                "mov %4, %%rdx\n"  // arg3 → rdx
                "mov %5, %%r10\n"  // arg4 → r10
                "mov %6, %%r8\n"   // arg5 → r8
                "mov %7, %%r9\n"   // arg6 → r9
                "syscall\n"        // Make the syscall
                : "=a"( ret )
                : "g"( syscall_number ), "g"( arg1 ), "g"( arg2 ), "g"( arg3 ), "g"( arg4 ), "g"( arg5 ), "g"( arg6 )
                : "rcx", "r11", "memory" );
  return return_value<return_t>( ret );
}

#endif