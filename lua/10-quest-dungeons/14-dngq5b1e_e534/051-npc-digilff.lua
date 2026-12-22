-- n_digilff_00.lua
-- Talk with the first Digi-Elf (number 0): shows five pages of text and closes the window. There is no choice and no
-- trade, and no flag is read or set.
funcOpenMessage("talk", "n_digilff", "デジルフ")
funcOneMessage(mswk61733)
funcOneMessage(mswk61734)
funcOneMessage(mswk61735)
funcOneMessage(mswk61736)
funcOneMessage(mswk61737)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
