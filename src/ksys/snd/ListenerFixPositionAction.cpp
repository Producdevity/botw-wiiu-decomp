#include "botw/ksys/snd/ListenerFixPositionAction.h"
#include "botw/runtime_tag_query.h"

extern "C" unsigned data_1048fe10;
extern "C" RuntimeTag data_10494054;
extern "C" const RuntimeVTable data_102d2138;
extern "C" const RuntimeVTable data_102d2128;
extern "C" const RuntimeVTable data_102d2118;

namespace ksys {
namespace snd {

typedef runtime_tag_query::Token<&data_1048fe10, &data_10494054, &data_102d2138>
    ListenerFixPositionActionTypeInfo;
typedef runtime_tag_query::Token<&data_10485ed4, &data_10486d3c, &data_102d2128> ActionTypeInfo;
typedef runtime_tag_query::Token<&data_10485ed0, &data_10486d38, &data_102d2118> ActionBaseTypeInfo;

ListenerFixPositionAction::ListenerFixPositionAction(const InitArg& arg) : Action(arg) {}

bool ListenerFixPositionAction::init_(sead::Heap* heap) { return Action::init_(heap); }

// The Action and ActionBase checks are inlined.
bool ListenerFixPositionAction::checkDerivedRuntimeTypeInfo(const RuntimeTag* type) const {
    if (type == &ListenerFixPositionActionTypeInfo::get())
        return true;
    return type == &ActionTypeInfo::get() ? 1u : (type == &ActionBaseTypeInfo::get()) & 0xffu;
}

} // namespace snd
} // namespace ksys

// Defined after its first use so that GHS inlines it late and keeps the null-this allocation.
namespace sead {

template <typename T>
inline SafeStringBase<T>::SafeStringBase()
    : mStringTop(reinterpret_cast<const T*>(data_10263a00)) {}

} // namespace sead
