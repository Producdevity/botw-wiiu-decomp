#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02d6b514(void* owner);

extern "C" int fn_02d8e888(void* owner);

extern "C" void fn_02ddfcbc(void* owner);

extern "C" void fn_037945e8(void* object, float* value, float scale);

extern "C" float data_101d4744;

namespace {
struct Owner {
    char unknown_0[0x12B8];
    float scale;
};

struct Class {
    char unknown_0[0x104];
    void (*method)(void*);
};

struct OwnerClassMethodTarget {
    void* owner;
    char unknown_4[8];
    Class* klass;
};
} // namespace

extern "C" void fn_02cb2204(void* object) {
    float value;
    void* owner;

    if (fn_02d8e888(static_cast<OwnerClassMethodTarget*>(object)->owner) == 0) {
        fn_02ddfcbc(static_cast<OwnerClassMethodTarget*>(object)->owner);
    }
    owner = static_cast<OwnerClassMethodTarget*>(object)->owner;
    value = data_101d4744;
    fn_037945e8((char*)owner + 0x1AE4, &value, ((Owner*)owner)->scale);
    static_cast<OwnerClassMethodTarget*>(object)->klass->method(object);
    fn_02d6b514(static_cast<OwnerClassMethodTarget*>(object)->owner);
}

extern "C" bool fn_02cb2e60(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cb2e6c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cb2e78(void* p) { return false; }

extern "C" bool fn_02cb2e80(void* p) { return false; }

extern "C" bool fn_02cb2e88(void* p) { return true; }

extern "C" bool fn_02cb2e90(void* p) { return true; }

extern "C" bool fn_02cb2e98(void* p) { return false; }

extern "C" bool fn_02cb2ea0(void* p) { return false; }

extern "C" bool fn_02cb2ea8(void* p) { return true; }

extern "C" void* fn_02cb2eb4(void*, void*) { return 0; }

extern "C" int fn_02cb2ebc(const void*) { return 0; }

extern "C" bool fn_02cb2ec4(void* p) { return true; }

extern "C" void* fn_02cb2ecc(const void*) { return 0; }

extern "C" bool fn_02cb2ed4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cb2ee8(void*) {}

extern "C" void* fn_02cb2eec(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cb2ef4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ffb8, data_10491058, data_101d4548, Pointer,
                            data_1048999c, data_104899a0, data_101d4538, Pointer, data_10487130,
                            data_10487158, data_101d4528, Token, data_10485ed4, data_10486d3c,
                            data_101d4518, Token, data_10485ed0, data_10486d38, data_101d4508);

extern "C" bool fn_02cb2efc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
