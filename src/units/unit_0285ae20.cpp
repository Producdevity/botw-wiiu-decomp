#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02714e98(void*, const void*);

extern "C" unsigned char data_101479fc[];

extern "C" void* fn_0285aba8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(64);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02714e98(storage, a);
    *(const void**)((char*)storage + 12) = data_101479fc;
    *(unsigned*)((char*)storage + 60) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0285ac14(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_0271529c(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_101479bc;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x3C];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_0285ac78(void* object) {
    Registration registration;

    fn_0271529c(object);
    registration.second = &data_10263910;
    registration.first = &data_101479bc;
    fn_030e9be0(object, static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" bool fn_0285b084(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0285b090(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0285b09c(void*) { return false; }

extern "C" bool fn_0285b0a4(void*) { return false; }

extern "C" bool fn_0285b0ac(void* p) { return true; }

extern "C" bool fn_0285b0b4(void* p) { return false; }

extern "C" bool fn_0285b0bc(void*) { return true; }

extern "C" void fn_0285b0c4(void*) {}

extern "C" int fn_0285b0d4(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0285b0dc(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0285b0fc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0285b104(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0285b110(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d708, data_1048d70c, data_101479ac, Pointer,
                            data_1048c888, data_1048c884, data_1014799c, Pointer, data_10485ed8,
                            data_10486e88, data_1014798c, Pointer, data_10485ed0, data_10486d38,
                            data_1014797c);

extern "C" bool fn_0285b164(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
