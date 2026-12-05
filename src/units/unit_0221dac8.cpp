#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10058f68[];

extern "C" void* fn_0221d928(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10058f68;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0221d998(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" int fn_0221d9ec() { return 1; }

extern "C" void fn_0221d9f4(char* self) {
    if (**(unsigned char**)(self + 20) == 0)
        return;
    *(unsigned char*)(self + 11) |= 4;
}

extern "C" void fn_0221da14(void*) {}

extern "C" void fn_0221da18() {}

extern "C" unsigned char data_10058f44[];

extern "C" unsigned char data_10058f50[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_0221da1c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10058f44;
        fn_030e9b44(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10058f50;
    }
    fn_030e9d18(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104ad8dc;

extern "C" float data_104ad8e0;

extern "C" float data_104ad8e4;

extern "C" unsigned data_104ad8e8;

extern "C" const float data_10058f60;

extern "C" const float data_10058f64;

extern "C" void fn_0221dac8() {
    data_104ad8dc = 0;
    data_104ad8e0 = data_10058f60;
    data_104ad8e4 = data_10058f64;
    data_104ad8e8 = 0x8004efu;
}

extern "C" bool fn_0221db08(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0221db14(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0221db20(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0221db2c(void* p) { return false; }

extern "C" bool fn_0221db34(void* p) { return false; }

extern "C" bool fn_0221db3c(void* p) { return true; }

extern "C" bool fn_0221db44(void* p) { return false; }

extern "C" bool fn_0221db4c(void* p) { return false; }

extern "C" bool fn_0221db54(void* p) { return true; }

extern "C" void* fn_0221db60(void*, void*) { return 0; }

extern "C" int fn_0221db68(const void*) { return 0; }

extern "C" bool fn_0221db70(void* p) { return true; }

extern "C" void* fn_0221db78(const void*) { return 0; }

extern "C" bool fn_0221db80(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0221db94(void*) {}

extern "C" void* fn_0221db98(const void*, unsigned int) { return 0; }

extern "C" bool fn_0221dba0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487c80, data_10487c84, data_10058f34, Token,
                            data_10485ed4, data_10486d3c, data_10058f24, Token, data_10485ed0,
                            data_10486d38, data_10058f14);

extern "C" bool fn_0221dba8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
