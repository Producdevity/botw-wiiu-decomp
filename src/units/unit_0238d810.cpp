#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_020ea5bc(void* object, unsigned flags);

extern "C" void fn_0238d5ac(void* object, unsigned flags) {
    teardown::destroy<fn_020ea5bc, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_020eb244(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10096748;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x4C];
    unsigned char member_4c[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0238d7ac(void* object) {
    TypeRecord record;

    fn_020eb244(object);
    record.base = &data_10263910;
    record.type = &data_10096748;
    fn_030e9be0(object, static_cast<SubobjectOwner*>(object)->member_4c, &record.type);
}

extern "C" bool fn_0238da38(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0238da44(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0238da50(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0238da5c(void* p) { return false; }

extern "C" bool fn_0238da64(void* p) { return true; }

extern "C" bool fn_0238da6c(void* p) { return false; }

extern "C" bool fn_0238da74(void* p) { return false; }

extern "C" void* fn_0238da80(void*, void*) { return 0; }

extern "C" int fn_0238da88(const void*) { return 0; }

extern "C" bool fn_0238da90(void* p) { return true; }

extern "C" void* fn_0238da98(const void*) { return 0; }

extern "C" bool fn_0238daa0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0238dab4(void*) {}

extern "C" void* fn_0238dab8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0238dac0(void*, const void*) { return true; }

extern "C" bool fn_0238dad0(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a368, data_1048a36c, data_1009672c, Pointer,
                            data_10486d68, data_10486d6c, data_1009671c, Pointer, data_10485ed4,
                            data_10486d3c, data_1009670c, Pointer, data_10485ed0, data_10486d38,
                            data_100966fc);

extern "C" bool fn_0238dad8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
