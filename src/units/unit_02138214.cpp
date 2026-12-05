#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1002a270;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02137724(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1002a270;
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

extern "C" void fn_021377b8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0213780c(void* p) { return true; }

extern "C" bool fn_02138268(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02138274(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02138280(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0213828c(void* p) { return false; }

extern "C" bool fn_02138294(void* p) { return false; }

extern "C" bool fn_0213829c(void* p) { return true; }

extern "C" bool fn_021382a4(void* p) { return false; }

extern "C" bool fn_021382ac(void* p) { return false; }

extern "C" bool fn_021382b4(void* p) { return true; }

extern "C" void* fn_021382c0(void*, void*) { return 0; }

extern "C" int fn_021382c8(const void*) { return 0; }

extern "C" bool fn_021382d0(void* p) { return true; }

extern "C" void* fn_021382d8(const void*) { return 0; }

extern "C" bool fn_021382e0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021382f4(void*) {}

extern "C" void* fn_021382f8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021384b0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487bb4, data_10487bb8, data_1002a1c4, Token,
                            data_10485ed4, data_10486d3c, data_1002a1b4, Token, data_10485ed0,
                            data_10486d38, data_1002a1a4);

extern "C" bool fn_021384b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
