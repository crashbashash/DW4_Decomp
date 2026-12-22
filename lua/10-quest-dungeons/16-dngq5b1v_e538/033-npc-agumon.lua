-- n_agumon_02.lua
-- Talk with the Agumon that is copy 2 of its model: opens the talk window, shows three pages and closes it.
funcOpenMessage("talk", "n_agumon", "アグモン")
funcOneMessage(mswk61740)
funcOneMessage(mswk61741)
funcOneMessage(mswk61742)
funcCloseMessage("talk", "n_agumon", "アグモン")
be:DMrun()
