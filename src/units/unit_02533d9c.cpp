#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100d7f68[];

extern "C" void* fn_02533714(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100d7f68;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02533780(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_025337d4(void*, void*) { return true; }

extern "C" void fn_02533d58(void*) {}

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" unsigned char data_100d7f54[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02533d5c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d7f54;
    }
    fn_030e9d18(self, (char*)self + 32, &key);
}

extern "C" bool fn_02533ee8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02533ef4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02533f00(void*) { return false; }

extern "C" bool fn_02533f08(void*) { return false; }

extern "C" bool fn_02533f10(void* p) { return true; }

extern "C" bool fn_02533f18(void* p) { return false; }

extern "C" bool fn_02533f20(void* p) { return false; }

extern "C" bool fn_02533f28(void*) { return true; }

extern "C" void fn_02533f30(void*) {}

extern "C" int fn_02533f40(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02533f48(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02533f68(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02533f70(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b72c, data_1048b730, data_100d7ec4, Token,
                            data_10485ed8, data_10486e88, data_100d7eb4, Token, data_10485ed0,
                            data_10486d38, data_100d7ea4);

extern "C" bool fn_02533f7c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
