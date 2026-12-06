#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1002d50c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_021493cc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1002d50c;
    *(int*)((char*)storage + 16) = 0;
    void* field = (char*)storage + 16;
    void* member = (char*)field + 4;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0214946c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" int fn_02ea235c(void*, void*);

extern "C" void fn_032043b4(void*, void*, void*);

extern "C" void* data_104698f8;

extern "C" void* data_1046d5b0;

namespace {
struct KeyPayloadOwner {
    char unknown_0[0x10];
    void** key;
    char payload[1];
};
} // namespace

extern "C" int fn_021494c0(void* object) {
    KeyPayloadOwner* self = static_cast<KeyPayloadOwner*>(object);
    fn_032043b4(data_1046d5b0, (void*)(fn_02ea235c(data_104698f8, *self->key) + 0x18),
                self->payload);
    return 1;
}

extern "C" bool fn_02149514(void* p) { return true; }

extern "C" bool fn_021499bc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02149a00(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02149a0c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02149a18(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02149a24(void* p) { return false; }

extern "C" bool fn_02149a2c(void* p) { return false; }

extern "C" bool fn_02149a3c(void* p) { return false; }

extern "C" bool fn_02149a44(void* p) { return false; }

extern "C" bool fn_02149a4c(void* p) { return true; }

extern "C" void* fn_02149a58(void*, void*) { return 0; }

extern "C" int fn_02149a60(const void*) { return 0; }

extern "C" bool fn_02149a68(void* p) { return true; }

extern "C" void* fn_02149a70(const void*) { return 0; }

extern "C" bool fn_02149a78(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02149a8c(void*) {}

extern "C" void* fn_02149a90(const void*, unsigned int) { return 0; }

extern "C" bool fn_02149ddc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487d10, data_10487d14, data_1002d4cc, Token,
                            data_10485ed4, data_10486d3c, data_1002d4bc, Token, data_10485ed0,
                            data_10486d38, data_1002d4ac);

extern "C" bool fn_02149de4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
