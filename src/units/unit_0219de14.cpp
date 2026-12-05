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

extern "C" void* fn_0219d948(void* storage) {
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

extern "C" unsigned char data_1003cc0c[];

extern "C" void* fn_0219d988(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1003cc0c;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0219d9f8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0219da4c(void*, void*) { return true; }

extern "C" void fn_0219dbac(void*) {}

extern "C" bool fn_0219de54(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0219de98(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0219dea4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0219deb0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0219debc(void*) { return false; }

extern "C" bool fn_0219dec4(void*) { return false; }

extern "C" bool fn_0219decc(void* p) { return true; }

extern "C" bool fn_0219ded4(void* p) { return false; }

extern "C" bool fn_0219dedc(void* p) { return false; }

extern "C" bool fn_0219dee4(void*) { return true; }

extern "C" void fn_0219deec(void*) {}

extern "C" void* fn_0219def0(void*, void*) { return 0; }

extern "C" int fn_0219def8(const void*) { return 0; }

extern "C" bool fn_0219df00(void*, void*, void*) { return true; }

extern "C" void* fn_0219df08(const void*) { return 0; }

extern "C" bool fn_0219df10(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0219df24(void*) {}

extern "C" void* fn_0219df28(const void*, unsigned int) { return 0; }

extern "C" bool fn_0219e0c0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488304, data_10488308, data_1003cbb4, Token,
                            data_10485ed4, data_10486d3c, data_1003cba4, Token, data_10485ed0,
                            data_10486d38, data_1003cb94);

extern "C" bool fn_0219e0c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
