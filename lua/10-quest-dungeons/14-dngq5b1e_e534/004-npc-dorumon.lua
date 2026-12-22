-- n_dorumon_02.lua
-- Talk with the third Dorumon (copy 2) of the plaza: shows three pages of text and closes, with no choice and no
-- flag.
funcOpenMessage("talk", "n_dorumon", "ドルモン")
funcOneMessage(mswk61749)
funcOneMessage(mswk61750)
funcOneMessage(mswk61751)
funcCloseMessage("talk", "n_dorumon", "ドルモン")
be:DMrun()
