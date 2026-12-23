-- n_agumon_02.lua
-- Talk of the third Agumon of the stage (copy 2) in the quest Trader Hall, run by hit_n_agumon.lua when a player
-- speaks to him: three pages, the same on every difficulty, with no choice, no trade and no flag. The words are found
-- in tables/texts/ (make mod-tables) by the mswk names. Which script assigns these names is not known.
funcOpenMessage("talk", "n_agumon", "アグモン")
funcOneMessage(mswk61740)
funcOneMessage(mswk61741)
funcOneMessage(mswk61742)
funcCloseMessage("talk", "n_agumon", "アグモン")
be:DMrun()
