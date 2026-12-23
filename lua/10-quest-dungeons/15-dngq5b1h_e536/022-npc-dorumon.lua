-- n_dorumon_02.lua
-- Talk of the third Dorumon (copy 2) in the quest Trader Hall, run by hit_n_dorumon.lua when a player speaks to him:
-- three pages, the same on every difficulty, with no choice, no trade and no flag; only copy 0 trades. The words are
-- found in tables/texts/ (make mod-tables) by the mswk names. Which script assigns these names is not known.
funcOpenMessage("talk", "n_dorumon", "ドルモン")
funcOneMessage(mswk61749)
funcOneMessage(mswk61750)
funcOneMessage(mswk61751)
funcCloseMessage("talk", "n_dorumon", "ドルモン")
be:DMrun()
