-- n_dorumon_02.lua
-- The talk of the third Dorumon (copy 2) in the stage: opens the talk window, shows three pages and closes it. It is
-- called when a player hits, that is addresses, this Dorumon.
funcOpenMessage("talk", "n_dorumon", "ドルモン")
funcOneMessage(mswk61749)
funcOneMessage(mswk61750)
funcOneMessage(mswk61751)
funcCloseMessage("talk", "n_dorumon", "ドルモン")
be:DMrun()
