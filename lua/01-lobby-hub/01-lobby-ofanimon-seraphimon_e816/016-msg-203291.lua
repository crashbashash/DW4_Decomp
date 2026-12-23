-- bML02071.lua
-- Answer to the second topic in the battle system staff member's menu (bML02069), regular attacks: they do direct
-- damage with the equipped weapon unit, and which attacks are available depends on the weapon unit or the skill
-- level. Then bML02073 offers to return to the topics or end the talk.
mswk203291 = "TALKFONT02/font00/I<162>"
funcOneMessage(mswk203291)
mswk203292 = "TALKFONT02/font00/I<163>"
funcOneMessage(mswk203292)
be:DMsetLua("bML02073.lua")
be:DMrun()
