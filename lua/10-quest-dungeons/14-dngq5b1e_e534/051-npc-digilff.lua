-- n_digilff_00.lua
-- Talk with the first Digi-Elf (copy 0) of the plaza, started by hit_n_digilff when a player hits the Digi-Elf: shows
-- five pages of text and closes the window. There is no choice and no trade, and no flag is read or set. The texts
-- are not set here but in start.lua, which prepares the talk texts of the stage; what they are about is not known
-- here.
funcOpenMessage("talk", "n_digilff", "デジルフ")
funcOneMessage(mswk61733)
funcOneMessage(mswk61734)
funcOneMessage(mswk61735)
funcOneMessage(mswk61736)
funcOneMessage(mswk61737)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
