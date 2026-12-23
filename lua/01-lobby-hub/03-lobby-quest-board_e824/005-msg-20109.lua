-- bML01037.lua
-- Choice in the talk about the quest Dungeon of Doom: hand over the item asked for, or refuse. The answers run
-- quest06end1.lua and quest06end2.lua, which are both empty in this stage, so nothing follows and the talk window is
-- not closed here. The working end of the quest is in treasure06.lua.
mswk20109 = "TALKFONT02/font01/I<46>"
mswk20110 = "TALKFONT02/font02/I<47>"
funcChoiceMessage(mswk20109, mswk20110)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
be:DMcase(0)
be:DMsetLua("quest06end1.lua")
be:DMcase(1)
be:DMsetLua("quest06end2.lua")
be:DMswtEnd()
be:DMrun()
