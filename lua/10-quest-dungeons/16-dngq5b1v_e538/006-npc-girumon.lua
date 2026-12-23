-- n_girumon_02.lua
-- Talk with the third Guilmon (copy 2), the same on every difficulty: opens the talk window, shows two pages and
-- closes it. hit_n_girumon.lua starts it when a player hits, that is addresses, him. He offers no trade and sets no
-- flag; what he says is not known here, the words are in the stage's texts.
funcOpenMessage("talk", "n_girumon", "ギルモン")
funcOneMessage(mswk61743)
funcOneMessage(mswk61744)
funcCloseMessage("talk", "n_girumon", "ギルモン")
be:DMrun()
