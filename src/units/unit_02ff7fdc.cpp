#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"
#include "botw/bounded_record_lookup.h"

extern "C" unsigned char data_10543c90[];

extern "C" void* fn_02febe20() { return data_10543c90; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_02fec71c(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(8));
    if (context) {
        context[1] = 0;
        context[0] = 0;
    }
    return context;
}

extern "C" void fn_02fecd0c(void* p) { *(int*)((char*)p + 7912) = 1; }

namespace {
struct InferredObject {
    unsigned char unknown_0[7912];
    unsigned int value;
};
} // namespace

extern "C" bool fn_02fecd18(const InferredObject* object) { return object->value != 0; }

extern "C" void fn_02fedacc() {}

extern "C" int fn_02fed1dc();

namespace {
struct CountFlagGate {
    char unknown_0[0x1B78];
    int count;
    char unknown_1b7c[8];
    int flag_1b84;
    char unknown_1b88[0x34];
    int flag_1bbc;
};
} // namespace

extern "C" int fn_02feed08(void* object) {
    if (static_cast<CountFlagGate*>(object)->count <= 0 ||
        static_cast<CountFlagGate*>(object)->flag_1b84 == 0 ||
        (static_cast<CountFlagGate*>(object)->flag_1bbc != 0 && fn_02fed1dc() == 0)) {
        return 0;
    }
    return 1;
}

namespace {
struct State {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02fef4cc(void* context) {
    State* state = static_cast<State*>(context);
    state->first = 0;
    state->second = 0;
    return context;
}

struct Holder {
    int value;
    void* const* vtable;
};

typedef void (*Action)(Holder*);

extern "C" Holder data_10543dec;

extern "C" int fn_02ff46d0() {
    ((Action)data_10543dec.vtable[7])(&data_10543dec);
    return data_10543dec.value;
}

typedef int s32;

extern "C" void* data_10467bfc;

namespace {
struct Source {
    char unknown_0[0x1DB8];
    s32 mode;
};

struct Target {
    char unknown_0[0xB0];
    s32 state;
};
} // namespace

extern "C" void fn_02ff5ce0(void* object) {
    if (data_10467bfc != 0) {
        s32 mode = ((Source*)object)->mode;
        if (mode == 0) {
            ((Target*)data_10467bfc)->state = 0;
            return;
        }
        if (mode == 2) {
            ((Target*)data_10467bfc)->state = 1;
            return;
        }
        s32 state = 4;
        if (mode == 1) {
            state = 2;
        }
        ((Target*)data_10467bfc)->state = state;
    }
}

extern "C" void fn_02ff94e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02ff9678(void* p) { return false; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02ff97dc(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10491830, data_10491834, data_1024ac64, Pointer,
                            data_10486708, data_10486fec, data_1024ac54, Pointer, data_10486700,
                            data_10486f80, data_1024ac44, Token, data_104866fc, data_10486f7c,
                            data_1024ac34, Token, data_104866f8, data_10486f78, data_1024ab7c);

extern "C" bool fn_02ff9900(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_02ff9aa4(void* p) { return true; }

extern "C" unsigned int fn_02ff9bd8(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02ff9be0(const void* owner, unsigned int index) {
    const bounded_record_lookup::RecordTables* tables =
        static_cast<const bounded_record_lookup::RecordTables*>(owner);
    typedef bounded_record_lookup::KeyRecord KeyRecord;
    const bounded_record_lookup::RecordArray<KeyRecord>& array = tables->keys;
    unsigned int offset = array.count;
    unsigned long records = reinterpret_cast<unsigned long>(array.records);
    if (index < offset) {
        offset = index * sizeof(KeyRecord);
        records += offset;
    }
    return reinterpret_cast<const KeyRecord*>(records)->key;
}

extern "C" const void* fn_02ff9c30(const void* owner, unsigned int index) {
    const bounded_record_lookup::RecordTables* tables =
        static_cast<const bounded_record_lookup::RecordTables*>(owner);
    typedef bounded_record_lookup::ValueRecord ValueRecord;
    const bounded_record_lookup::RecordArray<ValueRecord>& array = tables->values;
    unsigned int offset = array.count;
    unsigned long records = reinterpret_cast<unsigned long>(array.records);
    if (index < offset) {
        offset = index * sizeof(ValueRecord);
        records += offset;
    }
    return reinterpret_cast<const ValueRecord*>(records)->value;
}

extern "C" const float data_1024adcc;

extern "C" float fn_02ff9c50(void* p) { return data_1024adcc; }
