-- n_girumon_02.lua
-- Talk with the third Girumon (copy 2) of the plaza: shows two pages of text and closes, with no choice and no flag.
funcOpenMessage("talk", "n_girumon", "ギルモン")
funcOneMessage(mswk61743)
funcOneMessage(mswk61744)
funcCloseMessage("talk", "n_girumon", "ギルモン")
be:DMrun()
