-- n_vmon_02.lua
-- The talk of the third V-mon (copy 2) in the stage, started by hit_n_vmon.lua when a player hits, that is addresses,
-- him: opens the talk window, shows two pages and closes it. He offers no trade and sets no flag. The two texts are
-- not assigned in this file; what they say is not known.
funcOpenMessage("talk", "n_vmon", "ブイモン")
funcOneMessage(mswk61752)
funcOneMessage(mswk61753)
funcCloseMessage("talk", "n_vmon", "ブイモン")
be:DMrun()
