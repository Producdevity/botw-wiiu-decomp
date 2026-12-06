#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_028da320(void* object, unsigned flags);

extern "C" void fn_028e2a50(void* object, unsigned flags) {
    teardown::destroy<fn_028da320, 0, 0>(object, flags);
}

extern "C" unsigned data_104eed2c;

extern "C" float data_104eed30;

extern "C" float data_104eed34;

extern "C" unsigned data_104eed38;

extern "C" const float data_1015af38;

extern "C" const float data_1015af3c;

extern "C" void fn_028e2e84() {
    data_104eed2c = 0;
    data_104eed30 = data_1015af38;
    data_104eed34 = data_1015af3c;
    data_104eed38 = 0x8004efu;
}

extern "C" bool fn_028e2ec4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_028e2f08(void*) { return false; }

extern "C" bool fn_028e2f10(void*) { return false; }

extern "C" bool fn_028e2f18(void* p) { return true; }

extern "C" bool fn_028e2f20(void* p) { return false; }

extern "C" bool fn_028e2f28(void* p) { return false; }

extern "C" bool fn_028e2f30(void*) { return true; }

extern "C" void fn_028e2f38(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028e30d8(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_028e30e0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028e3100(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028e3108(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_028e3114(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048db90, data_1048db94, data_1015af14, Pointer,
                            data_1048d350, data_1048d354, data_1015af04, Pointer, data_10485ed8,
                            data_10486e88, data_1015aef4, Pointer, data_10485ed0, data_10486d38,
                            data_1015aee4);

extern "C" bool fn_028e311c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
