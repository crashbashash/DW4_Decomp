-- bML01005.lua
-- Offers the talking player two choices at the bank counter: the first opens the bank, the second shows one more page
-- and ends the talk with the Digi-Elf.
mswk20012 = "TALKFONT02/font01/I<0>"
mswk20013 = "TALKFONT02/font02/I<1>"
mswk20014 = "TALKFONT02/font00/I<2>"
funcChoiceMessage(mswk20012, mswk20013)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("bankshop.lua")
be:DMcase(1)
funcOneMessage(mswk20014)
funcCloseMessage("talk", "n_digilff", "デジルフ")
be:DMswtEnd()
be:DMrun()
