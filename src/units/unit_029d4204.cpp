extern "C" bool fn_029d3ee8(void* p) { return false; }

extern "C" bool fn_029d3ef0(void* p) { return false; }

extern "C" bool fn_029d3efc(void* p) { return true; }

extern "C" bool fn_029d4108(void* p) { return true; }

extern "C" void fn_0294f720(void*, int, void*);

namespace {
struct OwnerFieldsContext {
    void* owner;
    char unknown_4[0x10];
    char field_14[0x14];
    char field_28[0x14];
    char field_3c;
};
} // namespace

extern "C" void fn_029d4110(void** object) {
    OwnerFieldsContext* self = reinterpret_cast<OwnerFieldsContext*>(object);
    fn_0294f720(self->owner, 4, self->field_14);
    fn_0294f720(self->owner, 1, self->field_28);
    fn_0294f720(self->owner, 3, &self->field_3c);
}

extern "C" void fn_0294f828(void*, void*);

extern "C" void fn_029d416c(void** object) {
    OwnerFieldsContext* self = reinterpret_cast<OwnerFieldsContext*>(object);
    fn_0294f828(self->owner, self->field_14);
    fn_0294f828(self->owner, self->field_28);
    fn_0294f828(self->owner, &self->field_3c);
}

extern "C" void fn_029d41ec(void*, void*, void*, void*, void*, int* p) {
    if (*p == 25)
        *p = 26;
}
