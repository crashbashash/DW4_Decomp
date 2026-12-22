-- n_digilff_01.lua
-- A second, shorter talk of the character n_digilff: opens the talk window, shows two pages and closes it. It offers
-- no choice and sets no flag.
funcOpenMessage("talk", "n_digilff", "デジルフ")
funcOneMessage(mswk61738)
funcOneMessage(mswk61739)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMrun()
