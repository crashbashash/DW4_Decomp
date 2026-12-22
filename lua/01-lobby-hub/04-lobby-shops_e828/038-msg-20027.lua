-- bML01010.lua
-- Lets the player who is talking to the Digi-Elf choose whether to enter the armor shop: the first answer opens it,
-- the second gets a closing line and ends the talk.
mswk20027 = "TALKFONT02/font01/I<9>"
mswk20028 = "TALKFONT02/font02/I<10>"
mswk200281 = "TALKFONT02/font00/I<11>"
funcChoiceMessage(mswk20027, mswk20028)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("armorshop.lua")
be:DMcase(1)
funcOneMessage(mswk200281)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMswtEnd()
be:DMrun()
