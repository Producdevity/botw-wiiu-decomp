#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100a4578[];

extern "C" void* fn_023d9b88(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100a4578;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    *(unsigned*)((char*)storage + 28) = 0;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023d9c08(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023d9c5c(void*, void*) { return true; }

extern "C" void fn_030ea2cc(void*);

extern "C" int fn_03794838(void*, void*, void*);

extern "C" void fn_023d9e04(void* object) {
    if (fn_03794838(object, 0, 0) != 0) {
        fn_030ea2cc(object);
    }
}

extern "C" unsigned char data_100a454c[];

extern "C" unsigned char data_100a4554[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" void fn_023d9f54(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100a454c;
        fn_030e9ff4(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100a4554;
    }
    fn_030ea284(self, (char*)self + 20, &key);
}

extern "C" bool fn_023da008(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023da014(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023da020(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023da02c(void*) { return false; }

extern "C" bool fn_023da034(void*) { return false; }

extern "C" bool fn_023da03c(void* p) { return true; }

extern "C" bool fn_023da044(void* p) { return false; }

extern "C" bool fn_023da04c(void* p) { return false; }

extern "C" bool fn_023da054(void*) { return true; }

extern "C" void fn_023da05c(void*) {}

extern "C" void* fn_023da060(void*, void*) { return 0; }

extern "C" int fn_023da068(const void*) { return 0; }

extern "C" bool fn_023da070(void*, void*, void*) { return true; }

extern "C" void* fn_023da078(const void*) { return 0; }

extern "C" bool fn_023da080(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023da094(void*) {}

extern "C" void* fn_023da098(const void*, unsigned int) { return 0; }

extern "C" bool fn_023da0a0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a7b8, data_1048a7bc, data_100a4444, Token,
                            data_10485ed4, data_10486d3c, data_100a4434, Token, data_10485ed0,
                            data_10486d38, data_100a4424);

extern "C" bool fn_023da0a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
