# Runtime plugins

The game ships two runtime plugins, `libBecRuntimePlugin` (the Bec framework, 39 manager references)
and `libNdmwRuntimePlugin` (the Ndmw game, 21). Each is an `igObject` whose reflected fields are
references to the module's managers; the plugin's job is to create those managers and hand them to
the Insight core. Their source files share one shape
([Bec](../../src/game/libBecRuntimePlugin.cpp), [Ndmw](../../src/game/libNdmwRuntimePlugin.cpp)).

## Creating the managers

For every field, in a fixed order, `registerPlugin` creates the manager and stores it. `igMoviePlugin` does the same for its single manager. Bec's `_memory` is never created here but is
still added and removed.

## Adding and removing

The second half of `registerPlugin`, and all of `unregisterPlugin`, pass every non-null manager to
`igInsightCore::registerManager` / `igInsightCore::unRegisterManager`. Add does nothing when the manager is
already in the core's `_managerList`; otherwise it appends it, gives the manager the core
and calls its `begin`. Remove does the reverse: `end`, forget the core, drop from the
list. The add and remove orders differ from the field order and from each other; the source keeps
the retail order, since it is the order managers start and stop.
