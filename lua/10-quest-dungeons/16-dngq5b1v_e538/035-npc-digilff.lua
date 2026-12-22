-- n_digilff_01.lua
-- Talk with the second Digi-Elf (copy 1): opens the talk window, shows two pages and closes it.
funcOpenMessage("talk", "n_digilff", "デジルフ")
funcOneMessage(mswk61738)
funcOneMessage(mswk61739)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
