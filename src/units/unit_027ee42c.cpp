#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_037b7d90(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x38);
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_027ee20c(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101384bc[];

extern "C" void* fn_027ee268(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101384bc;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027ee2cc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027ee320(void*, void*) { return true; }

extern "C" void fn_027ee424(void*) {}

extern "C" bool fn_027ee480(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027ee48c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027ee498(void*) { return false; }

extern "C" bool fn_027ee4a0(void*) { return false; }

extern "C" bool fn_027ee4a8(void* p) { return true; }

extern "C" bool fn_027ee4b0(void* p) { return false; }

extern "C" bool fn_027ee4b8(void* p) { return false; }

extern "C" bool fn_027ee4c0(void*) { return true; }

extern "C" void fn_027ee4c8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_027ee4d8(const void* object) {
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

extern "C" void* fn_027ee4e0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027ee500(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027ee508(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d0a0, data_1048d0a4, data_10138494, Token,
                            data_10485ed8, data_10486e88, data_10138484, Token, data_10485ed0,
                            data_10486d38, data_10138474);

extern "C" bool fn_027ee514(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
