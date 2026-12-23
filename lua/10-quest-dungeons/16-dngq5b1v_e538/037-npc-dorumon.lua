-- n_dorumon_02.lua
-- The talk of the third Dorumon (copy 2) in the stage: opens the talk window, shows three pages and closes it.
-- hit_n_dorumon.lua starts it when a player hits, that is addresses, this Dorumon. He offers no trade and sets no
-- flag; what he says is not known here, the words are in the stage's texts.
funcOpenMessage("talk", "n_dorumon", "ドルモン")
funcOneMessage(mswk61749)
funcOneMessage(mswk61750)
funcOneMessage(mswk61751)
funcCloseMessage("talk", "n_dorumon", "ドルモン")
be:DMrun()
