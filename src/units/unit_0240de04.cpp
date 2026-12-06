#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0240e9c8(void* object, unsigned flags);

extern "C" void fn_0240db68(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0240e9c8, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_0240ed58(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100ac92c;

namespace {
struct SubobjectOwner {
    char unknown_0[0x38];
    char member;
};
} // namespace

extern "C" void fn_0240dca0(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_0240ed58(object);
    registration.second = &data_10263910;
    registration.first = &data_100ac92c;
    fn_030e9be0(object, &static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" bool fn_0240de58(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0240de64(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0240de70(void* p) { return false; }

extern "C" bool fn_0240de78(void* p) { return false; }

extern "C" bool fn_0240de80(void* p) { return true; }

extern "C" bool fn_0240de88(void* p) { return false; }

extern "C" bool fn_0240de90(void* p) { return false; }

extern "C" bool fn_0240de98(void* p) { return true; }

extern "C" void* fn_0240dea4(void*, void*) { return 0; }

extern "C" int fn_0240deac(const void*) { return 0; }

extern "C" bool fn_0240deb4(void* p) { return true; }

extern "C" void* fn_0240debc(const void*) { return 0; }

extern "C" bool fn_0240dec4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0240ded8(void*) {}

extern "C" void* fn_0240dedc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0240dee4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048aa8c, data_1048aa90, data_100ac91c, Pointer,
                            data_1048aa84, data_1048aa88, data_100ac90c, Pointer, data_10485ed4,
                            data_10486d3c, data_100ac8fc, Pointer, data_10485ed0, data_10486d38,
                            data_100ac8ec);

extern "C" bool fn_0240df54(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
