-- bML01031.lua
-- Part of the Digi-Elf's talk about the quest Trader Hall, reached by the first answer in bML01030.lua: he offers to
-- exchange an item the player has for one of his own. Yes runs quest05end1.lua, no runs quest05end2.lua. Both are
-- empty in this stage, so nothing is exchanged here; the working exchange is in treasure05.lua.
mswk200931 = "TALKFONT02/font00/I<32>"
funcOneMessage(mswk200931)
-- The words of this page and the next still have placeholders where the names of the two items belong.
mswk200932 = "TALKFONT02/font00/I<33>"
funcOneMessage(mswk200932)
mswk200933 = "TALKFONT02/font00/I<34>"
funcOneMessage(mswk200933)
mswk20094 = "TALKFONT02/font01/I<35>"
mswk20095 = "TALKFONT02/font02/I<36>"
funcChoiceMessage(mswk20094, mswk20095)
-- Goes on by the answer of the player who is talking: 0 is to exchange, 1 is to decline.
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("quest05end1.lua")
be:DMcase(1)
be:DMsetLua("quest05end2.lua")
be:DMswtEnd()
be:DMrun()
