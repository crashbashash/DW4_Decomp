-- bML01036.lua
-- The same choice as in bML01035.lua, to give up the quest Dungeon of Doom or go on, but the Digi-Elf (n_digilfm)
-- first asks in disbelief whether his offer is being turned down. Giving up runs quest06stop.lua, which clears the
-- quest's flags; going on gets the way to the gate and ends the talk.
mswk201051 = "TALKFONT02/font00/I<44>"
funcOneMessage(mswk201051)
-- The two answers are the same texts as in bML01035.lua: call the deal off, or continue.
mswk20106 = "TALKFONT02/font01/I<41>"
mswk20107 = "TALKFONT02/font02/I<42>"
mswk20108 = "TALKFONT02/font00/I<45>"
funcChoiceMessage(mswk20106, mswk20107)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("quest06stop.lua")
be:DMcase(1)
funcOneMessage(mswk20108)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMswtEnd()
be:DMrun()
