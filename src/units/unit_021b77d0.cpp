#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_021b712c(void* storage) {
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

extern "C" unsigned char data_10041170[];

extern "C" void* fn_021b716c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10041170;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021b71d8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021b7394(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021b73d8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021b73e4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021b73f0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021b73fc(void*) { return false; }

extern "C" bool fn_021b7404(void*) { return false; }

extern "C" bool fn_021b740c(void*, void*) { return true; }

extern "C" void fn_021b7418(void*) {}

extern "C" bool fn_021b741c(void* p) { return false; }

extern "C" bool fn_021b7424(void* p) { return false; }

extern "C" bool fn_021b742c(void*) { return true; }

extern "C" void fn_021b7434(void*) {}

extern "C" void* fn_021b7438(void*, void*) { return 0; }

extern "C" int fn_021b7440(const void*) { return 0; }

extern "C" bool fn_021b7448(void*, void*, void*) { return true; }

extern "C" void* fn_021b7450(const void*) { return 0; }

extern "C" bool fn_021b7458(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021b746c(void*) {}

extern "C" void* fn_021b7470(const void*, unsigned int) { return 0; }

extern "C" bool fn_021b760c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048848c, data_10488490, data_10041154, Token,
                            data_10485ed4, data_10486d3c, data_10041144, Token, data_10485ed0,
                            data_10486d38, data_10041134);

extern "C" bool fn_021b7614(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_021b76d0(void* p) { return true; }

extern "C" unsigned char data_100412a8[];

extern "C" void* fn_021b76d8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100412a8;
    return storage;
}

extern "C" void fn_021b773c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021b77c4(void*, void*) { return true; }

extern "C" unsigned data_104a9484;

extern "C" float data_104a9488;

extern "C" float data_104a948c;

extern "C" unsigned data_104a9490;

extern "C" const float data_100412a0;

extern "C" const float data_100412a4;

extern "C" void fn_021b77d0() {
    data_104a9484 = 0;
    data_104a9488 = data_100412a0;
    data_104a948c = data_100412a4;
    data_104a9490 = 0x8004efu;
}

extern "C" bool fn_021b7810(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021b781c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021b7828(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021b7834(void*) { return false; }

extern "C" bool fn_021b783c(void*) { return false; }

extern "C" void fn_021b7848(void*) {}

extern "C" bool fn_021b784c(void* p) { return false; }

extern "C" bool fn_021b7854(void* p) { return false; }

extern "C" bool fn_021b785c(void*) { return true; }

extern "C" void fn_021b7864(void*) {}

extern "C" void* fn_021b7868(void*, void*) { return 0; }

extern "C" int fn_021b7870(const void*) { return 0; }

extern "C" bool fn_021b7878(void*, void*, void*) { return true; }

extern "C" void* fn_021b7880(const void*) { return 0; }

extern "C" bool fn_021b7888(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021b789c(void*) {}

extern "C" void* fn_021b78a0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021b78ac(void*, const void*) { return true; }
