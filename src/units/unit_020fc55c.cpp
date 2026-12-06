#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef float f32;

extern "C" float fn_0344e848(void*);

extern "C" void* fn_037966a8(void*);

extern "C" f32 data_100203a4;

extern "C" f32 fn_020fbb40(void** handle) {
    void* target;

    target = fn_037966a8(*handle);
    if (target != 0) {
        return fn_0344e848(target);
    }
    return data_100203a4;
}

extern "C" int fn_02c1b6c0(void*, void*);

extern "C" void fn_020fbfd4(void* object) { fn_02c1b6c0(*(void**)object, 0); }

extern "C" void fn_020fbbfc(void*, float);

extern "C" void fn_020fbcf8(void*, float);

extern "C" void fn_0294f828(void*, void*);

namespace {
struct OwnerFloatPairView {
    void* owner;
    char unknown_4[0x74];
    float value_78;
    float value_7c;
};
} // namespace

extern "C" void fn_020fc170(void* object) {
    OwnerFloatPairView* view = static_cast<OwnerFloatPairView*>(object);
    fn_020fbbfc(object, view->value_78);
    fn_020fbcf8(object, view->value_7c);
    fn_0294f828(view->owner, (char*)object + 0x54);
}

extern "C" void* fn_037966a8(void* object);

extern "C" void fn_02b744a0(void* object, float value);

extern "C" void fn_020fc518(void* p) {
    void* object = fn_037966a8(*(void**)p);
    if (object)
        fn_02b744a0(object, **(float**)((char*)p + 20));
}

extern "C" bool fn_020fc5b0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_020fc5f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020fc600(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020fc60c(void* p) { return false; }

extern "C" bool fn_020fc614(void* p) { return false; }

extern "C" bool fn_020fc61c(void* p) { return true; }

extern "C" bool fn_020fc624(void* p) { return true; }

extern "C" bool fn_020fc62c(void* p) { return false; }

extern "C" bool fn_020fc634(void* p) { return false; }

extern "C" bool fn_020fc63c(void* p) { return true; }

extern "C" void* fn_020fc648(void*, void*) { return 0; }

extern "C" int fn_020fc650(const void*) { return 0; }

extern "C" bool fn_020fc658(void* p) { return true; }

extern "C" void* fn_020fc660(const void*) { return 0; }

extern "C" bool fn_020fc668(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020fc67c(void*) {}

extern "C" void* fn_020fc680(const void*, unsigned int) { return 0; }

extern "C" bool fn_020fc818(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048780c, data_10487810, data_10020394, Pointer,
                            data_10487130, data_10487158, data_1002035c, Pointer, data_10485ed4,
                            data_10486d3c, data_1002034c, Pointer, data_10485ed0, data_10486d38,
                            data_1002033c);

extern "C" bool fn_020fc820(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
