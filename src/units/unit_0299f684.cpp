#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0299e4f0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

namespace {
struct ClassInfo {
    char unknown_0[0x16C];
    void* (*get_target)(void*);
};
struct Owner {
    char unknown_0[0xE8];
    ClassInfo* info;
};
} // namespace

extern "C" void fn_030ea2e0(void*);

extern "C" void fn_03471628(void*);

extern "C" void fn_0299f54c(void** object) {
    Owner* owner = (Owner*)*object;
    void* target = owner->info->get_target(owner);
    if (target == 0) {
        fn_030ea2e0(object);
        return;
    }
    fn_03471628(target);
}

extern "C" bool fn_0299f8ac(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0299fa20(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0299fa2c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0299fa38(void* p) { return false; }

extern "C" bool fn_0299fa40(void* p) { return false; }

extern "C" bool fn_0299fa48(void* p) { return true; }

extern "C" bool fn_0299fa50(void* p) { return false; }

extern "C" bool fn_0299fa58(void* p) { return false; }

extern "C" bool fn_0299fa60(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0299fbc4(const void* object) {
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

extern "C" void* fn_0299fbcc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0299fbec(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0299fbf4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e394, data_1048e390, data_10176c6c, Token,
                            data_10485ed8, data_10486e88, data_10176c5c, Token, data_10485ed0,
                            data_10486d38, data_10176c4c);

extern "C" bool fn_0299fc00(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
