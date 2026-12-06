#include "botw/lazy_vec3.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" const float data_1030ad00;

extern "C" void fn_0370be80(void* p) {
    *(float*)((char*)p + 0) = data_1030ad00;
    *(float*)((char*)p + 4) = data_1030ad00;
    *(float*)((char*)p + 12) = data_1030ad00;
}

extern "C" void fn_0370bf10(void* p) { *((unsigned char*)p + 16) = 0; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_0370d854(const unsigned* value) { return *value; }

struct FlaggedEntry {
    char unknown_0[0x28];
    unsigned short flags;
};

extern "C" void* fn_0370d85c(void* context, int index, int flags);

extern "C" bool fn_0370e3bc(void* context, int index, int flags) {
    FlaggedEntry* entry = static_cast<FlaggedEntry*>(fn_0370d85c(context, index, flags));
    bool result = true;
    if (entry != 0) {
        result = entry->flags & 1;
    }
    return result;
}

extern "C" unsigned char data_10549fec[];

extern "C" void* fn_0370d85c(void* context, int index, int flags);

extern "C" void* fn_037143ec(void* entry);

extern "C" void* fn_0370e458(void* context, int index, int flags) {
    void* entry = fn_0370d85c(context, index, flags);
    void* result = data_10549fec;
    if (entry != 0) {
        result = fn_037143ec(entry);
    }
    return result;
}

extern "C" void fn_0370ece4(LazyVec3Owner* owner);

extern "C" LazyVec3* fn_0370eda4(LazyVec3Owner* owner) {
    unsigned validBit = owner->flags & 1;
    if (validBit ^ 1)
        fn_0370ece4(owner);
    return &owner->value;
}

extern "C" int fn_0370f0cc(int value, unsigned index) { return (index >> 31) ^ 1; }

extern "C" void fn_0370f0d8(int, int, int);

extern "C" void fn_0370f20c(int value, int index) { fn_0370f0d8(value, 0x42, index); }

extern "C" void fn_03711d64(void*, int, int, void*, int, int);

namespace {
struct Node {
    unsigned char unknown_0[12];
    unsigned char payload[8];
    int value;
    Node* next;
};

struct Owner {
    unsigned char unknown_0[4];
    int first;
    unsigned char unknown_8[0x9C];
    int second;
    unsigned char unknown_a8[84];
    Node* head;
};
} // namespace

extern "C" void fn_03711de8(void* owner, int context) {
    Node* node = ((Owner*)owner)->head;
    if (node != 0) {
        do {
            fn_03711d64(node, ((Owner*)owner)->second, ((Owner*)owner)->first, node->payload,
                        node->value, context);
            node = node->next;
        } while (node != 0);
    }
}

extern "C" void fn_0398a8b0(void*, int);

namespace {
struct Child {
    unsigned char unknown_0[0x54];
    void* owner;
};

struct Parent {
    unsigned char unknown_0[0xA4];
    Child* child;
};

struct ParentChildOwnerTarget {
    unsigned char unknown_0[4];
    Parent* parent;
};
} // namespace

extern "C" void fn_03711eb0(void* object) {
    Parent* parent;
    Child* child;

    parent = static_cast<ParentChildOwnerTarget*>(object)->parent;
    if (parent != 0) {
        child = parent->child;
        if (child != 0) {
            fn_0398a8b0(child, 1);
            child->owner = object;
        }
    }
}

extern "C" void fn_03712a24(void* object) {
    *(unsigned char*)((char*)object + 8) = 0;
    *(unsigned char*)((char*)object + 9) = 0;
}

namespace {
struct FloatSlotTable {
    unsigned char unknown_0[0xa8];
    unsigned value_count;
    float* values;
    signed char slots[67];

    signed char* slot_at(unsigned index) {
        if (index < 67)
            return &slots[index];
        return &slots[0];
    }

    signed char& slot(unsigned index) { return *slot_at(index); }

    float& value(int index) {
        if ((unsigned)index < value_count)
            return values[index];
        return values[0];
    }
};
typedef char FloatSlotTableSize[sizeof(FloatSlotTable) == 0xf4 ? 1 : -1];
} // namespace

extern "C" bool fn_03713060(void* table, unsigned index, float value, int unused) {
    int slot = static_cast<FloatSlotTable*>(table)->slot(index);
    int position = slot;
    if (position >= 0) {
        static_cast<FloatSlotTable*>(table)->value(slot) = value;
        return true;
    }
    return false;
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_03713670(unsigned* context, unsigned value1, unsigned value2) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(12));
    if (context) {
        context[0] = value1;
        context[1] = value2;
        context[2] = (-1);
    }
    return context;
}

extern "C" void fn_0371373c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03713750(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03713764(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03713778(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0371384c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03713920(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03713934(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03713a08(BufferedSafeString* self, const SafeString* other) {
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
