#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0240794c(void*, const void*);

extern "C" unsigned char data_100ab958[];

extern "C" void* fn_024070ec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(228);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0240794c(storage, a);
    *(const void**)((char*)storage + 12) = data_100ab958;
    *(unsigned*)((char*)storage + 224) = 0;
    return storage;
}

extern "C" void fn_02407a34(void* object, unsigned flags);

extern "C" void fn_02407158(void* object, unsigned flags) {
    teardown::destroy<fn_02407a34, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_0240840c(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100ab940;

namespace {
struct SubobjectOwner {
    char unknown_0[0xE0];
    char member;
};
} // namespace

extern "C" void fn_024073dc(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_0240840c(object);
    registration.second = &data_10263910;
    registration.first = &data_100ab940;
    fn_030e9b44(object, &static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" bool fn_024077b0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024077bc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024077c8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_024077d4(void*) { return false; }

extern "C" bool fn_024077dc(void*) { return false; }

extern "C" bool fn_024077e4(void* p) { return true; }

extern "C" bool fn_024077ec(void* p) { return false; }

extern "C" bool fn_024077f4(void* p) { return false; }

extern "C" bool fn_024077fc(void*) { return true; }

extern "C" void fn_02407804(void*) {}

extern "C" void* fn_02407808(void*, void*) { return 0; }

extern "C" int fn_02407810(const void*) { return 0; }

extern "C" bool fn_02407818(void*, void*, void*) { return true; }

extern "C" void* fn_02407820(const void*) { return 0; }

extern "C" bool fn_02407828(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0240783c(void*) {}

extern "C" void* fn_02407840(const void*, unsigned int) { return 0; }

extern "C" bool fn_02407848(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048aa38, data_1048aa3c, data_100ab90c, Pointer,
                            data_1048aa24, data_1048aa20, data_100ab8fc, Pointer, data_10485ed4,
                            data_10486d3c, data_100ab8ec, Pointer, data_10485ed0, data_10486d38,
                            data_100ab8dc);

extern "C" bool fn_02407850(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
