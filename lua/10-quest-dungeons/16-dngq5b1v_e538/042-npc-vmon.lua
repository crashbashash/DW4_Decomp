-- n_vmon_02.lua
-- The talk of the third V-mon (copy 2) in the stage: opens the talk window, shows two pages and closes it.
funcOpenMessage("talk", "n_vmon", "ブイモン")
funcOneMessage(mswk61752)
funcOneMessage(mswk61753)
funcCloseMessage("talk", "n_vmon", "ブイモン")
be:DMrun()
