#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02743740(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02743794(void* p) { return true; }

extern "C" int fn_0274379c(void* object);

extern "C" void fn_027437fc(void* object);

extern "C" void fn_027438d0(void* object);

namespace {
struct Object {
    char unknown_0[0x28];
    unsigned char* flag_28;
};
} // namespace

extern "C" void fn_027439a4(void* object) {
    if (*((Object*)object)->flag_28 != 0 && fn_0274379c(object) != 0) {
        fn_027437fc(object);
        return;
    }
    fn_027438d0(object);
}

extern "C" bool fn_02744204(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02744248(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0274428c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02744400(void* p) { return false; }

extern "C" bool fn_02744408(void* p) { return false; }

extern "C" bool fn_02744410(void* p) { return true; }

extern "C" bool fn_02744418(void* p) { return false; }

extern "C" bool fn_02744420(void* p) { return false; }

extern "C" bool fn_02744428(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027448ac(const void* object) {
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

extern "C" void* fn_027448b4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027448d4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027448dc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cafc, data_1048cb00, data_10122588, Token,
                            data_10485ed8, data_10486e88, data_10122578, Token, data_10485ed0,
                            data_10486d38, data_10122568);

extern "C" bool fn_027448e8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
