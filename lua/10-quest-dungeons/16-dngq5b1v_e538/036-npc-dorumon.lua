-- n_dorumon_01.lua
-- The talk of the second Dorumon (copy 1) in the stage: opens the talk window, shows two pages and closes it.
-- hit_n_dorumon.lua starts it when a player hits, that is addresses, this Dorumon. He offers no trade and sets no
-- flag; what he says is not known here, the words are in the stage's texts.
funcOpenMessage("talk", "n_dorumon", "ドルモン")
funcOneMessage(mswk61745)
funcOneMessage(mswk61746)
funcCloseMessage("talk", "n_dorumon", "ドルモン")
be:DMrun()
