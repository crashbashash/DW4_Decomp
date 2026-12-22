-- n_dorumon_01.lua
-- Talk with the second Dorumon (copy 1) of the plaza: shows two pages of text and closes, with no choice and no flag.
funcOpenMessage("talk", "n_dorumon", "ドルモン")
funcOneMessage(mswk61745)
funcOneMessage(mswk61746)
funcCloseMessage("talk", "n_dorumon", "ドルモン")
be:DMrun()
