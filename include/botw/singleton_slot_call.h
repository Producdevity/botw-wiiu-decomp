#ifndef BOTW_SINGLETON_SLOT_CALL_H
#define BOTW_SINGLETON_SLOT_CALL_H

namespace singleton_slot_call {

struct Singleton {
    int value;
    void* const* vtable;
};

typedef void (*Slot)(Singleton*);

// Calls virtual slot Index on the singleton, then reads its value.
template <Singleton* Instance, unsigned Index>
inline int refresh_and_read() {
    reinterpret_cast<Slot>(Instance->vtable[Index])(Instance);
    return Instance->value;
}

} // namespace singleton_slot_call

#endif
