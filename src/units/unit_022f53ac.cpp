#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1007bfe0;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_022f4fd0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1007bfe0;
    *(int*)((char*)storage + 16) = 0;
    void* field = (char*)storage + 16;
    void* member = (char*)field + 4;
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

extern "C" void fn_022f5070(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022f5118(void* p) { return true; }

extern "C" bool fn_022f55c0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_022f5604(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022f5610(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022f561c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022f5628(void* p) { return false; }

extern "C" bool fn_022f5630(void* p) { return false; }

extern "C" bool fn_022f5640(void* p) { return false; }

extern "C" bool fn_022f5648(void* p) { return false; }

extern "C" bool fn_022f5650(void* p) { return true; }

extern "C" void* fn_022f565c(void*, void*) { return 0; }

extern "C" int fn_022f5664(const void*) { return 0; }

extern "C" bool fn_022f566c(void* p) { return true; }

extern "C" void* fn_022f5674(const void*) { return 0; }

extern "C" bool fn_022f567c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022f5690(void*) {}

extern "C" void* fn_022f5694(const void*, unsigned int) { return 0; }

extern "C" bool fn_022f59e0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489a50, data_10489a54, data_1007bfa0, Token,
                            data_10485ed4, data_10486d3c, data_1007bf90, Token, data_10485ed0,
                            data_10486d38, data_1007bf80);

extern "C" bool fn_022f59e8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
