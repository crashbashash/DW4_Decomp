-- n_agumon_02.lua
-- Talk of the third Agumon of the stage (copy 2), run when a player speaks to him: three pages, the same on every
-- difficulty, with no choice and no flag.
funcOpenMessage("talk", "n_agumon", "アグモン")
funcOneMessage(mswk61740)
funcOneMessage(mswk61741)
funcOneMessage(mswk61742)
funcCloseMessage("talk", "n_agumon", "アグモン")
be:DMrun()
