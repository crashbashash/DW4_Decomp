-- n_dorumon_01.lua
-- Talk of the second Dorumon (copy 1) in the quest Trader Hall, run by hit_n_dorumon.lua when a player speaks to him:
-- two pages, the same on every difficulty, with no choice, no trade and no flag; only copy 0 trades. The words are
-- found in tables/texts/ (make mod-tables) by the mswk names. Which script assigns these names is not known.
funcOpenMessage("talk", "n_dorumon", "ドルモン")
funcOneMessage(mswk61745)
funcOneMessage(mswk61746)
funcCloseMessage("talk", "n_dorumon", "ドルモン")
be:DMrun()
