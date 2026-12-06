#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" float fn_02715cc0(void* p) { return *(float*)(*(char**)((char*)p + 32) + 0); }

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02715ccc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1011bea0[];

extern "C" void* fn_02715d20(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1011bea0;
    return storage;
}

extern "C" void fn_02715d84(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02715dd8(void*, void*) { return true; }

extern "C" void fn_027161a0(void*) {}

extern "C" bool fn_027164dc(void*) { return false; }

extern "C" bool fn_027164e4(void*) { return false; }

extern "C" bool fn_027164ec(void* p) { return true; }

extern "C" bool fn_027164f4(void* p) { return false; }

extern "C" bool fn_027164fc(void* p) { return false; }

extern "C" bool fn_02716504(void*) { return true; }

extern "C" void fn_0271650c(void*) {}

extern "C" int fn_0271651c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02716524(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02716544(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0271654c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c88c, data_1048c890, data_1011be10, Token,
                            data_10485ed8, data_10486e88, data_1011be00, Token, data_10485ed0,
                            data_10486d38, data_1011bdf0);

extern "C" bool fn_02716558(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
