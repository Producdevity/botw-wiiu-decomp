#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02d0624c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_02d062a0(void*, void*) { return true; }

extern "C" void fn_02d062a8(void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101df6f4[];

extern "C" void* fn_02d062b0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101df6f4;
    return storage;
}

extern "C" bool fn_02d06864(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02d06870(void*) { return false; }

extern "C" bool fn_02d06878(void*) { return false; }

extern "C" bool fn_02d06880(void* p) { return true; }

extern "C" void fn_02d06888(void*) {}

extern "C" bool fn_02d0688c(void* p) { return false; }

extern "C" bool fn_02d06894(void* p) { return false; }

extern "C" bool fn_02d0689c(void*) { return true; }

extern "C" void fn_02d068a4(void*) {}

extern "C" int fn_02d068b4(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02d068bc(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02d068dc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02d068e4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490208, data_104911b0, data_101df698, Token,
                            data_10485ed8, data_10486e88, data_101df688, Token, data_10485ed0,
                            data_10486d38, data_101df678);

extern "C" bool fn_02d068f0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
