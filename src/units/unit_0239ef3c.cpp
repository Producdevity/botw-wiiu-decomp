#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0239eb54(void* storage) {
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

extern "C" int data_10099da8;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0239eb94(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_10099da8;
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

extern "C" void fn_0239ec28(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0239edc4(void* p) { return true; }

extern "C" bool fn_0239f150(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0239f15c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0239f168(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0239f174(void* p) { return false; }

extern "C" bool fn_0239f17c(void* p) { return false; }

extern "C" bool fn_0239f18c(void* p) { return false; }

extern "C" bool fn_0239f194(void* p) { return false; }

extern "C" bool fn_0239f19c(void* p) { return true; }

extern "C" void* fn_0239f1a8(void*, void*) { return 0; }

extern "C" int fn_0239f1b0(const void*) { return 0; }

extern "C" bool fn_0239f1b8(void* p) { return true; }

extern "C" void* fn_0239f1c0(const void*) { return 0; }

extern "C" bool fn_0239f1c8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0239f1dc(void*) {}

extern "C" void* fn_0239f1e0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0239f39c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a47c, data_1048a480, data_10099d74, Token,
                            data_10485ed4, data_10486d3c, data_10099d64, Token, data_10485ed0,
                            data_10486d38, data_10099d54);

extern "C" bool fn_0239f3a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
