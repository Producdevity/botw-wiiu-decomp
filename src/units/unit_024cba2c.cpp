#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100c8de0[];

extern "C" void* fn_024cb378(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100c8de0;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_024cb3e4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_024cb438(void*, void*) { return true; }

extern "C" unsigned data_104cba44;

extern "C" float data_104cba48;

extern "C" float data_104cba4c;

extern "C" unsigned data_104cba50;

extern "C" const float data_100c8dd8;

extern "C" const float data_100c8ddc;

extern "C" void fn_024cba2c() {
    data_104cba44 = 0;
    data_104cba48 = data_100c8dd8;
    data_104cba4c = data_100c8ddc;
    data_104cba50 = 0x8004efu;
}

extern "C" bool fn_024cba6c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_024cbbbc(void*) { return false; }

extern "C" bool fn_024cbbc4(void*) { return false; }

extern "C" bool fn_024cbbcc(void* p) { return true; }

extern "C" bool fn_024cbbd4(void* p) { return false; }

extern "C" bool fn_024cbbdc(void* p) { return false; }

extern "C" bool fn_024cbbe4(void*) { return true; }

extern "C" void fn_024cbbec(void*) {}

extern "C" int fn_024cbd8c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_024cbd94(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_024cbdb4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024cbdbc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b238, data_1048b234, data_100c8d64, Token,
                            data_10485ed8, data_10486e88, data_100c8d54, Token, data_10485ed0,
                            data_10486d38, data_100c8d44);

extern "C" bool fn_024cbdc8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
