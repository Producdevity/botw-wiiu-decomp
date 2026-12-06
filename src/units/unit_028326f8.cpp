#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_027fe7bc(void*, const void*);

extern "C" unsigned char data_10140fb4[];

extern "C" void* fn_02831ea4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    fn_027fe7bc(storage, arg);
    *(const void**)((char*)storage + 12) = data_10140fb4;
    *(unsigned*)((char*)storage + 36) = 0;
    *(unsigned*)((char*)storage + 40) = 0;
    *(unsigned*)((char*)storage + 44) = -1;
    return storage;
}

extern "C" void fn_027fe828(void* object, unsigned flags);

extern "C" void fn_02831f1c(void* object, unsigned flags) {
    teardown::destroy<fn_027fe828, 0, 0>(object, flags);
}

extern "C" bool fn_0283274c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0283289c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028328a8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028328b4(void*) { return false; }

extern "C" bool fn_028328bc(void*) { return false; }

extern "C" bool fn_028328c4(void* p) { return true; }

extern "C" bool fn_028328cc(void* p) { return false; }

extern "C" bool fn_028328d4(void* p) { return false; }

extern "C" bool fn_028328dc(void*) { return true; }

extern "C" void fn_028328e4(void*) {}

extern "C" int fn_02832a84(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02832a8c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02832aac(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02832ab4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d4b0, data_1048d4ac, data_10140f44, Pointer,
                            data_1048d0d8, data_1048d0dc, data_10140f34, Pointer, data_10485ed8,
                            data_10486e88, data_10140f24, Pointer, data_10485ed0, data_10486d38,
                            data_10140f14);

extern "C" bool fn_02832ac0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
