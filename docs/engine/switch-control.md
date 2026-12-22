# Switch control (`beSwitchCtrl`)

`beSwitchCtrl` ([`src/game/beSwitchCtrl.cpp`](../../src/game/beSwitchCtrl.cpp)) shows or hides every child of
one `igSwitch` at once. It registers each of its rams with the messenger under the `SWITCHCTRL` group
(`beSwitchCtrl::onAddRam`, through `beMessenger::registerReceiverFromInfo`); its info class is
`beSwitchCtrlInfo` (`beSwitchCtrl::getInfoMeta`), whose `_switchNode` is the switch the ram drives.
`beSwitchCtrl::prepare` and the per-frame `beSwitchCtrl::update` are empty: everything happens in
`beSwitchCtrl::onMessage`.

## Messages

The message is resolved against the `MsgAction` enum (`beSwitchCtrl::getMsgActionMetaEnum`): ALLON, ALLOF (0, 1).

- **ALLON**: enables every child of the info's switch (`igSwitch::activateAllChildren`). Replies 1.
- **ALLOF**: disables every child of the info's switch (`igSwitch::deactivateAllChildren`). Replies 1.

Any other message returns 0.

The stage scripts' layer-setup chunks in `lua/` send `be:sd("SWITCHCTRL", nil, -1, "ALLON")` to turn every
switch control's switch on; no script sends ALLOF.
