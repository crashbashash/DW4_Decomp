-- n_digilff_01.lua
-- Talk with the second Digi-Elf (copy 1), the same on every difficulty, started by hit_n_digilff.lua when a player
-- hits, that is addresses, the Digi-Elf: opens the talk window, shows two pages and closes it. No trade and no flag;
-- what the pages say is not known here, the words are in the stage's texts.
funcOpenMessage("talk", "n_digilff", "デジルフ")
funcOneMessage(mswk61738)
funcOneMessage(mswk61739)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
