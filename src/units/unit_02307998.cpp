#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022c0478(void*, const void*);

extern "C" unsigned char data_1007fbe4[];

extern "C" void* fn_02306130(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(112);
        if (!storage)
            return storage;
    }
    fn_022c0478(storage, arg);
    *(const void**)((char*)storage + 12) = data_1007fbe4;
    return storage;
}

extern "C" bool fn_023061f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02306200(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0230620c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02306218(void*) { return false; }

extern "C" bool fn_02306220(void*) { return false; }

extern "C" bool fn_02306228(void* p) { return true; }

extern "C" bool fn_02306230(void* p) { return false; }

extern "C" bool fn_02306238(void* p) { return false; }

extern "C" bool fn_02306240(void*) { return true; }

extern "C" void fn_02306248(void*) {}

extern "C" void* fn_0230624c(void*, void*) { return 0; }

extern "C" int fn_02306254(const void*) { return 0; }

extern "C" bool fn_0230625c(void*, void*, void*) { return true; }

extern "C" void* fn_02306264(const void*) { return 0; }

extern "C" bool fn_0230626c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02306280(void*) {}

extern "C" void* fn_02306284(const void*, unsigned int) { return 0; }

extern "C" bool fn_0230628c(void*, const void*) { return true; }

extern "C" bool fn_02306294(void* p) { return true; }

extern "C" bool fn_0230629c(void* p) { return true; }

extern "C" bool fn_023062a4(void* p) { return true; }

extern "C" const unsigned char data_10549dd0[];

extern "C" const void* fn_023062b0() { return data_10549dd0; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489be0, data_10489be4, data_1007fbb4, Pointer,
                            data_1048775c, data_10487758, data_1007fba4, Pointer, data_10485ed4,
                            data_10486d3c, data_1007fb94, Pointer, data_10485ed0, data_10486d38,
                            data_1007fb84);

extern "C" bool fn_023062bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_022c059c(void* object, unsigned flags);

extern "C" void fn_023063b8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022c059c, 0, 0>(object, release_flags);
}

extern "C" void* fn_023066e4(void*, const void*);

extern "C" unsigned char data_1007fdac[];

extern "C" void* fn_0230640c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(116);
        if (!storage)
            return storage;
    }
    fn_023066e4(storage, arg);
    *(const void**)((char*)storage + 12) = data_1007fdac;
    return storage;
}

extern "C" bool fn_02306470(void*, void*) { return true; }

extern "C" bool fn_023064a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023064b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023064c0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023064cc(void*) { return false; }

extern "C" bool fn_023064d4(void*) { return false; }

extern "C" bool fn_023064dc(void* p) { return true; }

extern "C" bool fn_023064e4(void* p) { return false; }

extern "C" bool fn_023064ec(void* p) { return false; }

extern "C" bool fn_023064f4(void*) { return true; }

extern "C" void fn_023064fc(void*) {}

extern "C" void* fn_02306500(void*, void*) { return 0; }

extern "C" int fn_02306508(const void*) { return 0; }

extern "C" bool fn_02306510(void*, void*, void*) { return true; }

extern "C" void* fn_02306518(const void*) { return 0; }

extern "C" bool fn_02306520(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02306534(void*) {}

extern "C" void* fn_02306538(const void*, unsigned int) { return 0; }

extern "C" bool fn_02306540(void*, const void*) { return true; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02306688(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned fn_023078e0(void* p) { return *(unsigned*)((char*)p + 44); }

namespace {
struct InferredInner {
    float value;
};

struct InferredObject {
    unsigned char unknown_0[20];
    InferredInner* inner;
};
} // namespace

extern "C" float fn_02307980(const InferredObject* object) { return object->inner->value; }

extern "C" bool fn_023079ec(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02307a30(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02307a3c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02307a48(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02307a54(void* p) { return false; }

extern "C" bool fn_02307a5c(void* p) { return false; }

extern "C" bool fn_02307a64(void* p) { return true; }

extern "C" bool fn_02307a6c(void* p) { return true; }

extern "C" bool fn_02307a74(void* p) { return false; }

extern "C" bool fn_02307a7c(void* p) { return false; }

extern "C" bool fn_02307a84(void* p) { return true; }

extern "C" void* fn_02307a90(void*, void*) { return 0; }

extern "C" int fn_02307a98(const void*) { return 0; }

extern "C" bool fn_02307aa0(void* p) { return true; }

extern "C" void* fn_02307aa8(const void*) { return 0; }

extern "C" bool fn_02307ab0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02307ac4(void*) {}

extern "C" void* fn_02307ac8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02307c60(void*, const void*) { return true; }
