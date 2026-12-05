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

extern "C" void* fn_021c8f60(void* storage) {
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

extern "C" void* fn_021c6b5c(void*, const void*);

extern "C" unsigned char data_10044c20[];

extern "C" void* fn_021c8fa0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_021c6b5c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10044c20;
    return storage;
}

extern "C" void fn_021c6bec(void* object, unsigned flags);

extern "C" void fn_021c9004(void* object, unsigned flags) {
    teardown::destroy<fn_021c6bec, 0, 0>(object, flags);
}

extern "C" bool fn_021c9904(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021c9910(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021c991c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021c9928(void*) { return false; }

extern "C" bool fn_021c9930(void*) { return false; }

extern "C" bool fn_021c9938(void* p) { return true; }

extern "C" bool fn_021c9940(void* p) { return false; }

extern "C" bool fn_021c9948(void* p) { return false; }

extern "C" bool fn_021c9950(void*) { return true; }

extern "C" void fn_021c9958(void*) {}

extern "C" void* fn_021c995c(void*, void*) { return 0; }

extern "C" int fn_021c9964(const void*) { return 0; }

extern "C" bool fn_021c996c(void*, void*, void*) { return true; }

extern "C" void* fn_021c9974(const void*) { return 0; }

extern "C" bool fn_021c997c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021c9990(void*) {}

extern "C" void* fn_021c9994(const void*, unsigned int) { return 0; }

extern "C" bool fn_021c999c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104885d0, data_104885d4, data_10044a18, Pointer,
                            data_104885c0, data_104885c4, data_10044a08, Pointer, data_10485ed4,
                            data_10486d3c, data_100449f8, Pointer, data_10485ed0, data_10486d38,
                            data_100449e8);

extern "C" bool fn_021c99a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
