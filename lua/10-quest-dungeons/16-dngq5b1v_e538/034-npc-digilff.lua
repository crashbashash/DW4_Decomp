-- n_digilff_00.lua
-- Talk with the first Digi-Elf (copy 0): opens the talk window, shows five pages and closes it.
funcOpenMessage("talk", "n_digilff", "デジルフ")
funcOneMessage(mswk61733)
funcOneMessage(mswk61734)
funcOneMessage(mswk61735)
funcOneMessage(mswk61736)
funcOneMessage(mswk61737)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
