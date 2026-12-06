#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char fn_029ac770(void* p) { return *((unsigned char*)p + 100); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10178564[];

extern "C" void* fn_029ac778(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10178564;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_029ac7e8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_029ac83c(void*, void*) { return true; }

extern "C" unsigned data_104f6240;

extern "C" float data_104f6244;

extern "C" float data_104f6248;

extern "C" unsigned data_104f624c;

extern "C" const float data_1017855c;

extern "C" const float data_10178560;

extern "C" void fn_029accfc() {
    data_104f6240 = 0;
    data_104f6244 = data_1017855c;
    data_104f6248 = data_10178560;
    data_104f624c = 0x8004efu;
}

extern "C" bool fn_029acd3c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_029acd80(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_029acd8c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_029acd98(void*) { return false; }

extern "C" bool fn_029acda0(void*) { return false; }

extern "C" bool fn_029acda8(void* p) { return true; }

extern "C" bool fn_029acdb0(void* p) { return false; }

extern "C" bool fn_029acdb8(void* p) { return false; }

extern "C" bool fn_029acdc0(void*) { return true; }

extern "C" void fn_029acdc8(void*) {}

extern "C" int fn_029acf68(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_029acf70(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_029acf90(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029acf98(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e3e0, data_1048e3e4, data_101784cc, Token,
                            data_10485ed8, data_10486e88, data_101784bc, Token, data_10485ed0,
                            data_10486d38, data_101784ac);

extern "C" bool fn_029acfa4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
