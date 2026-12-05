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

extern "C" void* fn_03112390(void* storage) {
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

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1028117c[];

extern "C" void* fn_031123d0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1028117c;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_03112434(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_031124f8(void* p) { return true; }

extern "C" void fn_03112500() {}

extern "C" unsigned data_1054b0b8;

extern "C" float data_1054b0bc;

extern "C" float data_1054b0c0;

extern "C" unsigned data_1054b0c4;

extern "C" const float data_10281174;

extern "C" const float data_10281178;

extern "C" void fn_03112504() {
    data_1054b0b8 = 0;
    data_1054b0bc = data_10281174;
    data_1054b0c0 = data_10281178;
    data_1054b0c4 = 0x8004efu;
}

extern "C" bool fn_03112544(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03112550(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0311255c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03112568(void*) { return false; }

extern "C" bool fn_03112570(void*) { return false; }

extern "C" void fn_0311257c(void*) {}

extern "C" bool fn_03112580(void* p) { return false; }

extern "C" bool fn_03112588(void* p) { return false; }

extern "C" bool fn_03112590(void*) { return true; }

extern "C" void fn_03112598(void*) {}

extern "C" void* fn_0311259c(void*, void*) { return 0; }

extern "C" int fn_031125a4(const void*) { return 0; }

extern "C" bool fn_031125ac(void*, void*, void*) { return true; }

extern "C" void* fn_031125b4(const void*) { return 0; }

extern "C" bool fn_031125bc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_031125d0(void*) {}

extern "C" void* fn_031125d4(const void*, unsigned int) { return 0; }

extern "C" bool fn_031125e0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487e38, data_10487e3c, data_10281164, Token,
                            data_10485ed4, data_10486d3c, data_10281154, Token, data_10485ed0,
                            data_10486d38, data_10281144);

extern "C" bool fn_031125e8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" int data_102812d0;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_031126a4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_102812d0;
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

extern "C" void fn_03112738(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}
