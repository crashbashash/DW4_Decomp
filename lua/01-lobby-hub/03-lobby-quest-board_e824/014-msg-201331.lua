-- bML01046.lua
-- Asks again whether the player really wants to quit the Item Road game (quest 7), after bML01045.lua, and warns that
-- the money is not given back. Quitting runs quest07stop1.lua, which is empty in this stage, so nothing is called off
-- and the window is not closed here; going on gets the way there and ends the talk.
mswk201331 = "TALKFONT02/font00/I<72>"
funcOneMessage(mswk201331)
mswk20134 = "TALKFONT02/font01/I<73>"
mswk20135 = "TALKFONT02/font02/I<74>"
mswk20136 = "TALKFONT02/font00/I<75>"
funcChoiceMessage(mswk20134, mswk20135)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("quest07stop1.lua")
be:DMcase(1)
funcOneMessage(mswk20136)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMswtEnd()
be:DMrun()
