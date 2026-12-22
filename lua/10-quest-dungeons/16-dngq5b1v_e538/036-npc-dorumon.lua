-- n_dorumon_01.lua
-- The talk of the second Dorumon (copy 1) in the stage: opens the talk window, shows two pages and closes it. It is
-- called when a player hits, that is addresses, this Dorumon.
funcOpenMessage("talk", "n_dorumon", "ドルモン")
funcOneMessage(mswk61745)
funcOneMessage(mswk61746)
funcCloseMessage("talk", "n_dorumon", "ドルモン")
be:DMrun()
