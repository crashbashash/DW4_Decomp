-- n_digilff_00.lua
-- Talk with the first Digi-Elf (copy 0), the same on every difficulty, started by hit_n_digilff.lua when a player
-- hits, that is addresses, the Digi-Elf: opens the talk window, shows five pages and closes it. No trade and no flag;
-- what the pages say is not known here, the words are in the stage's texts.
funcOpenMessage("talk", "n_digilff", "デジルフ")
funcOneMessage(mswk61733)
funcOneMessage(mswk61734)
funcOneMessage(mswk61735)
funcOneMessage(mswk61736)
funcOneMessage(mswk61737)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
