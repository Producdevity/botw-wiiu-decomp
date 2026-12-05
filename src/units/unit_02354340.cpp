#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef void (*Action)(void*);

extern "C" unsigned fn_02353f0c(void* p) {
    char* object = (char*)p + 72;
    void* const* vtable = *(void* const* const*)((char*)p + 76);
    ((Action)vtable[7])(object);
    return *(unsigned*)object;
}

extern "C" int data_1008cf34;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02353f4c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1008cf34;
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

extern "C" void fn_02353fec(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02354040(void* p) { return true; }

extern "C" bool fn_02354554(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02354598(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023545a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023545b0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023545bc(void* p) { return false; }

extern "C" bool fn_023545c4(void* p) { return false; }

extern "C" bool fn_023545cc(void* p) { return true; }

extern "C" bool fn_023545d4(void* p) { return false; }

extern "C" bool fn_023545dc(void* p) { return false; }

extern "C" bool fn_023545e4(void* p) { return true; }

extern "C" void* fn_023545f0(void*, void*) { return 0; }

extern "C" int fn_023545f8(const void*) { return 0; }

extern "C" bool fn_02354600(void* p) { return true; }

extern "C" void* fn_02354608(const void*) { return 0; }

extern "C" bool fn_02354610(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02354624(void*) {}

extern "C" void* fn_02354628(const void*, unsigned int) { return 0; }

extern "C" bool fn_02354970(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a03c, data_1048a040, data_1008cef4, Token,
                            data_10485ed4, data_10486d3c, data_1008cee4, Token, data_10485ed0,
                            data_10486d38, data_1008ced4);

extern "C" bool fn_02354978(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
