#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0287c468(void*, int);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0287c468((char*)object + 0x3C, 2);
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0287c4f0(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_0287c550(void* p) { return true; }

extern "C" void fn_0287c558(void*);

struct Binding;

struct Source;

extern "C" void fn_0398863c(Binding*, Source*, const unsigned int*);

namespace {
struct Object {
    char unknown_0[0x28];
    float* value_source;
    char key[0x50 - 0x2C];
    Source* source;
    char unknown_54[0x58 - 0x54];
    char binding[0x74 - 0x58];
    float value;
};
} // namespace

extern "C" void fn_0287c600(void* object) {
    Object* self = (Object*)object;
    fn_0398863c((Binding*)self->binding, self->source,
                (const unsigned int*)&self->key[0x30 - 0x2C]);
    self->value = *self->value_source;
    fn_0287c558(self);
}

extern "C" bool fn_0287d414(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0287d458(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0287d5cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0287d5d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0287d5e4(void* p) { return false; }

extern "C" bool fn_0287d5ec(void* p) { return false; }

extern "C" bool fn_0287d5f4(void* p) { return true; }

extern "C" bool fn_0287d5fc(void* p) { return false; }

extern "C" bool fn_0287d604(void* p) { return false; }

extern "C" bool fn_0287d60c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0287d900(const void* object) {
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

extern "C" void* fn_0287d908(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0287d928(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0287d930(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d824, data_1048d820, data_1014c598, Token,
                            data_10485ed8, data_10486e88, data_1014c560, Token, data_10485ed0,
                            data_10486d38, data_1014c550);

extern "C" bool fn_0287d93c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
