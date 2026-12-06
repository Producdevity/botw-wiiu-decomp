#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0233c08c(void* p) { return (char*)p + 52; }

extern "C" void fn_0233ab60(void* object, unsigned flags);

extern "C" void fn_0233c12c(void* object, unsigned flags) {
    teardown::destroy<fn_0233ab60, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_0233aecc(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100888b0;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x2C];
    unsigned char member_2c[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0233c258(void* object) {
    TypeRecord record;

    fn_0233aecc(object);
    record.base = &data_10263910;
    record.type = &data_100888b0;
    fn_030e9b44(object, static_cast<SubobjectOwner*>(object)->member_2c, &record.type);
}

extern "C" unsigned data_104b9950;

extern "C" float data_104b9954;

extern "C" float data_104b9958;

extern "C" unsigned data_104b995c;

extern "C" const float data_100888bc;

extern "C" const float data_100888c0;

extern "C" void fn_0233c2ac() {
    data_104b9950 = 0;
    data_104b9954 = data_100888bc;
    data_104b9958 = data_100888c0;
    data_104b995c = 0x8004efu;
}

extern "C" bool fn_0233c2ec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0233c2f8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0233c304(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0233c310(void* p) { return false; }

extern "C" bool fn_0233c318(void* p) { return false; }

extern "C" bool fn_0233c320(void* p) { return true; }

extern "C" bool fn_0233c328(void* p) { return false; }

extern "C" bool fn_0233c330(void* p) { return false; }

extern "C" bool fn_0233c338(void* p) { return true; }

extern "C" void* fn_0233c344(void*, void*) { return 0; }

extern "C" int fn_0233c34c(const void*) { return 0; }

extern "C" bool fn_0233c354(void* p) { return true; }

extern "C" void* fn_0233c35c(const void*) { return 0; }

extern "C" bool fn_0233c364(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0233c378(void*) {}

extern "C" void* fn_0233c37c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0233c384(void*, const void*) { return true; }

extern "C" void* fn_0233c38c(void* p) { return (char*)p + 20; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489edc, data_10489ee0, data_10088888, Pointer,
                            data_10489ecc, data_10489ed0, data_10088878, Pointer, data_10485ed4,
                            data_10486d3c, data_10088868, Pointer, data_10485ed0, data_10486d38,
                            data_10088858);

extern "C" bool fn_0233c394(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
