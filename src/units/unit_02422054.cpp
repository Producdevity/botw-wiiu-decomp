#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_024211a0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_024211f4(void* p) { return true; }

extern "C" void fn_02b63234(void*, void*, int);

namespace {
struct Child {
    char unknown_0[0x26];
    unsigned short flags;
};
struct Owner {
    char unknown_0[0x3B0];
    Child* child;
};
struct OwnerModeContext {
    Owner* owner;
    char unknown_4[0x18];
    unsigned char* mode;
    char unknown_20[0x18];
    char member[1];
};
} // namespace

extern "C" void fn_02421a50(void* object) {
    OwnerModeContext* view = static_cast<OwnerModeContext*>(object);
    fn_02b63234(view->owner, view->member, *view->mode);
    Child* child = view->owner->child;
    if (child != 0) {
        unsigned int flags = child->flags;
        flags &= ~1;
        child->flags = flags;
    }
}

extern "C" unsigned fn_02421c94(void* p) { return *(unsigned*)((char*)p + 40); }

extern "C" bool fn_024220c8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0242210c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02422118(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02422124(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02422130(void* p) { return false; }

extern "C" bool fn_02422138(void* p) { return false; }

extern "C" bool fn_02422140(void* p) { return true; }

extern "C" bool fn_02422148(void* p) { return false; }

extern "C" bool fn_02422150(void* p) { return false; }

extern "C" bool fn_02422158(void* p) { return true; }

extern "C" void* fn_02422164(void*, void*) { return 0; }

extern "C" int fn_0242216c(const void*) { return 0; }

extern "C" bool fn_02422174(void* p) { return true; }

extern "C" void* fn_0242217c(const void*) { return 0; }

extern "C" bool fn_02422184(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02422198(void*) {}

extern "C" void* fn_0242219c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02422334(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487038, data_10487034, data_100b0910, Token,
                            data_10485ed4, data_10486d3c, data_100b0900, Token, data_10485ed0,
                            data_10486d38, data_100b08f0);

extern "C" bool fn_0242233c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
