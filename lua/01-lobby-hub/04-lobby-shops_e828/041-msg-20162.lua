-- bML01055.lua
-- Lets the player who is talking to PrinceMamemon choose between two answers: the first runs the key chain script,
-- the second gets a closing line and ends the talk.
mswk20162 = "TALKFONT02/font01/I<18>"
mswk20163 = "TALKFONT02/font02/I<19>"
mswk20164 = "TALKFONT02/font00/I<20>"
funcChoiceMessage(mswk20162, mswk20163)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("keychain.lua")
be:DMcase(1)
funcOneMessage(mswk20164)
funcCloseMessage("talk", "n_prmame", "プリンスマメモン")
be:DMswtEnd()
be:DMrun()
