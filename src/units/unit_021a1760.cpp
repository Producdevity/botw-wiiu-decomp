#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_03487098(void* manager, void* entry);

namespace {
struct Owner {
    char unknown_0[0xF4];
    void* manager;
};

struct OwnerEntryHolder {
    Owner* owner;
    char unknown_4[0x14];
    void* entry;
};
} // namespace

extern "C" void fn_021a1530(void* object) {
    OwnerEntryHolder* self = static_cast<OwnerEntryHolder*>(object);
    void* manager = self->owner->manager;
    if (manager != 0) {
        fn_03487098(manager, self->entry);
        self->entry = 0;
    }
}

extern "C" unsigned data_104a796c;

extern "C" float data_104a7970;

extern "C" float data_104a7974;

extern "C" unsigned data_104a7978;

extern "C" const float data_1003d414;

extern "C" const float data_1003d418;

extern "C" void fn_021a1760() {
    data_104a796c = 0;
    data_104a7970 = data_1003d414;
    data_104a7974 = data_1003d418;
    data_104a7978 = 0x8004efu;
}

extern "C" bool fn_021a17a0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021a17e4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021a17f0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021a17fc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021a1808(void* p) { return false; }

extern "C" bool fn_021a1810(void* p) { return false; }

extern "C" bool fn_021a1818(void* p) { return true; }

extern "C" bool fn_021a1820(void* p) { return false; }

extern "C" bool fn_021a1828(void* p) { return false; }

extern "C" bool fn_021a1830(void* p) { return true; }

extern "C" void* fn_021a183c(void*, void*) { return 0; }

extern "C" int fn_021a1844(const void*) { return 0; }

extern "C" bool fn_021a184c(void* p) { return true; }

extern "C" void* fn_021a1854(const void*) { return 0; }

extern "C" bool fn_021a185c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021a1870(void*) {}

extern "C" void* fn_021a1874(const void*, unsigned int) { return 0; }

extern "C" bool fn_021a1a0c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488330, data_10488334, data_1003d3f8, Token,
                            data_10485ed4, data_10486d3c, data_1003d3e8, Token, data_10485ed0,
                            data_10486d38, data_1003d3d8);

extern "C" bool fn_021a1a14(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
