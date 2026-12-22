-- bML02070.lua
-- Answer to the first topic in the battle system staff member's menu: shows one page of talk, then goes on to the
-- choice between returning to the topics and ending the talk.
mswk203281 = "TALKFONT02/font00/I<161>"
funcOneMessage(mswk203281)
be:DMsetLua("bML02073.lua")
be:DMrun()
