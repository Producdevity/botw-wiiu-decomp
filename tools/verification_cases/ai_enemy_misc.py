"""Synthetic differential inputs for BlownOff, NPCTerrorAI, and PriestBossShadowCloneThrow."""

from __future__ import annotations

import struct

from trace_io import TraceCallMock, TraceCase, TraceMemPatch, TraceOutWrite

HEAP = 0x88000000

# Exported trivial helpers (executed directly when linked=True, mocked when linked=False).
FN_RET_0 = 0x029EDCDC  # returnConstInt<0>
FN_RET_1 = 0x029EDCD4  # returnConstInt<1>
FN_STR_NOOP = 0x030B0C38  # SafeString::assureTerminationImpl_
FN_SET_FINISHED = 0x030EA2CC  # ActionBase::setFinished
FN_DESTROY_MSG = 0x031F9D70  # destroyKsysObject<0x031f9d20>
FN_SLEEP_ACTOR = 0x030E0BD0  # sleepWrappedActor_030e0bd0
FN_CONSTRUCT_ARRAY = 0x0420CBD8
FN_DESTROY_ARRAY = 0x0420CD64

# Exported AI helpers (execute directly when linked=True, mocked when linked=False).
FN_BLOWN_TO_GETUP_FROZEN = 0x02514FE0
FN_BLOWN_TO_FROZEN_BREAK = 0x02514FCC
FN_BLOWN_TO_DROWN = 0x0251529C
FN_BLOWN_TO_FROZEN = 0x025152EC

# Exported dynamic param helpers used by NPCTerrorAI::calc_ and PriestBossShadowCloneThrow::calc_.
FN_NPC_SET_DYN_VEC3 = 0x0332B6B8
FN_NPC_SET_DYN_BOOL = 0x0332B804
FN_NPC_SET_DYN_INT = 0x0332B56C
FN_NPC_SET_DYN_ACTOR = 0x0332B950
FN_NPC_SET_VAR_VEC3 = 0x0332AB80
FN_NPC_SET_VAR_BOOL = 0x0332ABE8
FN_NPC_SET_VAR_INT = 0x0332AB2C
FN_PARAM_SET_ACTOR = 0x030EC3D8

FN_PRIEST_SET_DYN_VEC3 = 0x0283E970
FN_PRIEST_SET_VAR_VEC3 = 0x0283E7B0

# Un-exported callees (always mocked in both linked=True and linked=False).
FN_IS_CURRENT_CHILD = 0x037B82E8
FN_CHANGE_CHILD = 0x037B8284
FN_BLOWN_CHECK_WATER = 0x02515214
FN_DELETE_ACTOR = 0x0294BA9C
FN_DELETE_ACTOR_DROWN_SUB = 0x02B62E04
FN_ASINF = 0x04211088
FN_GET_TARGET_POS = 0x0294E940
FN_TICK_TIMER = 0x037924B4
FN_ACQUIRE_LINK = 0x0378DCE8
FN_MEMORY_BARRIER = 0x04005140
FN_UNIT_QUERY_ACTOR = 0x02B480A8
FN_UNIT_QUERY_SLOT = 0x02B481A0
FN_GET_MSG_TARGET = 0x030E0414
FN_SEND_ACTOR_MSG = 0x02B38984
FN_PARAM_ADD_VEC3 = 0x030EC7DC
FN_CALC_STRING_HASH = 0x030EB970
FN_GET_ANIM_NAME = 0x0370E458
FN_DESTROY_MSG_IMPL = 0x031F9D20  # Called by FN_DESTROY_MSG.

# Distinct un-exported stub addresses for mocked virtual calls returning arbitrary values.
VFN_GET_CHILD = 0x02000100
VFN_ACTOR_STATE = 0x02000104
VFN_ACTOR_SUB126 = 0x02000108
VFN_SUB_STATE = 0x0200010C
VFN_VOID_33 = 0x02000110
VFN_VOID_34 = 0x02000114
VFN_VOID_38 = 0x02000118
VFN_GET_CHILD_IDX = 0x0200011C
VFN_GET_NUM_CHILDREN = 0x02000120

# Un-exported callees of NPCTerrorAI::enter_.
FN_GET_CUR_AS_NAME = 0x03712FD0
FN_CHANGE_AS = 0x0370EE34
FN_PARAM_ADD_BOOL = 0x030EC860
FN_PARAM_ADD_ACTOR = 0x030EC8D0
FN_PARAM_ADD_INT = 0x030EC67C
FN_BASE_PROC_LINK_RESET = 0x0378DA14
FN_SET_FAILED = 0x030EA2E0

# Guest .rodata string addresses (verified against Wii U v208).
STR_BLOWN_GETUP = 0x100D4EBC
STR_BLOWN_FROZEN = 0x100D4EAC
STR_BLOWN_DROWN = 0x100D4EB4
STR_BLOWN_GETUP_FROZEN = 0x100D4ECC

STR_PRIEST_WAIT_READY = 0x101430B4
STR_PRIEST_ATTACK = 0x10143094
STR_PRIEST_AFTER_ATTACK = 0x101430A8
STR_PRIEST_CALL_CLONE_END = 0x101430C8

# The oracle only compares strings that are printable ASCII. The Japanese state names are replaced
# with short tags (they have to fit in the original string), so that a check for the wrong state is
# found.
BLOWN_STATE_TAGS = {
    STR_BLOWN_GETUP: b"GetUp",
    STR_BLOWN_FROZEN: b"Frozen",
    STR_BLOWN_DROWN: b"Drown",
    STR_BLOWN_GETUP_FROZEN: b"GetUpFrozen",
}
PRIEST_STATE_TAGS = {
    STR_PRIEST_WAIT_READY: b"WaitReady",
    STR_PRIEST_ATTACK: b"Attack",
    STR_PRIEST_AFTER_ATTACK: b"AttackEnd",
}

# Guest RTTI globals.
RTTI_BLOWN_INIT = 0x10486330
RTTI_BLOWN_PTR = 0x10486334
RTTI_PRIEST_UNIT_INIT = 0x10486FBC
RTTI_PRIEST_UNIT_PTR = 0x1048712C


def _be32(x: int) -> bytes:
    return struct.pack(">I", x & 0xFFFFFFFF)


def _bef32(x: float) -> bytes:
    return struct.pack(">f", x)


def _f32(x: float) -> float:
    return struct.unpack(">f", struct.pack(">f", x))[0]


def _state_name_tags(tags: dict[int, bytes]) -> list[TraceMemPatch]:
    return [TraceMemPatch(addr, tag + b"\0") for addr, tag in tags.items()]


EPSILON = 1.1920928955078125e-07

# AIDefParamType values.
PARAM_INT = 1
PARAM_VEC3 = 3
PARAM_BOOL = 4
PARAM_BASE_PROC_LINK = 8


def _param_pack(nodes: int, types: list[int]) -> list[TraceMemPatch]:
    """Parameters 0x1000, 0x1001, ... of an action, so that the values that are set are compared."""
    patches = []
    for i, param_type in enumerate(types):
        node = nodes + 0x40 * i
        next_node = node + 0x40 if i + 1 < len(types) else 0
        patches.append(
            TraceMemPatch(
                node,
                struct.pack(">IIIIHBB", next_node, 0x1000 + i, 0, node + 0x20, param_type, 0, 0) + b"\xee" * 0x2C,
            )
        )
    return patches


# ---------------------------------------------------------------------------
# BlownOff::calc_ (0x025152fc)
# ---------------------------------------------------------------------------


def _blown_off_case(
    *,
    is_getup_top: int = 0,
    is_getup_done: int = 0,
    is_drown: int = 0,
    is_frozen_top: int = 0,
    is_frozen_run: int = 0,
    is_getup_frozen_run: int = 0,
    is_drown_run: int = 0,
    is_frozen_ice: int = 0,
    is_frozen_state_check: int = 0,
    is_getup_frozen_state_check: int = 0,
    child_finished: int = 0,
    child_failed: int = 0,
    child_changeable: int = 1,
    actor_null: bool = False,
    actor_rtti_ok: int = 1,
    rtti_cold: bool = False,
    state_3_top: int = 0,
    state_3_done: int = 0,
    state_3_run: int = 0,
    state_7_done: int = 0,
    state_8_done: int = 0,
    state_7_run: int = 0,
    state_8_run: int = 0,
    water_drown_done: int = 0,
    water_drown_run: int = 0,
    drown_depth: float = 0.0,
    force_getup: int = 0,
    ice_break: int = 0,
    sub126_null: bool = False,
    sub126_state6: int = 0,
    front_y: float = 0.0,
    asin_ret: float = 1.5707964,
    swap_actor: bool = False,
    linked: bool = True,
) -> TraceCase:
    self_addr = HEAP + 0x0000
    child_addr = HEAP + 0x0400
    actor_addr = HEAP + 0x0800
    actor2_addr = HEAP + 0x3000
    sub_addr = HEAP + 0x0C00
    vtbl_self = HEAP + 0x1000
    vtbl_child = HEAP + 0x1400
    vtbl_actor = HEAP + 0x1800
    vtbl_sub = HEAP + 0x1C00
    p_drown = HEAP + 0x2000
    p_force = HEAP + 0x2010
    p_ice = HEAP + 0x2020

    patches = [
        *_state_name_tags(BLOWN_STATE_TAGS),
        TraceMemPatch(RTTI_BLOWN_INIT, _be32(0 if rtti_cold else 1)),
        TraceMemPatch(RTTI_BLOWN_PTR, _be32(0 if rtti_cold else 0x100D4E34)),
        TraceMemPatch(self_addr + 0x00, _be32(0 if actor_null else actor_addr)),
        TraceMemPatch(self_addr + 0x0C, _be32(vtbl_self)),
        TraceMemPatch(self_addr + 0x20, _be32(p_drown)),
        TraceMemPatch(self_addr + 0x24, _be32(p_force)),
        TraceMemPatch(self_addr + 0x28, _be32(p_ice)),
        TraceMemPatch(p_drown, _bef32(drown_depth)),
        TraceMemPatch(p_force, bytes([force_getup])),
        TraceMemPatch(p_ice, bytes([ice_break])),
        TraceMemPatch(vtbl_self + 0xD4, _be32(VFN_GET_CHILD)),
        TraceMemPatch(vtbl_self + 0x114, _be32(VFN_VOID_33)),
        TraceMemPatch(child_addr + 0x0C, _be32(vtbl_child)),
        TraceMemPatch(vtbl_child + 0x24, _be32(FN_RET_1 if child_failed else FN_RET_0)),
        TraceMemPatch(vtbl_child + 0x2C, _be32(FN_RET_1 if child_finished else FN_RET_0)),
        TraceMemPatch(vtbl_child + 0x34, _be32(FN_RET_1 if child_changeable else FN_RET_0)),
        TraceMemPatch(actor_addr + 0xE8, _be32(vtbl_actor)),
        TraceMemPatch(actor_addr + 0x210, _bef32(0.25 if swap_actor else front_y)),
        TraceMemPatch(actor2_addr + 0xE8, _be32(vtbl_actor)),
        TraceMemPatch(actor2_addr + 0x210, _bef32(front_y)),
        TraceMemPatch(vtbl_actor + 0x0C, _be32(FN_RET_1 if actor_rtti_ok else FN_RET_0)),
        TraceMemPatch(vtbl_actor + 0x3FC, _be32(VFN_ACTOR_SUB126)),
        TraceMemPatch(vtbl_actor + 0x4BC, _be32(VFN_ACTOR_STATE)),
        TraceMemPatch(sub_addr + 0x1C, _be32(vtbl_sub)),
        TraceMemPatch(vtbl_sub + 0x44, _be32(VFN_SUB_STATE)),
    ]

    calls: list[TraceCallMock] = []

    # The last check of the actor's state can replace the actor, which is read again afterwards.
    swap = [TraceOutWrite(1, 0, self_addr, _be32(actor2_addr))] if swap_actor else []

    def mock_vbool(fn: int, val: int) -> None:
        if not linked:
            calls.append(TraceCallMock(target=fn, ret_r3=val))

    def mock_drown() -> None:
        if linked:
            calls.append(TraceCallMock(target=FN_DELETE_ACTOR_DROWN_SUB))
            calls.append(TraceCallMock(target=FN_CHANGE_CHILD))
        else:
            calls.append(TraceCallMock(target=FN_BLOWN_TO_DROWN))

    def mock_change(helper_fn: int) -> None:
        if linked:
            calls.append(TraceCallMock(target=FN_CHANGE_CHILD))
        else:
            calls.append(TraceCallMock(target=helper_fn))

    # Top GetUp -> Frozen check
    calls.append(TraceCallMock(target=FN_IS_CURRENT_CHILD, ret_r3=is_getup_top))
    if is_getup_top and not actor_null:
        mock_vbool(FN_RET_1 if actor_rtti_ok else FN_RET_0, actor_rtti_ok)
        if actor_rtti_ok:
            calls.append(TraceCallMock(target=VFN_ACTOR_STATE, ret_r3=state_3_top))
            if state_3_top:
                calls.append(TraceCallMock(target=FN_IS_CURRENT_CHILD, ret_r3=is_frozen_top))
                if not is_frozen_top:
                    mock_change(FN_BLOWN_TO_GETUP_FROZEN)
                    return TraceCase(entry_addr=0x025152FC, gpr=[self_addr], mem_patches=patches, calls=calls)

    # First getCurrentChild() + finished/failed check
    calls.append(TraceCallMock(target=VFN_GET_CHILD, ret_r3=child_addr))
    mock_vbool(FN_RET_1 if child_finished else FN_RET_0, child_finished)
    if not child_finished:
        mock_vbool(FN_RET_1 if child_failed else FN_RET_0, child_failed)

    if child_finished or child_failed:
        calls.append(TraceCallMock(target=FN_IS_CURRENT_CHILD, ret_r3=is_drown, out_writes=swap if is_drown else []))
        if is_drown:
            calls.append(TraceCallMock(target=FN_DELETE_ACTOR))
            return TraceCase(entry_addr=0x025152FC, gpr=[self_addr], mem_patches=patches, calls=calls)
        calls.append(TraceCallMock(target=FN_IS_CURRENT_CHILD, ret_r3=is_getup_done))
        if is_getup_done:
            if not linked:
                calls.append(TraceCallMock(target=FN_SET_FINISHED))
            return TraceCase(entry_addr=0x025152FC, gpr=[self_addr], mem_patches=patches, calls=calls)
        calls.append(TraceCallMock(target=FN_BLOWN_CHECK_WATER, ret_r3=water_drown_done))
        if water_drown_done:
            mock_drown()
            return TraceCase(entry_addr=0x025152FC, gpr=[self_addr], mem_patches=patches, calls=calls)
        if not actor_null:
            mock_vbool(FN_RET_1 if actor_rtti_ok else FN_RET_0, actor_rtti_ok)
            if actor_rtti_ok:
                if not (drown_depth < 0.0):
                    calls.append(TraceCallMock(target=VFN_ACTOR_STATE, ret_r3=state_7_done))
                    if state_7_done:
                        mock_drown()
                        return TraceCase(entry_addr=0x025152FC, gpr=[self_addr], mem_patches=patches, calls=calls)
                    calls.append(TraceCallMock(target=VFN_ACTOR_STATE, ret_r3=state_8_done))
                    if state_8_done:
                        mock_drown()
                        return TraceCase(entry_addr=0x025152FC, gpr=[self_addr], mem_patches=patches, calls=calls)
                calls.append(TraceCallMock(target=VFN_ACTOR_STATE, ret_r3=state_3_done, out_writes=swap))
                if state_3_done:
                    mock_change(FN_BLOWN_TO_FROZEN)
                    return TraceCase(entry_addr=0x025152FC, gpr=[self_addr], mem_patches=patches, calls=calls)
        if force_getup:
            calls.append(TraceCallMock(target=VFN_VOID_33))
            return TraceCase(entry_addr=0x025152FC, gpr=[self_addr], mem_patches=patches, calls=calls)
        calls.append(TraceCallMock(target=FN_ASINF, ret_f1=_f32(asin_ret)))
        eps = EPSILON
        abs_ang = abs(_f32(asin_ret))
        if not (-eps > abs_ang) and not (abs_ang > eps):
            if not linked:
                calls.append(TraceCallMock(target=FN_SET_FINISHED))
        else:
            calls.append(TraceCallMock(target=VFN_VOID_33))
        return TraceCase(entry_addr=0x025152FC, gpr=[self_addr], mem_patches=patches, calls=calls)

    # Running child branch
    calls.append(TraceCallMock(target=VFN_GET_CHILD, ret_r3=child_addr))
    mock_vbool(FN_RET_1 if child_changeable else FN_RET_0, child_changeable)
    if not child_changeable:
        return TraceCase(entry_addr=0x025152FC, gpr=[self_addr], mem_patches=patches, calls=calls)

    calls.append(TraceCallMock(target=FN_IS_CURRENT_CHILD, ret_r3=is_frozen_run))
    check_drown = bool(is_frozen_run)
    if not is_frozen_run:
        calls.append(TraceCallMock(target=FN_IS_CURRENT_CHILD, ret_r3=is_getup_frozen_run))
        check_drown = bool(is_getup_frozen_run)
    if check_drown:
        calls.append(TraceCallMock(target=FN_BLOWN_CHECK_WATER, ret_r3=water_drown_run))
        if water_drown_run:
            mock_drown()
            return TraceCase(entry_addr=0x025152FC, gpr=[self_addr], mem_patches=patches, calls=calls)

    if ice_break:
        calls.append(TraceCallMock(target=FN_IS_CURRENT_CHILD, ret_r3=is_frozen_ice, out_writes=swap))
        if is_frozen_ice:
            calls.append(TraceCallMock(target=VFN_ACTOR_SUB126, ret_r3=0 if sub126_null else sub_addr))
            if not sub126_null:
                calls.append(TraceCallMock(target=VFN_SUB_STATE, ret_r3=sub126_state6))
                if sub126_state6 == 23:
                    mock_change(FN_BLOWN_TO_FROZEN_BREAK)
                    return TraceCase(entry_addr=0x025152FC, gpr=[self_addr], mem_patches=patches, calls=calls)

    if actor_null:
        return TraceCase(entry_addr=0x025152FC, gpr=[self_addr], mem_patches=patches, calls=calls)
    mock_vbool(FN_RET_1 if actor_rtti_ok else FN_RET_0, actor_rtti_ok)
    if not actor_rtti_ok:
        return TraceCase(entry_addr=0x025152FC, gpr=[self_addr], mem_patches=patches, calls=calls)

    if not (drown_depth < 0.0):
        calls.append(TraceCallMock(target=VFN_ACTOR_STATE, ret_r3=state_7_run))
        in_water = bool(state_7_run)
        if not in_water:
            calls.append(TraceCallMock(target=VFN_ACTOR_STATE, ret_r3=state_8_run))
            in_water = bool(state_8_run)
        if in_water:
            calls.append(TraceCallMock(target=FN_IS_CURRENT_CHILD, ret_r3=is_drown_run))
            if not is_drown_run:
                mock_drown()
                return TraceCase(entry_addr=0x025152FC, gpr=[self_addr], mem_patches=patches, calls=calls)

    calls.append(TraceCallMock(target=VFN_ACTOR_STATE, ret_r3=state_3_run))
    if state_3_run:
        calls.append(TraceCallMock(target=FN_IS_CURRENT_CHILD, ret_r3=is_frozen_state_check))
        if not is_frozen_state_check:
            calls.append(TraceCallMock(target=FN_IS_CURRENT_CHILD, ret_r3=is_getup_frozen_state_check))
            if not is_getup_frozen_state_check:
                mock_change(FN_BLOWN_TO_FROZEN)

    return TraceCase(entry_addr=0x025152FC, gpr=[self_addr], mem_patches=patches, calls=calls)


def _blown_off_cases(linked: bool) -> list[TraceCase]:
    def c(**kw: object) -> TraceCase:
        return _blown_off_case(linked=linked, **kw)  # type: ignore[arg-type]

    return [
        # Top GetUp -> GetUpFrozen (cold RTTI)
        c(is_getup_top=1, rtti_cold=True, actor_rtti_ok=1, state_3_top=1, is_frozen_top=0),
        # Top GetUp -> already Frozen -> running unchangeable
        c(is_getup_top=1, state_3_top=1, is_frozen_top=1, child_changeable=0),
        # Top GetUp -> actor null -> finished Drown -> deleteActor
        c(is_getup_top=1, actor_null=True, child_finished=1, is_drown=1),
        # Failed non-GetUp -> checkWaterDrown -> actor null -> force_getup=1
        c(child_failed=1, is_drown=0, is_getup_done=0, actor_null=True, force_getup=1),
        # Finished GetUp -> setFinished
        c(child_finished=1, is_drown=0, is_getup_done=1),
        # Finished non-GetUp -> checkWaterDrown != 0 -> Drown
        c(child_finished=1, is_getup_done=0, water_drown_done=1),
        # Finished non-GetUp -> drown_depth>=0, state 7 -> Drown
        c(child_finished=1, is_getup_done=0, drown_depth=0.5, state_7_done=1),
        # Finished non-GetUp -> drown_depth=NaN (enters water check!), state 8 -> Drown
        c(child_finished=1, is_getup_done=0, drown_depth=float("nan"), state_8_done=1),
        # Finished non-GetUp -> drown_depth<0 (skips water), state 3 -> Frozen
        c(child_finished=1, is_getup_done=0, drown_depth=-1.0, state_3_done=1),
        # Finished non-GetUp -> actor non-null, force_getup=1 -> vcall 33
        c(child_finished=1, is_getup_done=0, drown_depth=-1.0, force_getup=1),
        # Finished non-GetUp -> actor null, force_getup=1 -> vcall 33
        c(child_finished=1, is_getup_done=0, actor_null=True, force_getup=1),
        # Finished non-GetUp -> front_y in range, asin=0 -> setFinished
        c(child_finished=1, is_getup_done=0, drown_depth=0.0, front_y=0.0, asin_ret=0.0),
        # Finished non-GetUp -> front_y > 1.0 (clamped to 1.0), asin=-1.57 -> vcall 33
        c(child_finished=1, is_getup_done=0, drown_depth=0.0, front_y=2.0, asin_ret=-1.5707964),
        # Finished non-GetUp -> front_y < -1.0 (clamped to -1.0), asin=1.57 -> vcall 33
        c(child_finished=1, is_getup_done=0, drown_depth=0.0, front_y=-2.0, asin_ret=1.5707964),
        # Finished non-GetUp -> front_y < -1.0 (clamped to -1.0), asin=-epsilon -> setFinished
        c(child_finished=1, is_getup_done=0, drown_depth=0.0, front_y=-1.5, asin_ret=-EPSILON),
        # Finished non-GetUp -> actor cast fails (null), asin=epsilon -> setFinished
        c(child_finished=1, is_getup_done=0, actor_rtti_ok=0, front_y=1.0, asin_ret=EPSILON),
        # Finished non-GetUp -> asin just above epsilon -> vcall 33
        c(child_finished=1, is_getup_done=0, actor_rtti_ok=0, front_y=-0.5, asin_ret=EPSILON * 1.0000002),
        # Finished non-GetUp -> actor cast fails (null), front_y = NaN, asin = NaN -> setFinished
        c(child_finished=1, is_getup_done=0, actor_rtti_ok=0, front_y=float("nan"), asin_ret=float("nan")),
        # Finished Drown -> the actor is read again for deleteActor
        c(child_finished=1, is_drown=1, swap_actor=True),
        # Finished non-GetUp -> the actor is read again for front_y
        c(child_finished=1, is_getup_done=0, drown_depth=0.0, front_y=0.75, swap_actor=True),
        # Running -> ice_break + Frozen -> the actor is read again for sub126 and the state checks
        c(ice_break=1, is_frozen_ice=1, sub126_state6=22, swap_actor=True),
        # Running -> Frozen + checkWaterDrown -> Drown
        c(is_frozen_run=1, water_drown_run=1),
        # Running -> GetUpFrozen + checkWaterDrown -> Drown
        c(is_frozen_run=0, is_getup_frozen_run=1, water_drown_run=1),
        # Running -> ice_break + Frozen + sub126==23 -> FrozenBreak
        c(is_frozen_run=1, ice_break=1, is_frozen_ice=1, sub126_state6=23),
        # Running -> ice_break + Frozen + sub126==22 (not 23) -> falls through to state 3 check
        c(is_frozen_run=1, ice_break=1, is_frozen_ice=1, sub126_state6=22, drown_depth=-1.0, state_3_run=0),
        # Running -> ice_break + Frozen + sub126 null -> falls through, actor rtti fail
        c(is_frozen_run=1, ice_break=1, is_frozen_ice=1, sub126_null=True, actor_rtti_ok=0),
        # Running -> actor null -> return
        c(actor_null=True),
        # Running -> drown_depth==0.0 (not < 0), state 7, not Drown -> Drown (kills flip_lt)
        c(drown_depth=0.0, state_7_run=1, is_drown_run=0),
        # Running -> drown_depth>=0, state 7, not Drown -> Drown
        c(drown_depth=1.0, state_7_run=1, is_drown_run=0),
        # Running -> drown_depth>=0, state 8, IS Drown -> skip drown, state 3 -> Frozen
        c(drown_depth=1.0, state_8_run=1, is_drown_run=1, state_3_run=1),
        # Running -> drown_depth=-1, state 3, already Frozen -> no change
        c(drown_depth=-1.0, state_3_run=1, is_frozen_state_check=1),
        # Running -> drown_depth=-1, state 3, already GetUpFrozen -> no change
        c(drown_depth=-1.0, state_3_run=1, is_getup_frozen_state_check=1),
    ]


# ---------------------------------------------------------------------------
# NPCTerrorAI::calc_ (0x033297d4)
# ---------------------------------------------------------------------------


def _npc_terror_case(
    *,
    child_flags: int = 0,
    num_children: int = 0,
    chain_child: bool = False,
    sub404_null: bool = False,
    self_finished: int = 0,
    self_failed: int = 0,
    cur_finished: int = 0,
    cur_failed: int = 0,
    terror_level: float = 2.75,
    terror_layer: int = 0x12345678,
    is_time_over: int = 1,
    is_need_unequip: int = 0xA5,
    linked: bool = True,
) -> TraceCase:
    self_addr = HEAP + 0x0000
    child_addr = HEAP + 0x0400
    child2_addr = HEAP + 0x0480
    actor_addr = HEAP + 0x0800
    sub404_addr = HEAP + 0x0C00
    vtbl_self = HEAP + 0x1000
    vtbl_child = HEAP + 0x1400
    vtbl_child2 = HEAP + 0x1500
    p_layer = HEAP + 0x2000
    p_level = HEAP + 0x2010
    p_timeover = HEAP + 0x2020
    p_unequip = HEAP + 0x2030
    p_tpos = HEAP + 0x2040
    p_tvel = HEAP + 0x2050
    p_emit = HEAP + 0x2060
    params = HEAP + 0x2800

    patches = [
        *_param_pack(
            params,
            [PARAM_VEC3, PARAM_BOOL, PARAM_INT, PARAM_VEC3, PARAM_BOOL, PARAM_BASE_PROC_LINK, PARAM_INT],
        ),
        TraceMemPatch(self_addr + 0x00, _be32(actor_addr)),
        TraceMemPatch(self_addr + 0x0B, bytes([0])),
        TraceMemPatch(self_addr + 0x0C, _be32(vtbl_self)),
        TraceMemPatch(self_addr + 0x24, _be32(p_layer)),
        TraceMemPatch(self_addr + 0x28, _be32(p_level)),
        TraceMemPatch(self_addr + 0x30, _be32(p_timeover)),
        TraceMemPatch(self_addr + 0x34, _be32(p_unequip)),
        TraceMemPatch(self_addr + 0x38, _be32(p_tpos)),
        TraceMemPatch(self_addr + 0x3C, _be32(p_tvel)),
        TraceMemPatch(self_addr + 0x40, _be32(p_emit)),
        TraceMemPatch(p_layer, _be32(terror_layer)),
        TraceMemPatch(p_level, _bef32(terror_level)),
        TraceMemPatch(p_timeover, bytes([is_time_over])),
        TraceMemPatch(p_unequip, bytes([is_need_unequip])),
        TraceMemPatch(p_tpos, _bef32(1.0) + _bef32(2.0) + _bef32(3.0)),
        TraceMemPatch(p_tvel, _bef32(4.0) + _bef32(5.0) + _bef32(6.0)),
        TraceMemPatch(p_emit, b"\0" * 12),
        TraceMemPatch(actor_addr + 0x404, _be32(0 if sub404_null else sub404_addr)),
        TraceMemPatch(sub404_addr + 0xB0, bytes([0])),
        TraceMemPatch(vtbl_self + 0x24, _be32(FN_RET_1 if self_failed else FN_RET_0)),
        TraceMemPatch(vtbl_self + 0x2C, _be32(FN_RET_1 if self_finished else FN_RET_0)),
        TraceMemPatch(vtbl_self + 0xD4, _be32(VFN_GET_CHILD)),
        TraceMemPatch(child_addr + 0x04, _be32(params)),
        TraceMemPatch(child_addr + 0x0B, bytes([child_flags])),
        TraceMemPatch(child_addr + 0x0C, _be32(vtbl_child)),
        TraceMemPatch(vtbl_child + 0x24, _be32(FN_RET_1 if cur_failed else FN_RET_0)),
        TraceMemPatch(vtbl_child + 0x2C, _be32(FN_RET_1 if cur_finished else FN_RET_0)),
        TraceMemPatch(vtbl_child + 0xC4, _be32(VFN_GET_NUM_CHILDREN)),
        TraceMemPatch(vtbl_child + 0xD4, _be32(VFN_GET_CHILD)),
        TraceMemPatch(vtbl_child + 0xF4, _be32(VFN_GET_CHILD_IDX)),
        TraceMemPatch(child2_addr + 0x04, _be32(params)),
        TraceMemPatch(child2_addr + 0x0B, bytes([0])),
        TraceMemPatch(child2_addr + 0x0C, _be32(vtbl_child2)),
    ]

    calls: list[TraceCallMock] = []
    dyn_entries = [
        (FN_NPC_SET_DYN_VEC3, FN_NPC_SET_VAR_VEC3, 0x1000),
        (FN_NPC_SET_DYN_BOOL, FN_NPC_SET_VAR_BOOL, 0x1001),
        (FN_NPC_SET_DYN_INT, FN_NPC_SET_VAR_INT, 0x1002),
        (FN_NPC_SET_DYN_VEC3, FN_NPC_SET_VAR_VEC3, 0x1003),
        (FN_NPC_SET_DYN_BOOL, FN_NPC_SET_VAR_BOOL, 0x1004),
        (FN_NPC_SET_DYN_ACTOR, FN_PARAM_SET_ACTOR, 0x1005),
        (FN_NPC_SET_DYN_INT, FN_NPC_SET_VAR_INT, 0x1006),
    ]
    for recurse_fn, setter_fn, param_hash in dyn_entries:
        calls.append(TraceCallMock(target=VFN_GET_CHILD, ret_r3=child_addr))
        if child_flags & 0x80:
            calls.append(TraceCallMock(target=VFN_GET_NUM_CHILDREN, ret_r3=num_children))
            for _ in range(num_children):
                calls.append(TraceCallMock(target=VFN_GET_CHILD_IDX, ret_r3=child2_addr))
                if linked:
                    calls.append(TraceCallMock(target=FN_CALC_STRING_HASH, ret_r3=param_hash))
                    if setter_fn == FN_PARAM_SET_ACTOR:
                        calls.append(TraceCallMock(target=0x0378DC60))
                else:
                    calls.append(TraceCallMock(target=recurse_fn))
        else:
            if linked:
                calls.append(TraceCallMock(target=FN_CALC_STRING_HASH, ret_r3=param_hash))
                if setter_fn == FN_PARAM_SET_ACTOR:
                    calls.append(TraceCallMock(target=0x0378DC60))
            else:
                calls.append(TraceCallMock(target=setter_fn))
            if child_flags & 0x10:
                calls.append(TraceCallMock(target=VFN_GET_CHILD, ret_r3=child2_addr if chain_child else 0))
                if chain_child:
                    if linked:
                        calls.append(TraceCallMock(target=FN_CALC_STRING_HASH, ret_r3=param_hash))
                        if setter_fn == FN_PARAM_SET_ACTOR:
                            calls.append(TraceCallMock(target=0x0378DC60))
                    else:
                        calls.append(TraceCallMock(target=setter_fn))

    # self finished / failed check
    if not linked:
        calls.append(TraceCallMock(target=FN_RET_1 if self_finished else FN_RET_0, ret_r3=self_finished))
        if not self_finished:
            calls.append(TraceCallMock(target=FN_RET_1 if self_failed else FN_RET_0, ret_r3=self_failed))
        if self_finished or self_failed:
            calls.append(TraceCallMock(target=FN_SET_FINISHED))

    # cur finished / failed check
    calls.append(TraceCallMock(target=VFN_GET_CHILD, ret_r3=child_addr))
    if not linked:
        calls.append(TraceCallMock(target=FN_RET_1 if cur_finished else FN_RET_0, ret_r3=cur_finished))
        if not cur_finished:
            calls.append(TraceCallMock(target=FN_RET_1 if cur_failed else FN_RET_0, ret_r3=cur_failed))
        if cur_finished or cur_failed:
            calls.append(TraceCallMock(target=FN_SET_FINISHED))

    return TraceCase(entry_addr=0x033297D4, gpr=[self_addr], mem_patches=patches, calls=calls)


def _npc_terror_cases(linked: bool) -> list[TraceCase]:
    def c(**kw: object) -> TraceCase:
        return _npc_terror_case(linked=linked, **kw)  # type: ignore[arg-type]

    return [
        # Normal child, sub404 present, nothing finished
        c(terror_level=2.75, is_time_over=0, is_need_unequip=1),
        # Flag_DynamicParamChild chain with 2 children, sub404 null
        c(child_flags=0x10, chain_child=True, sub404_null=True, terror_level=-3.9),
        # Flag_DynamicParamChild with null next child, self finished -> Flag_Changeable + setFinished
        c(child_flags=0x10, chain_child=False, self_finished=1, terror_level=1.0e20),
        # Flag_80 with 2 children, self failed -> Flag_Changeable + setFinished
        c(child_flags=0x80, num_children=2, self_failed=1, terror_level=-1.0e20),
        # Flag_80 with 0 children, cur finished -> setFinished
        c(child_flags=0x80, num_children=0, cur_finished=1, terror_level=float("nan")),
        # cur failed -> setFinished, exact float->s32 boundaries
        c(cur_failed=1, terror_level=2147483648.0, is_time_over=0x7F, is_need_unequip=0x80),
        c(cur_failed=0, terror_level=-2147483648.0, terror_layer=0xFFFFFFFF),
    ]


# ---------------------------------------------------------------------------
# PriestBossShadowCloneThrow::calc_ (0x0283d240)
# ---------------------------------------------------------------------------


def _priest_calc_case(
    *,
    child_flags: int = 0,
    num_children: int = 0,
    is_wait_ready: int = 0,
    is_attack: int = 0,
    is_after_attack: int = 0,
    v36: int = 1,
    v35: int = 0,
    timer: float = 1.0,
    rtti_cold: bool = False,
    unit_null: bool = False,
    unit_rtti_ok: int = 1,
    unit_query_ok: int = 1,
    chain_child: bool = False,
    swap_actor: bool = False,
    cur_finished: int = 0,
    cur_failed: int = 0,
    anim_str: bytes = b"OtherAnim\0",
    anim_same_ptr: bool = False,
    flag_2c8: int = 0,
    linked: bool = True,
) -> TraceCase:
    self_addr = HEAP + 0x0000
    child_addr = HEAP + 0x0400
    child2_addr = HEAP + 0x0480
    actor_addr = HEAP + 0x0800
    as_ctrl_addr = HEAP + 0x0900
    actor2_addr = HEAP + 0x3000
    as_ctrl2_addr = HEAP + 0x3800
    unit_ptr_slot = HEAP + 0x0A00
    unit_addr = HEAP + 0x0C00
    vtbl_self = HEAP + 0x1000
    vtbl_child = HEAP + 0x1400
    vtbl_unit = HEAP + 0x1800
    vtbl_str = HEAP + 0x1C00
    anim_obj = HEAP + 0x2000
    anim_buf = HEAP + 0x2100
    target_pos_buf = HEAP + 0x2200
    params = HEAP + 0x2800

    patches = [
        *_state_name_tags(PRIEST_STATE_TAGS),
        *_param_pack(params, [PARAM_VEC3]),
        TraceMemPatch(RTTI_PRIEST_UNIT_INIT, _be32(0 if rtti_cold else 1)),
        TraceMemPatch(RTTI_PRIEST_UNIT_PTR, _be32(0 if rtti_cold else 0x10143004)),
        TraceMemPatch(self_addr + 0x00, _be32(actor_addr)),
        TraceMemPatch(self_addr + 0x0C, _be32(vtbl_self)),
        TraceMemPatch(self_addr + 0x40, _be32(unit_ptr_slot)),
        TraceMemPatch(self_addr + 0x44, _bef32(timer)),
        TraceMemPatch(self_addr + 0x29C, _be32(0)),
        TraceMemPatch(self_addr + 0x2C8, bytes([flag_2c8])),
        TraceMemPatch(self_addr + 0x2CA, bytes([0])),
        TraceMemPatch(unit_ptr_slot, _be32(0 if unit_null else unit_addr)),
        TraceMemPatch(unit_addr + 0x00, _be32(vtbl_unit)),
        TraceMemPatch(vtbl_unit + 0x0C, _be32(FN_RET_1 if unit_rtti_ok else FN_RET_0)),
        TraceMemPatch(actor_addr + 0x394, _be32(as_ctrl_addr)),
        TraceMemPatch(actor2_addr + 0x394, _be32(as_ctrl2_addr)),
        TraceMemPatch(vtbl_self + 0xD4, _be32(VFN_GET_CHILD)),
        TraceMemPatch(vtbl_self + 0x114, _be32(VFN_VOID_33)),
        TraceMemPatch(vtbl_self + 0x11C, _be32(VFN_VOID_34)),
        TraceMemPatch(vtbl_self + 0x124, _be32(FN_RET_1 if v35 else FN_RET_0)),
        TraceMemPatch(vtbl_self + 0x12C, _be32(FN_RET_1 if v36 else FN_RET_0)),
        TraceMemPatch(vtbl_self + 0x13C, _be32(VFN_VOID_38)),
        TraceMemPatch(child_addr + 0x04, _be32(params)),
        TraceMemPatch(child_addr + 0x0B, bytes([child_flags])),
        TraceMemPatch(child_addr + 0x0C, _be32(vtbl_child)),
        TraceMemPatch(vtbl_child + 0x24, _be32(FN_RET_1 if cur_failed else FN_RET_0)),
        TraceMemPatch(vtbl_child + 0x2C, _be32(FN_RET_1 if cur_finished else FN_RET_0)),
        TraceMemPatch(vtbl_child + 0xC4, _be32(VFN_GET_NUM_CHILDREN)),
        TraceMemPatch(vtbl_child + 0xD4, _be32(VFN_GET_CHILD)),
        TraceMemPatch(vtbl_child + 0xF4, _be32(VFN_GET_CHILD_IDX)),
        TraceMemPatch(child2_addr + 0x04, _be32(params)),
        TraceMemPatch(child2_addr + 0x0B, bytes([0])),
        TraceMemPatch(vtbl_str + 0x1C, _be32(FN_STR_NOOP)),
        TraceMemPatch(anim_buf, anim_str),
        TraceMemPatch(
            anim_obj,
            _be32(STR_PRIEST_CALL_CLONE_END if anim_same_ptr else anim_buf) + _be32(vtbl_str),
        ),
        TraceMemPatch(target_pos_buf, _bef32(10.0) + _bef32(20.0) + _bef32(30.0)),
    ]

    # The first call can replace the actor, which is read again for every later use.
    swap = [TraceOutWrite(1, 0, self_addr, _be32(actor2_addr))] if swap_actor else []
    calls: list[TraceCallMock] = [
        TraceCallMock(target=VFN_GET_CHILD, ret_r3=child_addr),
        TraceCallMock(target=FN_GET_TARGET_POS, ret_r3=target_pos_buf, out_writes=swap),
    ]
    if child_flags & 0x80:
        calls.append(TraceCallMock(target=VFN_GET_NUM_CHILDREN, ret_r3=num_children))
        for _ in range(num_children):
            calls.append(TraceCallMock(target=VFN_GET_CHILD_IDX, ret_r3=child2_addr))
            if linked:
                calls.append(TraceCallMock(target=FN_CALC_STRING_HASH, ret_r3=0x1000))
            else:
                calls.append(TraceCallMock(target=FN_PRIEST_SET_DYN_VEC3))
    else:
        set_param = (
            TraceCallMock(target=FN_CALC_STRING_HASH, ret_r3=0x1000)
            if linked
            else TraceCallMock(target=FN_PRIEST_SET_VAR_VEC3)
        )
        calls.append(set_param)
        if child_flags & 0x10:
            calls.append(TraceCallMock(target=VFN_GET_CHILD, ret_r3=child2_addr if chain_child else 0))
            if chain_child:
                calls.append(set_param)

    def mock_change_with_target_pos(notify: bool = False) -> None:
        if not linked:
            calls.append(TraceCallMock(target=FN_CONSTRUCT_ARRAY))
        calls.append(TraceCallMock(target=FN_GET_TARGET_POS, ret_r3=target_pos_buf))
        calls.append(TraceCallMock(target=FN_PARAM_ADD_VEC3))
        calls.append(TraceCallMock(target=FN_CHANGE_CHILD))
        if notify:
            calls.append(TraceCallMock(target=VFN_VOID_33))
        if linked:
            calls.extend(TraceCallMock(target=FN_BASE_PROC_LINK_RESET) for _ in range(32))
        else:
            calls.append(TraceCallMock(target=FN_DESTROY_ARRAY))

    calls.append(TraceCallMock(target=FN_IS_CURRENT_CHILD, ret_r3=is_wait_ready))
    if is_wait_ready:
        if not linked:
            calls.append(TraceCallMock(target=FN_RET_1 if v36 else FN_RET_0, ret_r3=v36))
        if v36:
            calls.append(TraceCallMock(target=VFN_VOID_33))
        calls.append(TraceCallMock(target=FN_TICK_TIMER))
        eps = EPSILON
        if not (timer > eps):
            if not unit_null:
                if not linked:
                    calls.append(TraceCallMock(target=FN_RET_1 if unit_rtti_ok else FN_RET_0, ret_r3=unit_rtti_ok))
                if unit_rtti_ok:
                    calls.append(TraceCallMock(target=FN_ACQUIRE_LINK))
                    calls.append(TraceCallMock(target=FN_MEMORY_BARRIER))
                    calls.append(TraceCallMock(target=FN_UNIT_QUERY_ACTOR, ret_r3=unit_query_ok))
                    if unit_query_ok:
                        calls.append(TraceCallMock(target=FN_GET_MSG_TARGET, ret_r3=HEAP + 0x3000))
                        calls.append(TraceCallMock(target=FN_SEND_ACTOR_MSG))
                    calls.append(TraceCallMock(target=FN_DESTROY_MSG_IMPL if linked else FN_DESTROY_MSG))
            mock_change_with_target_pos(notify=not v36)
    else:
        calls.append(TraceCallMock(target=FN_IS_CURRENT_CHILD, ret_r3=is_attack))
        if is_attack:
            if not linked:
                calls.append(TraceCallMock(target=FN_RET_1 if v36 else FN_RET_0, ret_r3=v36))
            if v36:
                calls.append(TraceCallMock(target=VFN_VOID_34))
            if not linked:
                calls.append(TraceCallMock(target=FN_RET_1 if v35 else FN_RET_0, ret_r3=v35))
            if v35 and not linked:
                calls.append(TraceCallMock(target=FN_SET_FINISHED))
            calls.append(TraceCallMock(target=VFN_GET_CHILD, ret_r3=child_addr))
            if not linked:
                calls.append(TraceCallMock(target=FN_RET_1 if cur_finished else FN_RET_0, ret_r3=cur_finished))
                if not cur_finished:
                    calls.append(TraceCallMock(target=FN_RET_1 if cur_failed else FN_RET_0, ret_r3=cur_failed))
            if cur_finished or cur_failed:
                mock_change_with_target_pos()
        else:
            calls.append(TraceCallMock(target=FN_IS_CURRENT_CHILD, ret_r3=is_after_attack))
            if is_after_attack:
                if not linked:
                    calls.append(TraceCallMock(target=FN_RET_1 if v36 else FN_RET_0, ret_r3=v36))
                if v36:
                    calls.append(TraceCallMock(target=VFN_VOID_34))
                if not linked:
                    calls.append(TraceCallMock(target=FN_RET_1 if v35 else FN_RET_0, ret_r3=v35))
                if v35:
                    calls.append(TraceCallMock(target=FN_GET_ANIM_NAME, ret_r3=anim_obj))
                    if not linked:
                        calls.extend([
                            TraceCallMock(target=FN_STR_NOOP),
                            TraceCallMock(target=FN_STR_NOOP),
                            TraceCallMock(target=FN_STR_NOOP),
                        ])
                    if not (anim_same_ptr or anim_str == b"CallCloneEnd\0") and not linked:
                        calls.append(TraceCallMock(target=FN_SET_FINISHED))

    calls.append(TraceCallMock(target=VFN_VOID_38))
    return TraceCase(entry_addr=0x0283D240, gpr=[self_addr], mem_patches=patches, calls=calls)


def _priest_calc_cases(linked: bool) -> list[TraceCase]:
    def c(**kw: object) -> TraceCase:
        return _priest_calc_case(linked=linked, **kw)  # type: ignore[arg-type]

    return [
        # WaitReady, v36=0 -> v33, timer > eps -> no transition, flag_2c8 cleared
        c(is_wait_ready=1, v36=0, timer=0.5, flag_2c8=1),
        # WaitReady, timer <= eps, unit cold RTTI match, query_ok=1 -> send msg + change to Attack
        c(is_wait_ready=1, v36=1, timer=0.0, rtti_cold=True, unit_query_ok=1),
        # WaitReady, timer = NaN (falls through!), unit query_ok=0
        c(is_wait_ready=1, timer=float("nan"), unit_query_ok=0, flag_2c8=1),
        # WaitReady, unit null
        c(is_wait_ready=1, timer=EPSILON, unit_null=True),
        # WaitReady, unit RTTI mismatch
        c(is_wait_ready=1, timer=0.0, unit_rtti_ok=0),
        # WaitReady, v36=0, timer <= eps -> change to Attack + vcall 33
        c(is_wait_ready=1, v36=0, timer=0.0),
        # WaitReady, the actor is read again for the message and the target position
        c(is_wait_ready=1, timer=-1.0, swap_actor=True),
        # Flag_DynamicParamChild chain without and with a next child
        c(child_flags=0x10),
        c(child_flags=0x10, chain_child=True),
        # Attack, v36=0, v35=1, cur finished -> change to AfterAttack
        c(is_attack=1, v36=0, v35=1, cur_finished=1),
        # Attack, cur failed -> change to AfterAttack
        c(is_attack=1, v36=1, v35=0, cur_failed=1),
        # Attack, cur running, Flag_80 with 2 children
        c(is_attack=1, child_flags=0x80, num_children=2),
        # AfterAttack, v36=0, v35=1, matching anim string (different ptr)
        c(is_after_attack=1, v36=0, v35=1, anim_str=b"CallCloneEnd\0"),
        # AfterAttack, matching anim string (same ptr)
        c(is_after_attack=1, v36=1, v35=1, anim_same_ptr=True),
        # AfterAttack, non-matching anim string
        c(is_after_attack=1, v36=1, v35=1, anim_str=b"CallCloneEndX\0"),
        # AfterAttack, the actor is read again for the anim name
        c(is_after_attack=1, v36=0, v35=1, swap_actor=True),
        # AfterAttack, v35=0 -> skips anim check
        c(is_after_attack=1, v36=1, v35=0),
        # None matched -> epilogue only
        c(flag_2c8=1),
    ]


# ---------------------------------------------------------------------------
# PriestBossShadowCloneThrow::leave_ (0x0283d894)
# ---------------------------------------------------------------------------


def _priest_leave_case(
    *,
    rtti_cold: bool = False,
    unit_null: bool = False,
    unit_rtti_ok: int = 1,
    slot_hits: list[int] | None = None,
    unit_query_ok: int = 1,
    swap_actor: bool = False,
    linked: bool = True,
) -> TraceCase:
    if slot_hits is None:
        slot_hits = [0] * 8

    self_addr = HEAP + 0x0000
    actor_addr = HEAP + 0x0800
    unit_ptr_slot = HEAP + 0x0A00
    unit_addr = HEAP + 0x0C00
    vtbl_unit = HEAP + 0x1800

    patches = [
        TraceMemPatch(RTTI_PRIEST_UNIT_INIT, _be32(0 if rtti_cold else 1)),
        TraceMemPatch(RTTI_PRIEST_UNIT_PTR, _be32(0 if rtti_cold else 0x10143004)),
        TraceMemPatch(self_addr + 0x00, _be32(actor_addr)),
        TraceMemPatch(self_addr + 0x40, _be32(unit_ptr_slot)),
        TraceMemPatch(self_addr + 0x2C4, _be32(0)),
        TraceMemPatch(unit_ptr_slot, _be32(0 if unit_null else unit_addr)),
        TraceMemPatch(unit_addr + 0x00, _be32(vtbl_unit)),
        TraceMemPatch(vtbl_unit + 0x0C, _be32(FN_RET_1 if unit_rtti_ok else FN_RET_0)),
    ]

    calls: list[TraceCallMock] = []
    if not unit_null:
        if not linked:
            calls.append(TraceCallMock(target=FN_RET_1 if unit_rtti_ok else FN_RET_0, ret_r3=unit_rtti_ok))
        if unit_rtti_ok:
            # The queries can replace the actor, which is read afterwards.
            swap = [TraceOutWrite(1, 0, self_addr, _be32(HEAP + 0x3800))] if swap_actor else []
            for hit in slot_hits:
                calls.append(TraceCallMock(target=FN_UNIT_QUERY_SLOT, ret_r3=hit, out_writes=swap))
                if hit and not linked:
                    calls.append(TraceCallMock(target=FN_SLEEP_ACTOR))
                calls.append(TraceCallMock(target=FN_DESTROY_MSG_IMPL if linked else FN_DESTROY_MSG))
            calls.append(TraceCallMock(target=FN_ACQUIRE_LINK))
            calls.append(TraceCallMock(target=FN_MEMORY_BARRIER))
            calls.append(TraceCallMock(target=FN_UNIT_QUERY_ACTOR, ret_r3=unit_query_ok))
            if unit_query_ok:
                calls.append(TraceCallMock(target=FN_GET_MSG_TARGET, ret_r3=HEAP + 0x3000))
                calls.append(TraceCallMock(target=FN_SEND_ACTOR_MSG))
            calls.append(TraceCallMock(target=FN_DESTROY_MSG_IMPL if linked else FN_DESTROY_MSG))

    return TraceCase(entry_addr=0x0283D894, gpr=[self_addr], mem_patches=patches, calls=calls)


def _priest_leave_cases(linked: bool) -> list[TraceCase]:
    def c(**kw: object) -> TraceCase:
        return _priest_leave_case(linked=linked, **kw)  # type: ignore[arg-type]

    return [
        # Cold RTTI, unit null -> early return
        c(rtti_cold=True, unit_null=True),
        # Unit RTTI mismatch -> early return
        c(unit_rtti_ok=0),
        # Alternating slot hits, unit query ok
        c(slot_hits=[1, 0, 1, 0, 0, 1, 0, 1], unit_query_ok=1),
        # All slot misses, unit query fail
        c(slot_hits=[0] * 8, unit_query_ok=0),
        # The actor is read again after the slots
        c(slot_hits=[0, 1, 0, 1, 1, 0, 1, 0], swap_actor=True),
    ]


# ---------------------------------------------------------------------------
# NPCTerrorAI::enter_ (0x0332939c)
# ---------------------------------------------------------------------------


def _npc_terror_enter_case(
    *,
    terror_level: float = 0.0,
    terror_layer: int = 1,
    cur_as: bytes = b"Wait\0",
    is_return_demo: int = 0,
    is_time_over: int = 0,
    is_need_unequip: int = 0,
    swap_actor: bool = False,
    linked: bool = True,
) -> TraceCase:
    self_addr = HEAP + 0x0000
    actor_addr = HEAP + 0x0800
    as_ctrl_addr = HEAP + 0x0900
    cur_as_buf = HEAP + 0x1000
    p_layer = HEAP + 0x2000
    p_level = HEAP + 0x2010
    p_ret_demo = HEAP + 0x2020
    p_timeover = HEAP + 0x2030
    p_unequip = HEAP + 0x2040
    p_tpos = HEAP + 0x2050
    p_tvel = HEAP + 0x2060
    p_emit = HEAP + 0x2070

    patches = [
        TraceMemPatch(self_addr + 0x00, _be32(actor_addr)),
        TraceMemPatch(self_addr + 0x24, _be32(p_layer)),
        TraceMemPatch(self_addr + 0x28, _be32(p_level)),
        TraceMemPatch(self_addr + 0x2C, _be32(p_ret_demo)),
        TraceMemPatch(self_addr + 0x30, _be32(p_timeover)),
        TraceMemPatch(self_addr + 0x34, _be32(p_unequip)),
        TraceMemPatch(self_addr + 0x38, _be32(p_tpos)),
        TraceMemPatch(self_addr + 0x3C, _be32(p_tvel)),
        TraceMemPatch(self_addr + 0x40, _be32(p_emit)),
        TraceMemPatch(actor_addr + 0x394, _be32(as_ctrl_addr)),
        TraceMemPatch(HEAP + 0x3000 + 0x394, _be32(HEAP + 0x3800)),
        TraceMemPatch(cur_as_buf, cur_as),
        TraceMemPatch(p_layer, _be32(terror_layer)),
        TraceMemPatch(p_level, _bef32(terror_level)),
        TraceMemPatch(p_ret_demo, bytes([is_return_demo])),
        TraceMemPatch(p_timeover, bytes([is_time_over])),
        TraceMemPatch(p_unequip, bytes([is_need_unequip])),
        TraceMemPatch(p_tpos, _bef32(1.0) + _bef32(2.0) + _bef32(3.0)),
        TraceMemPatch(p_tvel, _bef32(4.0) + _bef32(5.0) + _bef32(6.0)),
        TraceMemPatch(p_emit, b"\0" * 12),
    ]

    lvl_i = int(terror_level)
    # The call can replace the actor, which is read again to change the AS.
    swap = [TraceOutWrite(1, 0, self_addr, _be32(HEAP + 0x3000))] if swap_actor else []
    calls: list[TraceCallMock] = [TraceCallMock(target=FN_GET_CUR_AS_NAME, ret_r3=cur_as_buf, out_writes=swap)]
    if not linked:
        calls.extend(TraceCallMock(target=FN_STR_NOOP) for _ in range(3))
    if cur_as != b"SitOnObject\0":
        calls.append(TraceCallMock(target=FN_CHANGE_AS))
    if not linked:
        calls.append(TraceCallMock(target=FN_CONSTRUCT_ARRAY))
    calls.append(TraceCallMock(target=FN_PARAM_ADD_VEC3))  # TargetPos
    calls.append(TraceCallMock(target=FN_PARAM_ADD_BOOL))  # IsReturnFromDemo
    calls.append(TraceCallMock(target=FN_PARAM_ADD_BOOL))  # IsTimeOver
    if not linked:
        calls.append(TraceCallMock(target=FN_PARAM_ADD_INT))  # TerrorLevel
    calls.append(TraceCallMock(target=FN_PARAM_ADD_BOOL))  # IsNeedUnEquipWeapon
    calls.append(TraceCallMock(target=FN_PARAM_ADD_BOOL))  # IsSitting
    calls.append(TraceCallMock(target=FN_PARAM_ADD_VEC3))  # TargetVel
    calls.append(TraceCallMock(target=FN_PARAM_ADD_ACTOR))  # TerrorEmitter
    if not linked:
        calls.append(TraceCallMock(target=FN_PARAM_ADD_INT))  # TerrorLayer
    calls.append(TraceCallMock(target=FN_CHANGE_CHILD))
    if lvl_i not in (1, 2, 3, 4, 5) and not linked:
        calls.append(TraceCallMock(target=FN_SET_FAILED))
    if linked:
        calls.extend(TraceCallMock(target=FN_BASE_PROC_LINK_RESET) for _ in range(32))
    else:
        calls.append(TraceCallMock(target=FN_DESTROY_ARRAY))

    return TraceCase(entry_addr=0x0332939C, gpr=[self_addr], mem_patches=patches, calls=calls)


def _npc_terror_enter_cases(linked: bool) -> list[TraceCase]:
    def c(**kw: object) -> TraceCase:
        return _npc_terror_enter_case(linked=linked, **kw)  # type: ignore[arg-type]

    return [
        c(terror_level=0.0, cur_as=b"Wait\0"),
        c(terror_level=1.0, cur_as=b"SitOnObject\0", is_return_demo=1),
        c(terror_level=2.0, cur_as=b"Wait\0", is_time_over=1),
        c(terror_level=3.0, cur_as=b"SitOnObject\0", is_need_unequip=1),
        c(terror_level=4.0, cur_as=b"Wait\0"),
        c(terror_level=5.0, cur_as=b"SitOnObject\0"),
        c(terror_level=6.0, cur_as=b"Wait\0"),
        c(terror_level=2.9, cur_as=b"SitOnObjectX\0", swap_actor=True),
    ]


def cases(linked: bool = True) -> list[TraceCase]:
    return [
        *_blown_off_cases(linked),
        *_npc_terror_enter_cases(linked),
        *_npc_terror_cases(linked),
        *_priest_calc_cases(linked),
        *_priest_leave_cases(linked),
    ]
