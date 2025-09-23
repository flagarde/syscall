#pragma once
namespace sys_call
{

class syscall_t
{
public:
  explicit syscall_t() noexcept = default;
  syscall_t( const int syscall_number ) noexcept : m_syscall_number( syscall_number ) {};
  operator unsigned long() const noexcept { return m_syscall_number; }

private:
  long m_syscall_number{ 0 };
};

template<typename T> class [[nodiscard]] Return
{
public:
  using errno_t = int;
  Return()      = default;
  explicit Return( const int error_code ) noexcept : m_is_error( true ) { m_value.m_error = error_code; }
  explicit Return( const T& val ) noexcept : m_is_error( false ) { m_value.m_return = val; }
  errno_t error() const noexcept { return m_is_error ? -m_value.m_error : 0; }
  T       value() const noexcept { return !m_is_error ? m_value.m_return : 0; }
  bool    is_error() const noexcept { return m_is_error; }

private:
  bool m_is_error{ false };
  union return_t
  {
    errno_t m_error;
    T       m_return;
  };
  return_t m_value;
};

// Specialization for T = void (no return value, just error code)
template<> class [[nodiscard]] Return<void>
{
public:
  using errno_t = int;
  Return()      = default;
  explicit Return( errno_t error_code ) noexcept : m_error( error_code ) {}
  errno_t error() const noexcept { return m_error; }
  bool    is_error() const noexcept { return m_error != 0; }

private:
  errno_t m_error{ 0 };
};

template<> class [[nodiscard]] Return<int>
{
public:
  using errno_t = int;
  Return()      = default;
  explicit Return( int value ) noexcept : m_value( value ) {}
  errno_t error() const noexcept { return ( m_value < 0 ) ? -m_value : 0; }
  int     value() const noexcept { return ( m_value >= 0 ) ? m_value : -1; }
  bool    is_error() const noexcept { return m_value < 0; }

private:
  int m_value{ 0 };
};

// Trait to extract the value type from Return<T>
template<typename T> struct return_value_type
{
};

template<typename T> struct return_value_type<Return<T>>
{
  using type = T;  // If it's Return<T>, the value type is T
};

// Specialization for x86
class Invoker
{
private:
  // Type trait to check if a type is a pointer
  template<typename T> struct is_pointer
  {
    static constexpr const bool value{ false };
  };
  template<typename T> struct is_pointer<T*>
  {
    static constexpr const bool value{ true };
  };
  template<typename T> static constexpr bool is_pointer_v = is_pointer<T>::value;
  template<bool Condition, typename T = void> struct enable_if
  {
  };
  template<typename T> struct enable_if<true, T>
  {
    using type = T;
  };
  template<typename return_t, typename U> static return_t return_value( const U& ret ) noexcept
  {
    if( ret < 0 ) return return_t( static_cast<int>( ret ) );
    if constexpr( is_pointer_v<typename return_value_type<return_t>::type> )
      return return_t( reinterpret_cast<typename return_value_type<return_t>::type>( ret ) );
    else
      return return_t( static_cast<typename return_value_type<return_t>::type>( ret ) );
  }
  template<typename T, typename U> struct is_same
  {
    static constexpr const bool value{ false };
  };
  template<typename T> struct is_same<T, T>
  {
    static constexpr const bool value{ true };
  };
  template<bool Condition, typename T = void> using enable_if_t = typename enable_if<Condition, T>::type;
  template<typename T> struct remove_reference
  {
    using type = T;
  };
  template<typename T> struct remove_reference<T&>
  {
    using type = T;
  };
  template<typename T> struct remove_reference<T&&>
  {
    using type = T;
  };
  template<typename T> struct remove_const
  {
    using type = T;
  };
  template<typename T> struct remove_const<const T>
  {
    using type = T;
  };
  template<typename T> struct decay
  {
    using type = typename remove_reference<typename remove_const<T>::type>::type;
  };
  template<typename T> using decay_t = typename decay<T>::type;
  template<typename T>
  using activate = Invoker::enable_if_t<Invoker::is_same<Invoker::decay_t<T>, Return<typename return_value_type<T>::type>>::value, T>;

public:
  // 0 argument
  [[nodiscard]] Return<void> static invoke( const syscall_t syscall_number ) noexcept;

  template<typename return_t> [[nodiscard]] Invoker::activate<return_t> static invoke( const syscall_t syscall_number ) noexcept;

  // 1 argument
  template<typename arg1_t> [[nodiscard]] Return<void> static invoke( const syscall_t syscall_number, const arg1_t arg1 ) noexcept;

  template<typename return_t, typename arg1_t>
  [[nodiscard]] Invoker::activate<return_t> static invoke( const syscall_t syscall_number, const arg1_t arg1 ) noexcept;

  // 2 arguments
  template<typename arg1_t, typename arg2_t>
  [[nodiscard]] Return<void> static invoke( const syscall_t syscall_number, const arg1_t arg1, const arg2_t arg2 ) noexcept;

  template<typename return_t, typename arg1_t, typename arg2_t>
  [[nodiscard]] Invoker::activate<return_t> static invoke( const syscall_t syscall_number, const arg1_t arg1, const arg2_t arg2 ) noexcept;

  // 3 arguments
  template<typename arg1_t, typename arg2_t, typename arg3_t>
  [[nodiscard]] Return<void> static invoke( const syscall_t syscall_number, const arg1_t arg1, const arg2_t arg2, const arg3_t arg3 ) noexcept;

  template<typename return_t, typename arg1_t, typename arg2_t, typename arg3_t>
  [[nodiscard]] Invoker::activate<return_t> static invoke( const syscall_t syscall_number, const arg1_t arg1, const arg2_t arg2,
                                                           const arg3_t arg3 ) noexcept;

  // 4 arguments
  template<typename arg1_t, typename arg2_t, typename arg3_t, typename arg4_t>
  [[nodiscard]] Return<void> static invoke( const syscall_t syscall_number, const arg1_t arg1, const arg2_t arg2, const arg3_t arg3,
                                            const arg4_t arg4 ) noexcept;

  template<typename return_t, typename arg1_t, typename arg2_t, typename arg3_t, typename arg4_t>
  [[nodiscard]] Invoker::activate<return_t> static invoke( const syscall_t syscall_number, const arg1_t arg1, const arg2_t arg2, const arg3_t arg3,
                                                           const arg4_t arg4 ) noexcept;

  // 5 arguments
  template<typename arg1_t, typename arg2_t, typename arg3_t, typename arg4_t, typename arg5_t>
  [[nodiscard]] Return<void> static invoke( const syscall_t syscall_number, const arg1_t arg1, const arg2_t arg2, const arg3_t arg3,
                                            const arg4_t arg4, const arg5_t arg5 ) noexcept;

  template<typename return_t, typename arg1_t, typename arg2_t, typename arg3_t, typename arg4_t, typename arg5_t>
  [[nodiscard]] Invoker::activate<return_t> static invoke( const syscall_t syscall_number, const arg1_t arg1, const arg2_t arg2, const arg3_t arg3,
                                                           const arg4_t arg4, const arg5_t arg5 ) noexcept;

  // 6 arguments
  template<typename arg1_t, typename arg2_t, typename arg3_t, typename arg4_t, typename arg5_t, typename arg6_t>
  [[nodiscard]] Return<void> static invoke( const syscall_t syscall_number, const arg1_t arg1, const arg2_t arg2, const arg3_t arg3,
                                            const arg4_t arg4, const arg5_t arg5, const arg6_t arg6 ) noexcept;

  template<typename return_t, typename arg1_t, typename arg2_t, typename arg3_t, typename arg4_t, typename arg5_t, typename arg6_t>
  [[nodiscard]] Invoker::activate<return_t> static invoke( const syscall_t syscall_number, const arg1_t arg1, const arg2_t arg2, const arg3_t arg3,
                                                           const arg4_t arg4, const arg5_t arg5, const arg6_t arg6 ) noexcept;
};

#if defined( __x86_64__ ) || defined( __amd64__ )
  #include "arch/x86_64_impl.hpp"
#else
  #error Architecture not yet available !
#endif

}  // namespace sys_call