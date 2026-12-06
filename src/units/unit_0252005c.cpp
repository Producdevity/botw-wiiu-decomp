#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" void fn_0308e6d0(void*);

struct ProcLink;

extern "C" void fn_0378c734(ProcLink*);

extern "C" void fn_037b7d90(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378c734((ProcLink*)((char*)object + 0x38));
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0251d928(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_02520284(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_025203d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025203e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025203ec(void* p) { return false; }

extern "C" bool fn_025203f4(void* p) { return false; }

extern "C" bool fn_025203fc(void* p) { return true; }

extern "C" bool fn_02520404(void* p) { return true; }

extern "C" bool fn_02520410(void* p) { return false; }

extern "C" bool fn_02520418(void* p) { return false; }

extern "C" bool fn_02520420(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025205c8(const void* object) {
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

extern "C" void* fn_025205d0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025205f0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025205f8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b688, data_1048b684, data_100d5d68, Token,
                            data_10485ed8, data_10486e88, data_100d5d58, Token, data_10485ed0,
                            data_10486d38, data_100d5d48);

extern "C" bool fn_02520604(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025206c0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}
