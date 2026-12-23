-- n_digilff_01.lua
-- Talk of the second n_digilff (copy 1) in the quest Trader Hall, run by hit_n_digilff.lua when a player speaks to
-- him: two pages, no choice, no trade and no flag; copy 0 has a talk of five pages. The words are found in
-- tables/texts/ (make mod-tables) by the mswk names. Which script assigns these names, and who he is beyond his
-- Japanese name 'Dejirufu', is not known.
funcOpenMessage("talk", "n_digilff", "デジルフ")
funcOneMessage(mswk61738)
funcOneMessage(mswk61739)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
