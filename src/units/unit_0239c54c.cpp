#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100992f0[];

extern "C" void* fn_0239c1d8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100992f0;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0239c248(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

typedef int s32;

extern "C" void fn_0339a080(void*);

extern "C" void fn_0339a0c4(void*);

namespace {
struct TargetFlagOwner {
    void* target;
    unsigned char unknown_4[0x10];
    s32* flag;
};
} // namespace

extern "C" s32 fn_0239c29c(void* object) {
    void* target;
    TargetFlagOwner* self = static_cast<TargetFlagOwner*>(object);

    target = self->target;
    if (*self->flag == 0) {
        fn_0339a0c4(target);
        return 1;
    }
    fn_0339a080(target);
    return 1;
}

extern "C" bool fn_0239c2e0(void*, void*) { return true; }

extern "C" unsigned data_104befc4;

extern "C" float data_104befc8;

extern "C" float data_104befcc;

extern "C" unsigned data_104befd0;

extern "C" const float data_100992e8;

extern "C" const float data_100992ec;

extern "C" void fn_0239c54c() {
    data_104befc4 = 0;
    data_104befc8 = data_100992e8;
    data_104befcc = data_100992ec;
    data_104befd0 = 0x8004efu;
}

extern "C" bool fn_0239c58c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0239c5d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0239c5dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0239c5e8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0239c5f4(void*) { return false; }

extern "C" bool fn_0239c5fc(void*) { return false; }

extern "C" void fn_0239c608(void*) {}

extern "C" bool fn_0239c60c(void* p) { return false; }

extern "C" bool fn_0239c614(void* p) { return false; }

extern "C" bool fn_0239c61c(void*) { return true; }

extern "C" void fn_0239c624(void*) {}

extern "C" void* fn_0239c628(void*, void*) { return 0; }

extern "C" int fn_0239c630(const void*) { return 0; }

extern "C" bool fn_0239c638(void*, void*, void*) { return true; }

extern "C" void* fn_0239c640(const void*) { return 0; }

extern "C" bool fn_0239c648(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0239c65c(void*) {}

extern "C" void* fn_0239c660(const void*, unsigned int) { return 0; }

extern "C" bool fn_0239c7fc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a44c, data_1048a450, data_100992c4, Token,
                            data_10485ed4, data_10486d3c, data_100992b4, Token, data_10485ed0,
                            data_10486d38, data_100992a4);

extern "C" bool fn_0239c804(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
