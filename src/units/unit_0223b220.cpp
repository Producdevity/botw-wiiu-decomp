#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1005ea8c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0223ad54(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1005ea8c;
    void* member = (char*)storage + 16;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0223ade8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0223ae3c(void* p) { return true; }

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" unsigned char data_1005ea70[];

extern "C" void fn_0223b1e0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005ea70;
    }
    fn_030e9aa8(self, (char*)self + 16, &key);
}

extern "C" bool fn_0223b448(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0223b454(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0223b460(void* p) { return false; }

extern "C" bool fn_0223b468(void* p) { return false; }

extern "C" bool fn_0223b470(void* p) { return true; }

extern "C" bool fn_0223b478(void* p) { return false; }

extern "C" bool fn_0223b480(void* p) { return false; }

extern "C" bool fn_0223b488(void* p) { return true; }

extern "C" void* fn_0223b494(void*, void*) { return 0; }

extern "C" int fn_0223b49c(const void*) { return 0; }

extern "C" bool fn_0223b4a4(void* p) { return true; }

extern "C" void* fn_0223b4ac(const void*) { return 0; }

extern "C" bool fn_0223b4b4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0223b4c8(void*) {}

extern "C" void* fn_0223b4cc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0223b4d4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488f4c, data_10488f50, data_1005e9ec, Token,
                            data_10485ed4, data_10486d3c, data_1005e9dc, Token, data_10485ed0,
                            data_10486d38, data_1005e9cc);

extern "C" bool fn_0223b4dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
