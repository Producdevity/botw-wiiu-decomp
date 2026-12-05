#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1008c278[];

extern "C" void* fn_0234d194(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1008c278;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0234d200(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0234d288(void*, void*) { return true; }

extern "C" unsigned data_104ba90c;

extern "C" float data_104ba910;

extern "C" float data_104ba914;

extern "C" unsigned data_104ba918;

extern "C" const float data_1008c270;

extern "C" const float data_1008c274;

extern "C" void fn_0234d3f8() {
    data_104ba90c = 0;
    data_104ba910 = data_1008c270;
    data_104ba914 = data_1008c274;
    data_104ba918 = 0x8004efu;
}

extern "C" bool fn_0234d438(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0234d47c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0234d488(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0234d494(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0234d4a0(void*) { return false; }

extern "C" bool fn_0234d4a8(void*) { return false; }

extern "C" void fn_0234d4b4(void*) {}

extern "C" bool fn_0234d4b8(void* p) { return false; }

extern "C" bool fn_0234d4c0(void* p) { return false; }

extern "C" bool fn_0234d4c8(void*) { return true; }

extern "C" void fn_0234d4d0(void*) {}

extern "C" void* fn_0234d4d4(void*, void*) { return 0; }

extern "C" int fn_0234d4dc(const void*) { return 0; }

extern "C" bool fn_0234d4e4(void*, void*, void*) { return true; }

extern "C" void* fn_0234d4ec(const void*) { return 0; }

extern "C" bool fn_0234d4f4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0234d508(void*) {}

extern "C" void* fn_0234d50c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0234d6a8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489ffc, data_1048a000, data_1008c254, Token,
                            data_10485ed4, data_10486d3c, data_1008c244, Token, data_10485ed0,
                            data_10486d38, data_1008c234);

extern "C" bool fn_0234d6b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
