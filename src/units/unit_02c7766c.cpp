#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c76f74(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02c76fc8(void* p) { return *((unsigned char*)p + 16); }

extern "C" void fn_02d6b514(void* owner);

extern "C" int fn_02d8e888(void* owner);

extern "C" void fn_02ddfcbc(void* owner);

extern "C" void fn_037945e8(void* object, float* value, float scale);

extern "C" float data_101cb9b4;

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

extern "C" void fn_02c773a4(void* object) {
    float value;
    void* owner;

    if (fn_02d8e888(static_cast<OwnerClassMethodTarget*>(object)->owner) == 0) {
        fn_02ddfcbc(static_cast<OwnerClassMethodTarget*>(object)->owner);
    }
    owner = static_cast<OwnerClassMethodTarget*>(object)->owner;
    value = data_101cb9b4;
    fn_037945e8((char*)owner + 0x1AE4, &value, ((Owner*)owner)->scale);
    static_cast<OwnerClassMethodTarget*>(object)->klass->method(object);
    fn_02d6b514(static_cast<OwnerClassMethodTarget*>(object)->owner);
}

extern "C" bool fn_02c78018(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c78024(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c78030(void* p) { return false; }

extern "C" bool fn_02c78038(void* p) { return false; }

extern "C" bool fn_02c78040(void* p) { return true; }

extern "C" bool fn_02c78048(void* p) { return true; }

extern "C" bool fn_02c78050(void* p) { return false; }

extern "C" bool fn_02c78058(void* p) { return false; }

extern "C" bool fn_02c78060(void* p) { return true; }

extern "C" void* fn_02c7806c(void*, void*) { return 0; }

extern "C" int fn_02c78074(const void*) { return 0; }

extern "C" bool fn_02c7807c(void* p) { return true; }

extern "C" void* fn_02c78084(const void*) { return 0; }

extern "C" bool fn_02c7808c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c780a0(void*) {}

extern "C" void* fn_02c780a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c780ac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048feb0, data_10490f2c, data_101cb7b8, Pointer,
                            data_1048999c, data_104899a0, data_101cb7a8, Pointer, data_10487130,
                            data_10487158, data_101cb798, Token, data_10485ed4, data_10486d3c,
                            data_101cb788, Token, data_10485ed0, data_10486d38, data_101cb778);

extern "C" bool fn_02c780b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
