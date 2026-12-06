#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100c8a90[];

extern "C" void* fn_024ca1a4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100c8a90;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    *(unsigned char*)((char*)storage + 40) = 1;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_024ca21c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_024ca270(void*, void*) { return true; }

extern "C" void fn_024cab1c(void*) {}

extern "C" bool fn_024cace4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_024cad28(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024cad34(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024cad40(void*) { return false; }

extern "C" bool fn_024cad48(void*) { return false; }

extern "C" bool fn_024cad50(void* p) { return true; }

extern "C" bool fn_024cad58(void* p) { return false; }

extern "C" bool fn_024cad60(void* p) { return false; }

extern "C" bool fn_024cad68(void*) { return true; }

extern "C" void fn_024cad70(void*) {}

extern "C" int fn_024caf10(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_024caf18(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_024caf38(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024caf40(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b210, data_1048b20c, data_100c8a10, Token,
                            data_10485ed8, data_10486e88, data_100c8a00, Token, data_10485ed0,
                            data_10486d38, data_100c89f0);

extern "C" bool fn_024caf4c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
