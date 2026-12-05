#ifndef BOTW_DESCRIPTOR_PREDICATE_H
#define BOTW_DESCRIPTOR_PREDICATE_H

namespace descriptor_predicate {

struct Descriptor {
    const void* payload;
    const void* dispatch;
};

typedef void (*DescriptorCallee)(void*, void*, const void*);

// Calls Callee with a descriptor and the member at Offset of base.
template <DescriptorCallee Callee, unsigned Offset, const unsigned char* Dispatch,
          const unsigned char* Payload>
inline void call_with_descriptor(void* receiver, char* base) {
    char* object = base + Offset;
    if (object) {
        Descriptor descriptor;
        descriptor.dispatch = Dispatch;
        descriptor.payload = Payload;
        Callee(receiver, object, &descriptor);
    }
}

}

extern "C" bool fn_037b82e8(void* receiver, const void* descriptor);

#endif
