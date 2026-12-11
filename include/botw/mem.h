#pragma once

#include <bit>
#include <cstdint>
#include <cstring>
#include <new>
#include <type_traits>
#include <utility>

#include "botw/types.h"

#if BOTW_GUEST_LAYOUT

extern "C" {
extern uint8_t* botw_guest_mem;
extern uint32_t botw_guest_sp;
extern uint32_t botw_guest_strpool_cur;
}

namespace botw {

namespace detail {

template <typename T> inline T bswap_raw(T v) noexcept {
    if constexpr (sizeof(T) == 1) {
        return v;
    } else if constexpr (sizeof(T) == 2) {
        return static_cast<T>(__builtin_bswap16(static_cast<uint16_t>(v)));
    } else if constexpr (sizeof(T) == 4) {
        return static_cast<T>(__builtin_bswap32(static_cast<uint32_t>(v)));
    } else if constexpr (sizeof(T) == 8) {
        return static_cast<T>(__builtin_bswap64(static_cast<uint64_t>(v)));
    }
}

template <typename T> struct storage_uint {
    static_assert(sizeof(T) == 1 || sizeof(T) == 2 || sizeof(T) == 4 || sizeof(T) == 8,
                  "be<T> supports 1, 2, 4, or 8 byte scalar/enum types");
    using type = std::conditional_t<
        sizeof(T) == 1, uint8_t,
        std::conditional_t<sizeof(T) == 2, uint16_t,
                           std::conditional_t<sizeof(T) == 4, uint32_t, uint64_t>>>;
};

template <typename T> inline typename storage_uint<T>::type to_be_bits(T val) noexcept {
    using U = typename storage_uint<T>::type;
    U bits{};
    std::memcpy(&bits, &val, sizeof(T));
    return bswap_raw(bits);
}

template <typename T> inline T from_be_bits(typename storage_uint<T>::type raw) noexcept {
    if constexpr (std::is_same_v<T, bool>) {
        return raw != 0;
    } else {
        using U = typename storage_uint<T>::type;
        U host = bswap_raw(raw);
        T val{};
        std::memcpy(&val, &host, sizeof(T));
        return val;
    }
}

} // namespace detail

// Big-endian scalar/enum wrapper with exact Wii U size and alignment.
// Compiles to plain native T under BOTW_NATIVE_LAYOUT=1.
template <typename T> class alignas(alignof(T)) be {
    static_assert(std::is_arithmetic_v<T> || std::is_enum_v<T>,
                  "be<T> requires an arithmetic or enum type");
    using U = typename detail::storage_uint<T>::type;
    U raw_{};

  public:
    using value_type = T;

    be() = default;
    be(T v) noexcept : raw_(detail::to_be_bits(v)) {}

    T get() const noexcept { return detail::from_be_bits<T>(raw_); }
    void set(T v) noexcept { raw_ = detail::to_be_bits(v); }
    U raw_be() const noexcept { return raw_; }

    operator T() const noexcept { return get(); }

    be& operator=(T v) noexcept {
        set(v);
        return *this;
    }

    be& operator+=(T rhs) noexcept
        requires std::is_arithmetic_v<T>
    {
        set(static_cast<T>(get() + rhs));
        return *this;
    }
    be& operator-=(T rhs) noexcept
        requires std::is_arithmetic_v<T>
    {
        set(static_cast<T>(get() - rhs));
        return *this;
    }
    be& operator*=(T rhs) noexcept
        requires std::is_arithmetic_v<T>
    {
        set(static_cast<T>(get() * rhs));
        return *this;
    }
    be& operator/=(T rhs) noexcept
        requires std::is_arithmetic_v<T>
    {
        set(static_cast<T>(get() / rhs));
        return *this;
    }
    be& operator|=(T rhs) noexcept
        requires std::is_integral_v<T>
    {
        set(static_cast<T>(get() | rhs));
        return *this;
    }
    be& operator&=(T rhs) noexcept
        requires std::is_integral_v<T>
    {
        set(static_cast<T>(get() & rhs));
        return *this;
    }
    be& operator^=(T rhs) noexcept
        requires std::is_integral_v<T>
    {
        set(static_cast<T>(get() ^ rhs));
        return *this;
    }
    be& operator<<=(int s) noexcept
        requires std::is_integral_v<T>
    {
        set(static_cast<T>(get() << s));
        return *this;
    }
    be& operator>>=(int s) noexcept
        requires std::is_integral_v<T>
    {
        set(static_cast<T>(get() >> s));
        return *this;
    }

    be& operator++() noexcept
        requires std::is_integral_v<T>
    {
        set(static_cast<T>(get() + 1));
        return *this;
    }
    T operator++(int) noexcept
        requires std::is_integral_v<T>
    {
        T old = get();
        set(static_cast<T>(old + 1));
        return old;
    }
    be& operator--() noexcept
        requires std::is_integral_v<T>
    {
        set(static_cast<T>(get() - 1));
        return *this;
    }
    T operator--(int) noexcept
        requires std::is_integral_v<T>
    {
        T old = get();
        set(static_cast<T>(old - 1));
        return old;
    }
};

inline uint32_t host_to_guest(const void* p) noexcept {
    if (!p)
        return 0u;
    uintptr_t u = reinterpret_cast<uintptr_t>(p);
    if (u < 0x10000u)
        return static_cast<uint32_t>(u);
    return static_cast<uint32_t>(u - reinterpret_cast<uintptr_t>(botw_guest_mem));
}

template <typename T> inline T* guest_to_host(uint32_t addr) noexcept {
    if (addr == 0u)
        return nullptr;
    return reinterpret_cast<T*>(botw_guest_mem + addr);
}

// 32-bit big-endian guest pointer with exact 4-byte Wii U layout.
// Compiles to plain native T* under BOTW_NATIVE_LAYOUT=1.
template <typename T> class alignas(4) gptr {
    uint32_t raw_be_ = 0;

  public:
    using element_type = T;

    gptr() = default;
    gptr(std::nullptr_t) noexcept : raw_be_(0) {}
    gptr(T* host_ptr) noexcept : raw_be_(__builtin_bswap32(host_to_guest(host_ptr))) {}

    template <typename U>
        requires std::is_convertible_v<U*, T*>
    gptr(const gptr<U>& other) noexcept : raw_be_(other.raw_be()) {}

    static gptr from_raw(uint32_t guest_addr) noexcept {
        gptr p;
        p.raw_be_ = __builtin_bswap32(guest_addr);
        return p;
    }

    uint32_t raw() const noexcept { return __builtin_bswap32(raw_be_); }
    uint32_t raw_be() const noexcept { return raw_be_; }

    T* get() const noexcept { return guest_to_host<T>(raw()); }
    operator T*() const noexcept { return get(); }
    explicit operator bool() const noexcept { return raw_be_ != 0; }

    gptr& operator=(std::nullptr_t) noexcept {
        raw_be_ = 0;
        return *this;
    }
    gptr& operator=(T* host_ptr) noexcept {
        raw_be_ = __builtin_bswap32(host_to_guest(host_ptr));
        return *this;
    }

    using ref_type = std::conditional_t<std::is_void_v<T>, int, T>&;

    T* operator->() const noexcept
        requires(!std::is_void_v<T>)
    {
        return get();
    }
    ref_type operator*() const noexcept
        requires(!std::is_void_v<T>)
    {
        return *get();
    }
    ref_type operator[](ptrdiff_t idx) const noexcept
        requires(!std::is_void_v<T>)
    {
        return get()[idx];
    }

    bool operator==(std::nullptr_t) const noexcept { return raw_be_ == 0; }
    bool operator!=(std::nullptr_t) const noexcept { return raw_be_ != 0; }
    bool operator==(const gptr& o) const noexcept { return raw_be_ == o.raw_be_; }
    bool operator!=(const gptr& o) const noexcept { return raw_be_ != o.raw_be_; }
};

// Allocates a stack local inside guest stack memory so its address can be passed to
// Wii U callees as a valid 32-bit guest pointer. Compiles to plain T in BOTW_NATIVE_LAYOUT.
template <typename T> class GuestLocal {
    uint32_t saved_sp_ = 0;
    T* ptr_ = nullptr;

  public:
    template <typename... Args> explicit GuestLocal(Args&&... args) {
        saved_sp_ = botw_guest_sp;
        uint32_t sz = static_cast<uint32_t>((sizeof(T) + 15u) & ~15u);
        botw_guest_sp -= sz;
        ptr_ = new (botw_guest_mem + botw_guest_sp) T(std::forward<Args>(args)...);
    }
    ~GuestLocal() {
        if (ptr_)
            ptr_->~T();
        botw_guest_sp = saved_sp_;
    }

    GuestLocal(const GuestLocal&) = delete;
    GuestLocal& operator=(const GuestLocal&) = delete;

    T* ptr() noexcept { return ptr_; }
    const T* ptr() const noexcept { return ptr_; }
    T* operator->() noexcept { return ptr_; }
    const T* operator->() const noexcept { return ptr_; }
    T& operator*() noexcept { return *ptr_; }
    const T& operator*() const noexcept { return *ptr_; }
    gptr<T> guest_ptr() const noexcept { return gptr<T>(ptr_); }
};

class GuestCString {
    uint32_t saved_sp_ = 0;
    const char* ptr_ = nullptr;

  public:
    explicit GuestCString(const char* str) {
        saved_sp_ = botw_guest_sp;
        if (!str)
            return;
        size_t len = std::strlen(str) + 1u;
        uint32_t sz = static_cast<uint32_t>((len + 15u) & ~15u);
        botw_guest_sp -= sz;
        char* dst = reinterpret_cast<char*>(botw_guest_mem + botw_guest_sp);
        std::memcpy(dst, str, len);
        ptr_ = dst;
    }
    ~GuestCString() { botw_guest_sp = saved_sp_; }

    GuestCString(const GuestCString&) = delete;
    GuestCString& operator=(const GuestCString&) = delete;

    const char* cstr() const noexcept { return ptr_; }
};

// Copies a C string literal into the per-iteration guest string pool so pointers persisted
// into heap objects remain valid after the calling function returns.
inline const char* guest_rodata_cstr(const char* str) noexcept {
    if (!str)
        return nullptr;
    size_t len = std::strlen(str) + 1u;
    uint32_t sz = static_cast<uint32_t>((len + 7u) & ~7u);
    uint32_t addr = botw_guest_strpool_cur;
    botw_guest_strpool_cur += sz;
    char* dst = reinterpret_cast<char*>(botw_guest_mem + addr);
    std::memcpy(dst, str, len);
    return dst;
}

} // namespace botw

#else // BOTW_NATIVE_LAYOUT

namespace botw {

class GuestCString {
    const char* ptr_ = nullptr;

  public:
    explicit GuestCString(const char* str) : ptr_(str) {}
    const char* cstr() const noexcept { return ptr_; }
};

inline const char* guest_rodata_cstr(const char* str) noexcept { return str; }

template <typename T> using be = T;

template <typename T> using gptr = T*;

template <typename T> class GuestLocal {
    T value_;

  public:
    template <typename... Args>
    explicit GuestLocal(Args&&... args) : value_(std::forward<Args>(args)...) {}

    T* ptr() noexcept { return &value_; }
    const T* ptr() const noexcept { return &value_; }
    T* operator->() noexcept { return &value_; }
    const T* operator->() const noexcept { return &value_; }
    T& operator*() noexcept { return value_; }
    const T& operator*() const noexcept { return value_; }
    T* guest_ptr() noexcept { return &value_; }
};

} // namespace botw

#endif

using botw::be;
using botw::gptr;
