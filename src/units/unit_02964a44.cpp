#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1016eff0[];

extern "C" void* fn_02964138(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1016eff0;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_029641a8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_029641fc(void*, void*) { return true; }

extern "C" void fn_029648bc(void*) {}

extern "C" bool fn_02964a98(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_02964be8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02964bf4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02964c00(void*) { return false; }

extern "C" bool fn_02964c08(void*) { return false; }

extern "C" bool fn_02964c10(void* p) { return true; }

extern "C" bool fn_02964c18(void* p) { return false; }

extern "C" bool fn_02964c20(void* p) { return false; }

extern "C" bool fn_02964c28(void*) { return true; }

extern "C" void fn_02964c30(void*) {}

extern "C" int fn_02964dd0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02964dd8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02964df8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02964e00(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e190, data_1048e194, data_1016ef48, Token,
                            data_10485ed8, data_10486e88, data_1016ef38, Token, data_10485ed0,
                            data_10486d38, data_1016ef28);

extern "C" bool fn_02964e0c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
