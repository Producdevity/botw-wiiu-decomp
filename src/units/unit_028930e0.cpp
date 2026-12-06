#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_028963d4(void*, const void*);

extern "C" unsigned char data_10150148[];

extern "C" void* fn_02892ea8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_028963d4(storage, arg);
    *(const void**)((char*)storage + 12) = data_10150148;
    return storage;
}

extern "C" void fn_02896460(void* object, unsigned flags);

extern "C" void fn_02892f0c(void* object, unsigned flags) {
    teardown::destroy<fn_02896460, 0, 0>(object, flags);
}

extern "C" bool fn_02893134(void*) { return false; }

extern "C" bool fn_0289313c(void*) { return false; }

extern "C" bool fn_02893144(void* p) { return true; }

extern "C" bool fn_0289314c(void* p) { return false; }

extern "C" bool fn_02893154(void* p) { return false; }

extern "C" bool fn_0289315c(void*) { return true; }

extern "C" void fn_02893164(void*) {}

extern "C" int fn_02893168(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02893170(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02893190(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02893198(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d960, data_1048d964, data_10150118, Pointer,
                            data_1048d958, data_1048d95c, data_10150108, Pointer, data_10485ed8,
                            data_10486e88, data_101500f8, Pointer, data_10485ed0, data_10486d38,
                            data_101500e8);

extern "C" bool fn_02893278(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
