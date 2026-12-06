#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10137184[];

extern "C" void* fn_027e93b8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10137184;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027e941c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027e9470(void*, void*) { return true; }

extern "C" void fn_027e9528(void*) {}

extern "C" bool fn_027e9758(void*) { return false; }

extern "C" bool fn_027e9760(void*) { return false; }

extern "C" bool fn_027e9768(void* p) { return true; }

extern "C" bool fn_027e9770(void* p) { return false; }

extern "C" bool fn_027e9778(void* p) { return false; }

extern "C" bool fn_027e9780(void*) { return true; }

extern "C" void fn_027e9788(void*) {}

extern "C" int fn_027e9798(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_027e97a0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_027e97c0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027e97c8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d020, data_1048d024, data_10137158, Token,
                            data_10485ed8, data_10486e88, data_10137148, Token, data_10485ed0,
                            data_10486d38, data_10137138);

extern "C" bool fn_027e97d4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
