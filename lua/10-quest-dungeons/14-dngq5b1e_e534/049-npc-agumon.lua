-- n_agumon_02.lua
-- Talk with the third Agumon (copy 2) of the plaza, started by hit_n_agumon when a player hits him: shows three pages
-- of text and closes the window. He offers no choice and no trade, and no flag is read or set. The texts are not set
-- here but in start.lua, which prepares the talk texts of the stage; what they are about is not known here.
funcOpenMessage("talk", "n_agumon", "アグモン")
funcOneMessage(mswk61740)
funcOneMessage(mswk61741)
funcOneMessage(mswk61742)
funcCloseMessage("talk", "n_agumon", "アグモン")
be:DMrun()
