-- n_agumon_02.lua
-- Talk with the third Agumon (number 2): shows three pages of text and closes the window. He offers no choice and no
-- trade, and no flag is read or set.
funcOpenMessage("talk", "n_agumon", "アグモン")
funcOneMessage(mswk61740)
funcOneMessage(mswk61741)
funcOneMessage(mswk61742)
funcCloseMessage("talk", "n_agumon", "アグモン")
be:DMrun()
