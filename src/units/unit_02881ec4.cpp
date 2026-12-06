#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0287f6d0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0287f724(void* p) { return true; }

typedef float f32;

namespace {
struct Timer {
    unsigned char unknown_0[0x3C];
    float value;
};

struct Slot {
    unsigned char unknown_0[0x4C];
    float scale;
};
} // namespace

extern "C" void* fn_02880238(void*, void*);

extern "C" f32 data_1014cd48;

extern "C" void fn_0288141c(void* object) {
    if (!(((Timer*)object)->value > data_1014cd48)) {
        Slot* slot = (Slot*)fn_02880238(object, 0);
        slot->scale = -slot->scale;
    }
}

extern "C" bool fn_0288210c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02882150(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_028822c4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028822d0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028822dc(void* p) { return false; }

extern "C" bool fn_028822e4(void* p) { return false; }

extern "C" bool fn_028822ec(void* p) { return true; }

extern "C" bool fn_028822f4(void* p) { return false; }

extern "C" bool fn_028822fc(void* p) { return false; }

extern "C" bool fn_02882304(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028825f8(const void* object) {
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

extern "C" void* fn_02882600(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02882620(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02882628(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d83c, data_1048d838, data_1014cc6c, Token,
                            data_10485ed8, data_10486e88, data_1014cc5c, Token, data_10485ed0,
                            data_10486d38, data_1014cc4c);

extern "C" bool fn_02882634(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
