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

extern "C" void* fn_02162b4c(void* storage) {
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

extern "C" unsigned char data_10032994[];

extern "C" void* fn_02162b8c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10032994;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02162bf0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02162c48(void*, void*) { return true; }

extern "C" bool fn_02162e68(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02162e74(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02162e80(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02162e8c(void*) { return false; }

extern "C" bool fn_02162e94(void*) { return false; }

extern "C" void fn_02162ea0(void*) {}

extern "C" bool fn_02162ea4(void* p) { return false; }

extern "C" bool fn_02162eac(void* p) { return false; }

extern "C" bool fn_02162eb4(void*) { return true; }

extern "C" void fn_02162ebc(void*) {}

extern "C" void* fn_02162ec0(void*, void*) { return 0; }

extern "C" int fn_02162ec8(const void*) { return 0; }

extern "C" bool fn_02162ed0(void*, void*, void*) { return true; }

extern "C" void* fn_02162ed8(const void*) { return 0; }

extern "C" bool fn_02162ee0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02162ef4(void*) {}

extern "C" void* fn_02162ef8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02162f04(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487f10, data_10487f14, data_10032970, Token,
                            data_10485ed4, data_10486d3c, data_10032960, Token, data_10485ed0,
                            data_10486d38, data_10032950);

extern "C" bool fn_02162f0c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
