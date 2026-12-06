#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02787bb0(void*, const void*);

extern "C" unsigned char data_101664f0[];

extern "C" void* fn_02921ba0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_02787bb0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101664f0;
    return storage;
}

extern "C" void fn_02787c3c(void* object, unsigned flags);

extern "C" void fn_02921c04(void* object, unsigned flags) {
    teardown::destroy<fn_02787c3c, 0, 0>(object, flags);
}

extern "C" bool fn_02921d50(void*) { return false; }

extern "C" bool fn_02921d58(void*) { return false; }

extern "C" bool fn_02921d60(void* p) { return true; }

extern "C" bool fn_02921d68(void* p) { return false; }

extern "C" bool fn_02921d70(void* p) { return false; }

extern "C" bool fn_02921d78(void*) { return true; }

extern "C" void fn_02921d80(void*) {}

extern "C" int fn_02921d90(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02921d98(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02921db8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02921dc0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02921e94(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048dea8, data_1048dea4, data_101664cc, Pointer,
                            data_1048cba8, data_1048cbac, data_101664bc, Pointer, data_10485ed8,
                            data_10486e88, data_101664ac, Pointer, data_10485ed0, data_10486d38,
                            data_1016649c);

extern "C" bool fn_02921ea4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
