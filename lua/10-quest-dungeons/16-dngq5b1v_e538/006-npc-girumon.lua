-- n_girumon_02.lua
-- Talk with the Guilmon that is copy 2 of its model: opens the talk window, shows two pages and closes it. It is the
-- same on every difficulty.
funcOpenMessage("talk", "n_girumon", "ギルモン")
funcOneMessage(mswk61743)
funcOneMessage(mswk61744)
funcCloseMessage("talk", "n_girumon", "ギルモン")
be:DMrun()
