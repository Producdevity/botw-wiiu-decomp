#include "botw/ghs_intrinsics.h"
#include "botw/field_accessors.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02b61568(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b61568((char*)object + 0xDC, 2U);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02470170(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_024701d0(void* p) { return true; }

namespace {
struct ObjectView {
    unsigned char unknown_0[44];
    const void* nested;
};
} // namespace

extern "C" unsigned char fn_02470538(const void* context) {
    const ObjectView* object = static_cast<const ObjectView*>(context);
    int result = 0;
    if (object->nested != 0 && fn_0314dbf0(object->nested) != 0) {
        result = 1;
    }
    return result;
}

extern "C" void* fn_033a6198(void*);

extern "C" void fn_02470aa8(char* self, float* out) {
    const float* value = (const float*)fn_033a6198(self + 0x10);
    out[0] = value[0];
    out[1] = value[1];
    out[2] = value[2];
}

extern "C" bool fn_02473800(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0247380c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02473818(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02473824(void* p) { return false; }

extern "C" bool fn_0247382c(void* p) { return false; }

extern "C" bool fn_02473834(void* p) { return true; }

extern "C" bool fn_0247383c(void* p) { return false; }

extern "C" bool fn_02473844(void* p) { return false; }

extern "C" bool fn_0247384c(void* p) { return true; }

extern "C" void* fn_02473858(void*, void*) { return 0; }

extern "C" int fn_02473860(const void*) { return 0; }

extern "C" bool fn_02473868(void* p) { return true; }

extern "C" void* fn_02473870(const void*) { return 0; }

extern "C" bool fn_02473878(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0247388c(void*) {}

extern "C" void* fn_02473890(const void*, unsigned int) { return 0; }

extern "C" bool fn_02473a48(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b08c, data_1048b088, data_100be98c, Token,
                            data_10485ed4, data_10486d3c, data_100be97c, Token, data_10485ed0,
                            data_10486d38, data_100be96c);

extern "C" bool fn_02473a50(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
