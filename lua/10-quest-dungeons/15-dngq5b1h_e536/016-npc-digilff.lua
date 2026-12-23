-- n_digilff_00.lua
-- Talk of the first n_digilff (copy 0) in the quest Trader Hall, run by hit_n_digilff.lua when a player speaks to
-- him: five pages, no choice, no trade and no flag. The words are not in the scripts; the mswk names find them in
-- tables/texts/ (make mod-tables). Which script assigns these names, and who he is beyond his Japanese name
-- 'Dejirufu', is not known.
funcOpenMessage("talk", "n_digilff", "デジルフ")
funcOneMessage(mswk61733)
funcOneMessage(mswk61734)
funcOneMessage(mswk61735)
funcOneMessage(mswk61736)
funcOneMessage(mswk61737)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
