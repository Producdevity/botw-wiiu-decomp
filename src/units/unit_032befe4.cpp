#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1046d6d0;

extern "C" void fn_032bd71c(int value) { data_1046d6d0 = value; }

namespace {
struct Timer {
    char padding_0[0xC];
    int value;
};
} // namespace

extern "C" void fn_032bd908(void* object, int value) {
    Timer* timer = (Timer*)object;
    if (value < 0) {
        timer->value = 0;
        return;
    }
    if (value > 0x5B8D7F) {
        value = 0x5B8D7F;
    }
    timer->value = value;
}

extern "C" bool fn_032bdbc4(void* p) { return true; }

typedef int s32;

extern "C" void fn_0344a898(void*, void*);

extern "C" void* fn_037966a8(void*);

namespace {
struct Source {
    void* owner;
    unsigned char padding_4[0x70];
    s32 value;
};
} // namespace

extern "C" void fn_032becf8(void* object) {
    s32 value;
    void* target;
    Source* source = (Source*)object;

    target = fn_037966a8(source->owner);
    if (target != 0) {
        value = source->value;
        fn_0344a898(target, &value);
    }
}

extern "C" unsigned data_1054d1e0;

extern "C" float data_1054d1e4;

extern "C" float data_1054d1e8;

extern "C" unsigned data_1054d1ec;

extern "C" const float data_102a6eb8;

extern "C" const float data_102a6ebc;

extern "C" void fn_032befe4() {
    data_1054d1e0 = 0;
    data_1054d1e4 = data_102a6eb8;
    data_1054d1e8 = data_102a6ebc;
    data_1054d1ec = 0x8004efu;
}

extern "C" bool fn_032bf024(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_032bf068(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032bf074(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032bf080(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032bf08c(void* p) { return false; }

extern "C" bool fn_032bf094(void* p) { return false; }

extern "C" bool fn_032bf09c(void* p) { return true; }

extern "C" bool fn_032bf0a4(void* p) { return false; }

extern "C" bool fn_032bf0ac(void* p) { return false; }

extern "C" bool fn_032bf0b4(void* p) { return true; }

extern "C" void* fn_032bf0c0(void*, void*) { return 0; }

extern "C" int fn_032bf0c8(const void*) { return 0; }

extern "C" bool fn_032bf0d0(void* p) { return true; }

extern "C" void* fn_032bf0d8(const void*) { return 0; }

extern "C" bool fn_032bf0e0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032bf0f4(void*) {}

extern "C" void* fn_032bf0f8(const void*, unsigned int) { return 0; }

extern "C" bool fn_032bf290(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fcec, data_10492cc8, data_102a6da0, Token,
                            data_10485ed4, data_10486d3c, data_102a6d90, Token, data_10485ed0,
                            data_10486d38, data_102a6d80);

extern "C" bool fn_032bf298(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
