#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_023fec98(void* object) {}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023fec9c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_02341598(void* object, unsigned flags);

extern "C" void fn_023feda4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02341598, 0, 0>(object, release_flags);
}

typedef int s32;

typedef float f32;

extern "C" void fn_023415f4(void*);

extern "C" float fn_02950a18(void*);

extern "C" float fn_02950a5c(void*);

namespace {
struct OwnerValueContext {
    void* owner;
    char unknown_4[0x30];
    s32 value_34;
    f32 value_38;
    f32 value_3c;
};
} // namespace

extern "C" void fn_023fedfc(void* object) {
    fn_023415f4(object);
    static_cast<OwnerValueContext*>(object)->value_38 =
        fn_02950a18(static_cast<OwnerValueContext*>(object)->owner);
    static_cast<OwnerValueContext*>(object)->value_3c =
        fn_02950a5c(static_cast<OwnerValueContext*>(object)->owner);
    static_cast<OwnerValueContext*>(object)->value_34 = 0;
}

extern "C" bool fn_023ffa3c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_023ffa80(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023ffa8c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023ffa98(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023ffaa4(void* p) { return false; }

extern "C" bool fn_023ffaac(void* p) { return false; }

extern "C" bool fn_023ffab4(void* p) { return true; }

extern "C" bool fn_023ffabc(void* p) { return false; }

extern "C" bool fn_023ffac4(void* p) { return false; }

extern "C" bool fn_023ffacc(void* p) { return true; }

extern "C" void* fn_023ffad8(void*, void*) { return 0; }

extern "C" int fn_023ffae0(const void*) { return 0; }

extern "C" bool fn_023ffae8(void* p) { return true; }

extern "C" void* fn_023ffaf0(const void*) { return 0; }

extern "C" bool fn_023ffaf8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023ffb0c(void*) {}

extern "C" void* fn_023ffb10(const void*, unsigned int) { return 0; }

extern "C" bool fn_023ffca8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a994, data_1048a990, data_100aa0a0, Pointer,
                            data_10489f4c, data_10489f50, data_100aa090, Pointer, data_10485ed4,
                            data_10486d3c, data_100aa080, Pointer, data_10485ed0, data_10486d38,
                            data_100aa070);

extern "C" bool fn_023ffcb0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
