-- n_agumon_02.lua
-- Talk with the third Agumon (copy 2), started by hit_n_agumon.lua when a player hits, that is addresses, him: opens
-- the talk window, shows three pages and closes it. He offers no trade and sets no flag; what he says is not known
-- here, the words are in the stage's texts.
funcOpenMessage("talk", "n_agumon", "アグモン")
funcOneMessage(mswk61740)
funcOneMessage(mswk61741)
funcOneMessage(mswk61742)
funcCloseMessage("talk", "n_agumon", "アグモン")
be:DMrun()
