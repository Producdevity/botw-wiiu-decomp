#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009b9e8[];

extern "C" void* fn_023a6f04(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1009b9e8;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023a6f68(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

namespace {
struct Owner {
    char padding_0[0x364];
    int flags;
};
} // namespace

extern "C" int fn_023a6fbc(void** object) {
    Owner* owner = static_cast<Owner*>(*object);
    if (owner != 0) {
        owner->flags |= 8;
    }
    return 0;
}

extern "C" bool fn_023a6fdc(void*, void*) { return true; }

extern "C" unsigned data_104bf8d8;

extern "C" float data_104bf8dc;

extern "C" float data_104bf8e0;

extern "C" unsigned data_104bf8e4;

extern "C" const float data_1009b9e0;

extern "C" const float data_1009b9e4;

extern "C" void fn_023a6fe8() {
    data_104bf8d8 = 0;
    data_104bf8dc = data_1009b9e0;
    data_104bf8e0 = data_1009b9e4;
    data_104bf8e4 = 0x8004efu;
}

extern "C" bool fn_023a7028(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023a7034(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023a7040(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023a704c(void*) { return false; }

extern "C" bool fn_023a7054(void*) { return false; }

extern "C" void fn_023a7060(void*) {}

extern "C" bool fn_023a7064(void* p) { return false; }

extern "C" bool fn_023a706c(void* p) { return false; }

extern "C" bool fn_023a7074(void*) { return true; }

extern "C" void fn_023a707c(void*) {}

extern "C" void* fn_023a7080(void*, void*) { return 0; }

extern "C" int fn_023a7088(const void*) { return 0; }

extern "C" bool fn_023a7090(void*, void*, void*) { return true; }

extern "C" void* fn_023a7098(const void*) { return 0; }

extern "C" bool fn_023a70a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023a70b4(void*) {}

extern "C" void* fn_023a70b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a70c4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a514, data_1048a518, data_1009b9d0, Token,
                            data_10485ed4, data_10486d3c, data_1009b9c0, Token, data_10485ed0,
                            data_10486d38, data_1009b9b0);

extern "C" bool fn_023a70cc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
