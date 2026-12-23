-- bML02070.lua
-- Answer to the first topic in the battle system staff member's menu (bML02069), the types of attacks: one page
-- saying that there are regular attacks and techniques that cost MP. Then bML02073 offers to return to the topics or
-- end the talk.
mswk203281 = "TALKFONT02/font00/I<161>"
funcOneMessage(mswk203281)
be:DMsetLua("bML02073.lua")
be:DMrun()
