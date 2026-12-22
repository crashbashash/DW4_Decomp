-- n_digilff_01.lua
-- Talk with the second Digi-Elf (copy 1) of the plaza: shows two pages of text and closes, with no choice and no
-- flag.
funcOpenMessage("talk", "n_digilff", "デジルフ")
funcOneMessage(mswk61738)
funcOneMessage(mswk61739)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
