"""Synthetic Player inputs for both the linked library and isolated verification."""

from . import (
    player_actions,
    player_movement,
    player_normal,
    player_throw,
    player_traversal,
)


def cases(linked=True):
    yield from player_normal.cases(linked)
    yield from player_traversal.cases(linked)
    yield from player_actions.cases(linked)
    yield from player_movement.cases(linked)
    yield from player_throw.cases(linked)
