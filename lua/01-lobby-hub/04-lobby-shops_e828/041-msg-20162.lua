-- bML01055.lua
-- Lets the player who is talking to PrinceMamemon choose whether to trade. Agreeing runs keychain.lua, which takes
-- disk items (Key Chains) from the first player and gives the next of twelve fixed rewards, weapons or armor, if
-- there is room; refusing gets a disappointed line and ends the talk.
mswk20162 = "TALKFONT02/font01/I<18>"
mswk20163 = "TALKFONT02/font02/I<19>"
mswk20164 = "TALKFONT02/font00/I<20>"
funcChoiceMessage(mswk20162, mswk20163)
-- Goes on by the line chosen by the player who is talking (g_messPlayerNo).
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
-- He agrees to the trade.
be:DMcase(0)
be:DMsetLua("keychain.lua")
-- He refuses.
be:DMcase(1)
funcOneMessage(mswk20164)
funcCloseMessage("talk", "n_prmame", "プリンスマメモン")
be:DMswtEnd()
be:DMrun()
