-- n_vmon_02.lua
-- Talk with the third Veemon in the plaza: he says two pages of text, the same on every difficulty, and the window
-- closes. There is no choice and no item exchange.
funcOpenMessage("talk", "n_vmon", "ブイモン")
funcOneMessage(mswk61752)
funcOneMessage(mswk61753)
funcCloseMessage("talk", "n_vmon", "ブイモン")
be:DMrun()
