-- n_girumon_02.lua
-- Talk of the third Guilmon (n_girumon, copy 2) in the quest Trader Hall, run by hit_n_girumon.lua when a player
-- speaks to him: two pages, the same on every difficulty, with no choice, no trade and no flag; copies 0 and 1 trade.
-- The words are found in tables/texts/ (make mod-tables) by the mswk names. Which script assigns these names is not
-- known.
funcOpenMessage("talk", "n_girumon", "ギルモン")
funcOneMessage(mswk61743)
funcOneMessage(mswk61744)
funcCloseMessage("talk", "n_girumon", "ギルモン")
be:DMrun()
