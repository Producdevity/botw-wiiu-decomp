#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1003d0dc[];

extern "C" void* fn_0219f92c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1003d0dc;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0219f99c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

namespace {
struct TargetFlagOwner {
    char unknown_0[0x10];
    void** target;
    unsigned char* flag;
};
} // namespace

extern "C" void fn_03077824(void*);

extern "C" void fn_030778f4(int);

extern "C" int fn_0219f9f0(void* object) {
    TargetFlagOwner* view = static_cast<TargetFlagOwner*>(object);
    if (*view->flag != 0) {
        fn_03077824(*view->target);
        return 1;
    }
    fn_030778f4((int)object);
    return 1;
}

extern "C" bool fn_0219fa38(void*, void*) { return true; }

extern "C" bool fn_0219fec0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0219ff04(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0219ff48(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0219ff54(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0219ff60(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0219ff6c(void*) { return false; }

extern "C" bool fn_0219ff74(void*) { return false; }

extern "C" void fn_0219ff80(void*) {}

extern "C" bool fn_0219ff84(void* p) { return false; }

extern "C" bool fn_0219ff8c(void* p) { return false; }

extern "C" bool fn_0219ff94(void*) { return true; }

extern "C" void fn_0219ff9c(void*) {}

extern "C" void* fn_0219ffa0(void*, void*) { return 0; }

extern "C" int fn_0219ffa8(const void*) { return 0; }

extern "C" bool fn_0219ffb0(void*, void*, void*) { return true; }

extern "C" void* fn_0219ffb8(const void*) { return 0; }

extern "C" bool fn_0219ffc0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0219ffd4(void*) {}

extern "C" void* fn_0219ffd8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021a0304(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488320, data_10488324, data_1003d0a0, Token,
                            data_10485ed4, data_10486d3c, data_1003d090, Token, data_10485ed0,
                            data_10486d38, data_1003d080);

extern "C" bool fn_021a030c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
