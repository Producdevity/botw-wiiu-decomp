#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_024cdde0(void* p) { return (char*)p + 16; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x10);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_024cdde8(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100c9498[];

extern "C" void* fn_024cde3c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100c9498;
    *(unsigned char*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_024cdea8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_024cdefc(void*, void*) { return true; }

typedef signed char s8;

typedef int s32;

extern "C" int fn_024cdf04(void*);

extern "C" int fn_0294bf4c(int);

extern "C" void fn_030ea2e0(void*);

extern "C" bool fn_0378da88(void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_100c9454;

extern "C" s32 data_100c945c;

namespace {
struct Object {
    s32 id;
    char padding_4[0x1C];
    s8 flag;
};

inline Object* fields(void* object) { return reinterpret_cast<Object*>(object); }
} // namespace

extern "C" void fn_024ce07c(void* object) {
    fields(object)->flag = 0;
    if (fn_0378da88(reinterpret_cast<void*>(fn_0294bf4c(fields(object)->id))) == 0 ||
        fn_024cdf04(object) != 0) {
        fn_030ea2e0(object);
        fn_037b8284(object, &data_100c9454, 0);
        return;
    }
    fn_037b8284(object, &data_100c945c, 0);
}

extern "C" void fn_024ce2b8(void*) {}

extern "C" bool fn_024ce314(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024ce320(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024ce32c(void*) { return false; }

extern "C" bool fn_024ce334(void*) { return false; }

extern "C" bool fn_024ce33c(void* p) { return true; }

extern "C" bool fn_024ce344(void* p) { return false; }

extern "C" bool fn_024ce34c(void* p) { return false; }

extern "C" bool fn_024ce354(void*) { return true; }

extern "C" void fn_024ce35c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_024ce36c(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_024ce374(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024ce394(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024ce39c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b27c, data_1048b280, data_100c9434, Token,
                            data_10485ed8, data_10486e88, data_100c9424, Token, data_10485ed0,
                            data_10486d38, data_100c9414);

extern "C" bool fn_024ce3a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
