#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0326c2f8(void* object) {
    *(int*)object = 0;
    *(unsigned char*)((char*)object + 4) = 0;
}

extern "C" int fn_0326c308(void* p) { return -1; }

extern "C" bool fn_0326c310(void* p) { return false; }

extern "C" bool fn_0326c318(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0326c320(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" int data_1029b95c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0326c360(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1029b95c;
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

extern "C" void fn_0326c3f4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0326c600(void* p) { return true; }

extern "C" bool fn_0326ce90(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0326ce9c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0326cea8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0326ceb4(void* p) { return false; }

extern "C" bool fn_0326cebc(void* p) { return false; }

extern "C" bool fn_0326cecc(void* p) { return false; }

extern "C" bool fn_0326ced4(void* p) { return false; }

extern "C" bool fn_0326cedc(void* p) { return true; }

extern "C" void* fn_0326cee8(void*, void*) { return 0; }

extern "C" int fn_0326cef0(const void*) { return 0; }

extern "C" bool fn_0326cef8(void* p) { return true; }

extern "C" void* fn_0326cf00(const void*) { return 0; }

extern "C" bool fn_0326cf08(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0326cf1c(void*) {}

extern "C" void* fn_0326cf20(const void*, unsigned int) { return 0; }

extern "C" bool fn_0326d0dc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490128, data_10492934, data_1029b738, Token,
                            data_10485ed4, data_10486d3c, data_1029b728, Token, data_10485ed0,
                            data_10486d38, data_1029b718);

extern "C" bool fn_0326d0e4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
