#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_029198b0(void* object, unsigned flags);

extern "C" void fn_0292be84(void* object, unsigned flags) {
    teardown::destroy<fn_029198b0, 0, 0>(object, flags);
}

extern "C" void fn_0292c320(void* p, float* out) {
    const char* q = *(const char* const*)((const char*)p + 0);
    out[0] = *(const float*)(q + 516);
    out[1] = *(const float*)(q + 532);
    out[2] = *(const float*)(q + 548);
}

extern "C" unsigned data_104f2094;

extern "C" float data_104f2098;

extern "C" float data_104f209c;

extern "C" unsigned data_104f20a0;

extern "C" const float data_10168724;

extern "C" const float data_10168728;

extern "C" void fn_0292c340() {
    data_104f2094 = 0;
    data_104f2098 = data_10168724;
    data_104f209c = data_10168728;
    data_104f20a0 = 0x8004efu;
}

extern "C" bool fn_0292c380(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0292c3c4(void* p) { return false; }

extern "C" bool fn_0292c3cc(void* p) { return false; }

extern "C" bool fn_0292c3d4(void* p) { return true; }

extern "C" bool fn_0292c3dc(void* p) { return false; }

extern "C" bool fn_0292c3e4(void* p) { return false; }

extern "C" bool fn_0292c3ec(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0292c594(const void* object) {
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

extern "C" void* fn_0292c59c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0292c5bc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0292c5c4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0292c5d0(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_0292c60c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048df4c, data_1048df50, data_101686f0, Pointer,
                            data_1048cf60, data_1048cf5c, data_101686e0, Pointer, data_10485ed8,
                            data_10486e88, data_101686d0, Pointer, data_10485ed0, data_10486d38,
                            data_101686c0);

extern "C" bool fn_0292c648(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
